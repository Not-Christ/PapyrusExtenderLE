#include "LE/X86Detour.h"

#include <Windows.h>
#include <cstring>
#include <mutex>
#include <vector>

namespace X86Detour
{
    namespace
    {
        std::mutex    g_trampolineMutex;
        std::uint8_t* g_trampolinePage = nullptr;
        std::size_t   g_trampolineUsed = 0;
        constexpr std::size_t kTrampolineCapacity = 4096;

        std::size_t ModRMLength(const std::uint8_t* p, std::size_t& idx) noexcept
        {
            const std::uint8_t modrm = p[idx++];
            const std::uint8_t mod = (modrm >> 6) & 3;
            const std::uint8_t rm = modrm & 7;
            if (mod != 3 && rm == 4) {
                const std::uint8_t sib = p[idx++];
                if (mod == 0 && (sib & 7) == 5) {
                    idx += 4;
                }
            }
            if (mod == 0 && rm == 5) {
                idx += 4;
            } else if (mod == 1) {
                idx += 1;
            } else if (mod == 2) {
                idx += 4;
            }
            return idx;
        }
    }

    std::size_t DecodeInstructionLength32(const std::uint8_t* a_code) noexcept
    {
        if (!a_code) {
            return 0;
        }
        std::size_t idx = 0;
        bool opSizeOverride = false;
        while (idx < 15) {
            const std::uint8_t b = a_code[idx];
            if (b == 0x66) { opSizeOverride = true; ++idx; continue; }
            if (b == 0xF0 || b == 0xF2 || b == 0xF3 || b == 0x67 ||
                b == 0x26 || b == 0x2E || b == 0x36 || b == 0x3E || b == 0x64 || b == 0x65) {
                ++idx;
                continue;
            }
            break;
        }
        const std::uint8_t op = a_code[idx++];
        // Single-byte push/pop/inc/dec/nop/ret/etc.
        if ((op >= 0x40 && op <= 0x5F) || op == 0x90 || op == 0xC3 || op == 0xC9 || op == 0xCC) {
            return idx;
        }
        // push imm8 / push imm32
        if (op == 0x6A) return idx + 1;
        if (op == 0x68) return idx + (opSizeOverride ? 2 : 4);
        // mov r32, imm32 (0xB8..0xBF) / mov r8, imm8 (0xB0..0xB7)
        if (op >= 0xB0 && op <= 0xB7) return idx + 1;
        if (op >= 0xB8 && op <= 0xBF) return idx + (opSizeOverride ? 2 : 4);
        // rel8 jumps
        if ((op >= 0x70 && op <= 0x7F) || op == 0xEB) return idx + 1;
        // rel32 call/jmp
        if (op == 0xE8 || op == 0xE9) return idx + 4;
        // mov al/eax, moffs32
        if (op >= 0xA0 && op <= 0xA3) return idx + 4;
        // ALU reg/rm8/rm32, mov reg/rm, lea, test, xchg
        if ((op <= 0x3B && (op & 7) <= 3) ||
            (op >= 0x84 && op <= 0x8B) || op == 0x8D || op == 0x8F || op == 0xFF) {
            return ModRMLength(a_code, idx);
        }
        // ALU r/m, imm8 (0x80, 0x82, 0x83, 0xC0, 0xC1, 0xC6)
        if (op == 0x80 || op == 0x82 || op == 0x83 || op == 0xC0 || op == 0xC1 || op == 0xC6) {
            ModRMLength(a_code, idx);
            return idx + 1;
        }
        // ALU r/m, imm32 (0x81, 0xC7)
        if (op == 0x81 || op == 0xC7) {
            ModRMLength(a_code, idx);
            return idx + (opSizeOverride ? 2 : 4);
        }
        // test/not/neg/mul/div (0xF6/0xF7)
        if (op == 0xF6 || op == 0xF7) {
            const std::uint8_t reg = (a_code[idx] >> 3) & 7;
            ModRMLength(a_code, idx);
            if (reg == 0 || reg == 1) {
                idx += (op == 0xF6) ? 1 : (opSizeOverride ? 2 : 4);
            }
            return idx;
        }
        // Two-byte opcode 0x0F
        if (op == 0x0F) {
            const std::uint8_t op2 = a_code[idx++];
            if (op2 >= 0x80 && op2 <= 0x8F) return idx + 4; // jcc rel32
            if (op2 == 0x1F || op2 == 0xAF || op2 == 0xB6 || op2 == 0xB7 || op2 == 0xBE || op2 == 0xBF ||
                (op2 >= 0x10 && op2 <= 0x17) || (op2 >= 0x28 && op2 <= 0x2F) || (op2 >= 0x40 && op2 <= 0x4F) ||
                (op2 >= 0x51 && op2 <= 0x5F) || op2 == 0x6E || op2 == 0x6F || op2 == 0x7E || op2 == 0x7F ||
                op2 == 0xD6) {
                return ModRMLength(a_code, idx);
            }
            return 0;
        }
        return 0;
    }

