#pragma once

#include "LE/LEAddresses.h"
#include "LE/REXCompat.h"
#include "LE/PapyrusVM.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace RE
{
    inline constexpr float NI_INFINITY = std::numeric_limits<float>::infinity();

    constexpr float deg_to_rad(float a_deg) noexcept
    {
        return a_deg * (3.14159265358979323846f / 180.0f);
    }

    namespace BSContainer
    {
        enum class ForEachResult : std::uint32_t
        {
            kStop = 0,
            kContinue = 1
        };
    }

    // =========================================================================
    // Runtime RTTI cast helper (TESV.exe 1.9.32.0 __RTDynamicCast)
    // =========================================================================
    inline void* Runtime_DynamicCast(const void* a_src, std::uintptr_t a_fromRTTI, std::uintptr_t a_toRTTI) noexcept
    {
        if (!a_src) {
            return nullptr;
        }
#ifdef PO3_PE_UNIT_TESTS
        (void)a_fromRTTI; (void)a_toRTTI;
        return nullptr;
#else
        using fn_t = void*(__cdecl*)(void*, std::uint32_t, const void*, const void*, std::uint32_t);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Runtime_DynamicCast))(
            const_cast<void*>(a_src),
            0,
            reinterpret_cast<const void*>(LEAddr::Reloc(a_fromRTTI)),
            reinterpret_cast<const void*>(LEAddr::Reloc(a_toRTTI)),
            0);
