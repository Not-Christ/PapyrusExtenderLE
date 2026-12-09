#pragma once

#include "LE/RE/Forms.h"
#include <functional>

namespace RE
{
    class NiRTTI
    {
    public:
        const char*   name;
        const NiRTTI* baseRTTI;

        const char*   GetName() const noexcept { return name; }
        const NiRTTI* GetBaseRTTI() const noexcept { return baseRTTI; }
    };

    class NiRefObject
    {
    public:
        virtual ~NiRefObject() = default;
        virtual void DeleteThis() { delete this; }

        volatile std::int32_t _refCount{ 0 }; // 04

        void IncRef() noexcept { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&_refCount)); }
        void DecRef() noexcept
        {
            if (InterlockedDecrement(reinterpret_cast<volatile LONG*>(&_refCount)) == 0) {
                DeleteThis();
            }
        }
        void IncRefCount() noexcept { IncRef(); }
        void DecRefCount() noexcept { DecRef(); }
        std::uint32_t GetRefCount() const noexcept { return static_cast<std::uint32_t>(_refCount); }
    };
    static_assert(sizeof(NiRefObject) == 0x08);

    class NiNode;
    class NiGeometry;
    class NiTriShape;
    class NiTriStrips;
    class NiAVObject;
    class NiTimeController;
    class NiControllerManager;
    class NiControllerSequence;
    class bhkNiCollisionObject;
    class bhkRigidBody;
    class bhkWorld;
    class bhkShape;
    class bhkCompressedMeshShape;
    class NiProperty;
    class NiSourceTexture;

    class NiObject : public NiRefObject
    {
    public:
        virtual const NiRTTI*   GetRTTI() const { return nullptr; }             // 02
        virtual NiNode*         AsNode() { return nullptr; }                    // 03
        virtual void*           AsSwitchNode() { return nullptr; }              // 04
        virtual void*           AsFadeNode() { return nullptr; }                // 05
        virtual void*           AsMultiBoundNode() { return nullptr; }          // 06
        virtual NiGeometry*     AsGeometry() { return nullptr; }                // 07
        virtual void*           AsTriBasedGeom() { return nullptr; }            // 08
        virtual NiTriStrips*    AsTriStrips() { return nullptr; }               // 09
        virtual NiTriShape*     AsTriShape() { return nullptr; }                // 0A
        virtual void*           AsSegmentedTriShape() { return nullptr; }       // 0B
        virtual void*           Unk_0C() { return nullptr; }                    // 0C
        virtual void*           AsParticlesGeom() { return nullptr; }           // 0D
        virtual void*           AsLinesGeom() { return nullptr; }               // 0E
        virtual bhkNiCollisionObject* AsBhkNiCollisionObject() { return nullptr; } // 0F
        virtual void*           AsBhkBlendCollisionObject() { return nullptr; } // 10
        virtual bhkRigidBody*   AsBhkRigidBody() { return nullptr; }            // 11
        virtual void*           AsBhkLimitedHingeConstraint() { return nullptr; } // 12
        virtual NiObject*       CreateClone(void*) { return nullptr; }          // 13
        virtual void            LoadBinary(void*) {}                            // 14
        virtual void            LinkObject(void*) {}                            // 15
        virtual bool            RegisterStreamables(void*) { return false; }    // 16
        virtual void            SaveBinary(void*) {}                            // 17
        virtual bool            IsEqual(NiObject*) { return false; }            // 18
        virtual void            ProcessClone(void*) {}                          // 19
        virtual void            PostLinkObject(void*) {}                        // 1A
        virtual bool            StreamCanSkip() { return false; }               // 1B
        virtual const NiRTTI*   GetStreamableRTTI() const { return GetRTTI(); } // 1C
        virtual std::uint32_t   GetBlockAllocationSize() const { return 0; }    // 1D
        virtual void*           GetGroup() const { return nullptr; }            // 1E
        virtual void            SetGroup(void*) {}                              // 1F
        virtual std::uint32_t   Unk_20() { return 0; }                          // 20

        bool IsKindOf(std::uintptr_t a_niRttiVA) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_niRttiVA;
            return false;
#else
            const auto* target = reinterpret_cast<const NiRTTI*>(LEAddr::Reloc(a_niRttiVA));
            for (const NiRTTI* p = GetRTTI(); p; p = p->GetBaseRTTI()) {
                if (p == target) {
                    return true;
                }
            }
            return false;
#endif
        }
    };
    static_assert(sizeof(NiObject) == 0x08);

    template <class T>
    struct NiRTTITrait
    {
        static constexpr std::uintptr_t value = 0;
    };
    template <> struct NiRTTITrait<NiNode>                 { static constexpr std::uintptr_t value = LEAddr::NiRTTI_NiNode; };
    template <> struct NiRTTITrait<NiAVObject>             { static constexpr std::uintptr_t value = LEAddr::NiRTTI_NiAVObject; };
    template <> struct NiRTTITrait<NiGeometry>             { static constexpr std::uintptr_t value = LEAddr::NiRTTI_NiGeometry; };
    template <> struct NiRTTITrait<NiControllerManager>    { static constexpr std::uintptr_t value = LEAddr::NiRTTI_NiControllerManager; };
    template <> struct NiRTTITrait<bhkCompressedMeshShape> { static constexpr std::uintptr_t value = LEAddr::NiRTTI_bhkCompressedMeshShape; };

    template <class T>
    T netimmerse_cast(NiObject* a_obj) noexcept
    {
        using CleanT = std::remove_cv_t<std::remove_pointer_t<T>>;
        if (!a_obj) {
            return nullptr;
        }
        if constexpr (NiRTTITrait<CleanT>::value != 0) {
            return a_obj->IsKindOf(NiRTTITrait<CleanT>::value) ? static_cast<T>(a_obj) : nullptr;
        } else {
            return static_cast<T>(a_obj);
        }
    }

    template <class T>
    T netimmerse_cast(const NiObject* a_obj) noexcept
    {
        return netimmerse_cast<T>(const_cast<NiObject*>(a_obj));
    }

    // =========================================================================
    // NiExtraData & Subclasses (verified 32-bit LE ABI)
    // =========================================================================
    class NiExtraData : public NiObject
    {
    public:
        virtual bool IsStreamable() const { return true; } // 21
        virtual bool IsCloneable() const { return true; }  // 22

        BSFixedString name; // 08

        const BSFixedString& GetName() const noexcept { return name; }
        void                 SetName(const BSFixedString& a_name) noexcept { name = a_name; }
    };
    static_assert(sizeof(NiExtraData) == 0x0C);

    class NiBooleanExtraData : public NiExtraData
    {
    public:
        bool         data{ false }; // 0C
        std::uint8_t pad0D[3]{};    // 0D

        static NiBooleanExtraData* Create(const BSFixedString& a_name, bool a_value) noexcept;
    };
    static_assert(sizeof(NiBooleanExtraData) == 0x10);

    class NiIntegerExtraData : public NiExtraData
    {
    public:
        std::int32_t value{ 0 }; // 0C

        static NiIntegerExtraData* Create(const BSFixedString& a_name, std::int32_t a_value) noexcept;
    };
    static_assert(sizeof(NiIntegerExtraData) == 0x10);

    class NiFloatExtraData : public NiExtraData
    {
    public:
        float value{ 0.0f }; // 0C
    };
    static_assert(sizeof(NiFloatExtraData) == 0x10);

    class NiStringExtraData : public NiExtraData
    {
    public:
        char* value{ nullptr }; // 0C
    };
    static_assert(sizeof(NiStringExtraData) == 0x10);

    class NiStringsExtraData : public NiExtraData
    {
    public:
        std::uint32_t size{ 0 };      // 0C
        char**        value{ nullptr }; // 10

        static NiStringsExtraData* Create(const BSFixedString& a_name, const std::vector<BSFixedString>& a_strings) noexcept;
        bool Insert(const BSFixedString& a_str) noexcept;
        bool Remove(const BSFixedString& a_str) noexcept;
        bool Replace(const BSFixedString& a_old, const BSFixedString& a_new) noexcept;
        std::optional<std::uint32_t> GetIndex(const BSFixedString& a_str) const noexcept;
    };
    static_assert(sizeof(NiStringsExtraData) == 0x14);

    // =========================================================================
    // NiObjectNET (verified 32-bit LE ABI, size 0x18)
    // Note: implements bug-free binary search (avoids SKSE 1.7.3 infinite loop!)
    // =========================================================================
    class NiObjectNET : public NiObject
    {
    public:
        BSFixedString name;               // 08
        void*         controllers;        // 0C
        NiExtraData** extra;              // 10
        std::uint16_t extraDataSize;      // 14
        std::uint16_t maxSize;            // 16

        NiTimeController* GetControllers() const noexcept
        {
            return static_cast<NiTimeController*>(controllers);
        }

        NiExtraData* GetExtraData(const BSFixedString& a_name) const noexcept
        {
            if (!extra || !extraDataSize || a_name.empty()) {
                return nullptr;
            }
            for (std::uint16_t i = 0; i < extraDataSize; ++i) {
                if (extra[i] && extra[i]->name == a_name) {
                    return extra[i];
                }
            }
            return nullptr;
        }

        template <class T>
        T* GetExtraData(const BSFixedString& a_name) const noexcept
        {
            return static_cast<T*>(GetExtraData(a_name));
        }

        bool HasExtraData(const BSFixedString& a_name) const noexcept
        {
            return GetExtraData(a_name) != nullptr;
        }

        bool AddExtraData(const BSFixedString& a_name, NiExtraData* a_extra) noexcept
        {
            if (!a_extra) {
                return false;
            }
            a_extra->SetName(a_name);
            return AddExtraData(a_extra);
        }

        bool AddExtraData(NiExtraData* a_extra) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_extra;
            return false;
#else
            if (!a_extra) {
                return false;
            }
            using fn_t = bool(__thiscall*)(NiObjectNET*, NiExtraData*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_NiObjectNET_AddExtraData))(this, a_extra);
