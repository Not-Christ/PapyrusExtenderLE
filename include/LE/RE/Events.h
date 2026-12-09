#pragma once

#include "LE/RE/Core.h"

namespace RE
{
    class TESForm;
    class TESBoundObject;
    class TESObjectCELL;
    class TESObjectREFR;
    class Actor;
    class PlayerCharacter;
    class TESObjectWEAP;
    class TESShout;
    class SpellItem;
    class TESQuest;
    class ActiveEffect;
    struct MapMarkerData;

    enum class BSEventNotifyControl : std::uint32_t
    {
        kContinue = 0,
        kStop = 1
    };

    template <class EventT>
    class BSTEventSource;

    template <class EventT>
    class BSTEventSink
    {
    public:
        virtual ~BSTEventSink() = default;
        virtual BSEventNotifyControl ProcessEvent(const EventT* a_event, BSTEventSource<EventT>* a_eventSource) = 0;
    };
    static_assert(sizeof(BSTEventSink<void*>) == 0x04);

    // Verified 32-bit LE EventDispatcher / BSTEventSource (0x30 bytes, SKSE 1.7.3 GameEvents.h)
    template <class EventT>
    class BSTEventSource
    {
    public:
        using Sink = BSTEventSink<EventT>;

        BSSpinLock      lock;          // 00
        BSTArray<Sink*> sinks;         // 08
        BSTArray<Sink*> pendingAdds;   // 14
        BSTArray<Sink*> pendingRem;    // 20
        bool            notifying{ false }; // 2C
        std::uint8_t    pad2D[3]{};    // 2D

        void AddEventSink(Sink* a_sink) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSTEventSource*, Sink*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_EventDisp_AddSink))(this, a_sink);
#else
            (void)a_sink;
#endif
        }

        template <class T>
        void AddEventSink(BSTEventSink<T>* a_sink) noexcept
        {
            AddEventSink(static_cast<Sink*>(a_sink));
        }

        void RemoveEventSink(Sink* a_sink) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSTEventSource*, Sink*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_EventDisp_RemoveSink))(this, a_sink);
#else
            (void)a_sink;
#endif
        }

        void SendEvent(const EventT* a_event) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSTEventSource*, const EventT*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_EventDisp_SendEvent))(this, a_event);
#else
            (void)a_event;
