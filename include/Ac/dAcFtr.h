#pragma once

#include "decomp.h"
#include "Bank/dBankTableBase.h"
#include "Bs/dBsFtrMgr.h"
#include "Bs/dBsStrcMgr.h"
#include "Other/dDemoActor.h"
#include "Other/dObjTalkRecept.h"
#include "Utl/dUtlBase.h"
#include "bgcheck/dMoveBg.h"
#include "ftr/dRemakeTexLoader.h"
#include "ftr/dResLoader.h"
#include "g3d/dMaterialAnim.h"
#include "g3d/dMorphSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "g3d/dVisibilityAnim.h"
#include "math/dAngle16.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "Sv/dSvFgName.h"
#include "item/item_Api.h"

class AudioObjFurnitureBase;
namespace graphic {
struct Shadow;
} // namespace graphic
namespace item {
struct ParamItemEntry;
} // namespace item
namespace nw {
namespace gfx {
namespace res {
struct ResMaterialData;
struct ResModelData;
} // namespace res
} // namespace gfx
namespace os {
class IAllocator;
} // namespace os
} // namespace nw
namespace ssys {
namespace ma {
class HeapAllocator;
} // namespace ma
} // namespace ssys
namespace sead {
class Heap;
} // namespace sead

// The furniture actor (class name after the RTTI; the base of all AcFtr* classes, created by BsFtrMgr::CreateFtrActor
// from a CreateFtrArg; the other names are ours). It takes the units of its shape on the field (layer 0 the floor,
// layer 1 the top of other furniture), has a model with up to three animations, a box of the background (MoveBg), a
// talk (ObjTalkRecept), a blob shadow, a sound object, up to four items on top of it (Slots), a light that can be
// switched on and off (m_IsOn), and states for appearing, turning, pushing, pulling and disappearing.
// RTTI 5AcFtr @ 0x008CD264
// vtable 0x008F85B0 (vptr 0x008F85B8), offset_to_top 0, 67 entries
// vtable 0x008F86C4 (vptr 0x008F86CC), offset_to_top -104, 4 entries
// vtable 0x008F86DC (vptr 0x008F86E4), offset_to_top -176, 72 entries
// vtable 0x008F8804 (vptr 0x008F880C), offset_to_top -300, 14 entries
// a furniture actor appears (src/Ac/dAcFtr.cpp)
extern bool g_IsFtrAppearing;

