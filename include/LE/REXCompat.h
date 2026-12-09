#pragma once

#include <Windows.h>
#include <ShlObj.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <format>
#include <limits>
#include <mutex>
#include <optional>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace REX
{
    template <class T>
    class TSingleton
    {
    public:
        static T* GetSingleton()
        {
            static T singleton;
            return std::addressof(singleton);
        }

    protected:
        TSingleton() = default;
        ~TSingleton() = default;

        TSingleton(const TSingleton&) = delete;
        TSingleton(TSingleton&&) = delete;
        TSingleton& operator=(const TSingleton&) = delete;
        TSingleton& operator=(TSingleton&&) = delete;
    };

    namespace LOG
    {
        inline std::mutex g_logMutex;
        inline FILE*      g_logFile = nullptr;

        inline void Init(const std::string_view a_logName)
        {
            std::lock_guard lk(g_logMutex);
            if (g_logFile) {
                std::fclose(g_logFile);
                g_logFile = nullptr;
            }
            wchar_t docs[MAX_PATH]{};
            if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_MYDOCUMENTS, nullptr, SHGFP_TYPE_CURRENT, docs))) {
                std::filesystem::path dir = std::filesystem::path(docs) / L"My Games" / L"Skyrim" / L"SKSE";
                std::error_code ec;
                std::filesystem::create_directories(dir, ec);
                std::filesystem::path logPath = dir / (std::string(a_logName) + ".log");
                g_logFile = _wfopen(logPath.c_str(), L"w");
            }
        }

        inline void Write(const char* a_level, const std::string& a_msg)
        {
            std::lock_guard lk(g_logMutex);
            SYSTEMTIME st{};
            GetLocalTime(&st);
            char prefix[64];
            std::snprintf(prefix, sizeof(prefix), "[%02u:%02u:%02u.%03u] [%s] ",
                st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, a_level);
            if (g_logFile) {
                std::fputs(prefix, g_logFile);
                std::fputs(a_msg.c_str(), g_logFile);
                std::fputc('\n', g_logFile);
                std::fflush(g_logFile);
            }
            OutputDebugStringA(prefix);
            OutputDebugStringA(a_msg.c_str());
            OutputDebugStringA("\n");
        }
    }

    template <class... Args>
    inline void INFO(std::format_string<Args...> a_fmt, Args&&... a_args)
    {
        LOG::Write("INFO", std::format(a_fmt, std::forward<Args>(a_args)...));
    }

    inline void INFO(std::string_view a_msg) { LOG::Write("INFO", std::string(a_msg)); }

    template <class... Args>
    inline void DEBUG(std::format_string<Args...> a_fmt, Args&&... a_args)
    {
#ifdef _DEBUG
        LOG::Write("DEBUG", std::format(a_fmt, std::forward<Args>(a_args)...));
#else
        (void)a_fmt;
        ((void)a_args, ...);
#endif
    }

    inline void DEBUG(std::string_view a_msg)
    {
#ifdef _DEBUG
        LOG::Write("DEBUG", std::string(a_msg));
#else
        (void)a_msg;
#endif
    }

    template <class... Args>
    inline void WARN(std::format_string<Args...> a_fmt, Args&&... a_args)
    {
        LOG::Write("WARN", std::format(a_fmt, std::forward<Args>(a_args)...));
    }

    inline void WARN(std::string_view a_msg) { LOG::Write("WARN", std::string(a_msg)); }

    template <class... Args>
    inline void ERROR(std::format_string<Args...> a_fmt, Args&&... a_args)
    {
        LOG::Write("ERROR", std::format(a_fmt, std::forward<Args>(a_args)...));
    }

    inline void ERROR(std::string_view a_msg) { LOG::Write("ERROR", std::string(a_msg)); }

    template <class... Args>
    inline void CRITICAL(std::format_string<Args...> a_fmt, Args&&... a_args)
    {
        LOG::Write("CRITICAL", std::format(a_fmt, std::forward<Args>(a_args)...));
    }

    inline void CRITICAL(std::string_view a_msg) { LOG::Write("CRITICAL", std::string(a_msg)); }

    // Typed bitflag wrapper compatible with CommonLibSSE REX::EnumSet / stl::enumeration
    template <class Enum, class Underlying = std::underlying_type_t<Enum>>
    class EnumSet
    {
    public:
        using enum_type = Enum;
        using underlying_type = Underlying;

        constexpr EnumSet() noexcept = default;
        constexpr EnumSet(Enum a_val) noexcept : _impl(static_cast<Underlying>(a_val)) {}
        template <class... Args>
            requires(sizeof...(Args) >= 1 && (std::is_same_v<Args, Enum> && ...))
        constexpr EnumSet(Enum a_first, Args... a_rest) noexcept :
            _impl((static_cast<Underlying>(a_first) | ... | static_cast<Underlying>(a_rest)))
        {}

        constexpr EnumSet& operator=(Enum a_val) noexcept
        {
            _impl = static_cast<Underlying>(a_val);
            return *this;
        }

        constexpr Enum       get() const noexcept { return static_cast<Enum>(_impl); }
        constexpr Underlying underlying() const noexcept { return _impl; }
        constexpr Enum       operator*() const noexcept { return get(); }
        constexpr explicit   operator bool() const noexcept { return _impl != 0; }

        template <class... Args>
        constexpr bool all(Args... a_args) const noexcept
        {
            const Underlying mask = (static_cast<Underlying>(a_args) | ...);
            return (_impl & mask) == mask;
        }

        template <class... Args>
        constexpr bool any(Args... a_args) const noexcept
        {
            const Underlying mask = (static_cast<Underlying>(a_args) | ...);
            return (_impl & mask) != 0;
        }

        template <class... Args>
        constexpr bool none(Args... a_args) const noexcept
        {
            const Underlying mask = (static_cast<Underlying>(a_args) | ...);
            return (_impl & mask) == 0;
        }

        template <class... Args>
        constexpr EnumSet& set(Args... a_args) noexcept
        {
            _impl |= (static_cast<Underlying>(a_args) | ...);
            return *this;
        }

        template <class... Args>
        constexpr EnumSet& reset(Args... a_args) noexcept
        {
            _impl &= ~(static_cast<Underlying>(a_args) | ...);
            return *this;
        }

        constexpr bool operator==(const EnumSet& a_rhs) const noexcept = default;
        constexpr bool operator==(Enum a_rhs) const noexcept { return _impl == static_cast<Underlying>(a_rhs); }

    private:
        Underlying _impl{ 0 };
    };

    template <class Enum, class Underlying = std::underlying_type_t<Enum>>
    using TEnumSet = EnumSet<Enum, Underlying>;

    template <class Enum, class Underlying = std::underlying_type_t<Enum>>
    class TEnum
    {
    public:
        using enum_type = Enum;
        using underlying_type = Underlying;

        constexpr TEnum() noexcept = default;
        constexpr TEnum(Enum a_val) noexcept : _impl(static_cast<Underlying>(a_val)) {}
        constexpr TEnum& operator=(Enum a_val) noexcept
        {
            _impl = static_cast<Underlying>(a_val);
            return *this;
        }

        constexpr Enum       get() const noexcept { return static_cast<Enum>(_impl); }
        constexpr Enum       operator*() const noexcept { return get(); }
        constexpr Underlying underlying() const noexcept { return _impl; }
        constexpr bool       operator==(const TEnum& a_rhs) const noexcept = default;
        constexpr bool       operator==(Enum a_rhs) const noexcept { return _impl == static_cast<Underlying>(a_rhs); }

    private:
        Underlying _impl{ 0 };
    };

    namespace FLT
    {
        inline bool APPROXIMATELY_EQUAL(float a, float b, float eps = std::numeric_limits<float>::epsilon()) noexcept
        {
            return std::fabs(a - b) <= ((std::fabs(a) < std::fabs(b) ? std::fabs(b) : std::fabs(a)) * eps);
        }

        inline bool ESSENTIALLY_EQUAL(float a, float b, float eps = std::numeric_limits<float>::epsilon()) noexcept
        {
            return std::fabs(a - b) <= ((std::fabs(a) > std::fabs(b) ? std::fabs(b) : std::fabs(a)) * eps);
        }
    }

    template <class T>
    class TRandom
    {
    public:
        TRandom() : _engine(std::random_device{}()) {}

        T Generate(T a_min, T a_max)
        {
            if (a_min > a_max) {
                std::swap(a_min, a_max);
            }
            if constexpr (std::is_floating_point_v<T>) {
                std::uniform_real_distribution<T> dist(a_min, a_max);
                return dist(_engine);
            } else {
                std::uniform_int_distribution<T> dist(a_min, a_max);
                return dist(_engine);
            }
        }

    private:
        std::mt19937 _engine;
    };

    namespace STR
    {
        inline bool IS_EMPTY(const char* a_str) noexcept
        {
            return !a_str || a_str[0] == '\0';
        }

        inline bool IEQUALS(std::string_view a_lhs, std::string_view a_rhs) noexcept
        {
            if (a_lhs.size() != a_rhs.size()) {
                return false;
            }
            for (std::size_t i = 0; i < a_lhs.size(); ++i) {
                if (std::tolower(static_cast<unsigned char>(a_lhs[i])) !=
                    std::tolower(static_cast<unsigned char>(a_rhs[i]))) {
                    return false;
                }
            }
            return true;
        }

        inline bool ICONTAINS(std::string_view a_haystack, std::string_view a_needle) noexcept
        {
            if (a_needle.empty()) {
                return true;
            }
            if (a_needle.size() > a_haystack.size()) {
                return false;
            }
            for (std::size_t i = 0; i <= a_haystack.size() - a_needle.size(); ++i) {
                if (IEQUALS(a_haystack.substr(i, a_needle.size()), a_needle)) {
                    return true;
                }
            }
            return false;
        }

        inline void TRIM(std::string& a_str)
        {
            auto isSpace = [](unsigned char c) { return std::isspace(c) != 0; };
            auto begin = std::find_if_not(a_str.begin(), a_str.end(), isSpace);
            auto end = std::find_if_not(a_str.rbegin(), a_str.rend(), isSpace).base();
            if (begin >= end) {
                a_str.clear();
            } else {
                a_str.assign(begin, end);
            }
        }

        inline std::string TRIM_COPY(std::string_view a_str)
        {
            std::string s(a_str);
            TRIM(s);
            return s;
        }

        inline void REPLACE_ALL(std::string& a_str, std::string_view a_from, std::string_view a_to)
        {
            if (a_from.empty()) {
                return;
            }
            std::size_t pos = 0;
            while ((pos = a_str.find(a_from, pos)) != std::string::npos) {
                a_str.replace(pos, a_from.size(), a_to);
                pos += a_to.size();
            }
        }

        inline std::vector<std::string> SPLIT(std::string_view a_str, std::string_view a_delim)
        {
            std::vector<std::string> result;
            if (a_delim.empty()) {
                result.emplace_back(a_str);
                return result;
            }
            std::size_t start = 0;
            while (start <= a_str.size()) {
                const auto pos = a_str.find(a_delim, start);
                if (pos == std::string_view::npos) {
                    result.emplace_back(a_str.substr(start));
                    break;
                }
                result.emplace_back(a_str.substr(start, pos - start));
                start = pos + a_delim.size();
            }
            return result;
        }

        inline bool IS_ONLY_DIGIT(std::string_view a_str) noexcept
        {
            if (a_str.empty()) {
                return false;
            }
            std::size_t i = (a_str[0] == '-' || a_str[0] == '+') ? 1 : 0;
            if (i >= a_str.size()) {
                return false;
            }
            for (; i < a_str.size(); ++i) {
                if (!std::isdigit(static_cast<unsigned char>(a_str[i]))) {
                    return false;
                }
            }
            return true;
        }

        inline bool IS_ONLY_HEX(std::string_view a_str, bool a_requirePrefix = false) noexcept
        {
            if (a_str.empty()) {
                return false;
            }
            if (a_str.size() >= 2 && a_str[0] == '0' && (a_str[1] == 'x' || a_str[1] == 'X')) {
                a_str.remove_prefix(2);
            } else if (a_requirePrefix) {
                return false;
            }
            if (a_str.empty()) {
                return false;
            }
            for (char c : a_str) {
                if (!std::isxdigit(static_cast<unsigned char>(c))) {
                    return false;
                }
            }
            return true;
        }

        inline bool IS_ONLY_SPACE(std::string_view a_str) noexcept
        {
            return std::ranges::all_of(a_str, [](unsigned char c) { return std::isspace(c) != 0; });
        }

        template <class T>
        inline T TO_NUM(std::string_view a_str, bool a_hex = false)
        {
            std::string s = TRIM_COPY(a_str);
            if (s.empty()) {
                return T{};
            }
            if constexpr (std::is_enum_v<T>) {
                return static_cast<T>(TO_NUM<std::underlying_type_t<T>>(s, a_hex));
            } else if constexpr (std::is_floating_point_v<T>) {
                return static_cast<T>(std::stof(s));
            } else if constexpr (std::is_signed_v<T>) {
                return static_cast<T>(std::stoll(s, nullptr, a_hex ? 16 : 10));
            } else {
                return static_cast<T>(std::stoull(s, nullptr, a_hex ? 16 : 10));
            }
        }

        constexpr std::uint32_t CONST_HASH(std::string_view a_str) noexcept
        {
            std::uint32_t hash = 2166136261u;
            for (unsigned char c : a_str) {
                hash ^= c;
                hash *= 16777619u;
            }
            return hash;
        }

        namespace literals
        {
            constexpr std::uint32_t operator""_h(const char* a_str, std::size_t a_len) noexcept
            {
                return CONST_HASH(std::string_view(a_str, a_len));
            }
        }
    }
}