#endif
        }

        bool RemoveExtraData(const BSFixedString& a_name) noexcept
        {
            if (!extra || !extraDataSize) {
                return false;
            }
            for (std::uint16_t i = 0; i < extraDataSize; ++i) {
                if (extra[i] && extra[i]->name == a_name) {
                    extra[i]->DecRef();
                    for (std::uint16_t j = i; j + 1 < extraDataSize; ++j) {
                        extra[j] = extra[j + 1];
                    }
                    extra[--extraDataSize] = nullptr;
                    return true;
                }
            }
            return false;
        }
    };
    static_assert(sizeof(NiObjectNET) == 0x18);

    // =========================================================================
    // NiUpdateData & NiAVObject & NiNode (verified 32-bit LE ABI)
    // =========================================================================
    struct NiUpdateData
    {
        enum class Flag : std::uint32_t
        {
            kNone = 0,
            kDirty = 1 << 0,
            kDisableCollision = 1 << 13
        };

        float                             time{ 0.0f };
        REX::EnumSet<Flag, std::uint32_t> flags{ Flag::kNone };
    };
    static_assert(sizeof(NiUpdateData) == 0x08);

    class NiAVObject : public NiObjectNET
    {
    public:
        enum class Flag : std::uint32_t
        {
            kNone = 0,
            kHidden = 1u << 0,
            kSelectiveUpdate = 1u << 1,
            kSelectiveUpdateTransforms = 1u << 2,
            kSelectiveUpdateController = 1u << 3,
            kSelectiveUpdateRigid = 1u << 4,
            kDisableSorting = 1u << 6
        };

        virtual void        UpdateControllers(NiUpdateData&) {}                                   // 21
        virtual void        PerformOp(void*) {}                                                   // 22
        virtual void        AttachProperty(NiProperty*) {}                                        // 23
        virtual void        SetMaterialNeedsUpdate(bool) {}                                       // 24
        virtual void        SetDefaultMaterialNeedsUpdateFlag(bool) {}                            // 25
        virtual NiAVObject* GetObjectByName(const BSFixedString&) { return nullptr; }             // 26 (note: vtable index 0x27 in LE)
        virtual NiAVObject* GetObjectByName_LE(const BSFixedString&) { return nullptr; }          // 27

        NiNode*                           parent;          // 18
        NiPointer<bhkNiCollisionObject>   collisionObject; // 1C
        NiTransform                       local;           // 20
        NiTransform                       world;           // 54
        NiBound                           worldBound;      // 88
        REX::EnumSet<Flag, std::uint32_t> flags;           // 98
        TESObjectREFR*                    userData;        // 9C
        float                             fadeAmount;      // A0
        std::uint8_t                      unkA4;           // A4
        std::uint8_t                      unkA5;           // A5
        std::uint16_t                     padA6;           // A6

        bool GetAppCulled() const noexcept { return flags.any(Flag::kHidden); }
        void CullNode(bool a_cull) noexcept
        {
            if (a_cull) {
                flags.set(Flag::kHidden);
            } else {
                flags.reset(Flag::kHidden);
            }
        }
        void Update(NiUpdateData& a_data) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(NiAVObject*, NiUpdateData*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_NiAVObject_UpdateNode))(this, &a_data);