class AcFtr : public ::UtlBase<DemoActor>, public ::bgcheck::MoveBg, public ::ObjTalkRecept
{
public:
    // the kind of the furniture actor (ParamItemEntry::ftr; the class that BsFtrMgr::CreateFtrActor creates for it, from
    // the table 0x00A194E4 of the static initializer 0x007A0594)
    enum FtrKind : u8
    {
        FTR_KIND_DEFAULT = 0,          // AcFtr
        FTR_KIND_LOOP_1 = 1,           // AcFtrLoop
        FTR_KIND_LOOP_2 = 2,           // AcFtrLoop
        FTR_KIND_TRIGGER_3 = 3,        // AcFtrTrigger
        FTR_KIND_TRIGGER_4 = 4,        // AcFtrTrigger
        FTR_KIND_LOOP_TRIGGER = 5,     // AcFtrLoopTrigger
        FTR_KIND_SWITCH = 6,           // AcFtrSwitch
        FTR_KIND_SWITCH_2 = 7,         // AcFtrSwitch2
        FTR_KIND_FLIP = 8,             // AcFtrFlip
        FTR_KIND_2_WAY = 9,            // AcFtr2Way
        FTR_KIND_FLIP_SWITCH = 10,     // AcFtrFlipSwitch
        FTR_KIND_CHAIR_11 = 11,        // AcFtrChair
        FTR_KIND_CHAIR_12 = 12,        // AcFtrChair
        FTR_KIND_CHAIR_13 = 13,        // AcFtrChair
        FTR_KIND_CHAIR_14 = 14,        // AcFtrChair
        FTR_KIND_CHAIR_15 = 15,        // AcFtrChair
        FTR_KIND_CHAIR_16 = 16,        // AcFtrChair
        FTR_KIND_CHAIR_17 = 17,        // AcFtrChair
        FTR_KIND_CHAIR_18 = 18,        // AcFtrChair
        FTR_KIND_CHAIR_19 = 19,        // AcFtrChair
        FTR_KIND_CHAIR_20 = 20,        // AcFtrChair
        FTR_KIND_CHAIR_21 = 21,        // AcFtrChair
        FTR_KIND_CHAIR_22 = 22,        // AcFtrChair
        FTR_KIND_CHEST_23 = 23,        // AcFtrChest
        FTR_KIND_CHEST_24 = 24,        // AcFtrChest
        FTR_KIND_CHEST_25 = 25,        // AcFtrChest
        FTR_KIND_CHEST_26 = 26,        // AcFtrChest
        FTR_KIND_CHEST_27 = 27,        // AcFtrChest
        FTR_KIND_HANIWA = 28,          // AcFtrHaniwa (gyroids)
        FTR_KIND_ONLY_CATALOG = 29,    // AcFtrOnlyCatalog
        FTR_KIND_CLOTH = 30,           // AcFtrCloth
        FTR_KIND_STAND = 31,           // AcFtrStand
        FTR_KIND_UMBRELLA = 32,        // AcFtrUmbrella
        FTR_KIND_MY_DESIGN_OBJECT = 33, // AcFtrMyDesignObject
        FTR_KIND_MANNEQUIN = 34,       // AcFtrMannequin
        FTR_KIND_BED_35 = 35,          // AcFtrBed
        FTR_KIND_BED_36 = 36,          // AcFtrBed
        FTR_KIND_AUDIO_37 = 37,        // AcFtrAudio
        FTR_KIND_AUDIO_38 = 38,        // AcFtrAudio
        FTR_KIND_AUDIO_39 = 39,        // AcFtrAudio
        FTR_KIND_AUDIO_40 = 40,        // AcFtrAudio
        FTR_KIND_TV = 41,              // AcFtrTV
        FTR_KIND_TV_FLIP = 42,         // AcFtrTVFlip
        FTR_KIND_PUSHCART_43 = 43,     // AcFtrPushcart
        FTR_KIND_PUSHCART_44 = 44,     // AcFtrPushcart
        FTR_KIND_INSTRUMENT = 45,      // AcFtrInstrument
        FTR_KIND_COMPASS = 46,         // AcFtrCompass
        FTR_KIND_PIG_BANK = 47,        // AcFtrPigBank
        FTR_KIND_METRONOME = 48,       // AcFtrMetronome
        FTR_KIND_TELEPHONE_49 = 49,    // AcFtrTelephone
        FTR_KIND_CHIRP = 50,           // AcFtrChirp
        FTR_KIND_KILLER = 51,          // AcFtrKiller
        FTR_KIND_LOOP_52 = 52,         // AcFtrLoop
        FTR_KIND_BARLEY = 53,          // AcFtrBarley
        FTR_KIND_TELEPHONE_54 = 54,    // AcFtrTelephone
        FTR_KIND_ROLLER = 55,          // AcFtrRoller
        FTR_KIND_ATM = 56,             // AcFtrATM
        FTR_KIND_CLOCK_57 = 57,        // AcFtrClock
        FTR_KIND_CLOCK_58 = 58,        // AcFtrClock
        FTR_KIND_CLOCK_59 = 59,        // AcFtrClock
        FTR_KIND_CLOCK_DIGITAL = 60,   // AcFtrClockDigital
        FTR_KIND_FIRE_WATER_61 = 61,   // AcFtrFireWater
        FTR_KIND_FIRE_WATER_62 = 62,   // AcFtrFireWater
        FTR_KIND_MONITOR = 63,         // AcFtrMonitor
        FTR_KIND_REMAKE_ORGEL = 64,    // AcFtrRemakeOrgel
        FTR_KIND_THEREMIN = 65,        // AcFtrTheremin
        FTR_KIND_BROMIDE_66 = 66,      // AcFtrBromide
        FTR_KIND_BROMIDE_67 = 67,      // AcFtrBromide
        FTR_KIND_BROMIDE_68 = 68,      // AcFtrBromide
        FTR_KIND_BROMIDE_69 = 69,      // AcFtrBromide
        FTR_KIND_BROMIDE_70 = 70,      // AcFtrBromide
        FTR_KIND_BROMIDE_71 = 71,      // AcFtrBromide
        FTR_KIND_BROMIDE_72 = 72,      // AcFtrBromide
        FTR_KIND_BROMIDE_73 = 73,      // AcFtrBromide
        FTR_KIND_MUSIC_JACKET = 74,    // AcFtrMusicJacket
        FTR_KIND_TRASH_BOX_75 = 75,    // AcFtrTrashBox
        FTR_KIND_TRASH_BOX_76 = 76,    // AcFtrTrashBox
        FTR_KIND_HOUSE_PARTS = 77,     // AcFtrHouseParts
        FTR_KIND_LOOP_78 = 78,         // AcFtrLoop
        FTR_KIND_MINI_GAME_3DS = 79,   // AcFtrMiniGame3DS
        FTR_KIND_MINI_GAME_WII_U = 80, // AcFtrMiniGameWiiU
        FTR_KIND_YUTARO_LAMP = 81,     // AcFtrYutaroLamp
        FTR_KIND_TROPHY = 82,          // AcFtrTrophy
        FTR_KIND_MANUAL_BOOK = 83,     // AcFtrManualBook
        FTR_KIND_GOSSIP_STONE = 84,    // AcFtrGossipStone
        FTR_KIND_TRIGGER_85 = 85,      // AcFtrTrigger
        FTR_KIND_NUM = 86,
    };

    // the shape of the furniture in units (ParamItemEntry::shape & 15; 5 and more count as SHAPE_1X1)
    enum Shape : u8
    {
        SHAPE_1X1 = 0,
        SHAPE_2X1 = 1, // two units side by side
        SHAPE_2X2 = 2,
        SHAPE_3X2 = 3, // three units wide, two deep
        SHAPE_3X3 = 4,
        SHAPE_NUM = 5,
    };

    // the layer of the room the furniture stands on (GetLayer; the layer of Field::GetFg; names are ours)
    enum Layer : u8
    {
        LAYER_FLOOR = 0,
        LAYER_ON_FTR = 1, // on top of another furniture (m_ParentLink)
    };

    // m_State (the begin functions s_StateFuncs and the update functions s_UpdateFuncs)
    enum State : u8
    {
        STATE_APPEAR = 0,     // the item is thrown and the furniture grows with a bounce
        STATE_APPEARED = 1,   // until the sound of the appearance ends
        STATE_IDLE = 2,
        STATE_ROTATE = 3,
        STATE_PUSH = 4,
        STATE_PULL = 5,
        STATE_SOLD = 6,       // shrinks with a puff and stops the actor
        STATE_STOP = 7,       // the actor stops
        STATE_VANISH = 8,     // shrinks with a puff, then STATE_VANISHED
        STATE_VANISHED = 9,
        STATE_UNKNOWN_10 = 10,
        STATE_TALK = 11,      // the talk of the model house starts
        STATE_TALK_END = 12,  // until the talk ends
        STATE_NUM = 13,
    };