    void* AllocateTrampoline(std::size_t a_size)
    {
        std::lock_guard lk(g_trampolineMutex);
        a_size = (a_size + 15u) & ~static_cast<std::size_t>(15u);
        if (!g_trampolinePage || g_trampolineUsed + a_size > kTrampolineCapacity) {
            g_trampolinePage = static_cast<std::uint8_t*>(
                VirtualAlloc(nullptr, kTrampolineCapacity, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
            g_trampolineUsed = 0;
        }
        if (!g_trampolinePage) {
            return nullptr;
        }
        void* out = g_trampolinePage + g_trampolineUsed;
        g_trampolineUsed += a_size;
        return out;
    }

    bool VerifyBytes(std::uintptr_t a_addr, std::initializer_list<std::uint8_t> a_expected)
    {
        if (!a_addr || a_expected.size() == 0) {
            return false;
        }
        const auto* ptr = reinterpret_cast<const std::uint8_t*>(a_addr);
        std::size_t i = 0;
        for (std::uint8_t b : a_expected) {
            if (ptr[i++] != b) {
                return false;
            }
        }
        return true;
    }

    bool VerifyCallTarget(std::uintptr_t a_callSite, std::uintptr_t a_expectedTarget)
    {
        if (!a_callSite) {
            return false;
        }
        const auto* ptr = reinterpret_cast<const std::uint8_t*>(a_callSite);
        if (ptr[0] != 0xE8) {
            return false;
        }
        std::int32_t rel = 0;
        std::memcpy(&rel, ptr + 1, sizeof(rel));
        return (a_callSite + 5 + static_cast<std::intptr_t>(rel)) == a_expectedTarget;
    }

    bool PatchBytes(std::uintptr_t a_addr, const void* a_data, std::size_t a_size)
    {
        if (!a_addr || !a_data || a_size == 0) {
            return false;
        }
        DWORD oldProtect = 0;
        if (!VirtualProtect(reinterpret_cast<void*>(a_addr), a_size, PAGE_EXECUTE_READWRITE, &oldProtect)) {
            return false;
        }
        std::memcpy(reinterpret_cast<void*>(a_addr), a_data, a_size);
        FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(a_addr), a_size);
        DWORD dummy = 0;
        VirtualProtect(reinterpret_cast<void*>(a_addr), a_size, oldProtect, &dummy);
        return true;
    }

    bool PatchBytes(std::uintptr_t a_addr, std::initializer_list<std::uint8_t> a_bytes)
    {
        std::vector<std::uint8_t> buf(a_bytes.begin(), a_bytes.end());
        return PatchBytes(a_addr, buf.data(), buf.size());
    }

    std::uintptr_t WriteCall5(std::uintptr_t a_callSite, std::uintptr_t a_dest, std::uintptr_t a_expectedTarget)
    {
        if (!a_callSite || !a_dest) {
            return 0;
        }
        const auto* ptr = reinterpret_cast<const std::uint8_t*>(a_callSite);
        if (ptr[0] != 0xE8) {
            return 0;
        }
        std::int32_t origRel = 0;
        std::memcpy(&origRel, ptr + 1, sizeof(origRel));
        const std::uintptr_t origTarget = a_callSite + 5 + static_cast<std::intptr_t>(origRel);
        if (a_expectedTarget && origTarget != a_expectedTarget) {
            return 0;
        }

        std::uint8_t patch[5];
        patch[0] = 0xE8;
        const std::int32_t newRel = static_cast<std::int32_t>(a_dest - (a_callSite + 5));
        std::memcpy(patch + 1, &newRel, sizeof(newRel));
        if (!PatchBytes(a_callSite, patch, sizeof(patch))) {
            return 0;
        }
        return origTarget;
    }

    bool WriteJmp5(std::uintptr_t a_addr, std::uintptr_t a_dest)
    {
        if (!a_addr || !a_dest) {
            return false;
        }
        std::uint8_t patch[5];
        patch[0] = 0xE9;
        const std::int32_t rel = static_cast<std::int32_t>(a_dest - (a_addr + 5));
        std::memcpy(patch + 1, &rel, sizeof(rel));
        return PatchBytes(a_addr, patch, sizeof(patch));
    }

    std::uintptr_t WriteVTable(std::uintptr_t a_vtableAddr, std::size_t a_slotIndex, std::uintptr_t a_dest, std::uintptr_t a_expectedOrig)
    {
        if (!a_vtableAddr || !a_dest) {
            return 0;
        }
        const std::uintptr_t slotAddr = a_vtableAddr + a_slotIndex * sizeof(std::uintptr_t);
        const std::uintptr_t orig = *reinterpret_cast<const std::uintptr_t*>(slotAddr);
        if (a_expectedOrig && orig != a_expectedOrig) {
            return 0;
        }
        if (!PatchBytes(slotAddr, &a_dest, sizeof(a_dest))) {
            return 0;
        }
        return orig;
    }

    std::uintptr_t HookPrologue(std::uintptr_t a_target, std::uintptr_t a_detour, std::size_t a_stolenBytes)
    {
        if (!a_target || !a_detour || a_stolenBytes < 5 || a_stolenBytes > 32) {
            return 0;
        }

        auto* stub = static_cast<std::uint8_t*>(AllocateTrampoline(a_stolenBytes + 5));
        if (!stub) {
            return 0;
        }

        std::memcpy(stub, reinterpret_cast<const void*>(a_target), a_stolenBytes);

        // Fix up 5-byte relative CALL/JMP if copied inside prologue
        std::size_t off = 0;
        while (off < a_stolenBytes) {
            const auto len = DecodeInstructionLength32(stub + off);
            if (len == 0) {
                break;
            }
            if (len == 5 && (stub[off] == 0xE8 || stub[off] == 0xE9)) {
                std::int32_t origRel = 0;
                std::memcpy(&origRel, stub + off + 1, 4);
                const std::uintptr_t absTarget = (a_target + off) + 5 + static_cast<std::intptr_t>(origRel);
                const std::int32_t   newRel = static_cast<std::int32_t>(absTarget - (reinterpret_cast<std::uintptr_t>(stub + off) + 5));
                std::memcpy(stub + off + 1, &newRel, 4);
            }
            off += len;
        }

        stub[a_stolenBytes] = 0xE9;
        const std::uintptr_t jumpBackSrc = reinterpret_cast<std::uintptr_t>(stub + a_stolenBytes);
        const std::uintptr_t jumpBackDst = a_target + a_stolenBytes;
        const std::int32_t   relBack = static_cast<std::int32_t>(jumpBackDst - (jumpBackSrc + 5));
        std::memcpy(stub + a_stolenBytes + 1, &relBack, sizeof(relBack));
        FlushInstructionCache(GetCurrentProcess(), stub, a_stolenBytes + 5);

        std::vector<std::uint8_t> patch(a_stolenBytes, 0x90);
        patch[0] = 0xE9;
        const std::int32_t relDetour = static_cast<std::int32_t>(a_detour - (a_target + 5));
        std::memcpy(patch.data() + 1, &relDetour, sizeof(relDetour));

        if (!PatchBytes(a_target, patch.data(), patch.size())) {
            return 0;
        }

        return reinterpret_cast<std::uintptr_t>(stub);
    }

    std::uintptr_t HookPrologueAuto(std::uintptr_t a_target, std::uintptr_t a_detour)
    {
        if (!a_target || !a_detour) {
            return 0;
        }
        const auto* code = reinterpret_cast<const std::uint8_t*>(a_target);
        std::size_t total = 0;
        while (total < 5) {
            const auto len = DecodeInstructionLength32(code + total);
            if (len == 0 || total + len > 24) {
                return 0;
            }
            total += len;
        }
        return HookPrologue(a_target, a_detour, total);
    }
}