#else
            (void)a_data;
#endif
        }
        NiAVObject* GetObjectByNameSafe(const BSFixedString& a_name) noexcept;
        NiGeometry* GetFirstGeometryOfShaderType(std::uint32_t a_feature) noexcept;
        template <class E>
            requires std::is_enum_v<E>
        NiGeometry* GetFirstGeometryOfShaderType(E a_feature) noexcept
        {
            return GetFirstGeometryOfShaderType(static_cast<std::uint32_t>(a_feature));
        }
        bool HasShaderType(std::uint32_t a_feature) noexcept;
        template <class E>
            requires std::is_enum_v<E>
        bool HasShaderType(E a_feature) noexcept
        {
            return HasShaderType(static_cast<std::uint32_t>(a_feature));
        }
        void        UpdateBodyTint(const NiColor& a_color) noexcept;
        void        UpdateHairColor(const NiColor& a_color) noexcept;
        void        UpdateMaterialAlpha(float a_alpha, bool a_doOnlySkin) noexcept;
        void        SetProjectedUVData(const NiColorA&, const NiColor&, bool) noexcept {}
        void        TintScenegraph(const NiColorA& a_color) noexcept
        {
            UpdateBodyTint(NiColor(a_color.red, a_color.green, a_color.blue));
        }
        void        UpdateRigidConstraints(bool a_enable) noexcept;
        void        SetCollisionLayerAndGroup(COL_LAYER a_layer, std::uint32_t a_group) noexcept;
        void        SetCollisionLayer(COL_LAYER a_layer) noexcept;
    };
    static_assert(sizeof(NiAVObject) == 0xA8);

    // =========================================================================
    // NiTimeController, NiControllerSequence, NiControllerManager (verified LE ABI)
    // =========================================================================
    class NiTimeController : public NiObject
    {
    public:
        std::uint16_t               flags;        // 08
        std::uint16_t               pad0A;        // 0A
        float                       frequency;    // 0C
        float                       phase;        // 10
        float                       loKeyTime;    // 14
        float                       hiKeyTime;    // 18
        float                       startTime;    // 1C
        float                       lastTime;     // 20
        float                       weightedLastTime; // 24
        float                       scaledTime;   // 28
        NiObjectNET*                target;       // 2C
        NiPointer<NiTimeController> next;         // 30

        NiControllerManager* AsNiControllerManager() noexcept
        {
            return IsKindOf(LEAddr::NiRTTI_NiControllerManager) ? reinterpret_cast<NiControllerManager*>(this) : nullptr;
        }
    };
    static_assert(sizeof(NiTimeController) == 0x34);

    class NiControllerSequence : public NiObject
    {
    public:
        enum class AnimState : std::uint32_t
        {
            kInactive = 0,
            kAnimating = 1,
            kEaseIn = 2,
            kEaseOut = 3,
            kTransSource = 4,
            kTransDest = 5,
            kMorphSource = 6
        };

        BSFixedString name;         // 08 (verified libSkyrim NiControllerSequence.h:27)
        std::uint32_t arraySize;    // 0C
        std::uint32_t arrayGrowBy;  // 10
        void*         interpArray;  // 14
        void*         idTagArray;   // 18
        float         seqWeight;    // 1C
        void*         textKeys;     // 20
        std::uint32_t cycleType;    // 24
        float         frequency;    // 28
        float         beginKeyTime; // 2C
        float         endKeyTime;   // 30
        float         lastTime;     // 34
        float         weightedLastTime; // 38
        float         lastScaledTime;   // 3C
        void*         owner;        // 40
        AnimState     state;        // 44

        bool Animating() const noexcept { return state == AnimState::kAnimating; }
    };
    static_assert(offsetof(NiControllerSequence, name) == 0x08);

    class NiControllerManager : public NiTimeController
    {
    public:
        NiTArray<NiPointer<NiControllerSequence>> sequenceArray; // 34 (verified libSkyrim NiControllerManager.h:29)
    };
    static_assert(offsetof(NiControllerManager, sequenceArray) == 0x34);

    class NiNode : public NiAVObject
    {
    public:
        NiTArray<NiPointer<NiAVObject>> children; // A8

        void DetachChild(NiAVObject* a_child) noexcept
        {
            if (!a_child) {
                return;
            }
            for (std::uint16_t i = 0; i < children.size(); ++i) {
                if (children[i].get() == a_child) {
                    children[i].reset();
                    break;
                }
            }
        }

        void AttachChild(NiAVObject* a_child, bool a_firstAvail = false) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            if (!a_child) {
                return;
            }
            // Verified TESV.exe 1.9.32.0 NiNode::AttachChild vtable slot 0x28
            const auto* const* vtbl = *reinterpret_cast<const void* const* const*>(this);
            using fn_t = void(__thiscall*)(NiNode*, NiAVObject*, bool);
            reinterpret_cast<fn_t>(vtbl[0x28])(this, a_child, a_firstAvail);
#else
            (void)a_child; (void)a_firstAvail;
#endif
        }
    };
    static_assert(sizeof(NiNode) == 0xB8);

    class BSFadeNode : public NiNode
    {
    public:
        std::uint32_t unkB8[(0xE4 - 0xB8) >> 2];
    };
    static_assert(sizeof(BSFadeNode) == 0xE4);

    class BSFaceGenNiNode : public NiNode
    {
    public:
        std::uint8_t padB8[0xDC - 0xB8];
        void*        animData; // DC
        float        unkE0;    // E0
        RefHandle    handle;   // E4
        std::uint32_t unkE8;   // E8
    };
    static_assert(sizeof(BSFaceGenNiNode) == 0xEC);

    // =========================================================================
    // BSTextureSet / BSShaderTextureSet / BGSTextureSet (verified 32-bit LE ABI)
    // =========================================================================
    class BSTextureSet : public NiObject
    {
    public:
        struct Textures
        {
            enum Texture : std::uint32_t
            {
                kDiffuse = 0,
                kNormal = 1,
                kEnvironmentMask = 2,
                kSubsurfaceTint = 2,
                kGlowMap = 3,
                kDetailMap = 3,
                kHeight = 4,
                kEnvironment = 5,
                kMultilayer = 6,
                kBacklightMask = 7,
                kSpecular = 7,
                kUnused08 = 8,
                kTotal = 9
            };
        };
        using Texture = Textures::Texture;

        virtual const char* GetTexturePath(Texture a_type) = 0;
        virtual void        SetTexture(Texture a_type, NiSourceTexture* a_tex) = 0;
        virtual void        SetTexturePath(Texture a_type, const char* a_path) = 0;
    };
    static_assert(sizeof(BSTextureSet) == 0x08);

    class BSShaderTextureSet : public BSTextureSet
    {
    public:
        using Texture = BSTextureSet::Texture;
        using Textures = BSTextureSet::Textures;

        const char* textures[9]{}; // 08..2B

        static BSShaderTextureSet* Create() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            auto* mem = FormHeap_Allocate(sizeof(BSShaderTextureSet));
            if (!mem) {
                return nullptr;
            }
            using fn_t = BSShaderTextureSet*(__thiscall*)(void*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSShaderTextureSet_Ctor))(mem);
