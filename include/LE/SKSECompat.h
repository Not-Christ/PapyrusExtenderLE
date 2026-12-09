#pragma once

#include "LE/REXCompat.h"
#include "LE/PapyrusVM.h"

#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace SKSE
{
    using PluginHandle = std::uint32_t;
    inline constexpr PluginHandle kInvalidPluginHandle = 0xFFFFFFFFu;
    inline constexpr std::uint32_t kRuntimeVersion_LE_1_9_32_0 = 0x09200000u;

    struct PluginInfo
    {
        enum : std::uint32_t
        {
            kVersion = 1
        };

        std::uint32_t infoVersion{ kVersion };
        const char*   name{ nullptr };
        std::uint32_t version{ 0 };
    };
    static_assert(sizeof(PluginInfo) == 0x0C);

    // Raw SKSE 1.7.3 ABI structs (verified against SKSE_LE_1_7_3/skse/PluginAPI.h)
    namespace Raw
    {
        enum InterfaceID : std::uint32_t
        {
            kInterface_Invalid = 0,
            kInterface_Scaleform = 1,
            kInterface_Papyrus = 2,
            kInterface_Serialization = 3,
            kInterface_Task = 4,
            kInterface_Messaging = 5,
        };

        struct SKSEInterface
        {
            std::uint32_t skseVersion;
            std::uint32_t runtimeVersion;
            std::uint32_t editorVersion;
            std::uint32_t isEditor;
            void* (*QueryInterface)(std::uint32_t id);
            PluginHandle (*GetPluginHandle)();
            std::uint32_t (*GetReleaseIndex)();
        };
        static_assert(sizeof(SKSEInterface) == 0x1C);
    }

    using QueryInterface = Raw::SKSEInterface;
    using LoadInterface = Raw::SKSEInterface;

    namespace Raw
    {

        struct TaskDelegate
        {
            virtual void Run() = 0;
            virtual void Dispose() = 0;
        };

        struct UIDelegate_v1
        {
            virtual void Run() = 0;
            virtual void Dispose() = 0;
        };

        struct SKSETaskInterface
        {
            std::uint32_t interfaceVersion;
            void (*AddTask)(TaskDelegate* task);
            void (*AddUITask)(UIDelegate_v1* task);
        };
        static_assert(sizeof(SKSETaskInterface) == 0x0C);

        struct SKSEPapyrusInterface
        {
            using RegisterFunctions = bool (*)(RE::BSScript::Internal::VirtualMachine* registry);
            std::uint32_t interfaceVersion;
            bool (*Register)(RegisterFunctions callback);
        };
        static_assert(sizeof(SKSEPapyrusInterface) == 0x08);

        struct SKSESerializationInterface
        {
            using EventCallback = void (*)(SKSESerializationInterface* intfc);
            using FormDeleteCallback = void (*)(std::uint64_t handle);

            std::uint32_t version;
            void (*SetUniqueID)(PluginHandle plugin, std::uint32_t uid);
            void (*SetRevertCallback)(PluginHandle plugin, EventCallback callback);
            void (*SetSaveCallback)(PluginHandle plugin, EventCallback callback);
            void (*SetLoadCallback)(PluginHandle plugin, EventCallback callback);
            void (*SetFormDeleteCallback)(PluginHandle plugin, FormDeleteCallback callback);
            bool (*WriteRecord)(std::uint32_t type, std::uint32_t version, const void* buf, std::uint32_t length);
            bool (*OpenRecord)(std::uint32_t type, std::uint32_t version);
            bool (*WriteRecordData)(const void* buf, std::uint32_t length);
            bool (*GetNextRecordInfo)(std::uint32_t* type, std::uint32_t* version, std::uint32_t* length);
            std::uint32_t (*ReadRecordData)(void* buf, std::uint32_t length);
            bool (*ResolveHandle)(std::uint64_t handle, std::uint64_t* handleOut);
            bool (*ResolveFormId)(std::uint32_t formId, std::uint32_t* formIdOut);
        };
        static_assert(sizeof(SKSESerializationInterface) == 0x34);

        struct SKSEMessagingInterface
        {
            struct Message
            {
                const char*   sender;
                std::uint32_t type;
                std::uint32_t dataLen;
                void*         data;
            };
            using EventCallback = void (*)(Message* msg);

            std::uint32_t interfaceVersion;
            bool (*RegisterListener)(PluginHandle listener, const char* sender, EventCallback handler);
            bool (*Dispatch)(PluginHandle sender, std::uint32_t messageType, void* data, std::uint32_t dataLen, const char* receiver);
            void* (*GetEventDispatcher)(std::uint32_t dispatcherId);
        };
        static_assert(sizeof(SKSEMessagingInterface) == 0x10);
    }

    // CommonLibSSE-compatible SerializationInterface wrapper over SKSE 1.7.3 SKSESerializationInterface
    class SerializationInterface
    {
    public:
        using EventCallback = void (*)(SerializationInterface*);
        using FormDeleteCallback = void (*)(RE::VMHandle);

        explicit SerializationInterface(Raw::SKSESerializationInterface* a_raw = nullptr) noexcept :
            _raw(a_raw)
        {}

        void SetUniqueID(std::uint32_t a_uid) const;
        void SetRevertCallback(EventCallback a_cb) const;
        void SetSaveCallback(EventCallback a_cb) const;
        void SetLoadCallback(EventCallback a_cb) const;
        void SetFormDeleteCallback(FormDeleteCallback a_cb) const;

        bool OpenRecord(std::uint32_t a_type, std::uint32_t a_version) const
        {
            return _raw && _raw->OpenRecord(a_type, a_version);
        }

        bool WriteRecord(std::uint32_t a_type, std::uint32_t a_version, const void* a_buf, std::uint32_t a_len) const
        {
            return _raw && _raw->WriteRecord(a_type, a_version, a_buf, a_len);
        }

        bool WriteRecordData(const void* a_buf, std::uint32_t a_len) const
        {
            return _raw && _raw->WriteRecordData(a_buf, a_len);
        }

        template <class T>
            requires(!std::is_pointer_v<T>)
        bool WriteRecordData(const T& a_val) const
        {
            return WriteRecordData(std::addressof(a_val), static_cast<std::uint32_t>(sizeof(T)));
        }

        bool GetNextRecordInfo(std::uint32_t& a_type, std::uint32_t& a_version, std::uint32_t& a_length) const
        {
            return _raw && _raw->GetNextRecordInfo(&a_type, &a_version, &a_length);
        }

        std::uint32_t ReadRecordData(void* a_buf, std::uint32_t a_len) const
        {
            return _raw ? _raw->ReadRecordData(a_buf, a_len) : 0u;
        }

        template <class T>
            requires(!std::is_pointer_v<T>)
        bool ReadRecordData(T& a_val) const
        {
            return ReadRecordData(std::addressof(a_val), static_cast<std::uint32_t>(sizeof(T))) == sizeof(T);
        }

        bool ResolveHandle(RE::VMHandle a_old, RE::VMHandle& a_new) const
        {
            return _raw && _raw->ResolveHandle(a_old, &a_new);
        }

        bool ResolveFormID(RE::FormID a_old, RE::FormID& a_new) const
        {
            return _raw && _raw->ResolveFormId(a_old, &a_new);
        }

        Raw::SKSESerializationInterface* raw() const noexcept { return _raw; }

    private:
        Raw::SKSESerializationInterface* _raw;
    };

    class MessagingInterface
    {
    public:
        using Message = Raw::SKSEMessagingInterface::Message;
        using EventCallback = Raw::SKSEMessagingInterface::EventCallback;

        enum : std::uint32_t
        {
            kPostLoad = 0,
            kPostPostLoad = 1,
            kPreLoadGame = 2,
            kPostLoadGame = 3,
            kSaveGame = 4,
            kDeleteGame = 5,
            kInputLoaded = 6,
            kNewGame = 7,
            kDataLoaded = 8
        };

        explicit MessagingInterface(Raw::SKSEMessagingInterface* a_raw = nullptr) noexcept :
            _raw(a_raw)
        {}

        bool RegisterListener(EventCallback a_handler) const;
        bool RegisterListener(const char* a_sender, EventCallback a_handler) const;
        bool Dispatch(std::uint32_t a_messageType, void* a_data, std::uint32_t a_dataLen, const char* a_receiver) const;

    private:
        Raw::SKSEMessagingInterface* _raw;
    };

    class PapyrusInterface
    {
    public:
        using RegisterFunctions = bool (*)(RE::BSScript::Internal::VirtualMachine*);

        explicit PapyrusInterface(Raw::SKSEPapyrusInterface* a_raw = nullptr) noexcept :
            _raw(a_raw)
        {}

        bool Register(RegisterFunctions a_callback) const
        {
            return _raw && _raw->Register(a_callback);
        }

    private:
        Raw::SKSEPapyrusInterface* _raw;
    };

    class TaskInterface
    {
    public:
        explicit TaskInterface(Raw::SKSETaskInterface* a_raw = nullptr) noexcept :
            _raw(a_raw)
        {}

        template <class Fn>
        void AddTask(Fn&& a_fn) const
        {
            if (!_raw || !_raw->AddTask) {
                return;
            }
            struct LambdaTask final : Raw::TaskDelegate
            {
                std::decay_t<Fn> fn;
                explicit LambdaTask(Fn&& f) : fn(std::forward<Fn>(f)) {}
                void Run() override { fn(); }
                void Dispose() override { delete this; }
            };
            _raw->AddTask(new LambdaTask(std::forward<Fn>(a_fn)));
        }

        template <class Fn>
        void AddUITask(Fn&& a_fn) const
        {
            if (!_raw || !_raw->AddUITask) {
                return;
            }
            struct LambdaUITask final : Raw::UIDelegate_v1
            {
                std::decay_t<Fn> fn;
                explicit LambdaUITask(Fn&& f) : fn(std::forward<Fn>(f)) {}
                void Run() override { fn(); }
                void Dispose() override { delete this; }
            };
            _raw->AddUITask(new LambdaUITask(std::forward<Fn>(a_fn)));
        }

    private:
        Raw::SKSETaskInterface* _raw;
    };

    // Global SKSE interface accessors
    bool                    Init(const Raw::SKSEInterface* a_skse, std::string_view a_logName);
    PluginHandle            GetPluginHandle() noexcept;
    const PapyrusInterface* GetPapyrusInterface() noexcept;
    const SerializationInterface* GetSerializationInterface() noexcept;
    const MessagingInterface* GetMessagingInterface() noexcept;
    const TaskInterface*    GetTaskInterface() noexcept;

    // =========================================================================
    // Registration Helpers (RegistrationSet / RegistrationMap / Unique variants)
    // Used by EventHolder for Papyrus event subscriptions & cosave persistence
    // =========================================================================
    namespace detail
    {
        inline RE::VMHandle MakeHandle(const RE::TESForm* a_form) noexcept
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr;
            if (!policy || !a_form) {
                return 0;
            }
            return policy->GetHandleForObject(static_cast<std::uint32_t>(a_form->GetFormType()), a_form);
        }

        inline RE::VMHandle MakeHandle(const RE::BGSBaseAlias* a_alias) noexcept
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr;
            if (!policy || !a_alias) {
                return 0;
            }
            return policy->GetHandleForObject(136u, a_alias);
        }

        inline RE::VMHandle MakeHandle(const RE::ActiveEffect* a_effect) noexcept
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr;
            if (!policy || !a_effect) {
                return 0;
            }
            return policy->GetHandleForObject(139u, a_effect);
        }

        inline RE::FormID ExtractUniqueID(const RE::TESForm* a_form) noexcept
        {
            return a_form ? a_form->GetFormID() : 0;
        }

        inline RE::FormID ExtractUniqueID(const RE::BGSBaseAlias* a_alias) noexcept
        {
            if (auto* refAlias = a_alias ? static_cast<const RE::BGSRefAlias*>(a_alias) : nullptr) {
                if (auto* refr = refAlias->GetReference()) {
                    return refr->GetFormID();
                }
            }
            return 0;
        }

        inline RE::FormID ExtractUniqueID(const RE::ActiveEffect* a_effect) noexcept
        {
            if (auto* target = a_effect ? a_effect->GetTargetActor() : nullptr) {
                return target->GetFormID();
            }
            return 0;
        }

        inline RE::VMHandle InvalidHandle() noexcept
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr;
            return policy ? policy->EmptyHandle() : 0x0000FFFF00000000ull;
        }

        inline void PersistHandle(RE::VMHandle a_handle) noexcept
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr) {
                policy->PersistHandle(a_handle);
            }
        }

        inline void ReleaseHandle(RE::VMHandle a_handle) noexcept
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (auto* policy = vm ? vm->GetObjectHandlePolicy() : nullptr) {
                policy->ReleaseHandle(a_handle);
            }
        }

        template <class T>
        inline bool SaveKey(SerializationInterface* a_intfc, const T& a_key)
        {
            if constexpr (requires(const T& k, SerializationInterface* i) { k.Save(i); }) {
                return a_key.Save(a_intfc);
            } else {
                return a_intfc->WriteRecordData(a_key);
            }
        }

        template <class T>
        inline bool LoadKey(SerializationInterface* a_intfc, T& a_key)
        {
            if constexpr (requires(T& k, SerializationInterface* i) { k.Load(i); }) {
                return a_key.Load(a_intfc);
            } else if constexpr (std::is_same_v<T, RE::FormID>) {
                RE::FormID raw = 0;
                if (!a_intfc->ReadRecordData(raw)) {
                    return false;
                }
                if (raw == 0) {
                    a_key = 0;
                    return true;
                }
                return a_intfc->ResolveFormID(raw, a_key);
            } else {
                return a_intfc->ReadRecordData(a_key);
            }
        }
    }

    template <class... Args>
    class RegistrationSet
    {
    public:
        explicit RegistrationSet(std::string_view a_eventName) :
            _eventName(a_eventName)
        {}

        bool Register(const RE::TESForm* a_form) { return RegisterHandle(detail::MakeHandle(a_form)); }
        bool Register(const RE::BGSBaseAlias* a_alias) { return RegisterHandle(detail::MakeHandle(a_alias)); }
        bool Register(const RE::ActiveEffect* a_effect) { return RegisterHandle(detail::MakeHandle(a_effect)); }

        bool Unregister(const RE::TESForm* a_form) { return Unregister(detail::MakeHandle(a_form)); }
        bool Unregister(const RE::BGSBaseAlias* a_alias) { return Unregister(detail::MakeHandle(a_alias)); }
        bool Unregister(const RE::ActiveEffect* a_effect) { return Unregister(detail::MakeHandle(a_effect)); }

        bool Unregister(RE::VMHandle a_handle)
        {
            std::scoped_lock lk(_lock);
            if (_handles.erase(a_handle) > 0) {
                detail::ReleaseHandle(a_handle);
                return true;
            }
            return false;
        }

        void Clear()
        {
            std::scoped_lock lk(_lock);
            for (auto h : _handles) {
                detail::ReleaseHandle(h);
            }
            _handles.clear();
        }

        void QueueEvent(Args... a_args) const
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (!vm) {
                return;
            }
            std::scoped_lock lk(_lock);
            if (_handles.empty()) {
                return;
            }
            RE::BSFixedString evName(_eventName.c_str());
            for (auto h : _handles) {
                auto* fnArgs = RE::MakeFunctionArguments(a_args...);
                vm->SendEvent(h, evName, fnArgs);
                delete fnArgs;
            }
        }

        bool Save(SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version) const
        {
            if (!a_intfc->OpenRecord(a_type, a_version)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            const std::uint32_t count = static_cast<std::uint32_t>(_handles.size());
            if (!a_intfc->WriteRecordData(count)) {
                return false;
            }
            for (auto h : _handles) {
                if (!a_intfc->WriteRecordData(h)) {
                    return false;
                }
            }
            return true;
        }

        bool Load(SerializationInterface* a_intfc)
        {
            Clear();
            std::uint32_t count = 0;
            if (!a_intfc->ReadRecordData(count)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            for (std::uint32_t i = 0; i < count; ++i) {
                RE::VMHandle oldH = 0, newH = 0;
                if (!a_intfc->ReadRecordData(oldH)) {
                    return false;
                }
                if (a_intfc->ResolveHandle(oldH, newH) && newH != detail::InvalidHandle()) {
                    if (_handles.insert(newH).second) {
                        detail::PersistHandle(newH);
                    }
                }
            }
            return true;
        }

        void Revert(SerializationInterface*) { Clear(); }

    private:
        bool RegisterHandle(RE::VMHandle a_handle)
        {
            if (!a_handle || a_handle == detail::InvalidHandle()) {
                return false;
            }
            std::scoped_lock lk(_lock);
            if (_handles.insert(a_handle).second) {
                detail::PersistHandle(a_handle);
                return true;
            }
            return false;
        }

        std::string               _eventName;
        std::set<RE::VMHandle>    _handles;
        mutable std::recursive_mutex _lock;
    };

    template <class Key, class... Args>
    class RegistrationMap
    {
    public:
        explicit RegistrationMap(std::string_view a_eventName) :
            _eventName(a_eventName)
        {}

        bool Register(const RE::TESForm* a_form, Key a_key) { return RegisterHandle(detail::MakeHandle(a_form), std::move(a_key)); }
        bool Register(const RE::BGSBaseAlias* a_alias, Key a_key) { return RegisterHandle(detail::MakeHandle(a_alias), std::move(a_key)); }
        bool Register(const RE::ActiveEffect* a_effect, Key a_key) { return RegisterHandle(detail::MakeHandle(a_effect), std::move(a_key)); }

        bool Unregister(const RE::TESForm* a_form, const Key& a_key) { return UnregisterHandle(detail::MakeHandle(a_form), a_key); }
        bool Unregister(const RE::BGSBaseAlias* a_alias, const Key& a_key) { return UnregisterHandle(detail::MakeHandle(a_alias), a_key); }
        bool Unregister(const RE::ActiveEffect* a_effect, const Key& a_key) { return UnregisterHandle(detail::MakeHandle(a_effect), a_key); }

        void UnregisterAll(const RE::TESForm* a_form) { UnregisterAll(detail::MakeHandle(a_form)); }
        void UnregisterAll(const RE::BGSBaseAlias* a_alias) { UnregisterAll(detail::MakeHandle(a_alias)); }
        void UnregisterAll(const RE::ActiveEffect* a_effect) { UnregisterAll(detail::MakeHandle(a_effect)); }

        void UnregisterAll(RE::VMHandle a_handle)
        {
            std::scoped_lock lk(_lock);
            for (auto it = _regs.begin(); it != _regs.end();) {
                if (it->second.erase(a_handle) > 0) {
                    detail::ReleaseHandle(a_handle);
                }
                if (it->second.empty()) {
                    it = _regs.erase(it);
                } else {
                    ++it;
                }
            }
        }

        void Clear()
        {
            std::scoped_lock lk(_lock);
            for (auto& [k, set] : _regs) {
                for (auto h : set) {
                    detail::ReleaseHandle(h);
                }
            }
            _regs.clear();
        }

        void QueueEvent(const Key& a_key, Args... a_args) const
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (!vm) {
                return;
            }
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_key);
            if (it == _regs.end() || it->second.empty()) {
                return;
            }
            RE::BSFixedString evName(_eventName.c_str());
            for (auto h : it->second) {
                auto* fnArgs = RE::MakeFunctionArguments(a_args...);
                vm->SendEvent(h, evName, fnArgs);
                delete fnArgs;
            }
        }

        bool Save(SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version) const
        {
            if (!a_intfc->OpenRecord(a_type, a_version)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            const std::uint32_t numKeys = static_cast<std::uint32_t>(_regs.size());
            if (!a_intfc->WriteRecordData(numKeys)) {
                return false;
            }
            for (const auto& [key, handles] : _regs) {
                if (!detail::SaveKey(a_intfc, key)) {
                    return false;
                }
                const std::uint32_t count = static_cast<std::uint32_t>(handles.size());
                if (!a_intfc->WriteRecordData(count)) {
                    return false;
                }
                for (auto h : handles) {
                    if (!a_intfc->WriteRecordData(h)) {
                        return false;
                    }
                }
            }
            return true;
        }

        bool Load(SerializationInterface* a_intfc)
        {
            Clear();
            std::uint32_t numKeys = 0;
            if (!a_intfc->ReadRecordData(numKeys)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            for (std::uint32_t i = 0; i < numKeys; ++i) {
                Key key{};
                const bool keyOk = detail::LoadKey(a_intfc, key);
                std::uint32_t count = 0;
                if (!a_intfc->ReadRecordData(count)) {
                    return false;
                }
                for (std::uint32_t j = 0; j < count; ++j) {
                    RE::VMHandle oldH = 0, newH = 0;
                    if (!a_intfc->ReadRecordData(oldH)) {
                        return false;
                    }
                    if (keyOk && a_intfc->ResolveHandle(oldH, newH) && newH != detail::InvalidHandle()) {
                        if (_regs[key].insert(newH).second) {
                            detail::PersistHandle(newH);
                        }
                    }
                }
            }
            return true;
        }

        void Revert(SerializationInterface*) { Clear(); }

    private:
        bool RegisterHandle(RE::VMHandle a_handle, Key a_key)
        {
            if (!a_handle || a_handle == detail::InvalidHandle()) {
                return false;
            }
            std::scoped_lock lk(_lock);
            if (_regs[std::move(a_key)].insert(a_handle).second) {
                detail::PersistHandle(a_handle);
                return true;
            }
            return false;
        }

        bool UnregisterHandle(RE::VMHandle a_handle, const Key& a_key)
        {
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_key);
            if (it == _regs.end()) {
                return false;
            }
            const bool erased = it->second.erase(a_handle) > 0;
            if (erased) {
                detail::ReleaseHandle(a_handle);
                if (it->second.empty()) {
                    _regs.erase(it);
                }
            }
            return erased;
        }

        std::string                              _eventName;
        std::map<Key, std::set<RE::VMHandle>>    _regs;
        mutable std::recursive_mutex             _lock;
    };

    // Unique-ID keyed registration set (filters by target FormID; used for OnEnterFurniture, OnWeaponHit, etc.)
    template <class... Args>
    class RegistrationSetUnique
    {
    public:
        explicit RegistrationSetUnique(std::string_view a_eventName) :
            _eventName(a_eventName)
        {}

        bool Register(const RE::TESForm* a_form) { return Register(a_form, detail::ExtractUniqueID(a_form)); }
        bool Register(const RE::BGSBaseAlias* a_alias) { return Register(a_alias, detail::ExtractUniqueID(a_alias)); }
        bool Register(const RE::ActiveEffect* a_effect) { return Register(a_effect, detail::ExtractUniqueID(a_effect)); }
        bool Register(const RE::TESForm* a_form, RE::FormID a_uniqueID) { return RegisterHandle(a_uniqueID, detail::MakeHandle(a_form)); }
        bool Register(const RE::BGSBaseAlias* a_alias, RE::FormID a_uniqueID) { return RegisterHandle(a_uniqueID, detail::MakeHandle(a_alias)); }
        bool Register(const RE::ActiveEffect* a_effect, RE::FormID a_uniqueID) { return RegisterHandle(a_uniqueID, detail::MakeHandle(a_effect)); }

        bool Unregister(const RE::TESForm* a_form) { return Unregister(a_form, detail::ExtractUniqueID(a_form)); }
        bool Unregister(const RE::BGSBaseAlias* a_alias) { return Unregister(a_alias, detail::ExtractUniqueID(a_alias)); }
        bool Unregister(const RE::ActiveEffect* a_effect) { return Unregister(a_effect, detail::ExtractUniqueID(a_effect)); }
        bool Unregister(const RE::TESForm* a_form, RE::FormID a_uniqueID) { return UnregisterHandle(a_uniqueID, detail::MakeHandle(a_form)); }
        bool Unregister(const RE::BGSBaseAlias* a_alias, RE::FormID a_uniqueID) { return UnregisterHandle(a_uniqueID, detail::MakeHandle(a_alias)); }
        bool Unregister(const RE::ActiveEffect* a_effect, RE::FormID a_uniqueID) { return UnregisterHandle(a_uniqueID, detail::MakeHandle(a_effect)); }

        void Unregister(RE::VMHandle a_handle)
        {
            std::scoped_lock lk(_lock);
            for (auto it = _regs.begin(); it != _regs.end();) {
                if (it->second.erase(a_handle) > 0) {
                    detail::ReleaseHandle(a_handle);
                }
                if (it->second.empty()) {
                    it = _regs.erase(it);
                } else {
                    ++it;
                }
            }
        }

        void Unregister(RE::FormID a_uniqueID)
        {
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_uniqueID);
            if (it != _regs.end()) {
                for (auto h : it->second) {
                    detail::ReleaseHandle(h);
                }
                _regs.erase(it);
            }
        }

        void Clear()
        {
            std::scoped_lock lk(_lock);
            for (auto& [id, set] : _regs) {
                for (auto h : set) {
                    detail::ReleaseHandle(h);
                }
            }
            _regs.clear();
        }

        void QueueEvent(const RE::TESForm* a_target, Args... a_args) const
        {
            if (!a_target) {
                return;
            }
            QueueEvent(a_target->GetFormID(), a_args...);
        }

        void QueueEvent(RE::FormID a_uniqueID, Args... a_args) const
        {
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (!vm) {
                return;
            }
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_uniqueID);
            if (it == _regs.end() || it->second.empty()) {
                return;
            }
            RE::BSFixedString evName(_eventName.c_str());
            for (auto h : it->second) {
                auto* fnArgs = RE::MakeFunctionArguments(a_args...);
                vm->SendEvent(h, evName, fnArgs);
                delete fnArgs;
            }
        }

        bool Save(SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version) const
        {
            if (!a_intfc->OpenRecord(a_type, a_version)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            const std::uint32_t numIDs = static_cast<std::uint32_t>(_regs.size());
            if (!a_intfc->WriteRecordData(numIDs)) {
                return false;
            }
            for (const auto& [id, handles] : _regs) {
                if (!a_intfc->WriteRecordData(id)) {
                    return false;
                }
                const std::uint32_t count = static_cast<std::uint32_t>(handles.size());
                if (!a_intfc->WriteRecordData(count)) {
                    return false;
                }
                for (auto h : handles) {
                    if (!a_intfc->WriteRecordData(h)) {
                        return false;
                    }
                }
            }
            return true;
        }

        bool Load(SerializationInterface* a_intfc)
        {
            Clear();
            std::uint32_t numIDs = 0;
            if (!a_intfc->ReadRecordData(numIDs)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            for (std::uint32_t i = 0; i < numIDs; ++i) {
                RE::FormID oldID = 0, newID = 0;
                if (!a_intfc->ReadRecordData(oldID)) {
                    return false;
                }
                const bool idOk = (oldID != 0) && a_intfc->ResolveFormID(oldID, newID);
                std::uint32_t count = 0;
                if (!a_intfc->ReadRecordData(count)) {
                    return false;
                }
                for (std::uint32_t j = 0; j < count; ++j) {
                    RE::VMHandle oldH = 0, newH = 0;
                    if (!a_intfc->ReadRecordData(oldH)) {
                        return false;
                    }
                    if (idOk && a_intfc->ResolveHandle(oldH, newH) && newH != detail::InvalidHandle()) {
                        if (_regs[newID].insert(newH).second) {
                            detail::PersistHandle(newH);
                        }
                    }
                }
            }
            return true;
        }

        void Revert(SerializationInterface*) { Clear(); }

    private:
        bool RegisterHandle(RE::FormID a_uniqueID, RE::VMHandle a_handle)
        {
            if (!a_uniqueID || !a_handle || a_handle == detail::InvalidHandle()) {
                return false;
            }
            std::scoped_lock lk(_lock);
            if (_regs[a_uniqueID].insert(a_handle).second) {
                detail::PersistHandle(a_handle);
                return true;
            }
            return false;
        }

        bool UnregisterHandle(RE::FormID a_uniqueID, RE::VMHandle a_handle)
        {
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_uniqueID);
            if (it == _regs.end()) {
                return false;
            }
            const bool erased = it->second.erase(a_handle) > 0;
            if (erased) {
                detail::ReleaseHandle(a_handle);
                if (it->second.empty()) {
                    _regs.erase(it);
                }
            }
            return erased;
        }

        std::string                                    _eventName;
        std::map<RE::FormID, std::set<RE::VMHandle>>   _regs;
        mutable std::recursive_mutex                   _lock;
    };

    // Unique-ID + Filter keyed registration map (used for OnHitEx, OnMagicEffectApplyEx)
    template <class Key, class... Args>
    class RegistrationMapUnique
    {
    public:
        struct Entry
        {
            Key  filter{};
            bool match{ true };

            bool operator<(const Entry& a_rhs) const
            {
                if (filter < a_rhs.filter) return true;
                if (a_rhs.filter < filter) return false;
                return match < a_rhs.match;
            }
        };

        explicit RegistrationMapUnique(std::string_view a_eventName) :
            _eventName(a_eventName)
        {}

        bool Register(const RE::TESForm* a_form, Key a_key, bool a_match = true)
        {
            return Register(a_form, detail::ExtractUniqueID(a_form), std::move(a_key), a_match);
        }
        bool Register(const RE::BGSBaseAlias* a_alias, Key a_key, bool a_match = true)
        {
            return Register(a_alias, detail::ExtractUniqueID(a_alias), std::move(a_key), a_match);
        }
        bool Register(const RE::ActiveEffect* a_effect, Key a_key, bool a_match = true)
        {
            return Register(a_effect, detail::ExtractUniqueID(a_effect), std::move(a_key), a_match);
        }
        bool Register(const RE::TESForm* a_form, RE::FormID a_uniqueID, Key a_key, bool a_match = true)
        {
            return RegisterHandle(a_uniqueID, detail::MakeHandle(a_form), Entry{ std::move(a_key), a_match });
        }
        bool Register(const RE::BGSBaseAlias* a_alias, RE::FormID a_uniqueID, Key a_key, bool a_match = true)
        {
            return RegisterHandle(a_uniqueID, detail::MakeHandle(a_alias), Entry{ std::move(a_key), a_match });
        }
        bool Register(const RE::ActiveEffect* a_effect, RE::FormID a_uniqueID, Key a_key, bool a_match = true)
        {
            return RegisterHandle(a_uniqueID, detail::MakeHandle(a_effect), Entry{ std::move(a_key), a_match });
        }

        bool Unregister(const RE::TESForm* a_form, const Key& a_key, bool a_match = true)
        {
            return Unregister(a_form, detail::ExtractUniqueID(a_form), a_key, a_match);
        }
        bool Unregister(const RE::BGSBaseAlias* a_alias, const Key& a_key, bool a_match = true)
        {
            return Unregister(a_alias, detail::ExtractUniqueID(a_alias), a_key, a_match);
        }
        bool Unregister(const RE::ActiveEffect* a_effect, const Key& a_key, bool a_match = true)
        {
            return Unregister(a_effect, detail::ExtractUniqueID(a_effect), a_key, a_match);
        }
        bool Unregister(const RE::TESForm* a_form, RE::FormID a_uniqueID, const Key& a_key, bool a_match = true)
        {
            return UnregisterHandle(a_uniqueID, detail::MakeHandle(a_form), Entry{ a_key, a_match });
        }
        bool Unregister(const RE::BGSBaseAlias* a_alias, RE::FormID a_uniqueID, const Key& a_key, bool a_match = true)
        {
            return UnregisterHandle(a_uniqueID, detail::MakeHandle(a_alias), Entry{ a_key, a_match });
        }
        bool Unregister(const RE::ActiveEffect* a_effect, RE::FormID a_uniqueID, const Key& a_key, bool a_match = true)
        {
            return UnregisterHandle(a_uniqueID, detail::MakeHandle(a_effect), Entry{ a_key, a_match });
        }

        void UnregisterAll(const RE::TESForm* a_form)
        {
            UnregisterAll(a_form, detail::ExtractUniqueID(a_form));
        }
        void UnregisterAll(const RE::BGSBaseAlias* a_alias)
        {
            UnregisterAll(a_alias, detail::ExtractUniqueID(a_alias));
        }
        void UnregisterAll(const RE::ActiveEffect* a_effect)
        {
            UnregisterAll(a_effect, detail::ExtractUniqueID(a_effect));
        }
        void UnregisterAll(const RE::TESForm* a_form, RE::FormID a_uniqueID)
        {
            UnregisterAllFor(a_uniqueID, detail::MakeHandle(a_form));
        }
        void UnregisterAll(const RE::BGSBaseAlias* a_alias, RE::FormID a_uniqueID)
        {
            UnregisterAllFor(a_uniqueID, detail::MakeHandle(a_alias));
        }
        void UnregisterAll(const RE::ActiveEffect* a_effect, RE::FormID a_uniqueID)
        {
            UnregisterAllFor(a_uniqueID, detail::MakeHandle(a_effect));
        }

        void UnregisterAll(RE::VMHandle a_handle)
        {
            std::scoped_lock lk(_lock);
            for (auto it = _regs.begin(); it != _regs.end();) {
                for (auto kit = it->second.begin(); kit != it->second.end();) {
                    if (kit->second.erase(a_handle) > 0) {
                        detail::ReleaseHandle(a_handle);
                    }
                    if (kit->second.empty()) {
                        kit = it->second.erase(kit);
                    } else {
                        ++kit;
                    }
                }
                if (it->second.empty()) {
                    it = _regs.erase(it);
                } else {
                    ++it;
                }
            }
        }

        void UnregisterAll(RE::FormID a_uniqueID)
        {
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_uniqueID);
            if (it != _regs.end()) {
                for (auto& [entry, handles] : it->second) {
                    for (auto h : handles) {
                        detail::ReleaseHandle(h);
                    }
                }
                _regs.erase(it);
            }
        }

        void Clear()
        {
            std::scoped_lock lk(_lock);
            for (auto& [id, inner] : _regs) {
                for (auto& [entry, handles] : inner) {
                    for (auto h : handles) {
                        detail::ReleaseHandle(h);
                    }
                }
            }
            _regs.clear();
        }

        template <class Pred>
        void QueueEvent(const RE::TESForm* a_target, Pred&& a_pred, Args... a_args) const
        {
            if (!a_target) {
                return;
            }
            auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
            if (!vm) {
                return;
            }
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_target->GetFormID());
            if (it == _regs.end()) {
                return;
            }
            RE::BSFixedString evName(_eventName.c_str());
            for (const auto& [entry, handles] : it->second) {
                if (!a_pred(entry.filter, entry.match)) {
                    continue;
                }
                for (auto h : handles) {
                    auto* fnArgs = RE::MakeFunctionArguments(a_args...);
                    vm->SendEvent(h, evName, fnArgs);
                    delete fnArgs;
                }
            }
        }

        bool Save(SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version) const
        {
            if (!a_intfc->OpenRecord(a_type, a_version)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            const std::uint32_t numIDs = static_cast<std::uint32_t>(_regs.size());
            if (!a_intfc->WriteRecordData(numIDs)) {
                return false;
            }
            for (const auto& [id, inner] : _regs) {
                if (!a_intfc->WriteRecordData(id)) {
                    return false;
                }
                const std::uint32_t numEntries = static_cast<std::uint32_t>(inner.size());
                if (!a_intfc->WriteRecordData(numEntries)) {
                    return false;
                }
                for (const auto& [entry, handles] : inner) {
                    if (!detail::SaveKey(a_intfc, entry.filter) || !a_intfc->WriteRecordData(entry.match)) {
                        return false;
                    }
                    const std::uint32_t count = static_cast<std::uint32_t>(handles.size());
                    if (!a_intfc->WriteRecordData(count)) {
                        return false;
                    }
                    for (auto h : handles) {
                        if (!a_intfc->WriteRecordData(h)) {
                            return false;
                        }
                    }
                }
            }
            return true;
        }

        bool Load(SerializationInterface* a_intfc)
        {
            Clear();
            std::uint32_t numIDs = 0;
            if (!a_intfc->ReadRecordData(numIDs)) {
                return false;
            }
            std::scoped_lock lk(_lock);
            for (std::uint32_t i = 0; i < numIDs; ++i) {
                RE::FormID oldID = 0, newID = 0;
                if (!a_intfc->ReadRecordData(oldID)) {
                    return false;
                }
                const bool idOk = (oldID != 0) && a_intfc->ResolveFormID(oldID, newID);
                std::uint32_t numEntries = 0;
                if (!a_intfc->ReadRecordData(numEntries)) {
                    return false;
                }
                for (std::uint32_t e = 0; e < numEntries; ++e) {
                    Entry entry{};
                    const bool keyOk = detail::LoadKey(a_intfc, entry.filter) && a_intfc->ReadRecordData(entry.match);
                    std::uint32_t count = 0;
                    if (!a_intfc->ReadRecordData(count)) {
                        return false;
                    }
                    for (std::uint32_t j = 0; j < count; ++j) {
                        RE::VMHandle oldH = 0, newH = 0;
                        if (!a_intfc->ReadRecordData(oldH)) {
                            return false;
                        }
                        if (idOk && keyOk && a_intfc->ResolveHandle(oldH, newH) && newH != detail::InvalidHandle()) {
                            if (_regs[newID][entry].insert(newH).second) {
                                detail::PersistHandle(newH);
                            }
                        }
                    }
                }
            }
            return true;
        }

        void Revert(SerializationInterface*) { Clear(); }

    private:
        bool RegisterHandle(RE::FormID a_uniqueID, RE::VMHandle a_handle, Entry a_entry)
        {
            if (!a_uniqueID || !a_handle || a_handle == detail::InvalidHandle()) {
                return false;
            }
            std::scoped_lock lk(_lock);
            if (_regs[a_uniqueID][std::move(a_entry)].insert(a_handle).second) {
                detail::PersistHandle(a_handle);
                return true;
            }
            return false;
        }

        bool UnregisterHandle(RE::FormID a_uniqueID, RE::VMHandle a_handle, const Entry& a_entry)
        {
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_uniqueID);
            if (it == _regs.end()) {
                return false;
            }
            auto kit = it->second.find(a_entry);
            if (kit == it->second.end()) {
                return false;
            }
            const bool erased = kit->second.erase(a_handle) > 0;
            if (erased) {
                detail::ReleaseHandle(a_handle);
                if (kit->second.empty()) {
                    it->second.erase(kit);
                }
                if (it->second.empty()) {
                    _regs.erase(it);
                }
            }
            return erased;
        }

        void UnregisterAllFor(RE::FormID a_uniqueID, RE::VMHandle a_handle)
        {
            std::scoped_lock lk(_lock);
            auto it = _regs.find(a_uniqueID);
            if (it == _regs.end()) {
                return;
            }
            for (auto kit = it->second.begin(); kit != it->second.end();) {
                if (kit->second.erase(a_handle) > 0) {
                    detail::ReleaseHandle(a_handle);
                }
                if (kit->second.empty()) {
                    kit = it->second.erase(kit);
                } else {
                    ++kit;
                }
            }
            if (it->second.empty()) {
                _regs.erase(it);
            }
        }

        std::string                                                   _eventName;
        std::map<RE::FormID, std::map<Entry, std::set<RE::VMHandle>>> _regs;
        mutable std::recursive_mutex                                  _lock;
    };
}