#endif
        }
    };
    static_assert(sizeof(BSTEventSource<void*>) == 0x30);

    // =========================================================================
    // Script Events (32-bit TESV.exe 1.9.32.0 ABI)
    // =========================================================================
    struct BGSEventProcessedEvent {};
    struct TESActivateEvent { TESObjectREFRPtr target; TESObjectREFRPtr caster; };
    struct TESActiveEffectApplyRemoveEvent
    {
        TESObjectREFRPtr caster;        // 00
        TESObjectREFRPtr target;        // 04
        std::uint16_t    activeEffectUniqueID; // 08
        bool             isApplied;     // 0A
        std::uint8_t     pad0B;         // 0B
    };
    struct TESActorLocationChangeEvent { TESForm* actor; TESForm* oldLoc; TESForm* newLoc; };
    struct TESBookReadEvent { TESObjectREFRPtr book; };
    struct TESCellAttachDetachEvent { TESObjectREFRPtr reference; bool attached; std::uint8_t pad05[3]; };
    struct TESCellFullyLoadedEvent
    {
        TESObjectCELL* cell;            // 00
    };
    static_assert(sizeof(TESCellFullyLoadedEvent) == 0x04);

    struct TESCellReadyToApplyDecalsEvent { TESObjectCELL* cell; };
    struct TESCombatEvent { TESObjectREFRPtr actor; TESObjectREFRPtr targetActor; std::uint32_t newState; };
    struct TESContainerChangedEvent
    {
        FormID    oldContainer;
        FormID    newContainer;
        FormID    baseObj;
        std::int32_t itemCount;
        ObjectRefHandle reference;
        std::uint16_t uniqueID;
        std::uint16_t pad16;
    };
    struct TESDeathEvent { TESObjectREFRPtr actorDying; TESObjectREFRPtr actorKiller; bool dead; std::uint8_t pad09[3]; };
    struct TESDestructionStageChangedEvent { TESObjectREFRPtr target; std::uint32_t oldStage; std::uint32_t newStage; };
    struct TESEnterBleedoutEvent { TESObjectREFRPtr actor; };
    struct TESEquipEvent { TESObjectREFRPtr actor; FormID baseObject; FormID originalRefr; std::uint16_t uniqueID; bool equipped; std::uint8_t pad0F; };

    struct TESFormDeleteEvent
    {
        FormID formID;                  // 00
    };
    static_assert(sizeof(TESFormDeleteEvent) == 0x04);

    struct TESFurnitureEvent
    {
        enum class FurnitureEventType : std::uint32_t
        {
            kEnter = 0,
            kExit = 1
        };

        TESObjectREFRPtr   actor;           // 00
        TESObjectREFRPtr   targetFurniture; // 04
        FurnitureEventType type;            // 08
    };
    static_assert(sizeof(TESFurnitureEvent) == 0x0C);

    struct TESGrabReleaseEvent
    {
        TESObjectREFRPtr ref;           // 00
        bool             grabbed;       // 04
        std::uint8_t     pad05[3];      // 05
    };
    static_assert(sizeof(TESGrabReleaseEvent) == 0x08);

    struct TESHitEvent
    {
        enum class Flag : std::uint8_t
        {
            kNone = 0,
            kPowerAttack = 1 << 0,
            kSneakAttack = 1 << 1,
            kBashAttack = 1 << 2,
            kHitBlocked = 1 << 3
        };

        TESObjectREFRPtr               target;      // 00
        TESObjectREFRPtr               cause;       // 04
        FormID                         source;      // 08
        FormID                         projectile;  // 0C
        REX::EnumSet<Flag, std::uint8_t> flags;     // 10
        std::uint8_t                   pad11[3];    // 11
    };
    static_assert(sizeof(TESHitEvent) == 0x14);

    struct TESInitScriptEvent { TESObjectREFRPtr objectInitialized; };
    struct TESLoadGameEvent {};
    struct TESLockChangedEvent { TESObjectREFRPtr lockedObject; };
    struct TESMagicEffectApplyEvent { TESObjectREFRPtr target; TESObjectREFRPtr caster; FormID magicEffect; };
    struct TESMagicWardHitEvent { TESObjectREFRPtr target; TESObjectREFRPtr caster; FormID spell; std::uint32_t status; };
    struct TESMoveAttachDetachEvent { TESObjectREFRPtr movedRef; bool isCellAttached; std::uint8_t pad05[3]; };

    struct TESObjectLoadedEvent
    {
        FormID       formID;            // 00
        bool         loaded;            // 04
        std::uint8_t pad05[3];          // 05
    };
    static_assert(sizeof(TESObjectLoadedEvent) == 0x08);

    struct TESObjectREFRTranslationEvent { TESObjectREFRPtr refr; std::uint32_t type; };
    struct TESOpenCloseEvent { TESObjectREFRPtr target; TESObjectREFRPtr activeRef; bool opened; std::uint8_t pad09[3]; };
    struct TESPackageEvent { TESObjectREFRPtr actor; FormID package; std::uint32_t type; };
    struct TESPerkEntryRunEvent { TESObjectREFRPtr cause; TESObjectREFRPtr target; FormID perk; std::uint32_t flag; };
    struct TESQuestInitEvent { FormID formID; };

    struct TESQuestStageEvent
    {
        void*         finishedCallback; // 00
        FormID        formID;           // 04
        std::uint16_t stage;            // 08
        std::uint8_t  unk0A;            // 0A
        std::uint8_t  pad0B;            // 0B
    };
    static_assert(sizeof(TESQuestStageEvent) == 0x0C);

    struct TESQuestStageItemDoneEvent { FormID questID; std::uint16_t stage; std::uint8_t stageIndex; std::uint8_t pad07; };

    struct TESQuestStartStopEvent
    {
        FormID       formID;            // 00
        bool         started;           // 04
        std::uint8_t unk05;             // 05
        std::uint16_t pad06;            // 06
    };
    static_assert(sizeof(TESQuestStartStopEvent) == 0x08);

    struct TESResetEvent { TESObjectREFRPtr object; };
    struct TESResolveNPCTemplatesEvent { FormID templateID; };
    struct TESSceneEvent { TESObjectREFRPtr reference; FormID sceneID; };
    struct TESSceneActionEvent { TESForm* reference; FormID sceneID; std::uint32_t actionIndex; FormID questID; std::uint32_t aliasID; };
    struct TESScenePhaseEvent { FormID sceneID; std::uint32_t phaseID; };
    struct TESSellEvent { TESObjectREFRPtr target; TESObjectREFRPtr seller; };
    struct TESSleepStartEvent { float sleepStartTime; float desiredSleepEndTime; };
    struct TESSleepStopEvent { bool interrupted; };
    struct TESSpellCastEvent { TESObjectREFRPtr object; FormID spell; };
    struct TESPlayerBowShotEvent { FormID weapon; FormID ammo; float shotPower; bool isSunGazing; };
    struct TESTopicInfoEvent { TESObjectREFRPtr speakerRef; void* callback; FormID topicInfoFormID; std::uint32_t type; };
    struct TESTrackedStatsEvent { BSFixedString stat; std::int32_t value; };
    struct TESTrapHitEvent {};
    struct TESTriggerEvent { TESObjectREFRPtr target; TESObjectREFRPtr caster; };
    struct TESTriggerEnterEvent { TESObjectREFRPtr target; TESObjectREFRPtr caster; };
    struct TESTriggerLeaveEvent { TESObjectREFRPtr target; TESObjectREFRPtr caster; };
    struct TESUniqueIDChangeEvent { FormID oldOwner; FormID newOwner; FormID object; std::uint16_t oldUniqueID; std::uint16_t newUniqueID; };
    struct TESWaitStartEvent { float current; float desired; };
    struct TESWaitStopEvent { bool interrupted; };
    struct TESSwitchRaceCompleteEvent { TESObjectREFRPtr subject; };

    // Verified 32-bit LE ScriptEventSourceHolder (size 0x9F0, inline global at 0x012E4C30)
    class ScriptEventSourceHolder :
        public BSTEventSource<BGSEventProcessedEvent>,          // 000
        public BSTEventSource<TESActivateEvent>,                // 030
        public BSTEventSource<TESActiveEffectApplyRemoveEvent>, // 060
        public BSTEventSource<TESActorLocationChangeEvent>,     // 090
        public BSTEventSource<TESBookReadEvent>,                // 0C0
        public BSTEventSource<TESCellAttachDetachEvent>,        // 0F0
        public BSTEventSource<TESCellFullyLoadedEvent>,         // 120
        public BSTEventSource<TESCellReadyToApplyDecalsEvent>,  // 150
        public BSTEventSource<TESCombatEvent>,                  // 180
        public BSTEventSource<TESContainerChangedEvent>,        // 1B0
        public BSTEventSource<TESDeathEvent>,                   // 1E0
        public BSTEventSource<TESDestructionStageChangedEvent>, // 210
        public BSTEventSource<TESEnterBleedoutEvent>,           // 240
        public BSTEventSource<TESEquipEvent>,                   // 270
        public BSTEventSource<TESFormDeleteEvent>,              // 2A0
        public BSTEventSource<TESFurnitureEvent>,               // 2D0
        public BSTEventSource<TESGrabReleaseEvent>,             // 300
        public BSTEventSource<TESHitEvent>,                     // 330
        public BSTEventSource<TESInitScriptEvent>,              // 360
        public BSTEventSource<TESLoadGameEvent>,                // 390
        public BSTEventSource<TESLockChangedEvent>,             // 3C0
        public BSTEventSource<TESMagicEffectApplyEvent>,        // 3F0
        public BSTEventSource<TESMagicWardHitEvent>,            // 420
        public BSTEventSource<TESMoveAttachDetachEvent>,        // 450
        public BSTEventSource<TESObjectLoadedEvent>,            // 480
        public BSTEventSource<TESObjectREFRTranslationEvent>,   // 4B0
        public BSTEventSource<TESOpenCloseEvent>,               // 4E0
        public BSTEventSource<TESPackageEvent>,                 // 510
        public BSTEventSource<TESPerkEntryRunEvent>,            // 540
        public BSTEventSource<TESQuestInitEvent>,               // 570
        public BSTEventSource<TESQuestStageEvent>,              // 5A0
        public BSTEventSource<TESQuestStageItemDoneEvent>,      // 5D0
        public BSTEventSource<TESQuestStartStopEvent>,          // 600
        public BSTEventSource<TESResetEvent>,                   // 630
        public BSTEventSource<TESResolveNPCTemplatesEvent>,     // 660
        public BSTEventSource<TESSceneEvent>,                   // 690
        public BSTEventSource<TESSceneActionEvent>,             // 6C0
        public BSTEventSource<TESScenePhaseEvent>,              // 6F0
        public BSTEventSource<TESSellEvent>,                    // 720
        public BSTEventSource<TESSleepStartEvent>,              // 750
        public BSTEventSource<TESSleepStopEvent>,               // 780
        public BSTEventSource<TESSpellCastEvent>,               // 7B0
        public BSTEventSource<TESPlayerBowShotEvent>,           // 7E0
        public BSTEventSource<TESTopicInfoEvent>,               // 810
        public BSTEventSource<TESTrackedStatsEvent>,            // 840
        public BSTEventSource<TESTrapHitEvent>,                 // 870
        public BSTEventSource<TESTriggerEvent>,                 // 8A0
        public BSTEventSource<TESTriggerEnterEvent>,            // 8D0
        public BSTEventSource<TESTriggerLeaveEvent>,            // 900
        public BSTEventSource<TESUniqueIDChangeEvent>,          // 930
        public BSTEventSource<TESWaitStartEvent>,               // 960
        public BSTEventSource<TESWaitStopEvent>,                // 990
        public BSTEventSource<TESSwitchRaceCompleteEvent>       // 9C0
    {
    public:
        static ScriptEventSourceHolder* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<ScriptEventSourceHolder*>(LEAddr::Reloc(LEAddr::g_scriptEventSourceHolder));
#endif
        }

        template <class EventT>
        BSTEventSource<EventT>* GetEventSource() noexcept
        {
            return static_cast<BSTEventSource<EventT>*>(this);
        }

        template <class EventT>
        void AddEventSink(BSTEventSink<EventT>* a_sink) noexcept
        {
            GetEventSource<EventT>()->AddEventSink(a_sink);
        }

        template <class EventT>
        void RemoveEventSink(BSTEventSink<EventT>* a_sink) noexcept
        {
            GetEventSource<EventT>()->RemoveEventSink(a_sink);
        }
    };
    static_assert(sizeof(ScriptEventSourceHolder) == 0x9F0);

    // =========================================================================
    // Story Event Sources (verified TESV.exe 1.9.32.0 inline global addresses)
    // =========================================================================
    struct ActorKill
    {
        struct Event
        {
            Actor* killer; // 00
            Actor* victim; // 04
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_ActorKill));
#endif
        }
    };

    struct CriticalHit
    {
        struct Event
        {
            TESObjectREFR* aggressor; // 00
            TESObjectWEAP* weapon;    // 04
            bool           sneakHit;  // 08
            std::uint8_t   pad09[3];  // 09
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_CriticalHit));
#endif
        }
    };

    struct DisarmedEvent
    {
        struct Event
        {
            Actor* source; // 00
            Actor* target; // 04
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_Disarmed));
#endif
        }
    };

    struct DragonSoulsGained
    {
        struct Event
        {
            float souls; // 00
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_DragonSoulsGained));
#endif
        }
    };

    struct TESHarvestedEvent
    {
        struct ItemHarvested
        {
            TESObjectREFR*  harvester;   // 00
            TESBoundObject* produceItem; // 04
        };
        static BSTEventSource<ItemHarvested>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<ItemHarvested>*>(LEAddr::Reloc(LEAddr::Evt_Harvested));
#endif
        }
    };

    struct LevelIncrease
    {
        struct Event
        {
            PlayerCharacter* player;    // 00
            std::uint16_t    newLevel;  // 04
            std::uint16_t    pad06;     // 06
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_LevelIncrease));
#endif
        }
    };

    struct LocationDiscovery
    {
        struct Event
        {
            MapMarkerData* mapMarkerData; // 00
            const char*    worldspaceID;  // 04
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_LocationDiscovery));
#endif
        }
    };

    struct ShoutAttack
    {
        struct Event
        {
            TESShout* shout; // 00
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_ShoutAttack));
#endif
        }
    };

    struct SkillIncrease
    {
        struct Event
        {
            PlayerCharacter* player;     // 00
            ActorValue       actorValue; // 04
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_SkillIncrease));
#endif
        }
    };

    struct SoulsTrapped
    {
        struct Event
        {
            Actor* trapper; // 00
            Actor* target;  // 04
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_SoulsTrapped));
#endif
        }
    };

    struct SpellsLearned
    {
        struct Event
        {
            SpellItem* spell; // 00
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_SpellsLearned));
#endif
        }
        static void SendEvent(SpellItem* a_spell) noexcept
        {
            if (auto* src = GetEventSource(); src && a_spell) {
                Event ev{ a_spell };
                src->SendEvent(&ev);
            }
        }
    };

    // Additional LE story events used by HookedEventHandler
    struct BookReadEvent
    {
        struct Event
        {
            TESObjectREFR* book; // 00
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_BookRead));
#endif
        }
    };

    struct ItemCraftedEvent
    {
        struct Event
        {
            TESForm*     item;     // 00
            bool         isSmithing; // 04
            bool         isEnchanting; // 05
            bool         isAlchemy; // 06
            std::uint8_t pad07;    // 07
            std::uint32_t unk08;   // 08
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_ItemCrafted));
#endif
        }
    };

    struct PoisonedWeaponEvent
    {
        struct Event
        {
            std::uint32_t unk00;
        };
        static BSTEventSource<Event>* GetEventSource() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BSTEventSource<Event>*>(LEAddr::Reloc(LEAddr::Evt_PoisonedWeapon));
#endif
        }
    };
}
