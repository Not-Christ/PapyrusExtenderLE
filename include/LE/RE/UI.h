#pragma once

#include "LE/RE/World.h"

namespace RE
{
    enum class UI_MESSAGE_TYPE : std::uint32_t
    {
        kUpdate = 0,
        kShow = 1,
        kReshow = 2,
        kHide = 3,
        kForceHide = 4
    };

    struct MenuOpenCloseEvent
    {
        BSFixedString menuName; // 00
        bool          opening;  // 04
        std::uint8_t  pad05[3]; // 05
    };
    static_assert(sizeof(MenuOpenCloseEvent) == 0x08);

    class IMenu
    {
    public:
        virtual ~IMenu() = default;
        std::uint8_t pad04[0x18];
    };
    static_assert(sizeof(IMenu) == 0x1C);

    class UI
    {
    public:
        static UI* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<UI**>(LEAddr::Reloc(LEAddr::g_menuManager));
#endif
        }

        bool IsMenuOpen(const BSFixedString& a_menuName) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_menuName;
            return false;
#else
            using fn_t = bool(__thiscall*)(const UI*, const BSFixedString&);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_MenuManager_IsMenuOpen))(this, a_menuName);
#endif
        }

        bool IsMenuOpen(std::string_view a_menuName) const noexcept
        {
            BSFixedString fs(a_menuName);
            return IsMenuOpen(fs);
        }

        IMenu* GetMenu(const BSFixedString& a_menuName) const noexcept;

        template <class T>
        T* GetMenu(std::string_view a_menuName = T::MENU_NAME) const noexcept
        {
            BSFixedString fs(a_menuName);
            return static_cast<T*>(GetMenu(fs));
        }

        bool GameIsPaused() const noexcept
        {
            return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(this) + 0xC8) > 0;
        }

        bool IsShowingMenus() const noexcept
        {
            return *reinterpret_cast<const bool*>(reinterpret_cast<const std::uint8_t*>(this) + 0x118);
        }
    };

    class UIMessageQueue
    {
    public:
        static UIMessageQueue* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<UIMessageQueue**>(LEAddr::Reloc(LEAddr::g_uiManager));
#endif
        }

        void AddMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, void* a_data = nullptr) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(UIMessageQueue*, const BSFixedString&, std::uint32_t, void*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_UIManager_AddMessage))(this, a_menuName, static_cast<std::uint32_t>(a_type), a_data);
#else
            (void)a_menuName; (void)a_type; (void)a_data;
#endif
        }

        void AddMessage(std::string_view a_menuName, UI_MESSAGE_TYPE a_type, void* a_data = nullptr) noexcept
        {
            BSFixedString fs(a_menuName);
            AddMessage(fs, a_type, a_data);
        }
    };

    class MapMenu : public IMenu
    {
    public:
        static constexpr std::string_view MENU_NAME = "MapMenu";
        std::uint8_t    pad1C[0x39C - 0x1C];
        ObjectRefHandle mapMarker; // 39C (selected fast travel marker handle in LE MapMenu)
    };

    class FastTravelConfirmCallback
    {
    public:
        static constexpr std::uintptr_t VTABLE_ADDR = LEAddr::Vtbl_FastTravelConfirmCallback;
        virtual ~FastTravelConfirmCallback() = default;
        virtual void Run(std::uint8_t a_msg) = 0;

        std::uint32_t refCount; // 04
        MapMenu*      mapMenu;  // 08
        std::int32_t  cursorPosX; // 0C
        std::int32_t  cursorPosY; // 10
    };

    class ContainerMenu : public IMenu
    {
    public:
        static constexpr std::string_view MENU_NAME = "ContainerMenu";

        static ObjectRefHandle GetTargetRefHandle() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return {};
#else
            // Verified SKSE/classic-re LE ContainerMenu target ref handle global: 0x01B3E6FC
            return ObjectRefHandle(*reinterpret_cast<RefHandle*>(LEAddr::Reloc(0x01B3E6FC)));
#endif
        }
    };

    class BookMenu
    {
    public:
        static constexpr std::string_view MENU_NAME = "BookMenu";
        static void OpenMenuFromBaseForm(TESObjectBOOK* a_book, ExtraDataList* a_extra = nullptr, TESObjectREFR* a_ref = nullptr,
                                         const NiPoint3& a_pos = {}, const NiMatrix3& a_rot = {}, float a_scale = 1.0f, bool a_default = true) noexcept;
    };

    class SleepWaitMenu
    {
    public:
        static constexpr std::string_view MENU_NAME = "SleepWaitMenu";
        static void ToggleOpenMenu(bool a_isSleep) noexcept;
    };

    class TutorialMenu
    {
    public:
        static constexpr std::string_view MENU_NAME = "TutorialMenu";
        static void OpenMenu(BGSMessage* a_message) noexcept;
    };
}