    // m_Flags
    enum Flag : u16
    {
        FLAG_INITIALIZED = 1 << 0,     // EndInitialize ran
        FLAG_UNKNOWN_1 = 1 << 1,       // set by EndInitialize (not on display) and after the bounce
        FLAG_VISIBLE_2 = 1 << 2,       // (with FLAG_VISIBLE_3) the model is drawn
        FLAG_VISIBLE_3 = 1 << 3,       // (with FLAG_VISIBLE_2) the model and the shadow are drawn
        FLAG_SHADOW = 1 << 4,          // it has a blob shadow
        FLAG_REDD_SIGN = 1 << 5,       // the sold-out sign of Redd's art (meaning of the setter unknown)
        FLAG_NOTIFIED = 1 << 6,        // OnNotify
        FLAG_DUST = 1 << 7,            // the dust of the appearance has started
        FLAG_PUFF = 1 << 8,            // the puff of the disappearance has started
        FLAG_LIGHT = 1 << 9,           // the light has been set up
        FLAG_UNKNOWN_10 = 1 << 10,     // set by StartInitialize
        FLAG_SOLD_AFTER_TALK = 1 << 11, // after the talk it disappears (STATE_SOLD) instead of STATE_IDLE
        FLAG_UNKNOWN_12 = 1 << 12,     // set by StartInitialize (the pushes are aligned to the player)
        FLAG_NO_UNITS = 1 << 13,       // it takes no units of the field
        FLAG_SHADOW_DIRTY = 1 << 14,   // the shadow is set again (cleared by Calc)
        FLAG_FAST_ROTATE = 1 << 15,    // the turn is fast and silent (StartRotate)
    };

    // m_HeightMode (the height of the model in GetMatrix)
    enum HeightMode : u8
    {
        HEIGHT_MODE_NONE = 0,
        HEIGHT_MODE_ON_FTR = 1, // on other furniture (the height from ModuleFtr; not for wall items)
        HEIGHT_MODE_UNKNOWN_2 = 2, // (ftr::SetFtrMusicState sets the music state of the others at once)
        HEIGHT_MODE_FIXED = 4,  // m_Height
    };

    // the light of the item (bits 4-5 of the byte 0x1B of the ParamItemEntry; GetLightKind)
    enum LightKind : u8
    {
        LIGHT_KIND_NONE = 0,
        LIGHT_KIND_UNKNOWN_1 = 1,
        LIGHT_KIND_UNKNOWN_2 = 2,
        LIGHT_KIND_UNKNOWN_3 = 3,
    };

    // the shadow shape of the item (bits 2-3 of the byte 0x1B of the ParamItemEntry)
    enum ShadowShape : u8
    {
        SHADOW_SHAPE_NONE = 0,
        SHADOW_SHAPE_UNKNOWN_1 = 1, // SHADOW_KIND_UNKNOWN_0
        SHADOW_SHAPE_UNKNOWN_2 = 2, // SHADOW_KIND_UNKNOWN_1
        SHADOW_SHAPE_SMALL = 3,     // SHADOW_KIND_UNKNOWN_0 at 0.6 of the size
    };

    // the kind of the blob shadow (GetShadowKind, the kind of SetShadow)
    enum ShadowKind : u8
    {
        SHADOW_KIND_UNKNOWN_0 = 0,
        SHADOW_KIND_UNKNOWN_1 = 1,
        SHADOW_KIND_NONE = 27, // no blob shadow
    };

    // the type of the furniture of an item (Func7493C4, GetFtrType; only the values this file uses)
    enum FtrType : u8
    {
        FTR_TYPE_UNKNOWN_1 = 1, // CanCarry
        FTR_TYPE_UNKNOWN_4 = 4, // a wall item 80 above the floor (GetDrawMatrix)
        FTR_TYPE_UNKNOWN_5 = 5, // a wall item 48 above the floor (GetDrawMatrix)
    };

    // the mode of GetWorldPosition (for wall items)
    enum WorldPositionMode : u8
    {
        WORLD_POSITION_MODE_DRAW = 0,       // the position of the draw matrix
        WORLD_POSITION_MODE_MATRIX = 1,     // the position of m_Mtx
        WORLD_POSITION_MODE_WALL_FRONT = 2, // the point in front of the wall item
    };

    // the units of a shape on the field (0xD8)
    struct FtrUnitList
    {
        struct Unit
        {
            s32 x; // 0x0
            s32 z; // 0x4
        };

        static const u32 UNIT_NUM = 9;
        static const u32 EXTRA_UNIT_NUM = 2;

        DECOMP_NOINLINE FtrUnitList(); // 0x005762BC

        // (an inline copy)
        DECOMP_NOINLINE Unit* GetUnit(u32 index); // 0x00752880

        void Add(s32 x, s32 z)
        {
            if (num < UNIT_NUM) {
                units[num].x = x;
                units[num].z = z;
                num++;
            }
        }
        void AddExtra(s32 x, s32 z)
        {
            if (extraNum < EXTRA_UNIT_NUM) {
                extraUnits[extraNum].x = x;
                extraUnits[extraNum].z = z;
                extraNum++;
            }
        }

        u32 num;                                // 0x00
        nn::math::VEC3 center;                  // 0x04 the world position of the first unit
        u32 extraNum;                           // 0x10
        Unit units[UNIT_NUM];                   // 0x14
        Unit extraUnits[EXTRA_UNIT_NUM];        // 0x5C the units next to SHAPE_3X2 while it is turned
        nn::math::VEC3 positions[UNIT_NUM];     // 0x6C
    };

    // the items on top of the furniture (four places)
    struct Slot
    {
        Slot(); // 0x00575F70
        ~Slot(); // 0x00575FB4

        SvFgName item;            // 0x00
        nn::math::VEC3 position;  // 0x04 in the space of the furniture
        u8 index;                 // 0x10
        s16 objectIndex;          // 0x12 the field object of the item (-1: none)
    };
    struct Slots
    {
        static const u32 SLOT_NUM = 4;

        // the items on the units of the furniture are taken (false: no place left)
        DECOMP_NOINLINE bool Setup(AcFtr* ftr); // 0x00577790
        // the items go back to the field at their new places
        DECOMP_NOINLINE void Release(AcFtr* ftr); // 0x00577A40
        void Draw(AcFtr* ftr, bool isVisible); // 0x00577BC4

        void Clear()
        {
            for (u32 i = 0; i < SLOT_NUM; i++) {
                Slot& slot = m_Items[i & 3];
                slot.item = SvFgName::s_Empty;
                slot.position.x = 0.0f;
                slot.position.y = 0.0f;
                slot.position.z = 0.0f;
                slot.index = 0;
                slot.objectIndex = -1;
            }
            m_IsSetup = false;
        }