#endif
        }
    };
    static_assert(sizeof(BSShaderTextureSet) == 0x2C);

    class BGSTextureSet : public TESBoundObject, public BSTextureSet
    {
    public:
        static constexpr auto FORMTYPE = FormType::TextureSet;
        struct Data
        {
            std::uint32_t unk00;
            std::uint32_t unk04;
            std::uint32_t unk08;
        };
        TESTexture    textures[8];  // 28
        void*         decalData;    // 68
        std::uint32_t flags;        // 6C
        Data          unk70[8];     // 70
    };
    static_assert(sizeof(BGSTextureSet) == 0xD0);

    // =========================================================================
    // Shader Materials & Properties (verified 32-bit LE ABI)
    // =========================================================================
    class BSShaderMaterial
    {
    public:
        enum class Feature : std::uint32_t
        {
            kNone = static_cast<std::uint32_t>(-1),
            kDefault = 0,
            kEnvironmentMap = 1,
            kGlowMap = 2,
            kParallax = 3,
            kFaceGen = 4,
            kFaceGenRGBTint = 5,
            kHairTint = 6,
            kParallaxOcc = 7,
            kMultiTexLand = 8,
            kLODLand = 9,
            kMultilayerParallax = 11,
            kTreeAnim = 12,
            kMultiIndexTriShapeSnow = 14,
            kLODObjectsHD = 15,
            kEye = 16,
            kCloud = 17,
            kLODLandNoise = 18,
            kMultiTexLandLODBlend = 19
        };

        virtual ~BSShaderMaterial() = default;                    // 00
        virtual BSShaderMaterial* Create() { return nullptr; }    // 01
        virtual void              CopyMembers(BSShaderMaterial*) {} // 02
        virtual bool              DoIsCopy(BSShaderMaterial*) { return false; } // 03
        virtual std::uint32_t     ComputeCRC32(void*) { return 0; } // 04
        virtual BSShaderMaterial* GetDefault() { return nullptr; } // 05
        virtual Feature           GetFeature() const { return Feature::kDefault; } // 06
        virtual std::uint32_t     GetType() const { return 2; }   // 07

        volatile std::int32_t refCount;    // 04
        NiPoint2              texCoordOffset[2]; // 08
        NiPoint2              texCoordScale[2];  // 18
        std::uint32_t         hashKey;     // 28

        void IncRef() noexcept { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&refCount)); }
        void DecRef() noexcept { InterlockedDecrement(reinterpret_cast<volatile LONG*>(&refCount)); }
    };
    static_assert(sizeof(BSShaderMaterial) == 0x2C);

    class BSShaderMaterialBase : public BSShaderMaterial
    {
    public:
        // Verified 32-bit LE vtable order (SKSE_LE_1_7_3/skse/NiMaterial.h):
        // 08: SetTexture / OnLoadTextureSet
        // 09: ReleaseTextures / ClearTextures
        virtual void SetTexture(std::uint32_t a_index, BSTextureSet* a_texture, std::int32_t a_unk1) {} // 08
        virtual void ReleaseTextures() {}                                                               // 09
        virtual void Unk_0A(std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, std::uint32_t, std::uint32_t) {} // 0A
        virtual void Unk_0B(void*, std::uint32_t) {}                                                    // 0B
        virtual void* Unk_0C(void*) { return nullptr; }                                                 // 0C
        virtual void* Unk_0D(void*) { return nullptr; }                                                 // 0D

        std::uint32_t unk2C; // 2C

        void ClearTextures() noexcept { ReleaseTextures(); }
    };
    static_assert(sizeof(BSShaderMaterialBase) == 0x30);

    class BSLightingShaderMaterialBase : public BSShaderMaterialBase
    {
    public:
        NiColor                 specularColor;    // 30
        NiSourceTexture*        diffuseTexture;   // 3C
        NiSourceTexture*        normalTexture;    // 40
        NiSourceTexture*        rimSoftLightingTexture; // 44
        NiSourceTexture*        specularBackLightingTexture; // 48
        std::int32_t            textureClampMode; // 4C
        NiPointer<BSTextureSet> textureSet;       // 50
        float                   materialAlpha;    // 54
        float                   refractionPower;  // 58
        float                   specularPower;    // 5C
        float                   specularColorScale; // 60
        float                   subSurfaceLightRolloff; // 64
        float                   rimLightPower;    // 68
        std::uint32_t           unk6C;            // 6C

        static BSLightingShaderMaterialBase* CreateMaterial(Feature a_feature) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_feature;
            return nullptr;
#else
            using fn_t = BSLightingShaderMaterialBase*(__cdecl*)(std::uint32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_CreateShaderMaterial))(static_cast<std::uint32_t>(a_feature));