#endif
    }

    template <class T>
    struct RTTITrait
    {
        static constexpr std::uintptr_t value = 0;
    };

    template <class To, class From>
    To skyrim_cast(From* a_from) noexcept
    {
        if (!a_from) {
            return nullptr;
        }
        using CleanTo = std::remove_cv_t<std::remove_pointer_t<To>>;
        using CleanFrom = std::remove_cv_t<From>;
        if constexpr (std::is_base_of_v<CleanTo, CleanFrom>) {
            return static_cast<To>(a_from);
        } else if constexpr (RTTITrait<CleanFrom>::value != 0 && RTTITrait<CleanTo>::value != 0) {
            return reinterpret_cast<To>(Runtime_DynamicCast(a_from, RTTITrait<CleanFrom>::value, RTTITrait<CleanTo>::value));
        } else {
            return nullptr;
        }
    }

    // =========================================================================
    // Basic Math & Color Types (32-bit LE ABI)
    // =========================================================================
    struct NiPoint2
    {
        float x{ 0.0f };
        float y{ 0.0f };
    };
    static_assert(sizeof(NiPoint2) == 0x08);

    struct NiPoint3
    {
        float x{ 0.0f };
        float y{ 0.0f };
        float z{ 0.0f };

        constexpr NiPoint3() noexcept = default;
        constexpr NiPoint3(float a_x, float a_y, float a_z) noexcept : x(a_x), y(a_y), z(a_z) {}

        NiPoint3 operator+(const NiPoint3& a_rhs) const noexcept { return { x + a_rhs.x, y + a_rhs.y, z + a_rhs.z }; }
        NiPoint3 operator-(const NiPoint3& a_rhs) const noexcept { return { x - a_rhs.x, y - a_rhs.y, z - a_rhs.z }; }
        NiPoint3 operator*(float a_s) const noexcept { return { x * a_s, y * a_s, z * a_s }; }
        NiPoint3 operator/(float a_s) const noexcept { return { x / a_s, y / a_s, z / a_s }; }

        float Length() const noexcept { return std::sqrt(x * x + y * y + z * z); }
        float GetDistance(const NiPoint3& a_rhs) const noexcept { return (*this - a_rhs).Length(); }
        float GetSquaredDistance(const NiPoint3& a_rhs) const noexcept
        {
            const float dx = x - a_rhs.x, dy = y - a_rhs.y, dz = z - a_rhs.z;
            return dx * dx + dy * dy + dz * dz;
        }
    };
    static_assert(sizeof(NiPoint3) == 0x0C);

    struct NiMatrix3
    {
        float entry[3][3]{
            { 1.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f }
        };

        void SetEulerAnglesXYZ(float a_x, float a_y, float a_z) noexcept
        {
            const float cx = std::cos(a_x), sx = std::sin(a_x);
            const float cy = std::cos(a_y), sy = std::sin(a_y);
            const float cz = std::cos(a_z), sz = std::sin(a_z);
            entry[0][0] = cy * cz;
            entry[0][1] = -cy * sz;
            entry[0][2] = sy;
            entry[1][0] = sx * sy * cz + cx * sz;
            entry[1][1] = -sx * sy * sz + cx * cz;
            entry[1][2] = -sx * cy;
            entry[2][0] = -cx * sy * cz + sx * sz;
            entry[2][1] = cx * sy * sz + sx * cz;
            entry[2][2] = cx * cy;
        }

        void SetEulerAnglesXYZ(const NiPoint3& a_rot) noexcept
        {
            SetEulerAnglesXYZ(a_rot.x, a_rot.y, a_rot.z);
        }

        bool ToEulerAnglesXYZ(float& a_x, float& a_y, float& a_z) const noexcept
        {
            const float sy = std::clamp(entry[0][2], -1.0f, 1.0f);
            a_y = std::asin(sy);
            if (std::fabs(sy) < 0.99999f) {
                a_x = std::atan2(-entry[1][2], entry[2][2]);
                a_z = std::atan2(-entry[0][1], entry[0][0]);
                return true;
            }
            a_x = std::atan2(entry[2][1], entry[1][1]);
            a_z = 0.0f;
            return false;
        }
    };
    static_assert(sizeof(NiMatrix3) == 0x24);

    struct NiTransform
    {
        NiMatrix3 rotate{};
        NiPoint3  translate{};
        float     scale{ 1.0f };
    };
    static_assert(sizeof(NiTransform) == 0x34);

    struct NiBound
    {
        NiPoint3 center{};
        float    radius{ 0.0f };
    };
    static_assert(sizeof(NiBound) == 0x10);

    struct NiColor
    {
        float red{ 0.0f };
        float green{ 0.0f };
        float blue{ 0.0f };

        constexpr NiColor() noexcept = default;
        constexpr NiColor(float a_r, float a_g, float a_b) noexcept : red(a_r), green(a_g), blue(a_b) {}
        explicit constexpr NiColor(std::uint32_t a_hex) noexcept :
            red(((a_hex >> 16) & 0xFF) / 255.0f),
            green(((a_hex >> 8) & 0xFF) / 255.0f),
            blue((a_hex & 0xFF) / 255.0f)
        {}

        std::uint32_t ToInt() const noexcept
        {
            const auto r = static_cast<std::uint32_t>(std::clamp(red, 0.0f, 1.0f) * 255.0f + 0.5f);
            const auto g = static_cast<std::uint32_t>(std::clamp(green, 0.0f, 1.0f) * 255.0f + 0.5f);
            const auto b = static_cast<std::uint32_t>(std::clamp(blue, 0.0f, 1.0f) * 255.0f + 0.5f);
            return (r << 16) | (g << 8) | b;
        }
        std::string ToHex() const
        {
            return std::format("{:06X}", ToInt() & 0xFFFFFFu);
        }
        constexpr bool operator==(const NiColor& a_rhs) const noexcept
        {
            return red == a_rhs.red && green == a_rhs.green && blue == a_rhs.blue;
        }
        constexpr bool operator!=(const NiColor& a_rhs) const noexcept { return !(*this == a_rhs); }
    };
    static_assert(sizeof(NiColor) == 0x0C);

    struct NiColorA
    {
        float red{ 0.0f };
        float green{ 0.0f };
        float blue{ 0.0f };
        float alpha{ 1.0f };

        constexpr NiColorA() noexcept = default;
        constexpr NiColorA(float a_r, float a_g, float a_b, float a_a = 1.0f) noexcept :
            red(a_r), green(a_g), blue(a_b), alpha(a_a)
        {}
    };
    static_assert(sizeof(NiColorA) == 0x10);

    struct Color
    {
        std::uint8_t red{ 0 };
        std::uint8_t green{ 0 };
        std::uint8_t blue{ 0 };
        std::uint8_t alpha{ 0 };

        constexpr std::uint8_t& operator[](std::size_t a_idx) noexcept
        {
            return a_idx == 0 ? red : (a_idx == 1 ? green : (a_idx == 2 ? blue : alpha));
        }
        constexpr std::uint8_t operator[](std::size_t a_idx) const noexcept
        {
            return a_idx == 0 ? red : (a_idx == 1 ? green : (a_idx == 2 ? blue : alpha));
        }

        constexpr Color() noexcept = default;
        constexpr Color(std::uint8_t a_r, std::uint8_t a_g, std::uint8_t a_b, std::uint8_t a_a = 0) noexcept :
            red(a_r), green(a_g), blue(a_b), alpha(a_a)
        {}
        explicit constexpr Color(std::uint32_t a_hex) noexcept :
            red(static_cast<std::uint8_t>((a_hex >> 16) & 0xFF)),
            green(static_cast<std::uint8_t>((a_hex >> 8) & 0xFF)),
            blue(static_cast<std::uint8_t>(a_hex & 0xFF)),
            alpha(static_cast<std::uint8_t>((a_hex >> 24) & 0xFF))
        {}
        explicit Color(const NiColor& a_c) noexcept :
            red(static_cast<std::uint8_t>(std::clamp(a_c.red, 0.0f, 1.0f) * 255.0f + 0.5f)),
            green(static_cast<std::uint8_t>(std::clamp(a_c.green, 0.0f, 1.0f) * 255.0f + 0.5f)),
            blue(static_cast<std::uint8_t>(std::clamp(a_c.blue, 0.0f, 1.0f) * 255.0f + 0.5f)),
            alpha(0)
        {}

        constexpr std::uint32_t ToInt() const noexcept
        {
            return (static_cast<std::uint32_t>(red) << 16) |
                   (static_cast<std::uint32_t>(green) << 8) |
                   static_cast<std::uint32_t>(blue);
        }

        operator NiColor() const noexcept
        {
            return NiColor(red / 255.0f, green / 255.0f, blue / 255.0f);
        }
    };
    static_assert(sizeof(Color) == 0x04);

    namespace ColorUtil
    {
        enum class BLEND_MODE : std::uint32_t
        {
            kDarken = 0,
            kMultiply,
            kColorBurn,
            kLinearBurn,
            kDarkerColor,
            kLighten,
            kScreen,
            kColorDodge,
            kLinearDodge,
            kLighterColor,
            kOverlay,
            kSoftLight,
            kHardLight,
            kVividLight,
            kLinearLight,
            kPinLight,
            kHardMix,
            kDifference,
            kExclusion,
            kSubtract,
            kDivide
        };

        inline float CalcLuminance(const NiColor& a_c) noexcept
        {
            return 0.2126f * a_c.red + 0.7152f * a_c.green + 0.0722f * a_c.blue;
        }

        inline float CalcLuminance(const Color& a_c) noexcept
        {
            return (0.2126f * a_c.red + 0.7152f * a_c.green + 0.0722f * a_c.blue) / 255.0f;
        }

        inline NiColor Mix(const NiColor& a_src, const NiColor& a_dst, float a_alpha) noexcept
        {
            const float t = std::clamp(a_alpha, 0.0f, 1.0f);
            auto mixCh = [t](float a, float b) {
                return std::sqrt(std::max(0.0f, (1.0f - t) * a * a + t * b * b));
            };
            return { mixCh(a_src.red, a_dst.red), mixCh(a_src.green, a_dst.green), mixCh(a_src.blue, a_dst.blue) };
        }

        inline Color Mix(const Color& a_src, const Color& a_dst, float a_alpha) noexcept
        {
            return Color(Mix(NiColor(a_src), NiColor(a_dst), a_alpha));
        }

        inline float BlendChannel(float a_src, float a_dst, BLEND_MODE a_mode) noexcept
        {
            switch (a_mode) {
            case BLEND_MODE::kDarken:       return std::min(a_src, a_dst);
            case BLEND_MODE::kMultiply:     return a_src * a_dst;
            case BLEND_MODE::kColorBurn:    return a_dst <= 0.0f ? 0.0f : std::max(0.0f, 1.0f - (1.0f - a_src) / a_dst);
            case BLEND_MODE::kLinearBurn:   return std::max(0.0f, a_src + a_dst - 1.0f);
            case BLEND_MODE::kLighten:      return std::max(a_src, a_dst);
            case BLEND_MODE::kScreen:       return 1.0f - (1.0f - a_src) * (1.0f - a_dst);
            case BLEND_MODE::kColorDodge:   return a_dst >= 1.0f ? 1.0f : std::min(1.0f, a_src / (1.0f - a_dst));
            case BLEND_MODE::kLinearDodge:  return std::min(1.0f, a_src + a_dst);
            case BLEND_MODE::kOverlay:      return a_src < 0.5f ? (2.0f * a_src * a_dst) : (1.0f - 2.0f * (1.0f - a_src) * (1.0f - a_dst));
            case BLEND_MODE::kSoftLight:    return (1.0f - 2.0f * a_dst) * a_src * a_src + 2.0f * a_dst * a_src;
            case BLEND_MODE::kHardLight:    return a_dst < 0.5f ? (2.0f * a_src * a_dst) : (1.0f - 2.0f * (1.0f - a_src) * (1.0f - a_dst));
            case BLEND_MODE::kVividLight:   return a_dst < 0.5f ? BlendChannel(a_src, 2.0f * a_dst, BLEND_MODE::kColorBurn) : BlendChannel(a_src, 2.0f * (a_dst - 0.5f), BLEND_MODE::kColorDodge);
            case BLEND_MODE::kLinearLight:  return std::clamp(a_src + 2.0f * a_dst - 1.0f, 0.0f, 1.0f);
            case BLEND_MODE::kPinLight:     return a_dst < 0.5f ? std::min(a_src, 2.0f * a_dst) : std::max(a_src, 2.0f * (a_dst - 0.5f));
            case BLEND_MODE::kHardMix:      return (a_src + a_dst >= 1.0f) ? 1.0f : 0.0f;
            case BLEND_MODE::kDifference:   return std::fabs(a_src - a_dst);
            case BLEND_MODE::kExclusion:    return a_src + a_dst - 2.0f * a_src * a_dst;
            case BLEND_MODE::kSubtract:     return std::max(0.0f, a_src - a_dst);
            case BLEND_MODE::kDivide:       return a_dst <= 0.0f ? 1.0f : std::min(1.0f, a_src / a_dst);
            default:                        return a_dst;
            }
        }

        inline NiColor Blend(const NiColor& a_src, const NiColor& a_dst, BLEND_MODE a_mode, float a_alpha) noexcept
        {
            NiColor blended;
            if (a_mode == BLEND_MODE::kDarkerColor) {
                blended = CalcLuminance(a_src) < CalcLuminance(a_dst) ? a_src : a_dst;
            } else if (a_mode == BLEND_MODE::kLighterColor) {
                blended = CalcLuminance(a_src) > CalcLuminance(a_dst) ? a_src : a_dst;
            } else {
                blended = {
                    BlendChannel(a_src.red, a_dst.red, a_mode),
                    BlendChannel(a_src.green, a_dst.green, a_mode),
                    BlendChannel(a_src.blue, a_dst.blue, a_mode)
                };
            }
            const float t = std::clamp(a_alpha, 0.0f, 1.0f);
            return {
                a_src.red * (1.0f - t) + blended.red * t,
                a_src.green * (1.0f - t) + blended.green * t,
                a_src.blue * (1.0f - t) + blended.blue * t
            };
        }

        inline Color Blend(const Color& a_src, const Color& a_dst, BLEND_MODE a_mode, float a_alpha) noexcept
        {
            return Color(Blend(NiColor(a_src), NiColor(a_dst), a_mode, a_alpha));
        }
    }

    // =========================================================================
    // Locks (TESV.exe 1.9.32.0 ABI)
    // =========================================================================
    struct BSReadWriteLock
    {
        volatile std::uint32_t writerThread{ 0 };
        volatile std::uint32_t lock{ 0 };

        void LockForRead() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSReadWriteLock*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSRWLock_LockWrite))(this);