        Slot m_Items[SLOT_NUM]; // 0x00
        bool m_IsSetup;         // 0x50
    };

    // the day and night of a material (its constant color 3)
    struct MaterialDayNight
    {
        MaterialDayNight(); // 0x005760A0
        bool Setup(const nw::gfx::res::ResModelData* model, const char* name, bool isNight); // 0x00575FB8

        void Update();

        StrcDayNight m_DayNight;                       // 0x00
        nw::gfx::res::ResMaterialData* m_pMaterial;    // 0x1C
    };
    // the day and night of the materials "mn_m", "wa_m", "wb_m", "fr_m" and "tv_m" (AcFtrAudio)
    struct MaterialDayNightList
    {
        static const u32 ITEM_NUM = 5;

        bool Set(bool isNight, bool fade, bool flag); // 0x0057662C
        bool Setup(const nw::gfx::res::ResModelData* model, bool isNight); // 0x00576688
        void Update(); // 0x005767B4
        // the value of the first material (1: none; an inline copy)
        DECOMP_NOINLINE f32 GetValue(); // 0x007528C0

        MaterialDayNight m_Items[ITEM_NUM]; // 0x00
        s8 m_Num;                           // 0xA0 (0 / 1: any)
    };

    // a countdown (AcFtrAudio)
    struct Timer
    {
        bool Tick(); // 0x00576284
        void Set(u32 count); // 0x005762A0
        void Clear(); // 0x005762AC

        u32 m_Max;   // 0x0
        u32 m_Count; // 0x4
    };

    // the furniture below that this one sits on (layer 1)
    struct ParentLink
    {
        s16 index;             // 0x0 the index of the parent (-1: none)
        s16 angle;             // 0x2 the turn against the parent
        nn::math::VEC3 offset; // 0x4 in the space of the parent
    };
    // the furniture on top of this one
    struct Children
    {
        static const u32 CHILD_NUM = 4;

        s32 indices[CHILD_NUM]; // 0x00 (-1: free)
        u32 num;                // 0x10
    };

    // (0x10; used by the derived classes)
    struct Unknown804
    {
        DECOMP_NOINLINE Unknown804(); // 0x005720C4

        nn::math::VEC3 position; // 0x0
        u8 unknownC;             // 0xC
        s16 unknownE;            // 0xE
    };

    // s_PlaceTypeInfos: the first state of a place type and whether the model is visible from the start
    struct PlaceTypeInfo
    {
        u8 state;   // 0x0 State
        bool flag;  // 0x1 FLAG_VISIBLE_2 | FLAG_VISIBLE_3
    };

    typedef bool (AcFtr::*BeginFunc)();
    typedef void (AcFtr::*UpdateFunc)();

    AcFtr(); // 0x00577F14
    virtual ~AcFtr(); // 0x005781E4 slot 0x00
    // 0x005781A4 (deleting dtor)
    // 0x00772E64 (thunk 104)
    // 0x00772E24 (deleting thunk 104)
    // 0x007755A4 (thunk 176)
    // 0x00775564 (deleting thunk 176)
    // 0x00776418 (thunk 300)
    // 0x007763D8 (deleting thunk 300)
    bool CanCalc() const override; // 0x0056F15C slot 0x20
    oml::framework::Result Calc() override; // 0x00576834 slot 0x24
    oml::framework::Result Draw() override; // 0x005760B4 slot 0x30
    void OnNotify(); // 0x0056FC8C slot 0x38
    u32 GetTypeMask() override; // 0x00751DF4 slot 0x3C (name is ours)
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x00577D9C slot 0x50
    // the talk position
    const nn::math::VEC3_* vf_0x58() override; // 0x0075198C slot 0x58
    bool StartInitialize() override; // 0x0056F4EC slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x0056F1AC slot 0x7C
    bool EndInitialize() override; // 0x0056ED34 slot 0x80
    bool StartFinalize() override; // 0x005719F8 slot 0x84
    oml::framework::Result UpdateFinalize() override; // 0x00571984 slot 0x88
    bool EndFinalize() override; // 0x00570B10 slot 0x8C
    // the furniture is in STATE_IDLE (BsFtrMgr: only then it can be talked to or carry items)
    virtual bool IsIdle(); // 0x00752418 slot 0x90
    // (AcFtrAudio) the menu of the stereo or its talk runs (the base: false)
    virtual bool IsBusy(); // 0x00751DBC slot 0x94
    // (AcFtrAudio) the state of the music begins (AcFtrAudio::MusicState; startTime: the session time the song starts
    // at, -1: none); the base clears m_IsLocked, keeps the time and returns false
    virtual bool SetMusicState(u32 state, u64 startTime); // 0x00573CFC slot 0x98
    // (AcFtrAudio) the stereo is switched on in the state (the base: false)
    virtual bool IsMusicOnState(u32 state); // 0x0075206C slot 0x9C
    // the player pushes against the box (MoveBg slot 0x08; object: the actor of the movement test)
    void OnTouch(const nn::math::VEC3* direction, void* object, u32 flags, f32 radius) override; // 0x0057591C slot 0xA0
    // 0x007727C8 (thunk 104)
    // the hooks of the steps of Initialize (true: done)
    virtual bool OnStartInitialize(); // 0x0057504C slot 0xA4
    virtual bool PrepareResources(); // 0x005757DC slot 0xA8
    virtual bool OnPrepared(); // 0x00575914 slot 0xAC
    virtual bool OnModelBuilt(); // 0x0057590C slot 0xB0
    // the sound object of the furniture
    virtual bool SetupAudio(); // 0x005757E4 slot 0xB4
    virtual bool OnCalc(); // 0x00573A30 slot 0xB8
    virtual bool OnCalcHidden(); // 0x00574CA4 slot 0xBC
    // the hooks of the steps of Finalize: the sound object is destroyed / the model resources are released
    virtual bool OnStartFinalize(); // 0x00574C74 slot 0xC0
    virtual bool OnEndFinalize(); // 0x005742DC slot 0xC4
    virtual bool IsVisible(); // 0x00752900 slot 0xC8
    // the scale of the model and the model added to the scene
    virtual void AddToScene(); // 0x0056FD94 slot 0xCC
    virtual void UpdateModelMatrix(); // 0x00571438 slot 0xD0
    virtual void vf_0xD4(); // 0x00571594 slot 0xD4
    virtual const nw::gfx::res::ResModelData* GetResModel(s32 index); // 0x005712A0 slot 0xD8
    virtual void UpdateAudio(); // 0x00573FA4 slot 0xDC
    // the model of the item is loaded at once / asynchronously (falls into ftr::ResLoader)
    virtual bool LoadModel(const SvFgName* item, sead::Heap* heap); // 0x004EAA30 slot 0xE0
    virtual bool LoadModelAsync(const SvFgName* item, sead::Heap* heap); // 0x004EA874 slot 0xE4
    virtual bool LoadExtra(const SvFgName* item, sead::Heap* heap); // 0x00572804 slot 0xE8
    virtual bool LoadExtraAsync(const SvFgName* item, sead::Heap* heap); // 0x0057458C slot 0xEC
    // a message of the demo (4: the talk of the model house starts)
    virtual bool OnMessage(u8 message, netgame::PlayerNo player); // 0x00572E88 slot 0xF0
    virtual void OnDisappear(); // 0x00571590 slot 0xF4
    // the sound of a push / pull (false: the sound of the floor)
    virtual bool PlayMoveSound(bool isPush); // 0x005745CC slot 0xF8
    virtual void OnRotateEnd(); // 0x00577F10 slot 0xFC
    virtual void OnRotate(bool isLeft); // 0x00576308 slot 0x100
    // the event 96 of the flow (parameter 0: the item of the talk, on audio furniture that is off; 1: the two items)
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // 0x0057039C slot 0x104
    // 0x00570394 (thunk 176)
    // 0x007763D0 (thunk 300)
    // the word 0: the item of the talk; else the music of the room
    void GetWord2C0(script::IWord* word, u32 index) override; // 0x0057498C slot 0x108
    // 0x00574984 (thunk 176)