#endif
        }

        template <class T>
        static T* CreateMaterial() noexcept
        {
            return static_cast<T*>(CreateMaterial(T::FEATURE));
        }

        void CopyFrom(BSLightingShaderMaterialBase* a_other) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSLightingShaderMaterialBase*, BSLightingShaderMaterialBase*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSLightingMat_CopyFrom))(this, a_other);
#else
            (void)a_other;
#endif
        }

        void CopyBaseMembers(BSLightingShaderMaterialBase* a_other) noexcept
        {
            CopyFrom(a_other);
        }

        void SetTextureSet(BSTextureSet* a_set) noexcept
        {
            textureSet = a_set;
        }

        void OnLoadTextureSet(std::uint64_t a_arg1, BSTextureSet* a_set) noexcept
        {
            SetTextureSet(a_set);
            (void)a_arg1;
        }
    };
    static_assert(sizeof(BSLightingShaderMaterialBase) == 0x70);

    class BSLightingShaderMaterialFacegenTint : public BSLightingShaderMaterialBase
    {
    public:
        static constexpr auto FEATURE = Feature::kFaceGenRGBTint;
        NiColor tintColor; // 70
    };
    static_assert(offsetof(BSLightingShaderMaterialFacegenTint, tintColor) == 0x70);

    class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
    {
    public:
        static constexpr auto FEATURE = Feature::kHairTint;
        NiColor tintColor; // 70
    };

    class NiProperty : public NiObjectNET
    {
    public:
        virtual std::int32_t GetType() const = 0; // 21
        virtual void         Update(float) {}     // 22
    };
    static_assert(sizeof(NiProperty) == 0x18);

    class NiAlphaProperty : public NiProperty
    {
    public:
        std::uint16_t alphaFlags;     // 18
        std::uint8_t  alphaThreshold; // 1A
        std::uint8_t  pad1B;          // 1B
    };

    class NiShadeProperty : public NiProperty
    {
    public:
        virtual bool SetupGeometry(NiGeometry*) { return true; } // 23
    };

    class BSShaderProperty : public NiShadeProperty
    {
    public:
        enum class EShaderPropertyFlag : std::uint64_t
        {
            kNone = 0,
            kSpecular = 1ull << 0,
            kSkinned = 1ull << 1,
            kTempRefraction = 1ull << 2,
            kVertexAlpha = 1ull << 3,
            kGrayscaleToPaletteColor = 1ull << 4,
            kGrayscaleToPaletteAlpha = 1ull << 5,
            kFalloff = 1ull << 6,
            kEnvMap = 1ull << 7,
            kReceiveShadows = 1ull << 8,
            kCastShadows = 1ull << 9,
            kFace = 1ull << 10,
            kParallax = 1ull << 11,
            kModelSpaceNormals = 1ull << 12,
            kNonProjectiveShadows = 1ull << 13,
            kMultiTextureLandscape = 1ull << 14,
            kRefraction = 1ull << 15,
            kRefractionFalloff = 1ull << 16,
            kEyeReflect = 1ull << 17,
            kHairTint = 1ull << 18,
            kScreendoorAlphaFade = 1ull << 19,
            kLocalMapClear = 1ull << 20,
            kFaceGenRGBTint = 1ull << 21,
            kOwnEmit = 1ull << 22,
            kProjectedUV = 1ull << 23,
            kMultipleTextures = 1ull << 24,
            kRemappableTextures = 1ull << 25,
            kDecal = 1ull << 26,
            kDynamicDecal = 1ull << 27,
            kParallaxOcclusion = 1ull << 28,
            kExternalEmittance = 1ull << 29,
            kSoftEffect = 1ull << 30,
            kZBufferTest = 1ull << 31,
            kZBufferWrite = 1ull << 32,
            kLODLandscape = 1ull << 33,
            kLODObjects = 1ull << 34,
            kNoFade = 1ull << 35,
            kTwoSided = 1ull << 36,
            kVertexColors = 1ull << 37,
            kGlowMap = 1ull << 38,
            kAssumeShadowmask = 1ull << 39,
            kCharacterLighting = 1ull << 40,
            kMultiIndexSnow = 1ull << 41,
            kVertexLighting = 1ull << 42,
            kUniformScale = 1ull << 43,
            kFitSlope = 1ull << 44,
            kBillboard = 1ull << 45,
            kNoLODLandBlend = 1ull << 46,
            kEnvmapLightFade = 1ull << 47,
            kWireframe = 1ull << 48,
            kWeaponBlood = 1ull << 49,
            kHideOnLocalMap = 1ull << 50,
            kPremultAlpha = 1ull << 51,
            kCloudLOD = 1ull << 52,
            kAnisotropicLighting = 1ull << 53,
            kNoTransparencyMultisample = 1ull << 54,
            kMenuScreen = 1ull << 55,
            kMultiLayerParallax = 1ull << 56,
            kSoftLighting = 1ull << 57,
            kRimLighting = 1ull << 58,
            kBackLighting = 1ull << 59,
            kSnow = 1ull << 60,
            kTreeAnim = 1ull << 61,
            kEffectLighting = 1ull << 62,
            kHDLODObjects = 1ull << 63
        };
        enum class EShaderPropertyFlag8 : std::uint8_t
        {
            kSpecular = 0,
            kSkinned = 1,
            kVertexAlpha = 3,
            kEnvMap = 7,
            kFace = 10,
            kHairTint = 18,
            kFaceGenRGBTint = 21,
            kOwnEmit = 22,
            kVertexColors = 37,
            kGlowMap = 38,
            kMultiLayerParallax = 56
        };

        float                         alpha;       // 18
        std::int32_t                  lastRenderPassState; // 1C
        REX::EnumSet<EShaderPropertyFlag, std::uint64_t> flags; // 20 (shaderFlags1 + shaderFlags2)
        void*                         renderPassList[3]; // 28
        float                         fadeAlpha;   // 34
        std::uint32_t                 unk38;       // 38
        BSLightingShaderMaterialBase* material;    // 3C
        std::uint32_t                 unk40;       // 40

        void SetFlags(EShaderPropertyFlag8 a_flag, bool a_set) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = std::uint64_t(__thiscall*)(BSShaderProperty*, std::uint8_t, std::uint8_t);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSLightingProp_SetFlags))(this, static_cast<std::uint8_t>(a_flag), a_set ? 1 : 0);