#endif
        }
        void UnlockForRead() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSReadWriteLock*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSRWLock_UnlockWrite))(this);
#endif
        }
        void LockForWrite() noexcept { LockForRead(); }
        void UnlockForWrite() noexcept { UnlockForRead(); }
    };
    static_assert(sizeof(BSReadWriteLock) == 0x08);

    struct BSReadLockGuard
    {
        BSReadWriteLock& lock;
        explicit BSReadLockGuard(BSReadWriteLock& a_lock) noexcept : lock(a_lock) { lock.LockForRead(); }
        ~BSReadLockGuard() noexcept { lock.UnlockForRead(); }
    };

    struct BSWriteLockGuard
    {
        BSReadWriteLock& lock;
        explicit BSWriteLockGuard(BSReadWriteLock& a_lock) noexcept : lock(a_lock) { lock.LockForWrite(); }
        ~BSWriteLockGuard() noexcept { lock.UnlockForWrite(); }
    };

    using BSSpinLock = BSScript::BSSpinLock;

    struct BSSpinLockGuard
    {
        BSSpinLock& lock;
        explicit BSSpinLockGuard(BSSpinLock& a_lock) noexcept : lock(a_lock) { lock.Lock(); }
        ~BSSpinLockGuard() noexcept { lock.Unlock(); }
    };

    // =========================================================================
    // BSString (TESV.exe 1.9.32.0 ABI, 8 bytes)
    // =========================================================================
    class BSString
    {
    public:
        char*         m_data{ nullptr };    // 00
        std::uint16_t m_dataLen{ 0 };       // 04
        std::uint16_t m_bufLen{ 0 };        // 06

        BSString() noexcept = default;
        ~BSString() noexcept
        {
            if (m_data) {
                FormHeap_Free(m_data);
                m_data = nullptr;
                m_dataLen = 0;
                m_bufLen = 0;
            }
        }

        const char* c_str() const noexcept { return m_data ? m_data : ""; }
        bool empty() const noexcept { return !m_data || m_data[0] == '\0'; }
        std::size_t size() const noexcept { return m_data ? std::strlen(m_data) : 0; }
        operator std::string_view() const noexcept { return c_str(); }
        bool operator==(const char* a_rhs) const noexcept { return _stricmp(c_str(), a_rhs ? a_rhs : "") == 0; }
        bool operator==(std::string_view a_rhs) const noexcept { return std::string_view(c_str()) == a_rhs; }
        bool operator==(const BSString& a_rhs) const noexcept { return _stricmp(c_str(), a_rhs.c_str()) == 0; }
    };
    static_assert(sizeof(BSString) == 0x08);

    // =========================================================================
    // Engine Containers (32-bit LE ABI)
    // =========================================================================
    template <class T>
    class BSTArray
    {
    public:
        using value_type = T;
        using size_type = std::uint32_t;

        T*            _data{ nullptr };     // 00
        std::uint32_t _capacity{ 0 };       // 04
        std::uint32_t _size{ 0 };           // 08

        T* data() noexcept { return _data; }
        const T* data() const noexcept { return _data; }
        std::uint32_t size() const noexcept { return _size; }
        std::uint32_t capacity() const noexcept { return _capacity; }
        bool empty() const noexcept { return _size == 0; }

        T& operator[](std::uint32_t a_i) noexcept { return _data[a_i]; }
        const T& operator[](std::uint32_t a_i) const noexcept { return _data[a_i]; }

        T* begin() noexcept { return _data; }
        T* end() noexcept { return _data ? _data + _size : nullptr; }
        const T* begin() const noexcept { return _data; }
        const T* end() const noexcept { return _data ? _data + _size : nullptr; }
        const T* cbegin() const noexcept { return begin(); }
        const T* cend() const noexcept { return end(); }

        void reserve(std::uint32_t a_newCap)
        {
            if (a_newCap <= _capacity) {
                return;
            }
            T* newBuf = static_cast<T*>(FormHeap_Allocate(sizeof(T) * a_newCap));
            if (!newBuf) {
                return;
            }
            for (std::uint32_t i = 0; i < _size; ++i) {
                new (&newBuf[i]) T(std::move(_data[i]));
                _data[i].~T();
            }
            if (_data) {
                FormHeap_Free(_data);
            }
            _data = newBuf;
            _capacity = a_newCap;
        }

        void push_back(const T& a_val)
        {
            if (_size >= _capacity) {
                reserve(_capacity ? _capacity * 2 : 4);
            }
            new (&_data[_size++]) T(a_val);
        }

        void emplace_back(T&& a_val)
        {
            if (_size >= _capacity) {
                reserve(_capacity ? _capacity * 2 : 4);
            }
            new (&_data[_size++]) T(std::move(a_val));
        }

        T* erase(T* a_pos)
        {
            if (!_data || a_pos < _data || a_pos >= _data + _size) {
                return end();
            }
            const auto idx = static_cast<std::uint32_t>(a_pos - _data);
            _data[idx].~T();
            for (std::uint32_t i = idx; i + 1 < _size; ++i) {
                new (&_data[i]) T(std::move(_data[i + 1]));
                _data[i + 1].~T();
            }
            --_size;
            return _data + idx;
        }

        void clear()
        {
            for (std::uint32_t i = 0; i < _size; ++i) {
                _data[i].~T();
            }
            _size = 0;
        }
    };
    static_assert(sizeof(BSTArray<void*>) == 0x0C);

    template <class T>
    class BSTSmallArray
    {
    public:
        union Data
        {
            T* heap;
            T  local;
        } _data;              // 00
        std::uint32_t _cap;   // 04 (bit 31 = local flag)
        std::uint32_t _size;  // 08

        bool is_local() const noexcept { return (_cap & 0x80000000u) != 0; }
        std::uint32_t size() const noexcept { return _size; }
        bool empty() const noexcept { return _size == 0; }
        T* data() noexcept { return is_local() ? &_data.local : _data.heap; }
        const T* data() const noexcept { return is_local() ? &_data.local : _data.heap; }
        T* begin() noexcept { return data(); }
        T* end() noexcept { return data() + _size; }
        const T* begin() const noexcept { return data(); }
        const T* end() const noexcept { return data() + _size; }
        T& operator[](std::uint32_t a_i) noexcept { return data()[a_i]; }
        const T& operator[](std::uint32_t a_i) const noexcept { return data()[a_i]; }
    };
    static_assert(sizeof(BSTSmallArray<void*>) == 0x0C);

    template <class T>
    class BSScrapArray
    {
    public:
        void*         allocator{ nullptr }; // 00
        T*            _data{ nullptr };     // 04
        std::uint32_t _capacity{ 0 };       // 08
        std::uint32_t _size{ 0 };           // 0C

        std::uint32_t size() const noexcept { return _size; }
        bool empty() const noexcept { return _size == 0; }
        T* begin() noexcept { return _data; }
        T* end() noexcept { return _data ? _data + _size : nullptr; }
        const T* begin() const noexcept { return _data; }
        const T* end() const noexcept { return _data ? _data + _size : nullptr; }
        T& operator[](std::uint32_t a_i) noexcept { return _data[a_i]; }
        const T& operator[](std::uint32_t a_i) const noexcept { return _data[a_i]; }
    };
    static_assert(sizeof(BSScrapArray<void*>) == 0x10);

    template <class T>
    class BSSimpleList
    {
    public:
        struct Node
        {
            T     item;
            Node* next;
        };

        Node _listHead{};

        bool empty() const noexcept { return !_listHead.item && !_listHead.next; }
        T&       front() noexcept { return _listHead.item; }
        const T& front() const noexcept { return _listHead.item; }

        std::size_t size() const noexcept
        {
            std::size_t n = 0;
            for (auto it = begin(); it != end(); ++it) {
                ++n;
            }
            return n;
        }

        struct iterator
        {
            using iterator_category = std::forward_iterator_tag;
            using iterator_concept = std::forward_iterator_tag;
            using value_type = T;
            using difference_type = std::ptrdiff_t;
            using reference = T&;
            using pointer = T*;

            Node* cur{ nullptr };
            iterator() noexcept = default;
            explicit iterator(Node* a_cur) noexcept : cur(a_cur) {}
            T& operator*() const noexcept { return cur->item; }
            T* operator->() const noexcept { return &cur->item; }
            iterator& operator++() noexcept { cur = cur ? cur->next : nullptr; return *this; }
            iterator  operator++(int) noexcept { auto tmp = *this; cur = cur ? cur->next : nullptr; return tmp; }
            bool operator!=(const iterator& a_rhs) const noexcept { return cur != a_rhs.cur; }
            bool operator==(const iterator& a_rhs) const noexcept { return cur == a_rhs.cur; }
        };

        iterator begin() noexcept { return empty() ? iterator{ nullptr } : iterator{ &_listHead }; }
        iterator end() noexcept { return iterator{ nullptr }; }

        struct const_iterator
        {
            using iterator_category = std::forward_iterator_tag;
            using iterator_concept = std::forward_iterator_tag;
            using value_type = T;
            using difference_type = std::ptrdiff_t;
            using reference = const T&;
            using pointer = const T*;

            const Node* cur{ nullptr };
            const_iterator() noexcept = default;
            explicit const_iterator(const Node* a_cur) noexcept : cur(a_cur) {}
            const T& operator*() const noexcept { return cur->item; }
            const T* operator->() const noexcept { return &cur->item; }
            const_iterator& operator++() noexcept { cur = cur ? cur->next : nullptr; return *this; }
            const_iterator  operator++(int) noexcept { auto tmp = *this; cur = cur ? cur->next : nullptr; return tmp; }
            bool operator!=(const const_iterator& a_rhs) const noexcept { return cur != a_rhs.cur; }
            bool operator==(const const_iterator& a_rhs) const noexcept { return cur == a_rhs.cur; }
        };

        const_iterator begin() const noexcept { return empty() ? const_iterator{ nullptr } : const_iterator{ &_listHead }; }
        const_iterator end() const noexcept { return const_iterator{ nullptr }; }
    };
    static_assert(sizeof(BSSimpleList<void*>) == 0x08);

    template <class T>
    class NiTArray
    {
    public:
        virtual ~NiTArray() = default;
        T*            _data{ nullptr };     // 04
        std::uint16_t _capacity{ 0 };       // 08
        std::uint16_t _freeRunStart{ 0 };   // 0A
        std::uint16_t _size{ 0 };           // 0C
        std::uint16_t _growthSize{ 0 };     // 0E

        std::uint16_t size() const noexcept { return _freeRunStart; }
        std::uint16_t capacity() const noexcept { return _capacity; }
        bool empty() const noexcept { return _size == 0; }
        T& operator[](std::uint16_t a_i) noexcept { return _data[a_i]; }
        const T& operator[](std::uint16_t a_i) const noexcept { return _data[a_i]; }
        T* begin() noexcept { return _data; }
        T* end() noexcept { return _data ? _data + _freeRunStart : nullptr; }
        const T* begin() const noexcept { return _data; }
        const T* end() const noexcept { return _data ? _data + _freeRunStart : nullptr; }
    };
    static_assert(sizeof(NiTArray<void*>) == 0x10);

    template <class T>
    class NiPointer
    {
    public:
        NiPointer() noexcept : _ptr(nullptr) {}
        NiPointer(std::nullptr_t) noexcept : _ptr(nullptr) {}
        NiPointer(T* a_ptr) noexcept : _ptr(a_ptr) { TryAttach(); }
        NiPointer(const NiPointer& a_rhs) noexcept : _ptr(a_rhs._ptr) { TryAttach(); }
        NiPointer(NiPointer&& a_rhs) noexcept : _ptr(a_rhs._ptr) { a_rhs._ptr = nullptr; }
        ~NiPointer() noexcept { TryDetach(); }

        NiPointer& operator=(T* a_ptr) noexcept
        {
            if (_ptr != a_ptr) {
                TryDetach();
                _ptr = a_ptr;
                TryAttach();
            }
            return *this;
        }
        NiPointer& operator=(const NiPointer& a_rhs) noexcept { return (*this = a_rhs._ptr); }
        NiPointer& operator=(NiPointer&& a_rhs) noexcept
        {
            if (this != &a_rhs) {
                TryDetach();
                _ptr = a_rhs._ptr;
                a_rhs._ptr = nullptr;
            }
            return *this;
        }

        void reset() noexcept { TryDetach(); }
        T* get() const noexcept { return _ptr; }
        T* operator->() const noexcept { return _ptr; }
        T& operator*() const noexcept { return *_ptr; }
        explicit operator bool() const noexcept { return _ptr != nullptr; }
        bool operator==(const NiPointer& a_rhs) const noexcept { return _ptr == a_rhs._ptr; }

    private:
        void TryAttach() noexcept
        {
            if (_ptr) {
                _ptr->IncRef();
            }
        }
        void TryDetach() noexcept
        {
            if (_ptr) {
                _ptr->DecRef();
                _ptr = nullptr;
            }
        }

        T* _ptr;
    };

    template <class T>
    using BSTSmartPointer = BSScript::SmartPtr<T>;

    class TESObjectREFR;
    class Actor;
    class Projectile;
    using TESObjectREFRPtr = NiPointer<TESObjectREFR>;
    using ActorPtr = NiPointer<Actor>;

    inline bool LookupReferenceByHandle(const RefHandle& a_handle, TESObjectREFRPtr& a_out) noexcept
    {
        a_out.reset();
        if (!a_handle) {
            return false;
        }
#ifdef PO3_PE_UNIT_TESTS
        return false;
#else
        // Verified TESV.exe 1.9.32.0: 0x004951F0 is LookupREFRByHandle(const RefHandle&, TESObjectREFRPtr&)
        // which populates NiPointer<TESObjectREFR> directly with exact engine refcounting.
        using fn_t = bool(__cdecl*)(const RefHandle&, TESObjectREFRPtr&);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(0x004951F0))(a_handle, a_out);
