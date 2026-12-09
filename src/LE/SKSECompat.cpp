#include "LE/SKSECompat.h"

namespace SKSE
{
    namespace
    {
        PluginHandle g_pluginHandle = kInvalidPluginHandle;

        PapyrusInterface       g_papyrus{};
        SerializationInterface g_serialization{};
        MessagingInterface     g_messaging{};
        TaskInterface          g_task{};

        SerializationInterface::EventCallback      g_revertCb = nullptr;
        SerializationInterface::EventCallback      g_saveCb = nullptr;
        SerializationInterface::EventCallback      g_loadCb = nullptr;
        SerializationInterface::FormDeleteCallback g_formDeleteCb = nullptr;

        void RawRevertThunk(Raw::SKSESerializationInterface* a_raw)
        {
            if (g_revertCb) {
                SerializationInterface wrap(a_raw);
                g_revertCb(&wrap);
            }
        }

        void RawSaveThunk(Raw::SKSESerializationInterface* a_raw)
        {
            if (g_saveCb) {
                SerializationInterface wrap(a_raw);
                g_saveCb(&wrap);
            }
        }

        void RawLoadThunk(Raw::SKSESerializationInterface* a_raw)
        {
            if (g_loadCb) {
                SerializationInterface wrap(a_raw);
                g_loadCb(&wrap);
            }
        }

        void RawFormDeleteThunk(std::uint64_t a_handle)
        {
            if (g_formDeleteCb) {
                g_formDeleteCb(a_handle);
            }
        }
    }

    void SerializationInterface::SetUniqueID(std::uint32_t a_uid) const
    {
        if (_raw && _raw->SetUniqueID) {
            _raw->SetUniqueID(g_pluginHandle, a_uid);
        }
    }

    void SerializationInterface::SetRevertCallback(EventCallback a_cb) const
    {
        g_revertCb = a_cb;
        if (_raw && _raw->SetRevertCallback) {
            _raw->SetRevertCallback(g_pluginHandle, a_cb ? &RawRevertThunk : nullptr);
        }
    }

    void SerializationInterface::SetSaveCallback(EventCallback a_cb) const
    {
        g_saveCb = a_cb;
        if (_raw && _raw->SetSaveCallback) {
            _raw->SetSaveCallback(g_pluginHandle, a_cb ? &RawSaveThunk : nullptr);
        }
    }

    void SerializationInterface::SetLoadCallback(EventCallback a_cb) const
    {
        g_loadCb = a_cb;
        if (_raw && _raw->SetLoadCallback) {
            _raw->SetLoadCallback(g_pluginHandle, a_cb ? &RawLoadThunk : nullptr);
        }
    }

    void SerializationInterface::SetFormDeleteCallback(FormDeleteCallback a_cb) const
    {
        g_formDeleteCb = a_cb;
        if (_raw && _raw->SetFormDeleteCallback) {
            _raw->SetFormDeleteCallback(g_pluginHandle, a_cb ? &RawFormDeleteThunk : nullptr);
        }
    }

    bool MessagingInterface::RegisterListener(EventCallback a_handler) const
    {
        return RegisterListener("SKSE", a_handler);
    }

    bool MessagingInterface::RegisterListener(const char* a_sender, EventCallback a_handler) const
    {
        return _raw && _raw->RegisterListener && _raw->RegisterListener(g_pluginHandle, a_sender, a_handler);
    }

    bool MessagingInterface::Dispatch(std::uint32_t a_messageType, void* a_data, std::uint32_t a_dataLen, const char* a_receiver) const
    {
        return _raw && _raw->Dispatch && _raw->Dispatch(g_pluginHandle, a_messageType, a_data, a_dataLen, a_receiver);
    }

    bool Init(const Raw::SKSEInterface* a_skse, std::string_view a_logName)
    {
        if (!a_logName.empty()) {
            REX::LOG::Init(a_logName);
        }
        if (!a_skse) {
            return false;
        }
        g_pluginHandle = a_skse->GetPluginHandle ? a_skse->GetPluginHandle() : kInvalidPluginHandle;
        if (a_skse->QueryInterface) {
            g_papyrus = PapyrusInterface(static_cast<Raw::SKSEPapyrusInterface*>(a_skse->QueryInterface(Raw::kInterface_Papyrus)));
            g_serialization = SerializationInterface(static_cast<Raw::SKSESerializationInterface*>(a_skse->QueryInterface(Raw::kInterface_Serialization)));
            g_messaging = MessagingInterface(static_cast<Raw::SKSEMessagingInterface*>(a_skse->QueryInterface(Raw::kInterface_Messaging)));
            g_task = TaskInterface(static_cast<Raw::SKSETaskInterface*>(a_skse->QueryInterface(Raw::kInterface_Task)));
        }
        return true;
    }

    PluginHandle GetPluginHandle() noexcept { return g_pluginHandle; }
    const PapyrusInterface* GetPapyrusInterface() noexcept { return &g_papyrus; }
    const SerializationInterface* GetSerializationInterface() noexcept { return &g_serialization; }
    const MessagingInterface* GetMessagingInterface() noexcept { return &g_messaging; }
    const TaskInterface* GetTaskInterface() noexcept { return &g_task; }
}