    // --- inline copies of the original (0x007510AC..0x00752D94)
    DECOMP_NOINLINE bool IsOn(); // 0x007510AC
    DECOMP_NOINLINE bool IsTheremin(); // 0x007510B8
    DECOMP_NOINLINE bool IsWallItem(); // 0x007510D0
    DECOMP_NOINLINE void GetUnits(FtrUnitList* out, const nn::math::VEC3* offset, const math::Angle16* angle,
                                  nn::math::MTX34* mtx); // 0x007510E4
    DECOMP_NOINLINE bool IsRoomParamFlag2(); // 0x007518B0
    DECOMP_NOINLINE const SvFgName* GetOrientedItem(); // 0x007518CC
    DECOMP_NOINLINE bool IsChair21(); // 0x00751998
    DECOMP_NOINLINE u8 GetRoomParam0(); // 0x007519B0
    DECOMP_NOINLINE const nn::math::VEC3* GetCenterPosition(); // 0x007519D4
    DECOMP_NOINLINE bool IsChair16Or17(); // 0x00751A48
    DECOMP_NOINLINE void GetDrawMatrix(nn::math::MTX34* out, const nn::math::VEC3* offset,
                                       const math::Angle16* angle); // 0x00751A64
    DECOMP_NOINLINE void GetDrawTranslation(nn::math::VEC3* out); // 0x00751D5C
    DECOMP_NOINLINE u8 GetPlaceType(); // 0x00751D80
    DECOMP_NOINLINE bool IsChair15(); // 0x00751D88
    DECOMP_NOINLINE bool IsChair17Or18(); // 0x00751DA0
    DECOMP_NOINLINE void MulMatrix(nn::math::VEC3* out, const nn::math::VEC3* v); // 0x00751DC4
    DECOMP_NOINLINE u8 GetParamKind(); // 0x00751DD8
    DECOMP_NOINLINE u16 GetAngle(); // 0x00751DFC
    DECOMP_NOINLINE void GetRotatedSize(nn::math::VEC3* out); // 0x00751E38
    DECOMP_NOINLINE bool IsRoomParamFlag3(); // 0x00751ED0
    DECOMP_NOINLINE bool HasItemOnTop(); // 0x00751EEC
    DECOMP_NOINLINE u32 GetQuarter(); // 0x00751FB8
    DECOMP_NOINLINE u32 GetShadowKind(); // 0x0075200C
    DECOMP_NOINLINE bool IsBirthdayTable(); // 0x00752058
    DECOMP_NOINLINE SvFgName* GetItem(); // 0x00752074
    // the dust of the appearance (false: no particle)
    DECOMP_NOINLINE bool StartDust(); // 0x00752080
    DECOMP_NOINLINE ssys::ma::HeapAllocator* GetModelAllocator(); // 0x007521D8
    DECOMP_NOINLINE bool IsOnChanged(); // 0x00752240
    // the furniture carries other furniture (layer 0 and type 1)
    DECOMP_NOINLINE bool CanCarry(); // 0x0075225C
    // the unit of the furniture on the field (false: not placed)
    DECOMP_NOINLINE bool GetPlacedUnit(s32* x, s32* z, const nn::math::VEC3* offset,
                                       const math::Angle16* angle); // 0x00752298
    DECOMP_NOINLINE bool IsChair20(); // 0x00752400
    // mode: WorldPositionMode
    DECOMP_NOINLINE void GetWorldPosition(nn::math::VEC3* out, u32 mode); // 0x0075242C
    DECOMP_NOINLINE bool IsPreviewPlace(); // 0x0075251C
    DECOMP_NOINLINE ssys::ma::HeapAllocator* GetSoundAllocator(); // 0x00752530
    DECOMP_NOINLINE void GetSize(nn::math::VEC3* out); // 0x00752594
    DECOMP_NOINLINE bool IsSmallStage(); // 0x007526C0
    // the same item stood on the unit in the field of the stage and of the stage before (the fossils of the tour)
    DECOMP_NOINLINE bool IsSameInPreviousStage(); // 0x00752714
    DECOMP_NOINLINE bool IsTv(); // 0x00752824
    DECOMP_NOINLINE u16 GetFtrSoundKind(); // 0x00752840
    DECOMP_NOINLINE bool IsBed(); // 0x0075285C
    DECOMP_NOINLINE u8 GetFtrKind(); // 0x0075288C
    DECOMP_NOINLINE u8 GetItemKind(); // 0x0075296C
    DECOMP_NOINLINE u8 GetShape(); // 0x0075298C
    DECOMP_NOINLINE bool IsAudio(); // 0x007529AC
    DECOMP_NOINLINE bool IsChair(); // 0x007529D0
    DECOMP_NOINLINE bool IsChest(); // 0x007529F4
    DECOMP_NOINLINE bool IsRemakeOrgel(); // 0x00752A18
    DECOMP_NOINLINE u8 GetLayer(); // 0x00752A3C
    DECOMP_NOINLINE bool IsChair11Or18(); // 0x00752A4C
    DECOMP_NOINLINE bool IsChair12(); // 0x00752A68
    DECOMP_NOINLINE void GetMatrix(nn::math::MTX34* out, const nn::math::VEC3* offset, const math::Angle16* angle,
                                   bool isFull); // 0x00752A80
    DECOMP_NOINLINE f32 GetTopHeight(); // 0x00752D1C
    DECOMP_NOINLINE u8 GetFtrType(); // 0x00752D50
    DECOMP_NOINLINE bool IsChair22(); // 0x00752D64
    DECOMP_NOINLINE bool IsChair13(); // 0x00752D7C
    DECOMP_NOINLINE bool IsChair14(); // 0x00752D94

