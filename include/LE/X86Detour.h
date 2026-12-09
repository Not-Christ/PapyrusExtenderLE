#pragma once

#include <cstddef>
#include <cstdint>
#include <initializer_list>

namespace X86Detour
{
    bool VerifyBytes(std::uintptr_t a_addr, std::initializer_list<std::uint8_t> a_expected);
    bool VerifyCallTarget(std::uintptr_t a_callSite, std::uintptr_t a_expectedTarget);

    bool PatchBytes(std::uintptr_t a_addr, const void* a_data, std::size_t a_size);
    bool PatchBytes(std::uintptr_t a_addr, std::initializer_list<std::uint8_t> a_bytes);

    std::uintptr_t WriteCall5(std::uintptr_t a_callSite, std::uintptr_t a_dest, std::uintptr_t a_expectedTarget = 0);
    bool           WriteJmp5(std::uintptr_t a_addr, std::uintptr_t a_dest);
    std::uintptr_t WriteVTable(std::uintptr_t a_vtableAddr, std::size_t a_slotIndex, std::uintptr_t a_dest, std::uintptr_t a_expectedOrig = 0);

    std::size_t    DecodeInstructionLength32(const std::uint8_t* a_code) noexcept;
    std::uintptr_t HookPrologue(std::uintptr_t a_target, std::uintptr_t a_detour, std::size_t a_stolenBytes);
    std::uintptr_t HookPrologueAuto(std::uintptr_t a_target, std::uintptr_t a_detour);

    void* AllocateTrampoline(std::size_t a_size);
}