// Lightweight drop-in for frozen::unordered_map and frozen::bidirectional_map
namespace frozen
{
    template <typename K, typename V, std::size_t N>
    struct unordered_map
    {
        std::array<std::pair<K, V>, N> entries{};

        constexpr unordered_map() = default;
        constexpr unordered_map(std::initializer_list<std::pair<K, V>> a_list)
        {
            std::size_t i = 0;
            for (const auto& kv : a_list) {
                if (i < N) {
                    entries[i++] = kv;
                }
            }
        }
        constexpr unordered_map(const std::array<std::pair<K, V>, N>& a_arr) : entries(a_arr) {}

        constexpr const std::pair<K, V>* begin() const noexcept { return entries.data(); }
        constexpr const std::pair<K, V>* end() const noexcept { return entries.data() + N; }

        constexpr const std::pair<K, V>* find(const K& a_key) const noexcept
        {
            for (std::size_t i = 0; i < N; ++i) {
                if (entries[i].first == a_key) {
                    return &entries[i];
                }
            }
            return end();
        }
    };

    template <typename K, typename V, std::size_t N>
    struct bidirectional_map
    {
        constexpr bidirectional_map() = delete;

        constexpr bidirectional_map(std::initializer_list<std::pair<K, V>> list) :
            _map(list),
            _reverseMap(reverse(list))
        {}