    // the light of the item (LightKind; inline in the original)
    u8 GetLightKind() const
    {
        if (m_pEntry == NULL) {
            return LIGHT_KIND_NONE;
        }
        return (m_pEntry->unk_0x1B[0] >> 4) & 3;
    }
    // the light is set up and on (inline in the original)
    bool IsLightOn() const
    {
        return GetLightKind() != LIGHT_KIND_NONE && (m_Flags & FLAG_LIGHT) &&
               m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE;
    }

    // --- the functions of the file
    bool IsCulled(const nn::math::VEC3* position); // 0x0056F0AC
    void SetAudioKind(u32 kind); // 0x0056F190
    void SetupLight(); // 0x0056F9C0
    void UpdateShadow(const nn::math::VEC3* position); // 0x0056FCA0
    u32 GetUnitInfo(const nn::math::VEC3* offset, const math::Angle16* angle); // 0x0056FE34
    DECOMP_NOINLINE bool SetupRemake(nw::os::IAllocator* allocator); // 0x0056FF7C
    bool CanRotate(const math::Angle16* angle, bool isOnTable); // 0x00570550
    bool CanRotateOnTable(const math::Angle16* angle); // 0x005705BC
    void AddToParent(); // 0x0057087C
    void RemoveFromParent(); // 0x005709D0
    void UpdateRotation(); // 0x00570D28
    void UpdateLight(); // 0x0057102C
    f32 GetAnimFrame(); // 0x005711E4
    FtrModelBank* GetModelBank(); // 0x00571234
    bool UpdateAnims(u32 mask, f32 speed); // 0x005712D8
    // (the callers in ftr/dFtrApi.cpp pass an argument that is not used)
    bool SetStateSold(u32 unused); // 0x005713D0
    DECOMP_NOINLINE bool SetState(u32 state); // 0x005713D8
    void ToggleLight(bool keepPrevious); // 0x00571598
    bool MatchesAnimCount(s32 count, u32 mask); // 0x005715C4
    void SetupShadow(); // 0x00571628
    void UpdatePull(); // 0x00571EAC
    void UpdateMove(); // 0x00571EB0
    void UpdateNone(); // 0x00571FF8
    bool BeginRotate(); // 0x00571FFC
    void SetSkeletalAnim(u32 index, u8 type, f32 duration); // 0x00572068
    void UpdateBounce(); // 0x005720EC
    void UpdateTalkEnd(); // 0x0057229C
    Children* GetChildren(); // 0x005723E0
    bool BeginPull(); // 0x005723EC
    bool BeginPush(); // 0x005725B4
    bool BeginIdle(); // 0x0057277C
    bool AttachToParent(); // 0x00572810
    bool TurnOnAudio(); // 0x0057298C
    void UpdateSold(); // 0x005729D0
    bool BeginAppear(); // 0x00572BBC
    bool BeginTalkEnd(); // 0x00572D38
    static bool IsFtrAudio(AcFtr* ftr); // 0x00572D40
    bool StartRotate(const math::Angle16* delta, bool isFast); // 0x00572D6C
    void SetAnimSpeed(u32 mask, f32 speed); // 0x00572E08
    bool TurnOffAudio(); // 0x00572FD4
    void DetachFromParent(); // 0x00573018
    void ShowHangup(); // 0x0057310C
    void UpdateUnknown10(); // 0x00573270
    bool BeginSold(); // 0x00573274
    static bool IsFtrHaniwa(AcFtr* ftr); // 0x005732E8
    void StartTalk(bool isSit); // 0x00573314
    bool StartPull(s16 angle); // 0x0057338C
    bool StartPush(s16 angle); // 0x0057344C
    void PlayAnim(u32 index, u32 playMode, s32 frame, f32 speed, u32 mask); // 0x00573508
    void ClampAnimFrames(u32 mask, f32 frame); // 0x0057371C
    void ChangeSkeletalAnim(nw::anim::res::ResAnim anim, u32 playMode, f32 speed, f32 frame); // 0x005737E0
    static bool IsFreeOfActors(const nn::math::VEC3* position, bool checkNpcs); // 0x0057384C
    void DrawSlots(); // 0x00573A38
    bool BeginUnknown10(); // 0x00573A94
    void UpdateBgRegistration(); // 0x00573A9C
    void UpdateVanish(); // 0x00573BB4
    static bool IsAudioOn(AcFtr* ftr); // 0x00573C98
    static bool IsFtrTheremin(AcFtr* ftr); // 0x00573CD0
    void InitHangupPosition(); // 0x00573D14
    void SetupResLoader(); // 0x00573E9C
    void SetAudioNextIsOn(); // 0x00574024
    void BuildAnims(u32 index, u32 playMode, u32 frame, f32 speed, u32 mask); // 0x00574040
    bool BuildSkeletalAnim(nw::anim::res::ResAnim anim, u32 playMode, f32 speed); // 0x00574260
    DECOMP_NOINLINE void PlaceReddSoldOutSign(); // 0x005742E4
    void UpdateTalk(); // 0x005744B8
    void UpdateAudioIgnoreMaster(); // 0x005744E4
    bool BeginVanish(); // 0x00574518
    // m_IsOn is switched (A at the furniture; false: m_IsLocked)
    bool Switch(); // 0x00574594
    void GetDrawPosition(nn::math::VEC3* out); // 0x005745D4
    void UpdateStop(); // 0x00574714
    bool BeginTalking(); // 0x00574718 (the state STATE_TALK; BeginTalk is a slot of ObjTalkRecept)
    void ResetUnitCache(); // 0x0057475C
    f32 GetMaxAnimFrames(u32 index, u32 mask); // 0x0057476C
    void AlignToTarget(const nn::math::VEC3* target, bool force); // 0x00574884
    bool BeginStop(); // 0x005748C0
    void PlayFossilRight(); // 0x005748D0
    void PlayHammockIn(); // 0x00574AF4
    void UpdateAppeared(); // 0x00574B18
    void PlayHammockOut(); // 0x00574C50
    bool BeginAppeared(); // 0x00574CAC
    void CalcPosition(nn::math::VEC3* out); // 0x00574CC8
    void SetAudioIgnoreMaster(bool isIgnoreMaster); // 0x00575054
    void PlayAnimsFromEnd(u32 index, u32 playMode, u32 mask, f32 speed); // 0x00575070
    bool ChangeSkeletalAnimToEnd(nw::anim::res::ResAnim anim, u32 playMode, f32 speed); // 0x00575218
    DECOMP_NOIPA void AlignToTarget2X1(const nn::math::VEC3* target, bool force); // 0x00575274
    DECOMP_NOIPA void AlignToTarget3X2(const nn::math::VEC3* target, bool force); // 0x00575528
    void RegisterBg(); // 0x00576CB0
    void UpdateUnits(bool flag, const nn::math::VEC3* offset, math::Angle16 angle, bool updateIndex); // 0x0057630C
    void MoveBy(const nn::math::VEC3* offset, math::Angle16 angle, bool updateCache, bool detach); // 0x00576AAC
    bool CanPlaceAt(const nn::math::VEC3* offset, const math::Angle16* angle, bool flag); // 0x00576D68
    bool CanPlaceAt(const nn::math::VEC3* offset); // 0x005775E0
    void RemoveUnits(bool flag, bool alsoLayer1); // 0x005775F8
    void UpdateBg(); // 0x00577DA8
    void SetLightOn(bool isOn, bool keepPrevious); // 0x00577EF8

