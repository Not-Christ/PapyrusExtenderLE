#pragma once

namespace Papyrus::Debug
{
	struct detail
	{
		static const bool* resolve_god_mode_ptr() noexcept
		{
#ifdef PO3_PE_UNIT_TESTS
			return nullptr;
#else
			// Verified TESV 1.9.32.0 Papyrus Debug::SetGodMode callback (0x008EE580).
			// Scan its short body (following at most one direct E8/E9 call/jmp) for
			// an absolute 8-bit store (A2 imm32 or 88 /r with mod=00, rm=101 disp32)
			// or a direct call to PlayerCharacter::SetGodMode.
			const auto scan_for_byte_store = [](const std::uint8_t* a_code, std::size_t a_limit, std::uint32_t& a_outCallTarget) -> const bool* {
				a_outCallTarget = 0;
				const auto modBase = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
				const auto dataMin = modBase + 0x00D00000u;
				const auto dataMax = modBase + 0x02000000u;

				std::size_t off = 0;
				while (off < a_limit) {
					const auto* p = a_code + off;
					if (p[0] == 0xC3 || p[0] == 0xC2) {  // ret
						break;
					}
					// A2 imm32 : mov byte ptr [imm32], al
					if (p[0] == 0xA2 && off + 5 <= a_limit) {
						std::uint32_t addr = 0;
						std::memcpy(&addr, p + 1, 4);
						if (addr >= dataMin && addr < dataMax) {
							return reinterpret_cast<const bool*>(static_cast<std::uintptr_t>(addr));
						}
					}
					// 88 modrm disp32 : mov byte ptr [disp32], r8 (mod=00, rm=101)
					if (p[0] == 0x88 && off + 6 <= a_limit && (p[1] & 0xC7) == 0x05) {
						std::uint32_t addr = 0;
						std::memcpy(&addr, p + 2, 4);
						if (addr >= dataMin && addr < dataMax) {
							return reinterpret_cast<const bool*>(static_cast<std::uintptr_t>(addr));
						}
					}
					// C6 05 disp32 imm8 : mov byte ptr [disp32], imm8
					if (p[0] == 0xC6 && off + 7 <= a_limit && p[1] == 0x05) {
						std::uint32_t addr = 0;
						std::memcpy(&addr, p + 2, 4);
						if (addr >= dataMin && addr < dataMax) {
							return reinterpret_cast<const bool*>(static_cast<std::uintptr_t>(addr));
						}
					}
					if ((p[0] == 0xE8 || p[0] == 0xE9) && off + 5 <= a_limit && a_outCallTarget == 0) {
						std::int32_t rel = 0;
						std::memcpy(&rel, p + 1, 4);
						a_outCallTarget = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p + 5) + rel);
					}
					const auto len = X86Detour::DecodeInstructionLength32(p);
					if (len == 0) {
						break;
					}
					off += len;
				}
				return nullptr;
			};

			const auto entry = LEAddr::Reloc(LEAddr::Fn_Papyrus_Debug_SetGodMode);
			std::uint32_t target = 0;
			if (const auto* ptr = scan_for_byte_store(reinterpret_cast<const std::uint8_t*>(entry), 64, target)) {
				return ptr;
			}
			if (target != 0) {
				std::uint32_t nested = 0;
				if (const auto* ptr = scan_for_byte_store(reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(target)), 64, nested)) {
					return ptr;
				}
			}
			REX::WARN("Debug::GetGodMode - failed to resolve LE god mode flag from Debug::SetGodMode (0x{:08X})", entry);
			return nullptr;
#endif
		}

		static bool get_god_mode_impl()
		{
			static const bool* const godModePtr = resolve_god_mode_ptr();
			return godModePtr ? *godModePtr : false;
		}
	};

	void GivePlayerSpellBook(RE::StaticFunctionTag*);
	void DumpAnimationVariables(RE::StaticFunctionTag*, RE::Actor* a_actor, RE::BSFixedString a_prefix);
	bool GetGodMode(RE::StaticFunctionTag*);

	void Bind(VM& a_vm);
}