        constexpr const V* find(const K& key) const
        {
            auto it = _map.find(key);
            return (it != _map.end()) ? &it->second : nullptr;
        }

        constexpr const K* find(const V& value) const
        {
            auto it = _reverseMap.find(value);
            return (it != _reverseMap.end()) ? &it->second : nullptr;
        }

    private:
        static constexpr std::array<std::pair<V, K>, N> reverse(const std::initializer_list<std::pair<K, V>>& list)
        {
            std::array<std::pair<V, K>, N> reversed{};
            std::size_t                    i = 0;
            for (auto it = list.begin(); it != list.end(); ++it) {
                reversed[i++] = { it->second, it->first };
            }
            return reversed;
        }

        const frozen::unordered_map<K, V, N> _map;
        const frozen::unordered_map<V, K, N> _reverseMap;
    };
}

// Drop-in replacements for boost::unordered_flat_map / boost::unordered_flat_set
template <class K, class D, class H = std::hash<K>, class KEqual = std::equal_to<K>>
using Map = std::unordered_map<K, D, H, KEqual>;

template <class K, class H = std::hash<K>, class KEqual = std::equal_to<K>>
using Set = std::unordered_set<K, H, KEqual>;

// ClibUtil::distribution replacement (used by ConditionParser)
namespace clib_util::distribution
{
    enum RECORD_TYPE : std::uint32_t
    {
        kNone = 0,
        kFormID,
        kEditorID,
        kFormIDMod
    };

    inline bool is_mod_name(std::string_view a_str)
    {
        auto lower = std::string(a_str);
        std::ranges::transform(lower, lower.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return lower.ends_with(".esp") || lower.ends_with(".esm") || lower.ends_with(".esl");
    }

    inline RECORD_TYPE get_record_type(std::string_view a_str)
    {
        if (a_str.find('~') != std::string_view::npos) {
            return kFormIDMod;
        }
        if (REX::STR::IS_ONLY_HEX(a_str, true)) {
            return kFormID;
        }
        return kEditorID;
    }

    inline std::pair<std::uint32_t, std::string> split_entry(std::string_view a_str)
    {
        auto parts = REX::STR::SPLIT(a_str, "~");
        if (parts.size() >= 2) {
            REX::STR::TRIM(parts[0]);
            REX::STR::TRIM(parts[1]);
            return { REX::STR::TO_NUM<std::uint32_t>(parts[0], true), parts[1] };
        }
        return { 0u, {} };
    }
}