    // a cleared block of the work pool of BsFtrMgr (without BsFtrMgr: the memory of Process)
    static void* operator new(size_t size); // 0x005782F8
    // (inline in the deleting destructor of AcFtr; the derived classes and the thunks call the copy)
    static void operator delete(void* p); // 0x005782C0

    static const BeginFunc s_BeginFuncs[STATE_NUM];
    static const UpdateFunc s_UpdateFuncs[STATE_NUM];
    static const PlaceTypeInfo s_PlaceTypeInfos[BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN + 1];
    static const char* const s_RemakeEnvTextures[2];
    static const char* const s_MaterialNames[MaterialDayNightList::ITEM_NUM];
    static f32 s_ActorRadius;
    // the place of the invisible chair NAME_RV_UNK_CHAIR_INVISIBLE in the two campsite stages (CalcPosition)
    struct ChairPosition
    {
        f32 x;
        f32 z;
    };
    static const ChairPosition s_AutoCampRChairPosition;
    static const ChairPosition s_AutoCampLChairPosition;
    // the branch of the talk of the furniture (OBJ_Modelhouse_Furniture) and its parameters (OnBranch)
    static const u16 BRANCH_FURNITURE = 96;
    enum BranchFurniture
    {
        BRANCH_FURNITURE_IS_PLAYING = 0, // 0: the furniture plays music (the talk item as the word 0)
        BRANCH_FURNITURE_TWO_ITEMS = 1,  // 0: there is a second talk item (words 0 and 1)
    };