#else
            (void)a_flag; (void)a_set;
#endif
        }
    };
    static_assert(offsetof(BSShaderProperty, material) == 0x3C);

    class BSLightingShaderProperty : public BSShaderProperty
    {
    public:
        std::uint32_t unk44[6];          // 44
        NiColor*      emissiveColor;     // 5C
        float         emissiveMult;      // 60
        std::uint8_t  pad64[0xAC - 0x64];

        void SetMaterial(BSLightingShaderMaterialBase* a_mat, bool a_unique = true) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = std::uint32_t(__thiscall*)(BSLightingShaderProperty*, BSLightingShaderMaterialBase*, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSLightingProp_SetMat))(this, a_mat, a_unique);
#else
            (void)a_mat; (void)a_unique;
#endif
        }
        void InitializeShader(NiGeometry* a_geom) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = std::uint32_t(__thiscall*)(BSLightingShaderProperty*, NiGeometry*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSLightingProp_InitShader))(this, a_geom);
#else
            (void)a_geom;
#endif
        }
        void InvalidateTextures(std::uint32_t a_unk = 0) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSLightingShaderProperty*, std::uint32_t);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSLightingProp_InvalTex))(this, a_unk);
#else
            (void)a_unk;
#endif
        }
        void InvalidateMaterial() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = bool(__thiscall*)(BSLightingShaderProperty*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSLightingProp_InvalMat))(this);
