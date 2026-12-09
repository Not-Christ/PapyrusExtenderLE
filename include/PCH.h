#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>
#ifdef ERROR
#undef ERROR
#endif
#ifdef GetObject
#undef GetObject
#endif
#ifdef SendMessage
#undef SendMessage
#endif
#ifdef PlaySound
#undef PlaySound
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cassert>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <numeric>
#include <optional>
#include <random>
#include <ranges>
#include <regex>
#include <set>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>
#include <xmmintrin.h>

#include "LE/SkyrimLE.h"

using RE::netimmerse_cast;

#define DLLEXPORT __declspec(dllexport)

using namespace std::literals;
using namespace REX::STR::literals;

namespace RE
{
    namespace literals {}
}
using namespace RE::literals;

template <class K, class D, class H = std::hash<K>, class KEqual = std::equal_to<K>>
using Map = std::unordered_map<K, D, H, KEqual>;

template <class K, class H = std::hash<K>, class KEqual = std::equal_to<K>>
using Set = std::unordered_set<K, H, KEqual>;

namespace dist = clib_util::distribution;

namespace clib_util::editorID
{
    using _GetFormEditorID = const char* (*)(std::uint32_t);

    inline std::string get_editorID(const RE::TESForm* a_form)
    {
        if (!a_form) {
            return {};
        }

        // Covers vanilla-retained EditorIDs (BGSKeyword, TESRace, TESGlobal, etc.)
        // and any form whose GetFormEditorID vtable slot (0x32) is hooked by po3_Tweaks.dll.
        if (const char* edid = a_form->GetFormEditorID(); edid && *edid) {
            return edid;
        }

#ifndef PO3_PE_UNIT_TESTS
        // Fallback to po3_Tweaks.dll's exported GetFormEditorID(formID) for forms where
        // only SetFormEditorID was hooked; returns "" if po3_Tweaks.dll is not loaded.
        if (const auto tweaks = GetModuleHandleA("po3_Tweaks")) {
            if (const auto fn = reinterpret_cast<_GetFormEditorID>(GetProcAddress(tweaks, "GetFormEditorID"))) {
                if (const char* edid = fn(a_form->GetFormID()); edid && *edid) {
                    return edid;
                }
            }
        }
#endif

        return {};
    }
}
namespace editorID = clib_util::editorID;

// =============================================================================
// stl:: Hook Helpers (32-bit x86 Skyrim LE via X86Detour) & Utilities
// =============================================================================
namespace stl
{
    template <class T>
    void write_thunk_call(std::uintptr_t a_src)
    {
        T::func = reinterpret_cast<decltype(T::func)>(
            X86Detour::WriteCall5(a_src, reinterpret_cast<std::uintptr_t>(&T::thunk)));
    }

    template <class F, std::size_t idx, class T>
    void write_vfunc()
    {
        const auto vtbl = LEAddr::Reloc(F::VTABLE_ADDR);
        T::func = reinterpret_cast<decltype(T::func)>(
            X86Detour::WriteVTable(vtbl, idx, reinterpret_cast<std::uintptr_t>(&T::thunk)));
    }

    template <class T, std::size_t BYTES>
    void hook_function_prologue(std::uintptr_t a_src)
    {
        T::func = reinterpret_cast<decltype(T::func)>(
            X86Detour::HookPrologue(a_src, reinterpret_cast<std::uintptr_t>(&T::thunk), BYTES));
    }

    template <class T>
    void hook_function_prologue_auto(std::uintptr_t a_src)
    {
        T::func = reinterpret_cast<decltype(T::func)>(
            X86Detour::HookPrologueAuto(a_src, reinterpret_cast<std::uintptr_t>(&T::thunk)));
    }

    template <typename First, typename... T>
    [[nodiscard]] bool is_in(First&& first, T&&... t)
    {
        return ((first == t) || ...);
    }

    constexpr inline auto enum_range(auto first, auto last)
    {
        return std::views::iota(
                   std::to_underlying(first),
                   std::to_underlying(last)) |
               std::views::transform([](auto enum_val) {
                   return static_cast<decltype(first)>(enum_val);
               });
    }
}

#include "API/API.h"
#include "Common.h"
#include "Version.h"