    g3d::SkeletalModel m_Model;                       // 0x1B4
    ftr::ResLoader m_ResLoader;                       // 0x1C0
    g3d::MorphSkeletalAnim m_SkeletalAnim;            // 0x2C8
    nn::math::VEC3 m_CenterPosition;                  // 0x2E0 the center of the model on the floor
    nn::math::VEC3 m_Scale;                           // 0x2EC
    u64 m_MusicStartTime __attribute__((packed, aligned(4))); // 0x2F8 (SetMusicState; ARMCC aligns it to 4)
    AudioObjFurnitureBase* m_pAudio;                  // 0x300
    s32 m_FtrIndex;                                   // 0x304 the index of the furniture actor (-1: none)
    bool m_IsAnimKept;                                // 0x308 (AcFtrChair: the animation goes on this frame, see
                                                      // AcFtrChair::KeepAnim; else OnCalc sets it back)
    u8 _309;
    SvFgName m_PreviewItem;                           // 0x30A
    bool m_IsAnimDirty;                               // 0x30E the animations are evaluated next frame
    bool m_IsAnimEvaluated;                           // 0x30F
    BankHandle m_SoundHandle;                         // 0x310 in ScStage::m_FtrSoundBanks
    BankHandle m_ModelHandle;                         // 0x318 in BsFtrMgr::m_ModelBanks
    ftr::RemakeTexLoader m_RemakeTexLoaders[2];       // 0x320 the body and the fabric of a remade item
    nn::math::MTX34 m_Mtx;                            // 0x548
    math::Angle16 m_PreviewAngle;                     // 0x578 the preview turns
    u8 _57A[2];
    g3d::MaterialAnim m_MaterialAnim;                 // 0x57C
    g3d::VisibilityAnim m_VisibilityAnim;             // 0x59C
    f32 m_BgScale;                                    // 0x5B4 grows to 1 (the box of the background)
    nn::math::VEC3 m_ShadowSize;                      // 0x5B8
    graphic::Shadow* m_pShadow;                       // 0x5C4
    u16 m_RotateWait;                                 // 0x5C8
    u8 _5CA[2];
    nn::math::VEC3 m_AlignOffset2X1;                  // 0x5CC
    nn::math::VEC3 m_AlignOffset3X2;                  // 0x5D8
    BsFtrMgr::CreateFtrArg m_CreateArg;               // 0x5E4
    const item::ParamItemEntry* m_pEntry;             // 0x5F0
    const u8* m_pRoomParam;                           // 0x5F4 the room parameters of the item (Func5360C8)
    u8 m_State;                                       // 0x5F8 State
    u8 m_MoveToken;                                   // 0x5F9 the owner of BsFtrMgr::s_CommonModel
    u8 _5FA[2];
    nn::math::VEC3 m_MoveTarget;                      // 0x5FC
    math::Angle16 m_TargetAngle;                      // 0x608
    u8 _60A[2];
    ParentLink m_ParentLink;                          // 0x60C
    Children m_Children;                              // 0x61C
    Slots m_Slots;                                    // 0x630
    FtrUnitList m_UnitList;                           // 0x684
    s32 m_UnitX;                                      // 0x75C the cached unit (-1: none)
    s32 m_UnitZ;                                      // 0x760
    u16 m_Flags;                                      // 0x764 Flag
    u8 _766[2];
    MaterialDayNight m_Light;                         // 0x768 the material "lp_m" of the lamps
    u16 m_BounceWait;                                 // 0x788
    s16 m_BounceAngle;                                // 0x78A
    s16 m_BounceSpeed;                                // 0x78C
    u8 _78E[2];
    f32 m_BounceAmplitude;                            // 0x790
    nn::math::VEC3 m_AppearPosition;                  // 0x794
    u8 _7A0[2];
    bool m_WasOn;                                     // 0x7A2 m_IsOn of the last frame
    bool m_IsOn;                                      // 0x7A3
    bool m_IsLocked;                                  // 0x7A4 it cannot be turned or switched
    bool m_CanSwitch;                                 // 0x7A5
    u8 _7A6[2];
    nn::math::VEC3 m_HangupPosition;                  // 0x7A8 (wall items in shops)
    u8 m_Layer;                                       // 0x7B4
    u8 _7B5[3];
    f32 m_IndoorScale;                                // 0x7B8
    s32 m_7BC;                                        // 0x7BC (the derived classes)
    nn::math::VEC3 m_7C0;                             // 0x7C0
    nn::math::VEC3 m_7CC;                             // 0x7CC
    nn::math::VEC3 m_7D8;                             // 0x7D8
    u16 m_7E4;                                        // 0x7E4
    u8 m_7E6;                                         // 0x7E6 (passed to Func1501D8)
    u8 _7E7;
    u32 m_7E8;                                        // 0x7E8
    f32 m_Height;                                     // 0x7EC (m_HeightMode 4)
    f32 m_7F0;                                        // 0x7F0
    u16 m_7F4;                                        // 0x7F4
    u8 _7F6[2];
    f32 m_TopScale;                                   // 0x7F8 the scale on layer 1
    u8 m_7FC;                                         // 0x7FC
    u8 m_HeightMode;                                  // 0x7FD HeightMode
    u8 _7FE[2];
    f32 m_BaseHeight;                                 // 0x800
    Unknown804 m_804[2];                              // 0x804
    u32 m_FinalizeFrames;                             // 0x824
    nn::math::VEC3 m_TalkPosition;                    // 0x828
};
ASSERT_OFFSET(AcFtr, m_Model, 0x1B4);
ASSERT_OFFSET(AcFtr, m_SkeletalAnim, 0x2C8);
ASSERT_OFFSET(AcFtr, m_MusicStartTime, 0x2F8);
ASSERT_OFFSET(AcFtr, m_PreviewItem, 0x30A);
ASSERT_OFFSET(AcFtr, m_RemakeTexLoaders, 0x320);
ASSERT_OFFSET(AcFtr, m_Mtx, 0x548);
ASSERT_OFFSET(AcFtr, m_MaterialAnim, 0x57C);
ASSERT_OFFSET(AcFtr, m_BgScale, 0x5B4);
ASSERT_OFFSET(AcFtr, m_CreateArg, 0x5E4);
ASSERT_OFFSET(AcFtr, m_State, 0x5F8);
ASSERT_OFFSET(AcFtr, m_ParentLink, 0x60C);
ASSERT_OFFSET(AcFtr, m_Slots, 0x630);
ASSERT_OFFSET(AcFtr, m_UnitList, 0x684);
ASSERT_OFFSET(AcFtr, m_Flags, 0x764);
ASSERT_OFFSET(AcFtr, m_Light, 0x768);
ASSERT_OFFSET(AcFtr, m_IsOn, 0x7A3);
ASSERT_OFFSET(AcFtr, m_Layer, 0x7B4);
ASSERT_OFFSET(AcFtr, m_HeightMode, 0x7FD);
ASSERT_OFFSET(AcFtr, m_804, 0x804);
ASSERT_SIZE(AcFtr, 0x834);
ASSERT_SIZE(AcFtr::FtrUnitList, 0xD8);
ASSERT_SIZE(AcFtr::Slot, 0x14);
ASSERT_SIZE(AcFtr::MaterialDayNight, 0x20);
ASSERT_SIZE(AcFtr::MaterialDayNightList, 0xA4);