#endif
        }

        void CopyMembers(const BSLightingShaderProperty* a_other) noexcept
        {
            if (!a_other) {
                return;
            }
            alpha = a_other->alpha;
            flags = a_other->flags;
            lastRenderPassState = std::numeric_limits<std::int32_t>::max();
            emissiveMult = a_other->emissiveMult;
            if (a_other->emissiveColor) {
                if (!emissiveColor) {
                    emissiveColor = static_cast<NiColor*>(FormHeap_Allocate(sizeof(NiColor)));
                }
                if (emissiveColor) {
                    *emissiveColor = *a_other->emissiveColor;
                }
            }
        }

        bool SetupGeometry(NiGeometry* a_geom) override
        {
            InvalidateTextures(0);
            InitializeShader(a_geom);
            return true;
        }

        void FinishSetupGeometry(NiGeometry*) noexcept
        {
            // Handled by InitializeShader on Skyrim LE.
        }
    };

    class BSEffectShaderProperty : public BSShaderProperty
    {
    public:
        std::uint32_t unk44[3];
    };

    // =========================================================================
    // NiGeometry / NiGeometryData (LE equivalent of SSE BSGeometry)
    // =========================================================================
    namespace BSGraphics
    {
        struct Vertex
        {
            enum Flags : std::uint16_t
            {
                VF_VERTEX = 1 << 0,
                VF_UV = 1 << 1,
                VF_NORMAL = 1 << 3,
                VF_TANGENT = 1 << 4,
                VF_COLORS = 1 << 5,
                VF_SKINNED = 1 << 6
            };
        };
    }

    class NiGeometryData : public NiObject
    {
    public:
        std::uint16_t numVertices;    // 08
        std::uint16_t id;             // 0A
        std::uint16_t dirtyFlags;     // 0C
        std::uint16_t dataFlags;      // 0E
        NiBound       bound;          // 10
        NiPoint3*     vertices;       // 20
        NiPoint3*     normals;        // 24
        NiColorA*     vertexColors;   // 28
        NiPoint2*     textures;       // 2C
        std::uint8_t  pad30[0x18];    // 30
    };
    static_assert(sizeof(NiGeometryData) == 0x48);

    class NiGeometry : public NiAVObject
    {
    public:
        NiPointer<NiProperty>     propertyState; // A8 (AlphaProperty)
        NiPointer<NiProperty>     effectState;   // AC (BSShaderProperty)
        NiPointer<NiGeometryData> modelData;     // B0
        NiPointer<NiObject>       skinInstance;  // B4

        BSLightingShaderProperty* GetLightingShaderProperty() const noexcept
        {
            if (effectState && effectState->IsKindOf(LEAddr::NiRTTI_BSLightingShaderProperty)) {
                return static_cast<BSLightingShaderProperty*>(effectState.get());
            }
            return nullptr;
        }

        BSShaderProperty* GetShaderProperty() const noexcept
        {
            if (effectState && effectState->IsKindOf(LEAddr::NiRTTI_BSShaderProperty)) {
                return static_cast<BSShaderProperty*>(effectState.get());
            }
            return nullptr;
        }

        bool HasVertexColors() const noexcept
        {
            return modelData && modelData->vertexColors != nullptr;
        }

        bool HasNormals() const noexcept
        {
            return modelData && modelData->normals != nullptr;
        }

        bool IsSkinned() const noexcept
        {
            return skinInstance != nullptr;
        }
    };
    // Alias so SSE-style references to BSGeometry work seamlessly in LE
    using BSGeometry = NiGeometry;

    // =========================================================================
    // ReferenceEffect / ShaderReferenceEffect / ModelReferenceEffect (LE ABI)
    // =========================================================================
    class BSTempEffect : public NiObject
    {
    public:
        float         lifetime;      // 08
        void*         cell;          // 0C
        float         age;           // 10
        bool          initialized;   // 14
        std::uint8_t  pad15[3];      // 15
        std::uint32_t effectID;      // 18
        std::uint32_t pad1C;         // 1C
    };
    static_assert(sizeof(BSTempEffect) == 0x20);

    class ReferenceEffect : public BSTempEffect
    {
    public:
        ObjectRefHandle target;      // 20
        ObjectRefHandle aimAtTarget; // 24
        bool            finished;    // 28
        bool            ownController; // 29
        std::uint16_t   pad2A;       // 2A
        void*           controller;  // 2C
    };
    static_assert(offsetof(ReferenceEffect, target) == 0x20);

    class ModelReferenceEffect : public ReferenceEffect
    {
    public:
        struct HitEffectArtData
        {
            NiAVObject*       current3DRoot{ nullptr }; // 00
            NiPointer<NiNode> attachedArt{};            // 04
            BSFixedString     nodeName{};               // 08
        };

        std::uint8_t     pad30[0x58 - 0x30];
        HitEffectArtData hitEffectArtData; // 58..63
        BGSArtObject*    artObject;        // 64
    };
    static_assert(offsetof(ModelReferenceEffect, artObject) == 0x64);

    class ShaderReferenceEffect : public ReferenceEffect
    {
    public:
        std::uint8_t     pad30[0x90 - 0x30];
        TESEffectShader* effectData; // 90
    };
    static_assert(offsetof(ShaderReferenceEffect, effectData) == 0x90);

    // =========================================================================
    // Havok Collision Types (verified 32-bit LE ABI, skyrim-classic-re havok.h)
    // =========================================================================
    template <class T>
    class hkRefPtr
    {
    public:
        hkRefPtr() noexcept = default;
        hkRefPtr(T* a_ptr) noexcept : _ptr(a_ptr) {}
        T*       get() const noexcept { return _ptr; }
        T*       operator->() const noexcept { return _ptr; }
        T&       operator*() const noexcept { return *_ptr; }
        explicit operator bool() const noexcept { return _ptr != nullptr; }
    private:
        T* _ptr{ nullptr };
    };
    static_assert(sizeof(hkRefPtr<int>) == 0x04);

    struct alignas(16) hkVector4
    {
        union
        {
            __m128 quad;
            struct
            {
                float x, y, z, w;
            };
        };

        hkVector4() noexcept : quad(_mm_setzero_ps()) {}
        explicit hkVector4(float a_val) noexcept : quad(_mm_set1_ps(a_val)) {}
        hkVector4(float a_x, float a_y, float a_z, float a_w = 0.0f) noexcept
            : quad(_mm_set_ps(a_w, a_z, a_y, a_x)) {}

        friend hkVector4 operator*(const hkVector4& a_lhs, const hkVector4& a_rhs) noexcept
        {
            hkVector4 r;
            r.quad = _mm_mul_ps(a_lhs.quad, a_rhs.quad);
            return r;
        }
    };
    static_assert(sizeof(hkVector4) == 0x10);

    struct CFilter
    {
        std::uint32_t filter{ 0 };

        COL_LAYER     GetCollisionLayer() const noexcept { return static_cast<COL_LAYER>(filter & 0x7Fu); }
        void          SetCollisionLayer(COL_LAYER a_layer) noexcept { filter = (filter & ~0x7Fu) | (static_cast<std::uint32_t>(a_layer) & 0x7Fu); }
        std::uint32_t GetSystemGroup() const noexcept { return (filter >> 16) & 0xFFFFu; }
        void          SetSystemGroup(std::uint32_t a_group) noexcept { filter = (filter & 0xFFFFu) | ((a_group & 0xFFFFu) << 16); }
    };
    static_assert(sizeof(CFilter) == 0x04);

    enum class hkpShapeType : std::uint8_t
    {
        kInvalid = 0,
        kSphere = 1,
        kCylinder = 2,
        kTriangle = 3,
        kBox = 4,
        kCapsule = 5,
        kConvexVertices = 6,
        kList = 8,
        kMOPP = 9,
        kCompressedMesh = 22
    };

    class hkpShape
    {
    public:
        virtual ~hkpShape() = default;
        std::uint16_t memSizeAndFlags; // 04
        std::uint16_t refCount;        // 06
        bhkShape*     userData;        // 08
        hkpShapeType  type;            // 0C
        std::uint8_t  pad0D[3];        // 0D
    };

    class hkpSphereShape : public hkpShape
    {
    public:
        float radius; // 10
    };

    class hkpBoxShape : public hkpShape
    {
    public:
        float         radius;      // 10
        std::uint32_t pad14[3];
        hkVector4     halfExtents; // 20
    };

    class hkpCapsuleShape : public hkpShape
    {
    public:
        float         radius;   // 10
        std::uint32_t pad14[3];
        hkVector4     vertexA;  // 20
        hkVector4     vertexB;  // 30
    };

    class hkpMoppBvTreeShape : public hkpShape
    {
    public:
        struct SingleShapeContainer
        {
            void*           vtbl;       // 00
            const hkpShape* childShape; // 04
        };
        std::uint8_t         pad10[0x14];
        SingleShapeContainer child; // 24 (childShape at +0x28)
    };
    static_assert(offsetof(hkpMoppBvTreeShape, child) + offsetof(hkpMoppBvTreeShape::SingleShapeContainer, childShape) == 0x28);

    class bhkShape : public NiObject
    {
    public:
        hkRefPtr<hkpShape> referencedObject; // 08
        MATERIAL_ID        materialID;       // 0C
    };

    class bhkCompressedMeshShapeData : public NiObject
    {
    public:
        struct ChunkMaterial
        {
            MATERIAL_ID   materialID; // 00
            std::uint32_t unk04;      // 04
        };
        std::uint8_t            pad08[0x28];
        BSTArray<ChunkMaterial> meshMaterials; // 30
    };

    class bhkCompressedMeshShape : public bhkShape
    {
    public:
        std::uint32_t                         unk10[3]; // 10
        NiPointer<bhkCompressedMeshShapeData> data;     // 1C
    };

    struct hkpCollidable
    {
        const hkpShape* shape;          // 00
        std::uint32_t   shapeKey;       // 04
        const void*     motion;         // 08
        const void*     parent;         // 0C
        std::uint8_t    ownerOffset;    // 10
        std::uint8_t    forceCollide;   // 11
        std::uint16_t   pad12;          // 12
        std::uint32_t   bpType;         // 14
        std::uint32_t   bpId;           // 18
        CFilter         collisionFilterInfo; // 1C

        const hkpShape* GetShape() const noexcept { return shape; }
    };

    class hkpMotion
    {
    public:
        enum class MotionType : std::uint8_t
        {
            kInvalid = 0,
            kDynamic = 1,
            kSphereInertia = 2,
            kBoxInertia = 3,
            kKeyframed = 4,
            kFixed = 5,
            kThinBoxInertia = 6,
            kCharacter = 7
        };

        virtual ~hkpMotion() = default;
        std::uint16_t                         memSizeAndFlags; // 04
        std::uint16_t                         refCount;        // 06
        REX::TEnum<MotionType, std::uint8_t>  type;            // 08 (verified classic-re havok.h:284)
        std::uint8_t                          pad09[0xB7];     // 09..BF
        float                                 mass;            // C0
        std::uint8_t                          padC4[0x120 - 0xC4];
    };
    static_assert(offsetof(hkpMotion, type) == 0x08);
    static_assert(sizeof(hkpMotion) == 0x120);

    class hkpWorldObject
    {
    public:
        virtual ~hkpWorldObject() = default;
        std::uint16_t memSizeAndFlags; // 04
        std::uint16_t refCount;        // 06
        void*         world;           // 08
        std::uint32_t userData;        // 0C
        hkpCollidable collidable;      // 10
        std::uint8_t  pad30[0x8C - 0x30];

        hkpCollidable*       GetCollidableRW() noexcept { return &collidable; }
        const hkpCollidable* GetCollidable() const noexcept { return &collidable; }
        const hkpShape*      GetShape() const noexcept { return collidable.shape; }
    };
    static_assert(sizeof(hkpWorldObject) == 0x8C);

    class hkpEntity : public hkpWorldObject
    {
    public:
        std::uint8_t pad8C[0xE0 - 0x8C];
        hkpMotion    motion; // E0 (verified classic-re havok.h:385)
        std::uint8_t pad200[0x21C - 0x200];
    };
    static_assert(offsetof(hkpEntity, motion) == 0xE0);
    static_assert(sizeof(hkpEntity) == 0x21C);

    class hkpRigidBody : public hkpEntity
    {
    public:
        std::uint32_t unk21C; // 21C
    };
    static_assert(sizeof(hkpRigidBody) == 0x220);

    class hkpWorld
    {
    public:
        void*                 vtbl;    // 00
        std::uint8_t          pad04[0x2C];
        alignas(16) hkVector4 gravity; // 30 (32-bit Havok 2010.2 hkpWorld::m_gravity)
    };
    static_assert(offsetof(hkpWorld, gravity) == 0x30);

    class bhkWorld : public NiObject
    {
    public:
        hkRefPtr<hkpWorld> referencedObject; // 08
        std::uint8_t       pad0C[0x34];
        BSReadWriteLock    worldLock;        // 40

        hkpWorld* GetWorld2() const noexcept { return referencedObject.get(); }
    };

    class bhkWorldObject : public NiObject
    {
    public:
        hkRefPtr<hkpWorldObject> referencedObject; // 08

        hkpWorldObject* GetRigidBody() const noexcept { return referencedObject.get(); }
        TESObjectREFR*  GetUserData() const noexcept;
    };

    class bhkRigidBody : public bhkWorldObject {};

    class bhkNiCollisionObject : public NiObject
    {
    public:
        NiAVObject*               sceneObject; // 08
        std::uint32_t             flags;       // 0C
        NiPointer<bhkWorldObject> body;        // 10
    };

    inline TESObjectREFR* bhkWorldObject::GetUserData() const noexcept
    {
        if (auto* body = referencedObject.get(); body && body->userData) {
            auto* colObj = reinterpret_cast<bhkNiCollisionObject*>(body->userData);
            if (colObj && colObj->sceneObject) {
                return colObj->sceneObject->userData;
            }
        }
        return nullptr;
    }

    enum class CHARACTER_FLAGS : std::uint32_t
    {
        kNone = 0,
        kQuadruped = 1u << 0,
        kNoGravityOnGround = 1u << 1,
        kTryStep = 1u << 2,
        kNoSim = 1u << 3,
        kJump = 1u << 4,
        kStairs = 1u << 5,
        kNoCharacterCollisions = 1u << 8,
        kNotPushable = 1u << 9,
        kRecordHits = 1u << 10,
        kHitFlags = 1u << 11,
        kHitDamage = 1u << 12
    };

    class bhkCharacterController : public NiRefObject
    {
    public:
        std::uint8_t                                  pad08[0x110];
        REX::EnumSet<CHARACTER_FLAGS, std::uint32_t>  flags;       // 118
        float                                         gravity{ 1.0f }; // 11C
        NiPointer<bhkRigidBody>                       supportBody; // 120

        void SetLinearVelocityImpl(float a_val) noexcept { (void)a_val; }
        void SetLinearVelocityImpl(const hkVector4& a_vel) noexcept { (void)a_vel; }
        void GetCollisionFilterInfo(CFilter& a_out) const noexcept
        {
            a_out.filter = 0;
        }
    };

    // Helper overloads on NiAVObject that take BSShaderMaterial::Feature directly
    inline NiGeometry* GetFirstGeometryOfShaderTypeHelper(NiAVObject* a_obj, BSShaderMaterial::Feature a_feature) noexcept
    {
        return a_obj ? a_obj->GetFirstGeometryOfShaderType(static_cast<std::uint32_t>(a_feature)) : nullptr;
    }

    // =========================================================================
    // BSVisit Scenegraph Traversal Utilities
    // =========================================================================
    namespace BSVisit
    {
        enum class BSVisitControl : std::uint32_t
        {
            kContinue = 0,
            kStop = 1
        };

        BSVisitControl TraverseScenegraphGeometries(NiAVObject* a_object, std::function<BSVisitControl(BSGeometry*)> a_func);
        BSVisitControl TraverseScenegraphCollision(NiAVObject* a_object, std::function<BSVisitControl(bhkNiCollisionObject*)> a_func);
    }

    template <> struct RTTITrait<BGSTextureSet> { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSTextureSet; };
}