#endif
    }

    struct ObjectRefHandle
    {
        RefHandle native_handle{ 0 };

        constexpr ObjectRefHandle() noexcept = default;
        explicit constexpr ObjectRefHandle(RefHandle a_h) noexcept : native_handle(a_h) {}
        explicit ObjectRefHandle(TESObjectREFR* a_refr) noexcept;

        explicit operator bool() const noexcept { return native_handle != 0; }
        void reset() noexcept { native_handle = 0; }
        RefHandle native() const noexcept { return native_handle; }
        constexpr bool operator==(const ObjectRefHandle& a_rhs) const noexcept { return native_handle == a_rhs.native_handle; }
        constexpr bool operator!=(const ObjectRefHandle& a_rhs) const noexcept { return native_handle != a_rhs.native_handle; }

        TESObjectREFRPtr get() const noexcept
        {
            TESObjectREFRPtr out;
            LookupReferenceByHandle(native_handle, out);
            return out;
        }
    };
    static_assert(sizeof(ObjectRefHandle) == 0x04);

    inline bool LookupReferenceByHandle(const ObjectRefHandle& a_handle, TESObjectREFRPtr& a_out) noexcept
    {
        return LookupReferenceByHandle(a_handle.native_handle, a_out);
    }

    struct ActorHandle : ObjectRefHandle
    {
        using ObjectRefHandle::ObjectRefHandle;
        ActorPtr get() const noexcept
        {
            TESObjectREFRPtr refr;
            if (LookupReferenceByHandle(native_handle, refr) && refr) {
                return ActorPtr(reinterpret_cast<Actor*>(refr.get()));
            }
            return {};
        }
    };
    static_assert(sizeof(ActorHandle) == 0x04);

    struct ProjectileHandle : ObjectRefHandle
    {
        using ObjectRefHandle::ObjectRefHandle;
    };
    static_assert(sizeof(ProjectileHandle) == 0x04);

    // =========================================================================
    // FormType Enum (TESV.exe 1.9.32.0 + CommonLibSSE alias names)
    // =========================================================================
    enum class FormType : std::uint8_t
    {
        None = 0,
        PluginInfo = 1,
        FormGroup = 2,
        GameSetting = 3,
        Keyword = 4,
        LocationRefType = 5,
        Action = 6,
        TextureSet = 7,
        MenuIcon = 8,
        Global = 9,
        Class = 10,
        Faction = 11,
        HeadPart = 12,
        Eyes = 13,
        Race = 14,
        Sound = 15,
        AcousticSpace = 16,
        Skill = 17,
        MagicEffect = 18,
        Script = 19,
        LandTexture = 20,
        Enchantment = 21,
        Spell = 22,
        Scroll = 23,
        Activator = 24,
        TalkingActivator = 25,
        Armor = 26,
        Book = 27,
        Container = 28,
        Door = 29,
        Ingredient = 30,
        Light = 31,
        Misc = 32,
        Apparatus = 33,
        Static = 34,
        StaticCollection = 35,
        MovableStatic = 36,
        Grass = 37,
        Tree = 38,
        Flora = 39,
        Furniture = 40,
        Weapon = 41,
        Ammo = 42,
        NPC = 43,
        LeveledNPC = 44,
        KeyMaster = 45,
        AlchemyItem = 46,
        IdleMarker = 47,
        Note = 48,
        ConstructibleObject = 49,
        Projectile = 50,
        Hazard = 51,
        SoulGem = 52,
        LeveledItem = 53,
        Weather = 54,
        Climate = 55,
        ShaderParticleGeometryData = 56,
        ReferenceEffect = 57,
        Region = 58,
        Navigation = 59,
        Cell = 60,
        Reference = 61,
        ActorCharacter = 62,
        ProjectileMissile = 63,
        ProjectileArrow = 64,
        ProjectileGrenade = 65,
        ProjectileBeam = 66,
        ProjectileFlame = 67,
        ProjectileCone = 68,
        ProjectileBarrier = 69,
        PlacedHazard = 70,
        WorldSpace = 71,
        Land = 72,
        NavMesh = 73,
        TLOD = 74,
        Dialogue = 75,
        Info = 76,
        Quest = 77,
        Idle = 78,
        Package = 79,
        CombatStyle = 80,
        LoadScreen = 81,
        LeveledSpell = 82,
        AnimatedObject = 83,
        Water = 84,
        EffectShader = 85,
        TOFT = 86,
        Explosion = 87,
        Debris = 88,
        ImageSpace = 89,
        ImageAdapter = 90,
        FormList = 91,
        Perk = 92,
        BodyPartData = 93,
        AddonNode = 94,
        ActorValueInfo = 95,
        CameraShot = 96,
        CameraPath = 97,
        VoiceType = 98,
        MaterialType = 99,
        Impact = 100,
        ImpactDataSet = 101,
        Armature = 102,
        EncounterZone = 103,
        Location = 104,
        Message = 105,
        Ragdoll = 106,
        DefaultObject = 107,
        LightingMaster = 108,
        MusicType = 109,
        Footstep = 110,
        FootstepSet = 111,
        StoryManagerBranchNode = 112,
        StoryManagerQuestNode = 113,
        StoryManagerEventNode = 114,
        DialogueBranch = 115,
        MusicTrack = 116,
        DialogueView = 117,
        WordOfPower = 118,
        Shout = 119,
        EquipSlot = 120,
        Relationship = 121,
        Scene = 122,
        AssociationType = 123,
        Outfit = 124,
        ArtObject = 125,
        MaterialObject = 126,
        MovementType = 127,
        SoundRecord = 128,
        DualCastData = 129,
        SoundCategory = 130,
        SoundOutputModel = 131,
        CollisionLayer = 132,
        ColorForm = 133,
        ReverbParam = 134,
        Max = 135
    };

    std::string_view FormTypeToString(FormType a_type) noexcept;
    FormType         StringToFormType(std::string_view a_str) noexcept;

    // =========================================================================
    // ActorValue, MagicSystem, MaterialID, Biped, Sex, Crime, Collision Enums
    // =========================================================================
    enum class ActorValue : std::int32_t
    {
        kNone = -1,
        kAggression = 0,
        kConfidence = 1,
        kEnergy = 2,
        kMorality = 3,
        kMood = 4,
        kAssistance = 5,
        kOneHanded = 6,
        kTwoHanded = 7,
        kArchery = 8,
        kBlock = 9,
        kSmithing = 10,
        kHeavyArmor = 11,
        kLightArmor = 12,
        kPickpocket = 13,
        kLockpicking = 14,
        kSneak = 15,
        kAlchemy = 16,
        kSpeech = 17,
        kAlteration = 18,
        kConjuration = 19,
        kDestruction = 20,
        kIllusion = 21,
        kRestoration = 22,
        kEnchanting = 23,
        kHealth = 24,
        kMagicka = 25,
        kStamina = 26,
        kHealRate = 27,
        kMagickaRate = 28,
        kStaminaRate = 29,
        kSpeedMult = 30,
        kInventoryWeight = 31,
        kCarryWeight = 32,
        kCriticalChance = 33,
        kMeleeDamage = 34,
        kUnarmedDamage = 35,
        kMass = 36,
        kVoicePoints = 37,
        kVoiceRate = 38,
        kDamageResist = 39,
        kPoisonResist = 40,
        kResistFire = 41,
        kResistShock = 42,
        kResistFrost = 43,
        kResistMagic = 44,
        kResistDisease = 45,
        kInvisibility = 54,
        kNightEye = 55,
        kWaterBreathing = 57,
        kWaterWalking = 58,
        kParalysis = 53,
        kTotal = 164
    };

    enum class ACTOR_VALUE_MODIFIER : std::uint32_t
    {
        kPermanent = 0,
        kTemporary = 1,
        kDamage = 2,
        kTotal = 3
    };

    enum class ACTOR_CRITICAL_STAGE : std::uint32_t
    {
        kNone = 0,
        kGooStart = 1,
        kGooEnd = 2,
        kDisintegrateStart = 3,
        kDisintegrateEnd = 4,
        kTotal = 5
    };

    struct SEXES
    {
        enum SEX : std::int32_t
        {
            kNone = -1,
            kMale = 0,
            kFemale = 1
        };
    };
    using SEX = SEXES::SEX;

    namespace PackageNS
    {
        enum class CRIME_TYPE : std::uint32_t
        {
            kNone = static_cast<std::uint32_t>(-1),
            kSteal = 0,
            kPickpocket = 1,
            kTrespass = 2,
            kAttack = 3,
            kMurder = 4,
            kEscape = 5,
            kUnused = 6,
            kWerewolf = 6,
            kTotal = 7
        };
    }

    namespace BGSBodyPartDefs
    {
        enum class LIMB_ENUM : std::int32_t
        {
            kNone = -1,
            kTorso = 0,
            kHead = 1,
            kEye = 2,
            kLookAt = 3,
            kFlyGrab = 4,
            kSaddle = 5,
            kTotal = 6
        };
    }

    struct BIPED_OBJECTS
    {
        enum BIPED_OBJECT : std::uint32_t
        {
            kNone = static_cast<std::uint32_t>(-1),
            kHead = 0,
            kHair = 1,
            kBody = 2,
            kHands = 3,
            kForearms = 4,
            kAmulet = 5,
            kRing = 6,
            kFeet = 7,
            kCalves = 8,
            kShield = 9,
            kTail = 10,
            kLongHair = 11,
            kCirclet = 12,
            kEars = 13,
            kTotal = 32
        };
    };
    using BIPED_OBJECT = BIPED_OBJECTS::BIPED_OBJECT;

    namespace BIPED_MODEL
    {
        enum class BipedObjectSlot : std::uint32_t
        {
            kNone = 0,
            kHead = 1u << 0,
            kHair = 1u << 1,
            kBody = 1u << 2,
            kHands = 1u << 3,
            kForearms = 1u << 4,
            kAmulet = 1u << 5,
            kRing = 1u << 6,
            kFeet = 1u << 7,
            kCalves = 1u << 8,
            kShield = 1u << 9,
            kTail = 1u << 10,
            kLongHair = 1u << 11,
            kCirclet = 1u << 12,
            kEars = 1u << 13,
            kModMouth = 1u << 14,
            kModNeck = 1u << 15,
            kModChestPrimary = 1u << 16,
            kModBack = 1u << 17,
            kModMisc1 = 1u << 18,
            kModPelvisPrimary = 1u << 19,
            kDecapitateHead = 1u << 20,
            kDecapitate = 1u << 21,
            kModPelvisSecondary = 1u << 22,
            kModLegRight = 1u << 23,
            kModLegLeft = 1u << 24,
            kModFaceJewelry = 1u << 25,
            kModChestSecondary = 1u << 26,
            kModShoulder = 1u << 27,
            kModArmLeft = 1u << 28,
            kModArmRight = 1u << 29,
            kModMisc2 = 1u << 30,
            kFX01 = 1u << 31
        };
    }

    namespace MagicSystem
    {
        enum class CastingSource : std::uint32_t
        {
            kLeftHand = 0,
            kRightHand = 1,
            kOther = 2,
            kInstant = 3
        };

        enum class CastingType : std::uint32_t
        {
            kConstantEffect = 0,
            kFireAndForget = 1,
            kConcentration = 2,
            kScroll = 3
        };

        enum class Delivery : std::uint32_t
        {
            kSelf = 0,
            kTouch = 1,
            kAimed = 2,
            kTargetActor = 3,
            kTargetLocation = 4
        };

        enum class SpellType : std::uint32_t
        {
            kSpell = 0,
            kDisease = 1,
            kPower = 2,
            kLesserPower = 3,
            kAbility = 4,
            kPoison = 5,
            kEnchantment = 6,
            kAlchemy = 7,
            kIngredient = 8,
            kLeveledSpell = 9,
            kAddiction = 10,
            kVoicePower = 11,
            kStaffEnchantment = 12,
            kScroll = 13
        };

        enum class SoundID : std::uint32_t
        {
            kDrawSheatheLPM = 0,
            kCharge = 1,
            kReadyLoop = 2,
            kRelease = 3,
            kCastLoop = 4,
            kHit = 5
        };

        enum class WardState : std::uint32_t
        {
            kNone = 0,
            kAbsorb = 1,
            kBreak = 2
        };
    }

    enum class COL_LAYER : std::uint32_t
    {
        kUnidentified = 0,
        kStatic = 1,
        kAnimStatic = 2,
        kTransparent = 3,
        kClutter = 4,
        kWeapon = 5,
        kProjectile = 6,
        kSpell = 7,
        kBiped = 8,
        kTrees = 9,
        kProps = 10,
        kWater = 11,
        kTrigger = 12,
        kTerrain = 13,
        kTrap = 14,
        kNonCollidable = 15,
        kCloudTrap = 16,
        kGround = 17,
        kPortal = 18,
        kDebrisSmall = 19,
        kDebrisLarge = 20,
        kAcousticSpace = 21,
        kActorZone = 22,
        kProjectileZone = 23,
        kGasTrap = 24,
        kShellCasting = 25,
        kTransparentWall = 26,
        kInvisibleWall = 27,
        kTransparentSmallAnim = 28,
        kClutterLarge = 29,
        kCharController = 30,
        kStairHelper = 31,
        kDeadBip = 32,
        kBipedNoCC = 33,
        kAvoidBox = 34,
        kCollisionBox = 35,
        kCameraSphere = 36,
        kDoorDetection = 37,
        kConeProjectile = 38,
        kCameraPick = 39,
        kItemPick = 40,
        kLineOfSight = 41,
        kPathPick = 42,
        kCustomPick1 = 43,
        kCustomPick2 = 44,
        kSpellExplosion = 45,
        kDroppingPick = 46
    };

    enum class MATERIAL_ID : std::uint32_t
    {
        kNone = 0,
        kStoneBroken = 131151687,
        kBlockBlade1Hand = 165778640,
        kMeat = 220124585,
        kCarriageWheel = 322207473,
        kMetalLight = 346811165,
        kWoodLight = 365420259,
        kSnow = 398949039,
        kGravel = 428587608,
        kChainMetal = 438912228,
        kBottle = 493553910,
        kWood = 500811281,
        kAsh = 534864873,
        kSkin = 591247106,
        kBlockBlunt = 593401068,
        kDLC1DeerSkin = 617099282,
        kInsect = 668408902,
        kBarrel = 732141076,
        kCeramicMedium = 781661019,
        kBasket = 790784366,
        kIce = 873356572,
        kGlassStairs = 880200008,
        kStoneStairs = 899511101,
        kWater = 1024582599,
        kDraugrSkeleton = 1028101969,
        kBlade1Hand = 1060167844,
        kBook = 1264672850,
        kCarpet = 1286705471,
        kMetalSolid = 1288358971,
        kAxe1Hand = 1305674443,
        kBlockBlade2Hand = 1312943906,
        kOrganicLarge = 1322093133,
        kAmulet = 1440721808,
        kWoodStairs = 1461712277,
        kMud = 1486385281,
        kBoulderSmall = 1550912982,
        kSnowStairs = 1560365355,
        kStoneHeavy = 1570821952,
        kDragonSkeleton = 1574477864,
        kTrap = 1591009235,
        kBowsStaves = 1607128641,
        kAlduin = 1730220269,
        kBlockBowsStaves = 1763418903,
        kWoodAsStairs = 1803571212,
        kSteelGreatSword = 1820198263,
        kGrass = 1848600814,
        kBoulderLarge = 1885326971,
        kStoneAsStairs = 1886078335,
        kBlade2Hand = 2022742644,
        kBottleSmall = 2025794648,
        kBoneActor = 2058949504,
        kSand = 2168343821,
        kMetalHeavy = 2229413539,
        kIceForm = 2431524493,
        kDragon = 2518321175,
        kBlade1HandSmall = 2617944780,
        kSkinSmall = 2632367422,
        kPotsPans = 2742858142,
        kSkinSkeleton = 2821299363,
        kBlunt1Hand = 2872791301,
        kStoneStairsBroken = 2892392795,
        kSkinLarge = 2965929619,
        kOrganic = 2974920155,
        kBone = 3049421844,
        kWoodHeavy = 3070783559,
        kChain = 3074114406,
        kDirt = 3106094762,
        kArmorLight = 3424720541,
        kShieldLight = 3448167928,
        kCoin = 3589100606,
        kBlockBlunt2Hand = 3662306947,
        kShieldHeavy = 3702389584,
        kArmorHeavy = 3708432437,
        kArrow = 3725505938,
        kGlass = 3739830338,
        kStone = 3741512247,
        kWaterPuddle = 3764646153,
        kCloth = 3839073443,
        kSkinMetalSmall = 3855001958,
        kWard = 3895166727,
        kWeb = 3934839107,
        kTrailerSteelSword = 3941234649,
        kBlunt2Hand = 3969592277,
        kDLC1SwingingBridge = 4035275417,
        kBoulderMedium = 4283869410,
        kGhost = 4284896600,
        kCharacterBumper = 428587609,
        kSkinMetalLarge = 428587610,
        kDLC1SabreCatPelt = 428587611,
        kBlockAxe = 428587612
    };

    std::string_view MaterialIDToString(MATERIAL_ID a_id) noexcept;

    enum class SOUL_LEVEL : std::uint32_t
    {
        kNone = 0,
        kPetty = 1,
        kLesser = 2,
        kCommon = 3,
        kGreater = 4,
        kGrand = 5
    };

    enum class ACTOR_LIFE_STATE : std::uint32_t
    {
        kAlive = 0,
        kDying = 1,
        kDead = 2,
        kUnconscious = 3,
        kReanimate = 4,
        kRecycle = 5,
        kRestrained = 6,
        kEssentialDown = 7,
        kBleedout = 8
    };

    enum class KNOCK_STATE_ENUM : std::uint32_t
    {
        kNormal = 0,
        kExplode = 1,
        kExplodeLeadIn = 2,
        kOut = 3,
        kOutLeadIn = 4,
        kQueued = 5,
        kGetUp = 6,
        kDown = 7,
        kWaitForTaskQueue = 8
    };

    enum class OBJECT_TYPE : std::uint32_t
    {
        kNone = 0,
        kActivators = 1,
        kArmor = 2,
        kBooks = 3,
        kContainers = 4,
        kDoors = 5,
        kIngredients = 6,
        kLights = 7,
        kMisc = 8,
        kFlora = 9,
        kFurniture = 10,
        kWeaponsAny = 11,
        kAmmo = 12,
        kKeys = 13,
        kAlchemy = 14,
        kFood = 15,
        kPoison = 16,
        kSoulGems = 17,
        kWeaponsMelee = 18,
        kWeaponsRanged = 19,
        kTotal = 20
    };
}
