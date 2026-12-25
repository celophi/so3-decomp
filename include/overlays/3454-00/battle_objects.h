#ifndef SO3_OVERLAYS_3454_00_BATTLE_OBJECTS_H
#define SO3_OVERLAYS_3454_00_BATTLE_OBJECTS_H

#include "types.h"
#include "main/sound_stream.h"
#include "overlays/lib/character.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/shape.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_random.h"

class LibImageModel;
class BattleActor;
class BattleEffect;
class BattleClass170160;

/**
 * @brief Free storage from the default heap.
 * @param object Storage to release.
 */
void operator delete(void* object);

/** One byte of independent flags. */
struct BattleFlagBits
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

/** Listed battle object, with vtable D_15EEF0 in main data. */
class BattleObject : public LibListObject
{
public:
    virtual ~BattleObject();

    u8 unk14[0xC];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    FieldVec4A unk30;
    FieldVec4A scale;
};

/** Battle object drawn by one model, with vtable D_15F5F0 in main data. */
class BattleModelObject : public BattleObject
{
public:
    BattleModelObject();

    /** @brief Release the model, then destroy the object. */
    virtual ~BattleModelObject();

    /** @brief Advance the object. */
    virtual void update();

    /** @brief Called when the model has been created; nothing to do here. */
    virtual void func_slot1C();

    /** @brief Take the model off the renderer if it is registered, then delete it. */
    void release_model();

    LibListObject* model;
    u8 model_registered;
    u8 unk55;
    u8 unk56;
    u8 unk57[0x1];
    ResidentSoundEmitter* sound_emitter;
    u8 unk5c[0x4];
    FieldVec4A position;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A rotation;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    u8 unkc0[0x1];
    u8 unkc1;
    u8 unkc2[0xE];
};

/** One 0x220-byte part of a battle effect's body. */
class BattleBodyPart
{
public:
    /** @brief Release the part. */
    ~BattleBodyPart();

    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    void* unk10[16];
    void* unk50[16];
    float frame;
    s32 unk94;
    float unk98;
    s32 unk9c;
    u8 unka0[0x4];
    s32 unka4;
    u8 unka8[0x8];
    u8 unkb0[0x70];
    u8 unk120[0xD0];
    FieldVec4A unk1f0;
    u8 unk200;
    u8 unk201;
    u8 unk202;
    u8 unk203;
    u8 unk204;
    u8 unk205;
    u8 unk206;
    u8 unk207;
    u8 unk208;
    u8 unk209;
    u8 unk20a;
    u8 unk20b;
    u8 unk20c;
    u8 unk20d;
    u8 unk20e[0x2];
    void* unk210;
    u8 unk214[0xC];
};

/** One entry of a loaded data block. */
struct BattleIndexedDataEntry
{
    s32 offset;
    u8 unk04[0x4];
};

/** Loaded data block that starts with the offsets of its entries. */
struct BattleIndexedDataBlock
{
    u8 unk00[0x8];
    BattleIndexedDataEntry entries[1];
};

/** Loaded data block together with its number of entries. */
struct BattleIndexedData
{
    BattleIndexedDataBlock* block;
    s32 count;
};

/** Parts of a body by number, with the one in use. */
struct BattlePartSet
{
    BattleBodyPart* parts[3];
    FieldVec4A* unk0c;
    FieldVec4A* unk10;
    s32 unk14;
    float unk18;
    float unk1c;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 index;
};

/** Animation frames between which one part of an action takes effect. */
struct BattleActionTiming
{
    u16 unk00;
    u16 start_frame;
    u16 end_frame;
    u16 unk06;
};

/** Data of one action an actor can take. */
struct BattleActionData
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10;
    u8 unk11[0x3];
    u16 unk14;
    u16 unk16;
    u8 unk18[0x4];
    s16 unk1c;
    s16 unk1e;
    BattleActionTiming timings[3];
    u8 unk38[0x18];
    u16 unk50;
    u16 unk52;
    u16 unk54;
};

/** Members of BattleClass15EF20 in front of its vtable pointer. */
struct BattleClass15EF20Data
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    LibTransform* unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24[16];
    u8 unk64[0xC0];
    u8 unk124[0x40];
    u8 unk164[0x90];
    s8 unk1f4;
    s8 unk1f5;
    s8 unk1f6;
    s8 unk1f7;
    s8 unk1f8;
    s8 unk1f9;
    s8 unk1fa;
    s8 unk1fb;
    u8 unk1fc;
    u8 unk1fd[0x3];
};

/** Object that func_003ACF40 creates from an entry of an actor's data and registers, with vtable D_15EF20. */
class BattleClass15EF20 : public BattleClass15EF20Data
{
public:
    virtual void func_slot08();

    virtual ~BattleClass15EF20();
};

/** Members of BattleClass15EDA0 in front of its vtable pointer. */
struct BattleClass15EDA0Data
{
    LibImageModel* model;
    void* unk04;
    s8 unk08;
    u8 unk09[0x3];
};

/** Second base of the battle objects that own an image model, with vtable D_15EDA0. */
class BattleClass15EDA0 : public BattleClass15EDA0Data
{
public:
    BattleClass15EDA0()
    {
        model = 0;
        unk04 = 0;
        unk08 = 0;
    }

    virtual ~BattleClass15EDA0()
    {
    }

    virtual s32 func_slot0C(const void* settings) = 0;

    virtual void func_slot10(void* settings) = 0;

    virtual void func_slot14();

    virtual s32 func_slot18();
};

/** Base of BattleClass16F680, with vtable D_15EE90. */
class BattleClass15EE90 : public LibListObject
{
public:
    BattleClass15EE90()
    {
        unk1c = -1.0f;
        unk20 = 0.0f;
        unk24 = 1.0f;
        unk28 = 0.0f;
        unk2c = 0;
        unk2e = 0;
        unk2d = 0;
    }

    virtual ~BattleClass15EE90()
    {
    }

    /** @brief Count the lifetime and the interval of func_slot1C, or end the object once func_slot20 says so. */
    virtual void update();

    virtual s32 get_default_list_kind()
    {
        return 4;
    }

    virtual void func_slot1C() = 0;

    virtual bool func_slot20() = 0;

    virtual void func_slot24();

    virtual void func_slot28();

    s32 unk14;
    s32 unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c;
    u8 unk2d;
    u8 unk2e;
    u8 unk2f[0x1];
};

/** Object that func_003B62B0 creates and registers, with vtable D_16F680. */
class BattleClass16F680 : public BattleClass15EE90, public BattleClass15EDA0
{
public:
    BattleClass16F680()
    {
        unk44 = 0;
        unk40 = 0;
        unk48 = 0;
        unk2e = 0;
        unk5d = 0;
    }

    virtual ~BattleClass16F680();

    /** @brief Advance the object. */
    virtual void update();

    virtual s32 func_slot0C(const void* settings);

    virtual void func_slot10(void* settings);

    virtual void func_slot1C();

    virtual bool func_slot20();

    virtual void func_slot28();

    BattleClass15EF20* unk40;
    s32 unk44;
    void* unk48;
    u8 unk4c[0x11];
    s8 unk5d;
    u8 unk5e[0x2];
};

/** BattleClass16F680 with vtable D_16F9C0 in main data. */
class BattleClass16F9C0 : public BattleClass16F680
{
public:
    virtual ~BattleClass16F9C0()
    {
    }

    virtual void update();
};
/** Second base of the battle objects that draw their image model, with vtable D_16E590. */
class BattleClass16E590 : public BattleClass15EDA0
{
public:
    BattleClass16E590();

    virtual ~BattleClass16E590();

    virtual s32 func_slot0C(const void* settings);

    virtual void func_slot10(void* settings);
};

/** Listed battle object with a drawn image model, with vtable D_15EE40. */
class BattleClass15EE40 : public BattleClass15EE90, public BattleClass16E590
{
public:
    virtual ~BattleClass15EE40()
    {
    }

    virtual void func_slot1C();

    virtual bool func_slot20();
};

/** BattleClass15EE40 with its own update, with vtable D_16F970. */
class BattleClass16F970 : public BattleClass15EE40
{
public:
    BattleClass16F970()
    {
        unk40 = 0;
    }

    virtual ~BattleClass16F970()
    {
    }

    virtual void update();

    virtual void func_slot1C();

    virtual bool func_slot20();

    s32 unk40;
};

/** Listed battle object that func_slot20 ends, with vtable D_15ED70. */
class BattleClass15ED70 : public LibListObject
{
public:
    BattleClass15ED70()
    {
        unk14 = -1;
        unk18 = -1;
        unk1c = 0;
        unk20 = 0;
        unk25 = 0;
    }

    virtual ~BattleClass15ED70();

    virtual s32 get_default_list_kind();

    virtual void update();

    virtual void func_slot1C() = 0;

    virtual void func_slot20();

    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24;
    s8 unk25;
    u8 unk26[0x2];
};

/** BattleClass15ED70 with vtable D_16F8B0. */
class BattleClass16F8B0 : public BattleClass15ED70
{
public:
    BattleClass16F8B0()
    {
        unk58 = 0;
        unk5c = 0;
    }

    virtual ~BattleClass16F8B0();

    virtual void update();

    virtual void func_slot1C();

    u8 unk28[0x8];
    FieldVec4A unk30;
    s32 unk40;
    s32 unk44;
    void* unk48;
    s32 unk4c;
    u8 unk50[0x8];
    s32 unk58;
    s32 unk5c;
};

/** Battle object built from an array of parts, with vtable D_15F9B0 in main data. */
class BattleEffectBody : public BattleModelObject
{
public:
    BattleEffectBody();

    /** @brief Delete the parts, then destroy the object. */
    virtual ~BattleEffectBody();

    /** @brief Advance the object. */
    virtual void update();

    /** @brief Look up the body's named node once the model has been created. */
    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    BattleBodyPart* parts;
    s32 part_index;
    s32 unkd8;
    s32 unkdc;
    float unke0;
    float unke4;
    u8 unke8;
    u8 unke9;
    u8 unkea;
    u8 unkeb;
    u8 unkec;
    s8 unked[10];
    s8 unkf7;
    u8 unkf8[0xF8];
    BattlePartSet part_set;
    void* unk214;
    void* unk218;
    s32 unk21c;
    void* unk220;
    u8 unk224[0x8];
    void* unk22c;
    s32 unk230;
    u8 unk234[0x4];
    s32 unk238;
    u8 unk23c[0x4];
    void* unk240;
    u8 unk244[0x4];
    s32 unk248;
    u8 unk24c[0x18];
    void* unk264;
    ResidentSoundEmitter* unk268;
    void* unk26c;
    void* unk270;
    void* unk274;
    void* unk278;
    u8 unk27c[0x10];
    ResidentSoundEmitter* unk28c;
};

/** First 0x18 bytes of BattleEffectOwner: its data ahead of the vtable pointer. */
struct BattleEffectOwnerLinks
{
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x4];
    u8 unk2a4;
    u8 unk2a5;
    u8 unk2a6[0x2];
};

/** Resource and sound bookkeeping shared by the battle effects, with vtable D_16F640 in main data. */
class BattleEffectOwner : public BattleEffectOwnerLinks
{
public:
    BattleEffectOwner();

    /**
     * @brief Report whether the effect is supported.
     * @return Always one here.
     */
    virtual s32 owner_slot08();

    /** @brief Release the loaded resource. */
    virtual void owner_slot0C();

    /** @brief Release the resource, the model and the sounds. */
    virtual ~BattleEffectOwner();

    /** @brief Nothing to do here. */
    virtual void owner_slot14();

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    virtual void owner_slot24();

    virtual void owner_slot28();

    virtual void owner_slot2C() = 0;

    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    FieldVec4A unk2c0;
    void* unk2d0;
    u8 unk2d4[0x10];
    void* unk2e4;
    void* unk2e8;
    u8 unk2ec[0xC];
    void* unk2f8;
    u8 unk2fc[0xC];
    float unk308;
    u8 unk30c[0x28];
    void* unk334;
    void* unk338;
    void* unk33c;
    BattleClass15EF20* unk340;
    void* unk344;
    s32 unk348;
    s32 unk34c;
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    float unk360;
    float unk364;
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f;
    s32 unk370;
    u8 unk374[0x1C];
    float unk390;
    float unk394;
    u8 unk398[0x1];
    u8 unk399;
    u8 unk39a;
    u8 unk39b;
    u8 unk39c[0x1];
    u8 unk39d;
    u8 unk39e;
    u8 unk39f;
    u8 unk3a0;
    u8 unk3a1;
    s8 unk3a2;
    u8 unk3a3[0x2];
    u8 unk3a5;
    u8 unk3a6;
    u8 unk3a7;
    u8 unk3a8;
    u8 unk3a9;
    u8 unk3aa;
    u8 unk3ab[0x35];
};

/** Battle effect made of a body and its owner, with vtable D_16F580 in main data. */
class BattleEffect : public BattleEffectBody, public BattleEffectOwner
{
public:
    BattleEffect();

    virtual ~BattleEffect()
    {
    }

    /** @brief Advance the effect. */
    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void owner_slot28();

    virtual void owner_slot2C();

    FieldVec4A unk3e0;
    FieldVec4A unk3f0;
    FieldVec4A unk400;
    FieldVec4A unk410;
    void* unk420;
    float unk424;
    float unk428;
    float unk42c;
    float unk430;
    u8 unk434;
    u8 unk435;
    u8 unk436;
    u8 unk437;
    u8 unk438;
    u8 unk439;
    u8 unk43a[0x6];
    s32 unk440;
    s32 unk444;
    void* unk448;
    s32 unk44c;
    float unk450;
    float unk454;
    s8 unk458[2];
    u8 unk45a;
    u8 unk45b[0x5];
};

/** Battle effect made of a single model and its owner, with vtable D_16F5E0 in main data. */
class BattleModelEffect : public BattleModelObject, public BattleEffectOwner
{
public:
    virtual ~BattleModelEffect()
    {
    }

    /** @brief Advance the effect. */
    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    virtual void owner_slot28();

    virtual void owner_slot2C();
};

/** Scene with vtable D_16D440 in main data. */
class BattleClass16D440 : public LibScene
{
public:
    virtual ~BattleClass16D440()
    {
    }

    virtual void* create_object(u8 kind);
};

/** Model effect with its own scene, with vtable D_16ED20 in main data. */
class BattleClass16ED20 : public BattleModelEffect
{
public:
    virtual ~BattleClass16ED20();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    u8 unk220[0x4];
    void* unk224;
    u8 unk228[0x318];
    BattleClass16D440 unk540;
    void* unk5f0;
    u8 unk5f4[0x4];
    s8 unk5f8;
    u8 unk5f9[0x7];
};
/** Shape of a battle body: attributes, one descriptor and its records. */
struct BattleBodyShape
{
    FieldShapeAttributes data;
    FieldShapeDescriptor descriptor;
    FieldShapeRecord records[3];
};

/** Battle effect body with two packet buffers, with vtable D_15F5C0 in main data. */
class BattleClass15F5C0 : public BattleEffectBody
{
public:
    BattleClass15F5C0();

    /** Return the address of the position. */
    FieldVec4A* get_position()
    {
        return &position;
    }

    /** Return the address of the rotation. */
    FieldVec4A* get_rotation()
    {
        return &rotation;
    }

    /** Return the float at offset 0x520. */
    float get_unk520()
    {
        return unk520;
    }

    /** Return the float at offset 0x698. */
    float get_unk698()
    {
        return unk698;
    }

    virtual ~BattleClass15F5C0();

    /** @brief Advance the object. */
    virtual void update();

    virtual void func_slot24();

    void* unk290;
    FieldShapeResource unk294;
    FieldShapeResource unk2a4;
    BattleBodyShape unk2c0;
    BattleBodyShape unk370;
    u8 unk420[0x100];
    float unk520;
    u8 unk524;
    u8 unk525[0x3];
    s32 unk528;
    s32 unk52c;
    u8 unk530;
    u8 unk531;
    u8 unk532;
    u8 unk533;
    u8 unk534[0xC];

    union
    {
        u8 unk540;
        BattleFlagBits unk540_bits;
    };

    union
    {
        u8 unk541;
        BattleFlagBits unk541_bits;
    };

    union
    {
        u8 unk542;
        BattleFlagBits unk542_bits;
    };

    union
    {
        u8 unk543;
        BattleFlagBits unk543_bits;
    };

    union
    {
        u8 unk544;
        BattleFlagBits unk544_bits;
    };

    union
    {
        u8 unk545;
        BattleFlagBits unk545_bits;
    };

    union
    {
        u8 unk546;
        BattleFlagBits unk546_bits;
    };

    union
    {
        u8 unk547;
        BattleFlagBits unk547_bits;
    };

    u8 unk548[0x5];
    u8 unk54d;
    u8 unk54e[0x5];
    u8 unk553;
    u8 unk554;
    u8 unk555;
    u8 unk556;
    u8 unk557;
    u8 unk558;
    u8 unk559;
    u8 unk55a;
    u8 unk55b;
    u8 unk55c;
    u8 unk55d;
    u8 unk55e;
    u8 unk55f;
    u8 unk560;
    u8 action;
    u8 unk562;
    u8 unk563;
    u8 unk564;
    u8 unk565[0x1];
    u8 unk566;
    u8 unk567[0x1];
    u8 unk568;
    u8 unk569;
    u8 unk56a;
    u8 unk56b;
    u8 unk56c;
    u8 unk56d;
    u8 unk56e;
    u8 unk56f;
    u8 action_step;
    u8 unk571;
    u8 unk572;
    u8 unk573;
    u8 unk574[0x4];
    u8 unk578;
    u8 unk579[0x3];
    s8 unk57c;
    s8 unk57d;
    s8 unk57e;
    u8 unk57f[0x1];
    u16 unk580;
    s16 unk582;
    s16 unk584;
    s16 unk586;
    s16 unk588;
    u8 unk58a[0x2];
    s16 unk58c;
    s16 unk58e;
    s16 unk590;
    u16 unk592;
    s16 unk594;
    s16 unk596;
    s16 unk598;
    s16 unk59a;
    u16 unk59c;
    u16 unk59e;
    u16 unk5a0;
    u16 unk5a2;
    s16 unk5a4;
    s16 unk5a6;
    s16 unk5a8;
    s16 unk5aa;
    s32 unk5ac;
    s32 unk5b0;
    s32 unk5b4;
    s32 unk5b8;
    s32 unk5bc;
    void* unk5c0;
    void* unk5c4;
    s32 unk5c8;
    s32 unk5cc;
    s32 unk5d0;
    s32 unk5d4;
    s32 unk5d8;
    s32 unk5dc;
    s32 unk5e0;
    s32 unk5e4;
    s32 unk5e8;
    s32 unk5ec;
    s32 unk5f0;
    s32 unk5f4;
    s32 unk5f8;
    s32 unk5fc;
    s32 unk600;
    s32 unk604;
    s32 unk608;
    s32 unk60c;
    s32 unk610;
    s32 unk614;
    u8 unk618[0x14];
    float unk62c;
    s32 unk630;
    s32 unk634;
    s32 unk638;
    s32 unk63c;
    float unk640;
    u8 unk644[0x14];
    float unk658;
    float unk65c;
    float unk660;
    float unk664;
    float unk668;
    float unk66c;
    float unk670;
    float unk674;
    float action_timer;
    float unk67c;
    float unk680;
    float unk684;
    float turn_ticks;
    float unk68c;
    float unk690;
    float unk694;
    float unk698;
    float unk69c;
    float unk6a0;
    float unk6a4;
    float unk6a8;
    float unk6ac;
    float unk6b0;
    float unk6b4;
    float unk6b8;
    float unk6bc;
    float unk6c0;
    float unk6c4;
    float unk6c8;
    float unk6cc;
    float unk6d0;
    float unk6d4;
    float unk6d8;
    float unk6dc;
    float unk6e0;
    float unk6e4;
    float unk6e8;
    float unk6ec;
    float unk6f0;
    float unk6f4;
    float unk6f8;
    float unk6fc;
    float unk700;
    float unk704;
    float unk708;
    float unk70c;
    float unk710;
    float unk714;
    float unk718;
    float unk71c;
    float unk720;
    float unk724;
    float unk728;
    float unk72c;
    float unk730;
    float unk734;
    float unk738;
    float unk73c;
    float unk740;
    float unk744[5];
    float unk758;
    float unk75c;
    float unk760;
    float unk764;
    float unk768;
    float unk76c;
    s32 unk770;
    s32 unk774;
    u8 unk778[0x288];
    FieldVec4A turn_target_rotation;
    FieldVec4A turn_start_rotation;
    FieldVec4A unka20;
    FieldVec4A unka30;
    FieldVec4A unka40;
    FieldVec4A unka50;
    FieldVec4A unka60;
    FieldVec4A unka70;
    FieldVec4A unka80;
    FieldVec4A unka90;
};

/** Battle effect body with 0xCD0 bytes of character state, with vtable D_15F8D0 in main data. */
class BattleActor : public BattleClass15F5C0
{
public:
    BattleActor();

    virtual ~BattleActor();

    /** @brief Advance the object. */
    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30(void* value0) = 0;

    virtual void func_slot34(s32 value0, BattleActor* value1, const FieldVec4A* value2);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot3C(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slot44(BattleActor* value0, s32 value1, s32 value2);

    virtual s32 func_slot48() = 0;

    virtual s32 func_slot4C() = 0;

    virtual void func_slot50();

    virtual void func_slot54();

    virtual u8 func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual s32 func_slot68(s32 value0);

    virtual s32 func_slot6C(s32 value0);

    virtual s32 func_slot70(s32 value0);

    virtual s32 func_slot74();

    virtual void func_slot78(s32 value0);

    virtual s32 func_slot7C();

    virtual void func_slot80();

    virtual float func_slot84(s32 value0);

    virtual s32 func_slot88(s32 value0, void* value1);

    virtual s32 func_slot8C();

    virtual s32 func_slot90(s32 value0);

    virtual s32 func_slot94(s32 value0);

    virtual s32 func_slot98();

    virtual s32 func_slot9C();

    virtual s32 func_slotA0();

    virtual s32 func_slotA4();

    virtual s32 func_slotA8();

    virtual s32 func_slotAC();

    virtual s32 func_slotB0();

    virtual s32 func_slotB4();

    virtual s32 func_slotB8();

    virtual s32 func_slotBC();

    virtual s32 func_slotC0();

    virtual s32 func_slotC4();

    virtual s32 func_slotC8();

    virtual s32 func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    void* unkaa0;
    float unkaa4;
    float unkaa8;
    float unkaac;
    float unkab0;
    float unkab4;
    float unkab8;
    float unkabc;
    float unkac0;
    s32 unkac4;
    float unkac8;
    float unkacc;
    void* unkad0;
    u8 unkad4[0xC];
    FieldVec4A unkae0;
    FieldVec4A unkaf0;
    FieldVec4A unkb00;
    s32 unkb10;
    u8 unkb14[0xC];
    s32 unkb20;
    u8 unkb24[0x20];
    s32 unkb44;
    void* unkb48;
    s32 unkb4c[14];
    LibCharacterRecord* record;
    BattleActor* target;
    void* unkb8c;
    void* unkb90;
    s32 unkb94;
    void* unkb98;
    void* unkb9c;
    s32 unkba0;
    void* unkba4;
    void* unkba8;
    void* unkbac;
    void* unkbb0;
    void* unkbb4;
    BattleClass15EF20* unkbb8;
    void* unkbbc;
    u8 unkbc0[0xC];
    s32 unkbcc;
    u8 unkbd0[0x28];
    BattleActionData* action_data[36];
    s32 unkc88[2];
    u8 unkc90;
    u8 unkc91[0x3];
    void* unkc94;
    s32 unkc98;
    void* unkc9c;
    void* unkca0;
    s32 unkca4;
    float unkca8;
    u8 unkcac;
    u8 unkcad;
    u8 unkcae;
    u8 unkcaf[0x1];
    s32 unkcb0;
    u8 unkcb4[0xC];
};

/** First 0x24 bytes of BattleClass15FA80: its data ahead of the vtable pointer. */
struct BattleClass15FA80Data
{
    u8 unk00[0x18];
    float unk18;
    u8 unk1c[0x4];
    u8 unk20;
    u8 unk21[0x3];
};

/** Extra base of a few battle effects, with vtable D_15FA80 in main data. */
class BattleClass15FA80 : public BattleClass15FA80Data
{
public:
    BattleClass15FA80()
    {
        unk18 = 0;
        unk20 = 0;
    }

    virtual ~BattleClass15FA80()
    {
    }
};

/** First 0xA0 bytes of BattleClass15EE20: its data ahead of the vtable pointer. */
struct BattleClass15EE20Data
{
    u8 unk460[0x60];
    s32 unk4c0;
    u8 unk4c4[0x1C];
    float unk4e0;
    u8 unk4e4[0xC];
    s8 unk4f0;
    u8 unk4f1[0x2];
    u8 unk4f3;
    u8 unk4f4[0x4];
    s8 unk4f8;
    u8 unk4f9[0x2];
    u8 unk4fb;
    s8 unk4fc;
    u8 unk4fd[0x3];
};

/** Extra base of many battle effects, with vtable D_15EE20 in main data. */
class BattleClass15EE20 : public BattleClass15EE20Data
{
public:
    BattleClass15EE20();

    virtual ~BattleClass15EE20()
    {
    }

    virtual void third_slotC() = 0;

    virtual void third_slot10();
};

/** Battle object with vtable D_15EDC0 in main data. */
class BattleClass15EDC0 : public BattleModelEffect
{
public:
    BattleClass15EDC0()
    {
        unk23c = 0x22;
    }

    virtual ~BattleClass15EDC0()
    {
    }

    u8 unk220[0x10];
    void* unk230;
    s32 unk234;
    s32 unk238;
    s32 unk23c;
};

/** Second base of BattleClass16BE80, starts with both of its flags set. */
struct BattleClass16BE80Part
{
    BattleClass16BE80Part()
    {
        unk478 = 1;
        unk479 = 1;
    }

    u8 unk460[0x18];
    u8 unk478;
    u8 unk479;
    u8 unk47a[0x6];
};

/** Battle object with vtable D_16BE80 in main data. */
class BattleClass16BE80 : public BattleEffect, public BattleClass16BE80Part
{
public:
    virtual ~BattleClass16BE80()
    {
    }

    virtual void update();

    virtual void func_slot3C();

    virtual void func_slot40();
};

/** Battle object with vtable D_15F370 in main data. */
class BattleClass15F370 : public BattleClass16BE80
{
public:
    virtual ~BattleClass15F370();

    virtual void func_slot44();
};

/** Interface that samples a height, with vtable D_15EEE0 in main data. */
class BattleClass15EEE0
{
public:
    virtual float sample_height(LibVector4* position) = 0;
};

/** Interface with vtable D_15EED0 in main data. */
class BattleClass15EED0
{
public:
    virtual s32 func_slot08(const void* value, float* zero_output, float* small_output);
};

/** Battle object that owns a height grid, with vtable D_15EF90 in main data. */
class BattleClass15EF90 : public BattleModelObject, public BattleClass15EEE0, public BattleClass15EED0
{
public:
    BattleClass15EF90();

    virtual ~BattleClass15EF90();

    virtual void update();

    /**
     * @brief Sample the height grid.
     * @param position Point to sample at.
     * @return Height at the point; 0 without a grid.
     */
    virtual float sample_height(LibVector4* position)
    {
        float result = 0.0f;

        if (unk194 != 0)
        {
            result = lib_height_grid_sample(unk194, position);
        }

        return result;
    }

    virtual s32 func_slot08(const void* value, float* zero_output, float* small_output);

    virtual void func_slot14();

    u8 unkd8[0xA4];
    void* unk17c;
    BattleObject* unk180;
    void* unk184;
    BattleObject* unk188;
    void* unk18c;
    u8 unk190[0x4];
    LibHeightGridTransform* unk194;
    u8 unk198[0x54];
    s32 unk1ec;
    u8 unk1f0;
    s8 unk1f1;
};

/** Entry of BattleClass15F0B0. */
struct BattleClass15F0B0Entry
{
    FieldVec4A unk00;
    FieldVec4A unk10[4];
    u8 unk50[0x10];
};

/** Extra base of BattleClass15F060, with vtable D_15F0B0 in main data. */
class BattleClass15F0B0
{
public:
    BattleClass15F0B0()
    {
    }

    u8 unk00[0x20];
    BattleClass15F0B0Entry unk20[2];
    s32 unke0;

    virtual void update();
};

/** Battle object with vtable D_15F060 in main data. */
class BattleClass15F060 : public BattleClass15EF90, public BattleClass15F0B0
{
public:
    /**
     * @brief Create the object for a battle stage.
     * @param stage Number of the stage.
     */
    BattleClass15F060(s32 stage) : stage(stage)
    {
    }

    virtual ~BattleClass15F060();

    virtual void update();

    virtual void func_slot14();

    s32 stage;
    u8 unk2f4[0xC];
};

/** First 0x1C bytes of BattleClass15EEC0: its data ahead of the vtable pointer. */
struct BattleClass15EEC0Data
{
    u8 unk00[0x1C];
};

/** Extra base of BattleClass15F0C0, with vtable D_15EEC0 in main data. */
class BattleClass15EEC0 : public BattleClass15EEC0Data
{
public:
    /** @brief Nothing to do here. */
    virtual void func_slot08()
    {
    }
};

/** Battle effect with vtable D_15F0C0 in main data. */
class BattleClass15F0C0 : public BattleEffect, public BattleClass15EEC0
{
public:
    virtual ~BattleClass15F0C0();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual s32 func_slot0C();

    float unk480;
    u8 unk484[0x3C];
    FieldVec4A unk4c0;
};

/** Battle effect with vtable D_15F2F0 in main data. */
class BattleClass15F2F0 : public BattleClass15F0C0
{
public:
    BattleClass15F2F0();

    /** @brief Free the owned array and leave the global table of these effects. */
    virtual ~BattleClass15F2F0();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    u8 unk4d0[0x18];
    u8* unk4e8;
    u8 unk4ec[0x4];
    float unk4f0;
    float unk4f4;
    s32 unk4f8;
};

/** Battle effect with vtable D_15F270 in main data. */
class BattleClass15F270 : public BattleClass15F2F0
{
public:
    BattleClass15F270()
    {
        unk4f0 = -1.0f;
        unk4f4 = -1.0f;
        unk4f8 = 0;
    }

    virtual ~BattleClass15F270();

    virtual void update();

    virtual s32 func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void owned_slot1C();
};

/** Battle object with vtable D_15F530 in main data. */
class BattleClass15F530 : public BattleClass16BE80
{
public:
    BattleClass15F530()
    {
        unk484 = 0;
        unk488 = 0;
        unk490 = 0;
        unk4a0 = 0;
        unk4a1 = 0;
        unk4a2 = 1;
        unk4b0 = 0;
        unk4ac = 0;
        unk49c = 0;
        unk480 = 0;
        unk498 = 0;
        unk4a3 = 0;
        unk4a4 = 0;
    }

    virtual ~BattleClass15F530();

    virtual void update();

    virtual void func_slot44();

    virtual void owner_slot0C();

    void* unk480;
    void* unk484;
    s32 unk488;
    s32 unk48c;
    s32 unk490;
    s32 unk494;
    s32 unk498;
    void* unk49c;
    u8 unk4a0;
    u8 unk4a1;
    u8 unk4a2;
    u8 unk4a3;
    u8 unk4a4;
    u8 unk4a5[0x3];
    float unk4a8;
    s32 unk4ac;
    void* unk4b0;
    u8 unk4b4[0xC];
};

/** Battle object with vtable D_15F660 in main data. */
class BattlePlayerActor : public BattleActor
{
public:
    BattlePlayerActor();

    virtual ~BattlePlayerActor();

    virtual void update();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot30(void* value0);

    virtual void func_slot34(s32 value0, BattleActor* value1, const FieldVec4A* value2);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot3C(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slot44(BattleActor* value0, s32 value1, s32 value2);

    virtual s32 func_slot48();

    virtual s32 func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual u8 func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual s32 func_slot68(s32 value0);

    virtual s32 func_slot6C(s32 value0);

    virtual s32 func_slot70(s32 value0);

    virtual s32 func_slot74();

    virtual void func_slot78(s32 value0);

    virtual s32 func_slot7C();

    virtual void func_slot80();

    virtual float func_slot84(s32 value0);

    virtual s32 func_slot88(s32 value0, void* value1);

    virtual s32 func_slot8C();

    virtual s32 func_slot90(s32 value0);

    virtual s32 func_slot94(s32 value0);

    virtual s32 func_slot98();

    virtual s32 func_slot9C();

    virtual s32 func_slotA0();

    virtual s32 func_slotA4();

    virtual s32 func_slotA8();

    virtual s32 func_slotAC();

    virtual s32 func_slotB0();

    virtual s32 func_slotB4();

    virtual s32 func_slotB8();

    virtual s32 func_slotBC();

    virtual s32 func_slotC0();

    virtual s32 func_slotC4();

    virtual s32 func_slotC8();

    virtual s32 func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110(u8 value0, u8 value1);

    float unkcc0;
    s32 unkcc4;
    float unkcc8;
    float unkccc;
    u8 unkcd0;
    u8 unkcd1;
    u8 unkcd2;
    u8 unkcd3;
    u8 unkcd4;
    u8 unkcd5;
    u8 unkcd6;
    u8 unkcd7;
    u8 unkcd8;
    u8 unkcd9;
    u8 unkcda;
    u8 unkcdb;
    u8 unkcdc;
    u8 unkcdd;
    u8 unkcde;
    u8 unkcdf;
    u8 unkce0;
    u8 unkce1;
    u8 unkce2;
    u8 unkce3;
    u8 unkce4;
    u8 unkce5;
    u8 unkce6;
    u8 unkce7;
    s8 unkce8;
    s8 unkce9;
    s8 unkcea;
    s8 unkceb;
    u8 unkcec;
    s8 unkced;
    s8 unkcee;
    u8 unkcef[0x1];
    s16 unkcf0;
    u8 unkcf2[0x12];
    s32 unkd04[11];
    s32 unkd30;
    s32 unkd34;
    s32 unkd38;
    u8 unkd3c[0x4];
    FieldVec4A unkd40;
    void* unkd50;
    s32 unkd54;
    LibCharacterEquipment* equipment;
    s32 unkd5c[6];
    s32 unkd74[6];
    s32 unkd8c[6];
    BattleIndexedData unkda4[6];
    s32 unkdd4;
    s32 unkdd8;
    s32 unkddc;
    void* unkde0;
    s16 unkde4;
    s16 unkde6;
    s32 unkde8;
    u8 unkdec[0x20];
    s32 unke0c;
    s32 unke10;
    s32 unke14;
    u8 unke18[0x1F28];
    float unk2d40[36];
    float unk2dd0;
    float unk2dd4;
    float unk2dd8;
    s32 unk2ddc[11];
    s32 unk2e08;
    s32 unk2e0c;
    s32 unk2e10;
    s32 unk2e14;
    u8 unk2e18;
    u8 unk2e19;
    u8 unk2e1a;
    u8 unk2e1b[0x1];
    u8 unk2e1c;
    u8 unk2e1d;
    u8 unk2e1e;
    u8 unk2e1f;
    u8 unk2e20;
    u8 unk2e21[0x1];
    u8 unk2e22;
    u8 unk2e23;
    u8 unk2e24;
    u8 unk2e25;
    u8 unk2e26[0x2];
    float unk2e28;
    float unk2e2c;
    float unk2e30;
    u8 unk2e34[0x4];
    float unk2e38;
    float unk2e3c;
    float unk2e40;
    u8 unk2e44;
    u8 unk2e45;
    u8 unk2e46[0x2];
    void* unk2e48;
    s32 unk2e4c;
    u8 unk2e50;
    u8 unk2e51;
    u8 unk2e52[0x2];
    s32 unk2e54;
    void* unk2e58;
    u8 unk2e5c[0x4];
    FieldVec4A unk2e60;
    float unk2e70;
    s32 unk2e74;
    float unk2e78;
    float unk2e7c;
    s32 unk2e80;
    float unk2e84;
    u8 unk2e88;
    u8 unk2e89;
    u8 unk2e8a;
    u8 unk2e8b;
    u8 unk2e8c;
    u8 unk2e8d;
    s16 unk2e8e;
    s16 unk2e90;
    s16 unk2e92;
    s16 unk2e94;
    u8 unk2e96;
    u8 unk2e97;
    u8 unk2e98;
    u8 unk2e99;
    u8 unk2e9a;
    u8 unk2e9b[0x1];
    void* unk2e9c;
    void* unk2ea0;
    void* unk2ea4;
    u8 unk2ea8;
    u8 unk2ea9;
    u8 unk2eaa;
    u8 unk2eab[0x1];
    s16 unk2eac;
    s16 unk2eae;
    u8 unk2eb0;
    u8 unk2eb1;
    u8 unk2eb2;
    u8 unk2eb3;
    u8 unk2eb4;
    u8 unk2eb5;
    u8 unk2eb6;
    u8 unk2eb7;
    u8 unk2eb8;
    u8 unk2eb9[0x7];
};

/** Battle object with vtable D_15F780 in main data. */
class BattleEnemyActor : public BattleActor
{
public:
    BattleEnemyActor();

    virtual ~BattleEnemyActor()
    {
    }

    virtual void update();

    virtual void func_slot28();

    virtual void func_slot30(void* value0);

    virtual void func_slot34(s32 value0, BattleActor* value1, const FieldVec4A* value2);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot3C(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slot44(BattleActor* value0, s32 value1, s32 value2);

    virtual s32 func_slot48();

    virtual s32 func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual u8 func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual s32 func_slot68(s32 value0);

    virtual s32 func_slot6C(s32 value0);

    virtual s32 func_slot70(s32 value0);

    virtual s32 func_slot74();

    virtual void func_slot78(s32 value0);

    virtual s32 func_slot7C();

    virtual void func_slot80();

    virtual float func_slot84(s32 value0);

    virtual s32 func_slot88(s32 value0, void* value1);

    virtual s32 func_slot8C();

    virtual s32 func_slot90(s32 value0);

    virtual s32 func_slot94(s32 value0);

    virtual s32 func_slot98();

    virtual s32 func_slot9C();

    virtual s32 func_slotA0();

    virtual s32 func_slotA4();

    virtual s32 func_slotA8();

    virtual s32 func_slotAC();

    virtual s32 func_slotB0();

    virtual s32 func_slotB4();

    virtual s32 func_slotB8();

    virtual s32 func_slotBC();

    virtual s32 func_slotC0();

    virtual s32 func_slotC4();

    virtual s32 func_slotC8();

    virtual s32 func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    // TODO: The parameter list is inferred from the callers.
    virtual void func_slot128();

    // TODO: The parameter list is inferred from the callers.
    virtual void func_slot12C(s32 value0);

    // TODO: The parameter list is inferred from the callers.
    virtual void func_slot130();

    virtual void func_slot134();

    virtual void func_slot138();

    virtual void func_slot13C();

    virtual void func_slot140(s32 value0, s32 value1);

    virtual void func_slot144();

    BattleIndexedData unkcc0;
    s32 unkcc8;
    s32 unkccc[16];
    float unkd0c;
    float unkd10;
    s32 unkd14;
    u8 unkd18;
    u8 unkd19[0x3];
    u16 unkd1c;
    u8 unkd1e[0x1DA];
    s32 unkef8[3];
    s32 unkf04;
    s32 unkf08;
    u8 unkf0c;
    u8 unkf0d;
    u8 unkf0e;
    u8 unkf0f;
    u8 unkf10;
    s8 unkf11;
    s8 unkf12;
    u8 unkf13;
    u8 unkf14;
    u8 unkf15;
    u8 unkf16;
    u8 unkf17;
    u8 unkf18;
    u8 unkf19[0x3];
    void* unkf1c;
    s32 unkf20;
    s32 unkf24;
    s32 unkf28;
    s32 unkf2c;
    u8 unkf30;
    u8 unkf31;
    u8 unkf32;
    u8 unkf33[0x1EE9];
    s32 unk2e1c;
    s32 unk2e20;
    s32 unk2e24;
    s32 unk2e28;
    s32 unk2e2c;
    u8 unk2e30[0x18];
    float unk2e48[36];
    float unk2ed8;
    float unk2edc;
    s32 unk2ee0[11];
    s32 unk2f0c;
    u8 unk2f10;
    u8 unk2f11;
    u8 unk2f12;
    u8 unk2f13;
    u8 unk2f14;
    u8 unk2f15;
    u8 unk2f16;
    u8 unk2f17;
    u8 unk2f18;
    u8 unk2f19;
    u8 unk2f1a;
    u8 unk2f1b[0x1];
    void* unk2f1c;
    u8 unk2f20;
    u8 unk2f21;
    u8 unk2f22[0x2];
    s32 unk2f24;
    u8 unk2f28[0x8];
    FieldVec4A unk2f30;
    float unk2f40;
    float unk2f44;
    float unk2f48;
    float unk2f4c;
    float unk2f50;
    float unk2f54;
    float unk2f58;
    s32 unk2f5c;
    s32 unk2f60;
    s16 unk2f64;
    s16 unk2f66;
    s16 unk2f68;
    s16 unk2f6a;
    s16 unk2f6c;
    s16 unk2f6e;
    s16 unk2f70;
    s16 unk2f72;
    s16 unk2f74;
    u8 unk2f76[0x2];
    float unk2f78;
    s16 unk2f7c;
    s16 unk2f7e;
    s16 unk2f80;
    s16 unk2f82;
    u8 unk2f84[0xC];
};

/** Battle object with vtable D_15FA10 in main data. */
class BattleClass15FA10 : public BattleEffect
{
public:
    BattleClass15FA10()
    {
        unk460 = 0;
    }

    virtual ~BattleClass15FA10();

    virtual void update();

    u8 unk460;
    u8 unk461[0xF];
};

/** Battle object with vtable D_15FA90 in main data. */
class BattleClass15FA90 : public BattleEffect
{
public:
    BattleClass15FA90()
    {
        unk460 = 0;
        unk470 = 0;
        unk471 = 0;
    }

    virtual ~BattleClass15FA90();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    void* unk460;
    s32 unk464;
    float unk468;
    float unk46c;
    u8 unk470;
    u8 unk471;
    u8 unk472[0xE];
};

/** Battle object with vtable D_15FAF0 in main data. */
class BattleClass15FAF0 : public BattlePlayerActor
{
public:
    virtual ~BattleClass15FAF0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot30(void* value0);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slot54();

    virtual void func_slot5C();

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleClass170160> unk2ec0;
    u8 unk2ecc[0x1C];
    s16 unk2ee8;
    u8 unk2eea[0x6];
    BattleEffectHandle<BattleClass170160> unk2ef0;
    float unk2efc;
    u8 unk2f00[0xC];
    void* unk2f0c;
    void* unk2f10;
    s32 unk2f14;
    s32 unk2f18;
    s32 unk2f1c;
    BattleEffect* unk2f20;
    BattleEffect* unk2f24;
    void* unk2f28[8];
    u8 unk2f48;
    u8 unk2f49;
    u8 unk2f4a[0x6];
};

/** Battle object with vtable D_15FC10 in main data. */
class BattleClass15FC10 : public BattleEffect
{
public:
    BattleClass15FC10()
    {
        unk39a = 2;
        unk350 = 6.0f;
        unk468 = 0;
    }

    virtual ~BattleClass15FC10();

    virtual void update();

    virtual void owner_slot28();

    void* unk460;
    float unk464;
    u8 unk468;
    u8 unk469[0x7];
};

/** Battle object with vtable D_170160 in main data. */
class BattleClass170160 : public BattleEffect
{
public:
    BattleClass170160();

    virtual ~BattleClass170160()
    {
    }

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void owner_slot18();

    u8 unk460[0x1C];
    float unk47c;
    float unk480;
    u8 unk484[0x1];
    u8 unk485;
    u8 unk486;
    u8 unk487[0x49];
    float unk4d0;
    u8 unk4d4[0x24];
    float unk4f8;
    u8 unk4fc[0x74];
    float unk570;
    u8 unk574[0x7C];
    s32 unk5f0;
    u8 unk5f4;
    u8 unk5f5;
    u8 unk5f6;
    u8 unk5f7[0x1];
    u8 unk5f8;
    u8 unk5f9;
    u8 unk5fa[0x6];
};

/** Battle object with vtable D_15FC70 in main data. */
class BattleClass15FC70 : public BattleClass170160
{
public:
    BattleClass15FC70()
    {
        unk608 = 0;
        unk60c = 0;
        unk614 = 0;
    }

    virtual ~BattleClass15FC70();

    virtual void update();

    virtual void func_slot1C();

    s32 unk600;
    s32 unk604;
    s32 unk608;
    s32 unk60c;
    s32 unk610;
    u8 unk614;
    u8 unk615[0xB];
};

/** Battle object with vtable D_15FCE0 in main data. */
class BattleClass15FCE0 : public BattleEffect
{
public:
    BattleClass15FCE0()
    {
        unk504 = 0;
    }

    virtual ~BattleClass15FCE0();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    void* unk470;
    void* unk474;
    float unk478;
    u8 unk47c;
    u8 unk47d[0x73];
    s32 unk4f0;
    s32 unk4f4;
    float unk4f8;
    u8 unk4fc[0x8];
    u8 unk504;
    u8 unk505[0xB];
};

/** Battle object with vtable D_15FD70 in main data. */
class BattleClass15FD70 : public BattleEffect
{
public:
    BattleClass15FD70()
    {
        unk36c = 0;
        unk488 = 0;
        unk498 = 6.2831855f * battle_random_fraction();
        unk490 = 20.0f;
        unk49c = 0;
        unk49d = 1;
        unk49e = 0;
        unk49f = 0;
        unk4a0 = 0;
    }

    virtual ~BattleClass15FD70();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    FieldVec4A unk470;
    void* unk480;
    void* unk484;
    void* unk488;
    float unk48c;
    float unk490;
    float unk494;
    float unk498;
    u8 unk49c;
    u8 unk49d;
    u8 unk49e;
    u8 unk49f;
    u8 unk4a0;
    u8 unk4a1[0xF];
};

/** Battle object with vtable D_15FDD0 in main data. */
class BattleClass15FDD0 : public BattlePlayerActor
{
public:
    virtual ~BattleClass15FDD0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleEffect> unk2ec0;
    u8 unk2ecc[0x24];
    FieldVec4A unk2ef0;
    FieldVec4A unk2f00;
    float unk2f10;
    float unk2f14;
    float unk2f18;
    s32 unk2f1c;
    void* unk2f20;
    void* unk2f24;
    s32 unk2f28;
    u8 unk2f2c;
    u8 unk2f2d[0x3];
};

/** Battle object with vtable D_15FEF0 in main data. */
class BattleClass15FEF0 : public BattleClass170160
{
public:
    BattleClass15FEF0()
    {
        unk600 = 0;
        unk604 = 0;
        unk608 = 0;
    }

    virtual ~BattleClass15FEF0();

    virtual void update();

    virtual void owner_slot18();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void owner_slot1C();

    virtual void owner_slot20();

    void* unk600;
    BattleActor* unk604;
    u8 unk608;
    u8 unk609[0x7];
};

/** Battle object with vtable D_15FF60 in main data. */
class BattleClass15FF60 : public BattleEffect
{
public:
    BattleClass15FF60()
    {
        unk36c = 0;
        unk464 = 0;
        unk470 = 0;
    }

    virtual ~BattleClass15FF60();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot18();

    void* unk460;
    BattleEffect* unk464;
    void* unk468;
    void* unk46c;
    u8 unk470;
    u8 unk471[0xF];
};

/** Battle object with vtable D_15FFD0 in main data. */
class BattleClass15FFD0 : public BattleEffect
{
public:
    BattleClass15FFD0()
    {
        unk36d = 0;
        unk4b0 = 0;
        unk470[0] = 0;
        unk470[1] = 0;
        unk470[2] = 0;
        unk350 = 20.0f;
    }

    virtual ~BattleClass15FFD0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual void owner_slot18();

    virtual void owner_slot14();

    s32 unk460;
    s32 unk464;
    s32 unk468;
    void* unk46c;
    BattleObject* unk470[3];
    u8 unk47c[0x4];
    FieldVec4A unk480;
    FieldVec4A unk490;
    FieldVec4A unk4a0;
    u8 unk4b0;
    u8 unk4b1[0xF];
};

/** Battle object with vtable D_160040 in main data. */
class BattleClass160040 : public BattleClass170160
{
public:
    BattleClass160040()
    {
        unk610 = 0;
    }

    virtual ~BattleClass160040();

    virtual void update();

    virtual void owner_slot18();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    u8 unk600[0x10];
    void* unk610;
    u8 unk614[0xC];
};

/** Battle object with vtable D_1600B0 in main data. */
class BattleClass1600B0 : public BattleEffect, public BattleClass15FA80
{
public:
    BattleClass1600B0()
    {
        unk36c = 0;
        unk18 = 35.0f;
    }

    virtual ~BattleClass1600B0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    u8 unk488[0x8];
};

/** Battle object with vtable D_160130 in main data. */
class BattleClass160130 : public BattleEffect, public BattleClass15FA80
{
public:
    BattleClass160130()
    {
        unk36c = 0;
        unk4a0 = 0;
    }

    virtual ~BattleClass160130();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    u8 unk488[0x8];
    FieldVec4A unk490;
    void* unk4a0;
    u8 unk4a4[0xC];
};

/** Battle object with vtable D_1601A0 in main data. */
class BattleClass1601A0 : public BattleModelEffect, public BattleClass15FA80
{
public:
    BattleClass1601A0()
    {
        unk36c = 0;
        unk250 = 0;
        unk254 = 0;
    }

    virtual ~BattleClass1601A0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    u8 unk248[0x8];
    float unk250;
    u8 unk254;
    u8 unk255[0xB];
};

/** Battle object with vtable D_160210 in main data. */
class BattleClass160210 : public BattleEffect
{
public:
    BattleClass160210()
    {
        unk468 = 3.0f;
        unk46c = 0;
    }

    virtual ~BattleClass160210();

    virtual void update();

    virtual void owner_slot28();

    virtual void owner_slot18();

    s32 unk460;
    u8 unk464[0x4];
    float unk468;
    u8 unk46c;
    u8 unk46d[0x3];
};

/** Battle object with vtable D_160280 in main data. */
class BattleClass160280 : public BattleEffect
{
public:
    virtual ~BattleClass160280();

    virtual void update();
};

/** Battle object with vtable D_1602E0 in main data. */
class BattleClass1602E0 : public BattleEffect
{
public:
    BattleClass1602E0()
    {
        unk36c = 0;
    }

    virtual ~BattleClass1602E0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot18();

    void* unk460;
    u8 unk464[0x3C];
    s32 unk4a0;
    u8 unk4a4[0xC];
};

/** Battle object with vtable D_160350 in main data. */
class BattleClass160350 : public BattlePlayerActor
{
public:
    virtual ~BattleClass160350();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleClass170160> unk2ec0;
    u8 unk2ecc[0x24];
    s32 unk2ef0;
    s32 unk2ef4;
    void* unk2ef8;
    s16 unk2efc;
    s16 unk2efe;
    s32 unk2f00;
    u8 unk2f04[0x6C];
    void* unk2f70;
    s16 unk2f74;
    s16 unk2f76;
    s32 unk2f78;
    void* unk2f7c;
    s16 unk2f80;
    s16 unk2f82;
    s32 unk2f84;
    void* unk2f88;
    s16 unk2f8c;
    s16 unk2f8e;
    s32 unk2f90;
    void* unk2f94;
    s16 unk2f98;
    s16 unk2f9a;
    s32 unk2f9c;
    void* unk2fa0;
    s16 unk2fa4;
    s16 unk2fa6;
    s32 unk2fa8;
    u8 unk2fac[0x4];
    FieldVec4A unk2fb0;
    float unk2fc0;
    float unk2fc4;
    float unk2fc8;
    float unk2fcc;
    s32 unk2fd0;
    float unk2fd4;
    float unk2fd8;
    u8 unk2fdc;
    u8 unk2fdd;
    u8 unk2fde;
    u8 unk2fdf[0x1];
    u8 unk2fe0;
    u8 unk2fe1;
    u8 unk2fe2[0x2];
    float unk2fe4;
    void* unk2fe8[2];
};

/** Battle object with vtable D_160470 in main data. */
class BattleClass160470 : public BattleEffect
{
public:
    BattleClass160470()
    {
        unk470 = 0;
        unk471 = 0;
        unk350 = 5.0f;
    }

    virtual ~BattleClass160470();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    s32 unk460;
    void* unk464;
    void* unk468;
    void* unk46c;
    u8 unk470;
    u8 unk471;
    u8 unk472[0xE];
};

/** Battle object with vtable D_1701D0 in main data. */
class BattleClass1701D0 : public BattleEffect, public BattleClass15EE20
{
public:
    virtual ~BattleClass1701D0()
    {
    }

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void third_slotC();

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    virtual void owner_slot24();

    virtual void third_slot28();

    u8 unk504[0xC];
};

/** Battle object with vtable D_1604D0 in main data. */
class BattleClass1604D0 : public BattleClass1701D0
{
public:
    BattleClass1604D0()
    {
        unk520 = 0;
        unk524 = 0;
    }

    virtual ~BattleClass1604D0();

    virtual void owner_slot20();

    virtual void third_slot10();

    u8 unk510[0x10];
    s32 unk520;
    s8 unk524;
    u8 unk525[0xB];
};

/** Battle object with vtable D_160560 in main data. */
class BattleClass160560 : public BattleEffect
{
public:
    BattleClass160560()
    {
        unk36c = 0;
        unk48c = 0;
        unk490 = 0;

        for (s32 i = 0; i < 9; i++)
        {
            unk494[i] = 0;
        }
    }

    virtual ~BattleClass160560();

    virtual void update();

    virtual void owner_slot28();

    void* unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    s32 unk488;
    void* unk48c;
    void* unk490;
    void* unk494[9];
    u8 unk4b8[0x8];
};

/** Battle object with vtable D_170260 in main data. */
class BattleClass170260 : public BattleModelEffect, public BattleClass15EE20
{
public:
    virtual ~BattleClass170260()
    {
    }

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    virtual void third_slotC();

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    virtual void owner_slot24();

    virtual void third_slot28();

    u8 unk2c4[0xC];
};

/** Members of BattleClass162048 in front of its vtable pointer. */
struct BattleClass162048Data
{
    void* unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    float unk18;
};

/** Settings in front of some battle effects, with vtable D_162048 in main data. */
class BattleClass162048 : public BattleClass162048Data
{
public:
    BattleClass162048()
    {
        unk04 = 0;
        unk05 = 0;
        unk06 = 0;
        unk07 = 0;
        unk08 = -1;
        unk14 = 0;
        unk18 = 3.4028235e38f;
    }

    virtual s32 func_slot08(void* object) = 0;
};

/** Battle effect with settings in front, with vtable D_161FA0 in main data. */
class BattleClass161FA0 : public BattleClass162048, public BattleClass170260
{
public:
    virtual s32 func_slot08(void* object);

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    virtual ~BattleClass161FA0()
    {
    }
};

/** BattleClass161FA0 with a different last value, with vtable D_164DB0 in main data. */
class BattleClass164DB0 : public BattleClass161FA0
{
public:
    BattleClass164DB0()
    {
        unk2f0 = -16.0f;
    }

    virtual ~BattleClass164DB0();

    virtual void update();

    float unk2f0;
    u8 unk2f4[0xC];
};

/** Battle effect with settings in front, with vtable D_161EF0 in main data. */
class BattleClass161EF0 : public BattleClass162048, public BattleClass1701D0
{
public:
    virtual s32 func_slot08(void* object);

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    virtual ~BattleClass161EF0();
};

/** Battle object with vtable D_1605C0 in main data. */
class BattleClass1605C0 : public BattleClass170260
{
public:
    virtual ~BattleClass1605C0();

    virtual void owner_slot18();

    u8 unk2d0[0x10];
};

/** Battle object with vtable D_160650 in main data. */
class BattleClass160650 : public BattleEffect
{
public:
    virtual ~BattleClass160650();

    virtual void update();

    virtual void owner_slot18();

    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
    u8 unk478[0x28];
    s32 unk4a0;
    u8 unk4a4;
    u8 unk4a5[0xB];
};

/** Battle object with vtable D_1606C0 in main data. */
class BattleClass1606C0 : public BattleClass170260
{
public:
    virtual ~BattleClass1606C0();

    virtual void update();

    virtual void owner_slot18();
};

/** Battle object with vtable D_160750 in main data. */
class BattleClass160750 : public BattleEffect
{
public:
    BattleClass160750()
    {
        unk36c = 0;
        unk464 = 0;
        unk350 = 8.0f;
    }

    virtual ~BattleClass160750();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    void* unk460;
    u8 unk464;
    u8 unk465[0xB];
};

/** Battle object with vtable D_1607B0 in main data. */
class BattleClass1607B0 : public BattlePlayerActor
{
public:
    virtual ~BattleClass1607B0();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleEffect> unk2ec0;
    s32 unk2ecc;
    u8 unk2ed0[0x20];
    void* unk2ef0;
    s16 unk2ef4;
    s16 unk2ef6;
    s32 unk2ef8;
    void* unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
    void* unk2f08;
    s16 unk2f0c;
    s16 unk2f0e;
    s32 unk2f10;
    void* unk2f14;
    s16 unk2f18;
    s16 unk2f1a;
    s32 unk2f1c;
    u8 unk2f20[0x10];
    FieldVec4A unk2f30;
    float unk2f40;
    float unk2f44;
    float unk2f48;
    u8 unk2f4c[0x4];
    float unk2f50;
    u8 unk2f54;
    u8 unk2f55;
    u8 unk2f56[0xA];
};

/** Battle object with vtable D_1608D0 in main data. */
class BattleClass1608D0 : public BattleEffect
{
public:
    BattleClass1608D0()
    {
        unk36c = 0;
    }

    virtual ~BattleClass1608D0();

    virtual void update();
};

/** Battle object with vtable D_160930 in main data. */
class BattleClass160930 : public BattleEffect
{
public:
    BattleClass160930()
    {
        unk36c = 0;
        unk474 = 0;
        unk478 = 0;
        unk480 = 0;
        unk481 = 0;
    }

    virtual ~BattleClass160930();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual void owner_slot18();

    void* unk460;
    void* unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    float unk474;
    float unk478;
    float unk47c;
    u8 unk480;
    u8 unk481;
    u8 unk482[0xE];
};

/** Battle object with vtable D_1609A0 in main data. */
class BattleClass1609A0 : public BattleClass170160
{
public:
    virtual ~BattleClass1609A0();

    virtual void update();

    u8 unk600[0x10];
};

/** Battle object with vtable D_160A10 in main data. */
class BattleClass160A10 : public BattleClass170260
{
public:
    BattleClass160A10()
    {
        unk2d0 = 0;
        unk2d4 = 0;
        unk2dc = 0;
    }

    virtual ~BattleClass160A10();

    virtual void update();

    void* unk2d0;
    void* unk2d4;
    s32 unk2d8;
    u8 unk2dc;
    u8 unk2dd[0x3];
};

/** Battle object with vtable D_160AA0 in main data. */
class BattleClass160AA0 : public BattleClass1701D0
{
public:
    BattleClass160AA0()
    {
        unk510 = 0;
    }

    virtual ~BattleClass160AA0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot18();

    void* unk510;
    float unk514;
    u8 unk518[0x8];
};

/** Battle object with vtable D_160B30 in main data. */
class BattleClass160B30 : public BattleEffect
{
public:
    BattleClass160B30()
    {
        unk36c = 0;
        unk478 = 0.0f;
        unk48c = 0;
        unk48d = 0;
    }

    virtual ~BattleClass160B30();

    virtual void update();

    FieldVec4A unk460;
    s32 unk470;
    s32 unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    u8 unk488[0x4];
    u8 unk48c;
    u8 unk48d;
    u8 unk48e;
    u8 unk48f[0x1];
};

/** Battle object with vtable D_160B90 in main data. */
class BattleClass160B90 : public BattleEffect
{
public:
    virtual ~BattleClass160B90();

    virtual void update();

    virtual void func_slot1C();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    void* unk460;
    void* unk464;
    void* unk468;
    float unk46c;
};

/** Battle object with vtable D_160BF0 in main data. */
class BattleClass160BF0 : public BattleEffect
{
public:
    BattleClass160BF0()
    {
        unk36c = 0;
        unk470 = 0;
        unk478 = 0;
        unk479 = 0;
    }

    virtual ~BattleClass160BF0();

    virtual void update();

    virtual void owner_slot28();

    virtual void owner_slot18();

    u8 unk460[0x10];
    void* unk470;
    u8 unk474[0x4];
    u8 unk478;
    u8 unk479;
    u8 unk47a[0x6];
};

/** Battle object with vtable D_160C60 in main data. */
class BattleClass160C60 : public BattleEffect
{
public:
    BattleClass160C60()
    {
        unk36c = 0;
        unk460 = 0;
        unk464 = 0;
        unk46c = 0;
    }

    virtual ~BattleClass160C60();

    virtual void update();

    void* unk460;
    void* unk464;
    float unk468;
    u8 unk46c;
    u8 unk46d[0x3];
};

/** Battle object with vtable D_160CC0 in main data. */
class BattleClass160CC0 : public BattlePlayerActor
{
public:
    virtual ~BattleClass160CC0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot5C();

    virtual void func_slotDC();

    virtual void func_slotEC();

    virtual void func_slotF4();

    virtual void func_slotF8();

    BattleEffectHandle<BattleEffect> unk2ec0;
    u8 unk2ecc[0x24];
    FieldVec4A unk2ef0;
    FieldVec4A unk2f00;
    float unk2f10;
    u8 unk2f14[0xC];
    u8 unk2f20;
    u8 unk2f21[0x3];
    float unk2f24;
    BattleEffectHandle<BattleEffect> unk2f28;
    BattleEffectHandle<BattleEffect> unk2f34;
    BattleEffectHandle<BattleEffect> unk2f40[4];
    FieldVec4A unk2f70;
    void* unk2f80;
    s32 unk2f84;
    u8 unk2f88;
    u8 unk2f89;
    u8 unk2f8a;
    u8 unk2f8b;
    u8 unk2f8c[0x4];
};

/** Battle object with vtable D_160DE0 in main data. */
class BattleClass160DE0 : public BattleEffect
{
public:
    BattleClass160DE0()
    {
        unk36c = 0;
    }

    virtual ~BattleClass160DE0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual void owner_slot18();

    void* unk460;
    void* unk464;
    void* unk468[3];
    u8 unk474[0xC];
};

/** Battle object with vtable D_160E50 in main data. */
class BattleClass160E50 : public BattleEffect
{
public:
    BattleClass160E50()
    {
        unk464 = 0;
        unk460 = 2.413793f;
        unk478 = 1;
    }

    virtual ~BattleClass160E50();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void owner_slot18();

    float unk460;
    void* unk464;
    s16 unk468;
    s16 unk46a;
    s32 unk46c;
    u8 unk470[0x8];
    u8 unk478;
    u8 unk479[0x7];
};

/** Battle object with vtable D_160EC0 in main data. */
class BattleClass160EC0 : public BattleClass170160
{
public:
    virtual ~BattleClass160EC0();

    virtual void update();
};

/** Battle object with vtable D_160F30 in main data. */
class BattleClass160F30 : public BattleClass170160
{
public:
    BattleClass160F30()
    {
        unk600 = 0;
    }

    virtual ~BattleClass160F30();

    virtual void update();

    virtual void owner_slot18();

    s8 unk600;
    u8 unk601[0xF];
};

/** Battle object with vtable D_160FA0 in main data. */
class BattleClass160FA0 : public BattleClass170160
{
public:
    BattleClass160FA0()
    {
        unk604 = 0;
    }

    virtual ~BattleClass160FA0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot18();

    s32 unk600;
    s32 unk604;
    u8 unk608[0x8];
};

/** Battle object with vtable D_161010 in main data. */
class BattleClass161010 : public BattleEffect
{
public:
    BattleClass161010()
    {
        unk36c = 0;
        unk464[0] = 0;
        unk464[1] = 0;
        unk46c = 0;
        unk470 = 0;
        unk474 = 0;
    }

    virtual ~BattleClass161010();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    void* unk460;
    s32 unk464[2];
    BattleObject* unk46c;
    void* unk470;
    s32 unk474;
    u8 unk478[0x8];
};

/** Battle object with vtable D_161070 in main data. */
class BattleClass161070 : public BattlePlayerActor
{
public:
    virtual ~BattleClass161070();

    virtual void func_slot30(void* value0);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleEffect> unk2ec0;
    u8 unk2ecc[0x24];
    FieldVec4A unk2ef0;
    float unk2f00;
    float unk2f04;
    u8 unk2f08[0x8];
};

/** Battle object with vtable D_161190 in main data. */
class BattleClass161190 : public BattleEffect
{
public:
    virtual ~BattleClass161190();

    virtual void update();

    virtual void func_slot1C();

    void* unk460;
    void* unk464;
    u8 unk468[0x8];
    float unk470;
    u8 unk474[0xC];
};

/** Battle object with vtable D_1611F0 in main data. */
class BattleClass1611F0 : public BattleClass170160
{
public:
    BattleClass1611F0()
    {
        unk5f8 = 0;
    }

    virtual ~BattleClass1611F0();

    virtual void owner_slot18();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_161260 in main data. */
class BattleClass161260 : public BattleClass1701D0
{
public:
    BattleClass161260()
    {
        unk514 = 0;
    }

    virtual ~BattleClass161260();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    s32 unk510;
    float unk514;
    u8 unk518[0x8];
};

/** Battle object with vtable D_1612F0 in main data. */
class BattleClass1612F0 : public BattleEffect
{
public:
    BattleClass1612F0()
    {
        unk36c = 0;
        unk470 = 0;
    }

    virtual ~BattleClass1612F0();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    u8 unk460[0x10];
    void* unk470;
    void* unk474;
    float unk478;
    u8 unk47c[0x4];
};

/** Battle object with vtable D_161350 in main data. */
class BattleClass161350 : public BattlePlayerActor
{
public:
    virtual ~BattleClass161350();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleClass170160> unk2ec0;
    u8 unk2ecc[0x24];
    BattleEffectHandle<BattleClass170160> unk2ef0;
    s32 unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
    u8 unk2f08[0x8];
    FieldVec4A unk2f10;
    FieldVec4A unk2f20;
    u8 unk2f30;
    u8 unk2f31[0xF];
};

/** Battle object with vtable D_161470 in main data. */
class BattleClass161470 : public BattleEffect
{
public:
    BattleClass161470()
    {
        unk36c = 0;
        unk4cc = 0;
        unk4c8 = 0;
        unk468 = 0;
        unk46c = 0;
    }

    virtual ~BattleClass161470();

    virtual void update();

    virtual void func_slot1C();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    FieldVec4A unk470;
    void* unk480;
    void* unk484;
    float unk488;
    u8 unk48c[0x38];
    s32 unk4c4;
    s32 unk4c8;
    s32 unk4cc;
};

/** Vector whose constructor leaves the values alone. */
struct BattlePoint
{
    BattlePoint()
    {
    }

    float values[4];
};

/** Battle object with vtable D_1614D0 in main data. */
class BattleClass1614D0 : public BattleModelEffect
{
public:
    BattleClass1614D0()
    {
        unk36c = 0;
    }

    virtual ~BattleClass1614D0();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    u8 unk220[0x10];
    BattlePoint unk230[3];
};

/** Battle object with vtable D_161530 in main data. */
class BattleClass161530 : public BattlePlayerActor
{
public:
    virtual ~BattleClass161530();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotEC();

    void* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x24];
    BattleEffectHandle<BattleClass170160> unk2ef0;
    BattleEffectHandle<BattleEffect> unk2efc;
    u8 unk2f08[0x8];
};

/** Battle object with vtable D_161650 in main data. */
class BattleClass161650 : public BattleClass1701D0
{
public:
    virtual ~BattleClass161650();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    float unk510;
    u8 unk514;
    u8 unk515[0xB];
};

/** Battle object with vtable D_1616E0 in main data. */
class BattleClass1616E0 : public BattleEffect
{
public:
    virtual ~BattleClass1616E0();

    virtual void update();

    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    u8 unk470;
    u8 unk471[0xF];
};

/** Battle object with vtable D_161740 in main data. */
class BattleClass161740 : public BattleClass1701D0
{
public:
    virtual ~BattleClass161740();

    virtual void owner_slot18();
};

/** Battle object with vtable D_1617D0 in main data. */
class BattleClass1617D0 : public BattlePlayerActor
{
public:
    virtual ~BattleClass1617D0();

    virtual void func_slot30(void* value0);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotEC();

    BattleEffectHandle<BattleClass170160> unk2ec0;
    s32 unk2ecc;
    u8 unk2ed0[0x8];
    void* unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    u8 unk2ee4[0xC];
    FieldVec4A unk2ef0;
    float unk2f00;
    float unk2f04;
    float unk2f08;
    float unk2f0c;
};

/** Battle object with vtable D_1618F0 in main data. */
class BattleClass1618F0 : public BattleClass170160
{
public:
    virtual ~BattleClass1618F0();

    virtual void update();

    void* unk600;
    s32 unk604;
    s32 unk608;
    s32 unk60c;
};

/** Battle object with vtable D_161960 in main data. */
class BattleClass161960 : public BattleClass170160
{
public:
    virtual ~BattleClass161960();

    virtual void update();

    virtual void func_slot1C();

    s32 unk600;
    s32 unk604;
    u8 unk608[0x8];
};

/** Battle object with vtable D_1619D0 in main data. */
class BattleClass1619D0 : public BattleClass170160
{
public:
    BattleClass1619D0()
    {
        unk604 = 0;
        unk608 = 0;
    }

    virtual ~BattleClass1619D0();

    virtual void update();

    virtual void func_slot1C();

    s32 unk600;
    s32 unk604;
    s32 unk608;
    float unk60c;
};

/** Battle object with vtable D_161A40 in main data. */
class BattleClass161A40 : public BattleClass1701D0
{
public:
    BattleClass161A40()
    {
        clear_vector((LibVector4*)&unk530);
        unk518 = 0.0f;
        unk51c = 0;
        unk520 = 0;
        unk540_word = 0;
    }

    virtual ~BattleClass161A40();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot18();

    virtual void owner_slot1C();

    virtual void owner_slot20();

    virtual void third_slot28();

    void* unk510;
    s32 unk514;
    float unk518;
    s32 unk51c;
    s32 unk520;
    u8 unk524[0xC];
    float unk530;
    float unk534;
    float unk538;
    u8 unk53c[0x4];

    union
    {
        s32 unk540_word;
        u8 unk540;
        BattleFlagBits unk540_bits;
    };

    union
    {
        u8 unk544;
        BattleFlagBits unk544_bits;
    };

    s32 unk548;
    s32 unk54c;
    s32 unk550;
    u8 unk554[0xC];
};

/** Battle object with vtable D_161AD0 in main data. */
class BattleClass161AD0 : public BattleEffect
{
public:
    virtual ~BattleClass161AD0();

    virtual void func_slot1C();

    s32 unk460;
    u8 unk464[0xC];
};

/** Battle object with vtable D_161B30 in main data. */
class BattleClass161B30 : public BattlePlayerActor
{
public:
    virtual ~BattleClass161B30();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotEC();

    void* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    BattleEffectHandle<BattleEffect> unk2ecc;
    s32 unk2ed8;
    u8 unk2edc[0x8];
    s32 unk2ee4;
    u8 unk2ee8[0x8];
    BattleEffectHandle<BattleEffect> unk2ef0;
    void* unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
    BattleEffectHandle<BattleEffect> unk2f08;
    BattleEffectHandle<BattleEffect> unk2f14;
    BattleEffectHandle<BattleEffect> unk2f20;
    BattleEffectHandle<BattleEffect> unk2f2c;
    u8 unk2f38[0x8];
    FieldVec4A unk2f40;
    FieldVec4A unk2f50;
    float unk2f60;
    u8 unk2f64[0xC];
};

/** Battle object with vtable D_161C50 in main data. */
class BattleClass161C50 : public BattleEffect
{
public:
    BattleClass161C50()
    {
        unk468[0] = 1.0f;
        unk468[1] = 1.0f;
        unk468[2] = 1.0f;
    }

    virtual ~BattleClass161C50();

    virtual void update();

    virtual void func_slot1C();

    s32 unk460;
    void* unk464;
    float unk468[3];
    u8 unk474[0xC];
};

/** Battle object with vtable D_161CB0 in main data. */
class BattleClass161CB0 : public BattleEnemyActor
{
public:
    BattleClass161CB0();

    virtual ~BattleClass161CB0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    BattleObjectRef<BattleClass170160> unk2f90;
    BattleObjectRef<BattleEffect> unk2fa0;
    FieldVec4A unk2fb0;
    s32 unk2fc0[3];
    u8 unk2fcc[0x4];
};

/** Battle object with vtable D_161E00 in main data. */
class BattleClass161E00 : public BattleEffect
{
public:
    virtual ~BattleClass161E00();

    virtual void owner_slot28();
};

/** Battle object with vtable D_161E60 in main data. */
class BattleClass161E60 : public BattleClass1701D0
{
public:
    BattleClass161E60()
    {
        unk514 = 0;
        unk510 = 0;
    }

    virtual ~BattleClass161E60();

    virtual void owner_slot18();

    virtual void owner_slot20();

    void* unk510;
    s32 unk514;
    u8 unk518[0x8];
};

/** Battle object with vtable D_162060 in main data. */
class BattleClass162060 : public BattleClass1701D0
{
public:
    BattleClass162060()
    {
        unk510 = 0;
    }

    virtual ~BattleClass162060();

    virtual void update();

    virtual void owner_slot1C();

    float unk510;
    u8 unk514[0xC];
};

/** Battle object with vtable D_1700F0 in main data. */
class BattleClass1700F0 : public BattleModelEffect
{
public:
    BattleClass1700F0();

    virtual ~BattleClass1700F0();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    virtual void owner_slot0C();

    virtual void owner_slot20();

    FieldVec4A unk220;
    FieldVec4A unk230;
    void* unk240;
    void* unk244;
    void* unk248;
    void* unk24c;
    void* unk250;
    void* unk254;
    float unk258;
    u8 unk25c[0x8];
    float unk264;
    float unk268;
    float unk26c;
    s32 unk270;
    u8 unk274;
    u8 unk275;
    u8 unk276;
    u8 unk277;
    u8 unk278;
    u8 unk279;
    u8 unk27a[0x6];
};

/** Battle object with vtable D_1620F0 in main data. */
class BattleClass1620F0 : public BattleClass1700F0
{
public:
    BattleClass1620F0()
    {
        unk280 = 0;
    }

    virtual ~BattleClass1620F0();

    virtual void owner_slot20();

    void* unk280;
    u8 unk284[0xC];
};

/** Battle object with vtable D_162160 in main data. */
class BattleClass162160 : public BattleClass170260
{
public:
    BattleClass162160()
    {
        unk2d0 = 0;
    }

    virtual ~BattleClass162160();

    virtual void owner_slot20();

    void* unk2d0;
    s32 unk2d4;
    u8 unk2d8[0x8];
};

/** Battle object with vtable D_1621F0 in main data. */
class BattleClass1621F0 : public BattleClass170260
{
public:
    BattleClass1621F0()
    {
        unk2d4 = 0;
        unk2d0 = 0;
    }

    virtual ~BattleClass1621F0();

    virtual void owner_slot18();

    virtual void owner_slot20();

    void* unk2d0;
    s32 unk2d4;
    u8 unk2d8[0x8];
};

/** Battle object with vtable D_162280 in main data. */
class BattleClass162280 : public BattleEnemyActor
{
public:
    BattleClass162280();

    virtual ~BattleClass162280();

    virtual void func_slot30(void* value0);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleActor> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    FieldVec4A unk2fc0;
    float unk2fd0;
    float unk2fd4;
    float unk2fd8;
    float unk2fdc;
    u8 unk2fe0;
    u8 unk2fe1;
    u8 unk2fe2[0xE];
};

/** Battle object with vtable D_1623D0 in main data. */
class BattleClass1623D0 : public BattleEnemyActor
{
public:
    BattleClass1623D0();

    virtual ~BattleClass1623D0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleClass170160> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleEffect> unk2fc0;
    BattleEffectHandle<BattleEffect> unk2fcc;
    BattleEffectHandle<BattleEffect> unk2fd8;
    BattleEffectHandle<BattleEffect> unk2fe4;
    FieldVec4A unk2ff0;
    FieldVec4A unk3000;
    float unk3010;
    u8 unk3014[0xC];
};

/** Battle object with vtable D_162520 in main data. */
class BattleClass162520 : public BattleEnemyActor
{
public:
    BattleClass162520();

    virtual ~BattleClass162520();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    float unk2fc0;
    u8 unk2fc4[0xC];
    s32 unk2fd0;
    u8 unk2fd4;
    u8 unk2fd5;
    u8 unk2fd6[0xA];
};

/** Battle object with vtable D_162670 in main data. */
class BattleClass162670 : public BattleEnemyActor
{
public:
    BattleClass162670();

    virtual ~BattleClass162670();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleEffect> unk2fc0;
    BattleEffectHandle<BattleEffect> unk2fcc;
    void* unk2fd8[2];
    s32 unk2fe0;
    s32 unk2fe4;
    u8 unk2fe8[0x8];
    FieldVec4A unk2ff0;
    float unk3000;
    float unk3004;
    float unk3008;
    float unk300c;
    u8 unk3010;
    u8 unk3011;
    u8 unk3012;
    u8 unk3013[0xD];
};

/** Battle object with vtable D_1627C0 in main data. */
class BattleClass1627C0 : public BattleEnemyActor
{
public:
    BattleClass1627C0();

    virtual ~BattleClass1627C0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleClass170160> unk2f90;
    BattleEffectHandle<BattleActor> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    void* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
    void* unk2fcc;
    s16 unk2fd0;
    s16 unk2fd2;
    s32 unk2fd4;
    void* unk2fd8;
    s16 unk2fdc;
    s16 unk2fde;
    s32 unk2fe0;
    void* unk2fe4;
    s16 unk2fe8;
    s16 unk2fea;
    s32 unk2fec;
    FieldVec4A unk2ff0;
    u8 unk3000[0x10];
    float unk3010;
    float unk3014;
    float unk3018;
    u8 unk301c[0x4];
    u8 unk3020;
    u8 unk3021;
    u8 unk3022;
    u8 unk3023[0xD];
};

/** Battle object with vtable D_162910 in main data. */
class BattleClass162910 : public BattleEnemyActor
{
public:
    BattleClass162910();

    virtual ~BattleClass162910();

    virtual void func_slot30(void* value0);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    FieldVec4A unk2fc0;
    float unk2fd0;
    float unk2fd4;
    u8 unk2fd8[0x8];
    u8 unk2fe0;
    u8 unk2fe1;
    u8 unk2fe2[0xE];
};

/** Battle object with vtable D_162A60 in main data. */
class BattleClass162A60 : public BattleEnemyActor
{
public:
    BattleClass162A60();

    virtual ~BattleClass162A60();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot5C();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleClass170160> unk2fc0;
    u8 unk2fcc[0x4];
    FieldVec4A unk2fd0;
    void* unk2fe0;
    s32 unk2fe4;
    u8 unk2fe8;
    u8 unk2fe9;
    u8 unk2fea;
    u8 unk2feb;
    u8 unk2fec[0x4];
};

/** Battle object with vtable D_162BB0 in main data. */
class BattleClass162BB0 : public BattleEnemyActor
{
public:
    BattleClass162BB0();

    virtual ~BattleClass162BB0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleClass170160> unk2fc0;
    BattleEffectHandle<BattleEffect> unk2fcc;
    u8 unk2fd8[0x8];
};

/** Battle object with vtable D_162D00 in main data. */
class BattleClass162D00 : public BattleEnemyActor
{
public:
    BattleClass162D00();

    virtual ~BattleClass162D00();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slot54();

    virtual void func_slot5C();

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleEffectHandle<BattleEffect> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    // TODO: The length is what fits before the next member; no loop bound proves it.
    s32 unk2fc0[11];
    void* unk2fec;
    u8 unk2ff0;
    u8 unk2ff1;
    u8 unk2ff2;
    u8 unk2ff3;
    u8 unk2ff4[0xC];
};

/** Battle object with vtable D_162E50 in main data. */
class BattleClass162E50 : public BattleEnemyActor
{
public:
    BattleClass162E50();

    virtual ~BattleClass162E50();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

    u8 unk2f90[0x4];
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    u8 unk2fb4[0xC];
};

/** Battle object with vtable D_162FA0 in main data. */
class BattleClass162FA0 : public BattleEnemyActor
{
public:
    BattleClass162FA0();

    virtual ~BattleClass162FA0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

    BattleObjectRef<BattleClass170160> unk2f90;
};

/** Battle object with vtable D_1630F0 in main data. */
class BattleClass1630F0 : public BattleEnemyActor
{
public:
    BattleClass1630F0();

    virtual ~BattleClass1630F0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_163240 in main data. */
class BattleClass163240 : public BattleEnemyActor
{
public:
    BattleClass163240();

    virtual ~BattleClass163240();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot2C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    void* unk2fb4[6];
    float unk2fcc;
    float unk2fd0;
    BattleObjectRef<BattleClass170160> unk2fd4;
    void* unk2fe4;
    s32 unk2fe8;
    u8 unk2fec[0x4];
    FieldVec4A unk2ff0;
    float unk3000;
    u8 unk3004;
    u8 unk3005[0xB];
};

/** Battle object with vtable D_163390 in main data. */
class BattleClass163390 : public BattleClass1701D0
{
public:
    BattleClass163390()
    {
        unk510 = 0;
        unk514 = 0;
        unk518 = 1;
        unk51c = 0.0f;
        unk520 = 0.0f;
        unk524 = 0;
        unk528 = 0;
        unk52c = 65535.0f;
    }

    virtual ~BattleClass163390();

    virtual void update();

    virtual void owner_slot18();

    virtual void owner_slot20();

    s32 unk510;
    s32 unk514;
    s32 unk518;
    float unk51c;
    float unk520;
    void* unk524;
    s32 unk528;
    float unk52c;
};

/** Battle object with vtable D_163420 in main data. */
class BattleClass163420 : public BattleEnemyActor
{
public:
    BattleClass163420();

    virtual ~BattleClass163420();

    virtual void update();

    virtual void func_slot2C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotE4();

    virtual void func_slotEC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot11C();

    BattleObjectRef<BattleEffect> unk2f90;
    BattleObjectRef<BattleClass170160> unk2fa0;
    BattleObjectRef<BattleClass163390> unk2fb0[2];
    s32 unk2fd0[2];
    void* unk2fd8;
    float unk2fdc;
    s32 unk2fe0;
    float unk2fe4[11];
    void* unk3010;
    s16 unk3014;
    s16 unk3016;
    float unk3018;
    float unk301c;
    float unk3020;
    float unk3024;
    s32 unk3028;
    s32 unk302c;
    void* unk3030;
    u8 unk3034;
    u8 unk3035;
    u8 unk3036;
    u8 unk3037;
    u8 unk3038;
    u8 unk3039[0x7];
};

/** Battle object with vtable D_163570 in main data. */
class BattleClass163570 : public BattleEnemyActor
{
public:
    BattleClass163570();

    virtual ~BattleClass163570();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    float unk2f94[2];
    float unk2f9c;
    float unk2fa0;
    void* unk2fa4;
    void* unk2fa8;
    void* unk2fac;
    BattleObjectRef<BattleClass170160> unk2fb0;
    BattleClass16F680* unk2fc0;
    void* unk2fc4;
    // TODO: The length is what fits before the next member; no loop bound proves it.
    s32 unk2fc8[11];
    s32 unk2ff4;
    u8 unk2ff8[0x8];
};

/** Battle object with vtable D_1636F0 in main data. */
class BattleClass1636F0 : public BattleEnemyActor
{
public:
    BattleClass1636F0();

    virtual ~BattleClass1636F0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotE4();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    BattleObjectRef<BattleEffect> unk2f98[4];
    BattleObjectRef<BattleEffect> unk2fd8;
    s32 unk2fe8;
    u8 unk2fec;
    u8 unk2fed[0x3];
    float unk2ff0;
    u8 unk2ff4[0xC];
};

/** Battle object with vtable D_163840 in main data. */
class BattleClass163840 : public BattleEnemyActor
{
public:
    BattleClass163840();

    virtual ~BattleClass163840();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    BattleObjectRef<BattleEffect> unk2fb4;
    s32 unk2fc4;
    s32 unk2fc8;
    s32 unk2fcc;
    BattleEffect* unk2fd0;
    void* unk2fd4;
    void* unk2fd8;
    u8 unk2fdc[0x4];
};

/** Battle object with vtable D_163990 in main data. */
class BattleClass163990 : public BattleEnemyActor
{
public:
    BattleClass163990();

    virtual ~BattleClass163990();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    u8 unk2f90[0x4];
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    s32 unk2fb4;
    void* unk2fb8;
    s16 unk2fbc;
    s16 unk2fbe;
    void* unk2fc0;
    s32 unk2fc4[3];
    s32 unk2fd0[3];
    s32 unk2fdc;
};

/** Battle object with vtable D_163AE0 in main data. */
class BattleClass163AE0 : public BattleClass1700F0
{
public:
    BattleClass163AE0()
    {
        unk284 = 0;
        unk280 = 0;
    }

    virtual ~BattleClass163AE0();

    virtual void update();

    virtual void owner_slot18();

    s32 unk280;
    s32 unk284;
    s32 unk288;
    s32 unk28c;
};

/** Battle object with vtable D_163B50 in main data. */
class BattleClass163B50 : public BattleEnemyActor
{
public:
    BattleClass163B50();

    virtual ~BattleClass163B50();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    virtual void func_slot140(s32 value0, s32 value1);

    u8 unk2f90[0x4];
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    s32 unk2fb4;
    s32 unk2fb8[2][12];
    float unk3018[12];
    float unk3048[12];
    float unk3078[12];
    s32 unk30a8;
    s32 unk30ac;
    s32 unk30b0;
    void* unk30b4;
    void* unk30b8;
    void* unk30bc;
    s32 unk30c0;
    void* unk30c4;
    s16 unk30c8;
    s16 unk30ca;
    BattleActor* unk30cc;
    void* unk30d0[3];
    void* unk30dc[3];
    float unk30e8[3];
    float unk30f4[3];
};

/** Battle object with vtable D_163CA0 in main data. */
class BattleClass163CA0 : public BattleEnemyActor
{
public:
    BattleClass163CA0();

    virtual ~BattleClass163CA0();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    BattleClass16F680* unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    u8 unk2fac[0x4];
};

/** Battle object with vtable D_163DF0 in main data. */
class BattleClass163DF0 : public BattleEnemyActor
{
public:
    BattleClass163DF0();

    virtual ~BattleClass163DF0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot11C();

    virtual void func_slot140(s32 value0, s32 value1);

    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    void* unk2fa0;
    void* unk2fa4;
    float unk2fa8;
    float unk2fac;
    float unk2fb0;
    float unk2fb4;
    u8 unk2fb8[0x8];
};

/** Battle object with vtable D_163F40 in main data. */
class BattleClass163F40 : public BattleEnemyActor
{
public:
    BattleClass163F40();

    virtual ~BattleClass163F40();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleModelEffect> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    s32 unk2fb4;
    float unk2fb8;
    float unk2fbc;
};

/** Battle object with vtable D_164090 in main data. */
class BattleClass164090 : public BattleEnemyActor
{
public:
    BattleClass164090();

    virtual ~BattleClass164090();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    void* unk2fa0;
    s32 unk2fa4;
    BattleObjectRef<BattleEffect> unk2fa8;
    float unk2fb8;
    u8 unk2fbc[0x4];
};

/** Battle object with vtable D_1641E0 in main data. */
class BattleClass1641E0 : public BattleEnemyActor
{
public:
    BattleClass1641E0();

    virtual ~BattleClass1641E0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    float unk2f94;
    float unk2f98;
    BattleObjectRef<BattleClass170160> unk2f9c[3];
    u8 unk2fcc[0x2C];
    s32 unk2ff8;
    s32 unk2ffc;
    s32 unk3000;
    void* unk3004;
    s32 unk3008;
    s32 unk300c;
    s32 unk3010;
    void* unk3014;
    s32 unk3018;
    s32 unk301c;
    s32 unk3020;
    void* unk3024;
    s32 unk3028;
    u8 unk302c;
    u8 unk302d[0x3];
    s32 unk3030;
    u8 unk3034[0xC];
};

/** Battle object with vtable D_164330 in main data. */
class BattleClass164330 : public BattleEnemyActor
{
public:
    BattleClass164330();

    virtual ~BattleClass164330();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    u8 unk2fb4[0xC];
    FieldVec4A unk2fc0;
    s32 unk2fd0;
    u8 unk2fd4;
    u8 unk2fd5[0xB];
};

/** Battle object with vtable D_164480 in main data. */
class BattleClass164480 : public BattleEnemyActor
{
public:
    BattleClass164480();

    virtual ~BattleClass164480();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    u8 unk2f98[0x8];
};

/** Battle object with vtable D_1645D0 in main data. */
class BattleClass1645D0 : public BattleEnemyActor
{
public:
    BattleClass1645D0();

    virtual ~BattleClass1645D0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_164720 in main data. */
class BattleClass164720 : public BattleEnemyActor
{
public:
    BattleClass164720();

    virtual ~BattleClass164720();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    void* unk2f94;
    u8 unk2f98[0x2C];
    BattleObjectRef<BattleEffect> unk2fc4;
    BattleObjectRef<BattleClass170160> unk2fd4;
    u8 unk2fe4[0xC];
};

/** Battle object with vtable D_164870 in main data. */
class BattleClass164870 : public BattleEnemyActor
{
public:
    BattleClass164870();

    virtual ~BattleClass164870();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot2C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleModelEffect> unk2f94;
    BattleObjectRef<BattleModelEffect> unk2fa4;
    BattleObjectRef<BattleClass170160> unk2fb4;
    void* unk2fc4;
    s32 unk2fc8[3];
    void* unk2fd4;
    s32 unk2fd8;
    s32 unk2fdc;
    s32 unk2fe0;
    float unk2fe4;
    float unk2fe8;
    s32 unk2fec[2];
    u8 unk2ff4[0xC];
};

/** Battle object with vtable D_1649C0 in main data. */
class BattleClass1649C0 : public BattleEnemyActor
{
public:
    BattleClass1649C0();

    virtual ~BattleClass1649C0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    float unk2f94;
    BattleObjectRef<BattleEffect> unk2f98;
    u8 unk2fa8[0x8];
};

/** Battle object with vtable D_164B10 in main data. */
class BattleClass164B10 : public BattleEnemyActor
{
public:
    BattleClass164B10();

    virtual ~BattleClass164B10();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    void* unk2f98;
    s32 unk2f9c;
    BattleObjectRef<BattleClass170160> unk2fa0;
    s32 unk2fb0;
    s32 unk2fb4;
    u8 unk2fb8[0x8];
};

/** Battle object with vtable D_164C60 in main data. */
class BattleClass164C60 : public BattleEnemyActor
{
public:
    BattleClass164C60();

    virtual ~BattleClass164C60();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    BattleObjectRef<BattleEffect> unk2f98;
    u8 unk2fa8[0x8];
    FieldVec4A unk2fb0;
};

/** Battle object with vtable D_164E60 in main data. */
class BattleClass164E60 : public BattleEnemyActor
{
public:
    BattleClass164E60();

    virtual ~BattleClass164E60();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    s32 unk2f90;
    BattleObject* unk2f94[3];
    float unk2fa0;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_164FB0 in main data. */
class BattleClass164FB0 : public BattleEnemyActor
{
public:
    BattleClass164FB0();

    virtual ~BattleClass164FB0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    BattleObjectRef<BattleEffect> unk2fa0;
    u8 unk2fb0[0x2C];
    u8 unk2fdc[0x4];
};

/** Battle object with vtable D_165100 in main data. */
class BattleClass165100 : public BattleEffect
{
public:
    BattleClass165100()
    {
        unk36c = 0;
    }

    virtual ~BattleClass165100();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    u8 unk460[0x10];
};

/** Battle object with vtable D_165160 in main data. */
class BattleClass165160 : public BattleEnemyActor
{
public:
    BattleClass165160();

    virtual ~BattleClass165160();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    BattleObjectRef<BattleClass170160> unk2f90;
};

/** Battle object with vtable D_1652B0 in main data. */
class BattleClass1652B0 : public BattleEnemyActor
{
public:
    BattleClass1652B0();

    virtual ~BattleClass1652B0();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    BattleObjectRef<BattleClass170160> unk2f90;
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    void* unk2fb0;
    s32 unk2fb4;
    s32 unk2fb8;
    u8 unk2fbc[0x4];
    FieldVec4A unk2fc0;
    float unk2fd0;
    u8 unk2fd4[0xC];
    FieldVec4A unk2fe0;
    FieldVec4A unk2ff0;
    s32 unk3000[2];
    u8 unk3008[0x8];
};

/** Battle object with vtable D_165400 in main data. */
class BattleClass165400 : public BattleEnemyActor
{
public:
    BattleClass165400();

    virtual ~BattleClass165400();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_165550 in main data. */
class BattleClass165550 : public BattleClass170260
{
public:
    BattleClass165550()
    {
        unk2d0 = 0;
    }

    virtual ~BattleClass165550();

    virtual void update();

    virtual void owner_slot20();

    u8 unk2d0;
    u8 unk2d1[0xF];
    FieldVec4A unk2e0;
};

/** Battle object with vtable D_1655E0 in main data. */
class BattleClass1655E0 : public BattleEnemyActor
{
public:
    BattleClass1655E0();

    virtual ~BattleClass1655E0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    float unk2f98;
    u8 unk2f9c[0x4];
};

/** Battle object with vtable D_165730 in main data. */
class BattleClass165730 : public BattleEnemyActor
{
public:
    BattleClass165730();

    virtual ~BattleClass165730();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    u8 unk2fa4[0x2C];
    s32 unk2fd0;
    float unk2fd4;
    void* unk2fd8;
    s32 unk2fdc;
    float unk2fe0;
    float unk2fe4;
    s32 unk2fe8;
    u8 unk2fec[0x4];
};

/** Battle object with vtable D_165880 in main data. */
class BattleClass165880 : public BattleEnemyActor
{
public:
    BattleClass165880();

    virtual ~BattleClass165880();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    u8 unk2f94[0xC];
    FieldVec4A unk2fa0;
    FieldVec4A unk2fb0;
    FieldVec4A unk2fc0;
    float unk2fd0;
    float unk2fd4;
    u8 unk2fd8;
    u8 unk2fd9[0x3];
    BattleObjectRef<BattleClass170160> unk2fdc;
    u8 unk2fec[0x4];
    FieldVec4A unk2ff0;
    FieldVec4A unk3000;
    float unk3010;
    u8 unk3014[0xC];
};

/** Battle object with vtable D_1659D0 in main data. */
class BattleClass1659D0 : public BattleEnemyActor
{
public:
    BattleClass1659D0();

    virtual ~BattleClass1659D0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    s32 unk2fb4;
    void* unk2fb8;
    float unk2fbc;
    u8 unk2fc0[0x30];
};

/** Battle object with vtable D_165B20 in main data. */
class BattleClass165B20 : public BattleEnemyActor
{
public:
    BattleClass165B20();

    virtual ~BattleClass165B20();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    s32 unk2fb4;
    u8 unk2fb8[0x38];
};

/** Battle object with vtable D_165C70 in main data. */
class BattleClass165C70 : public BattleEnemyActor
{
public:
    BattleClass165C70();

    virtual ~BattleClass165C70();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    float unk2fa4;
    float unk2fa8;
    float unk2fac;
    float unk2fb0;
    s32 unk2fb4;
    u8 unk2fb8[0x8];
};

/** Battle object with vtable D_165DC0 in main data. */
class BattleClass165DC0 : public BattleEnemyActor
{
public:
    BattleClass165DC0();

    virtual ~BattleClass165DC0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_165F10 in main data. */
class BattleClass165F10 : public BattleClass1701D0
{
public:
    BattleClass165F10()
    {
        unk510 = 0;
        unk514 = 0.0f;
        unk518 = 0;
        FieldVec4A vector;
        vector.x = 0.1f;
        vector.y = 0.0f;
        vector.z = 0.1f;
        vector.w = 1.0f;
        *(FieldVec4A*)unk460 = vector;
    }

    virtual ~BattleClass165F10();

    virtual void update();

    virtual void owner_slot18();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    s32 unk510;
    float unk514;
    void* unk518;
    u8 unk51c[0x4];
};

/** Battle object with vtable D_165FA0 in main data. */
class BattleClass165FA0 : public BattleEnemyActor
{
public:
    BattleClass165FA0();

    virtual ~BattleClass165FA0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot11C();

    virtual void func_slot128();

    virtual void func_slot12C(s32 value0);

    virtual void func_slot130();

    virtual void func_slot138();

    virtual void func_slot140(s32 value0, s32 value1);

    virtual void func_slot144();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    void* unk2fb0;
    BattleObjectRef<BattleEffect> unk2fb4;
    void* unk2fc4;
    u8 unk2fc8;
    u8 unk2fc9[0x3];
    float unk2fcc;
    float unk2fd0;
    u8 unk2fd4[0xC];
};

/** Battle object with vtable D_1660F0 in main data. */
class BattleClass1660F0 : public BattleEnemyActor
{
public:
    BattleClass1660F0();

    virtual ~BattleClass1660F0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_166240 in main data. */
class BattleClass166240 : public BattleEnemyActor
{
public:
    BattleClass166240();

    virtual ~BattleClass166240();

    virtual void func_slot1C();

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    u8 unk2f94[0xC];
    FieldVec4A unk2fa0;
    FieldVec4A unk2fb0;
};

/** Battle object with vtable D_166390 in main data. */
class BattleClass166390 : public BattleEnemyActor
{
public:
    BattleClass166390();

    virtual ~BattleClass166390();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    u8 unk2fb4[0xC];
};

/** Battle object with vtable D_1664E0 in main data. */
class BattleClass1664E0 : public BattleEnemyActor
{
public:
    BattleClass1664E0();

    virtual ~BattleClass1664E0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot140(s32 value0, s32 value1);

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    s32 unk2fb4;
    u8 unk2fb8[0x8];
};

/** Battle object with vtable D_166630 in main data. */
class BattleClass166630 : public BattleEnemyActor
{
public:
    BattleClass166630();

    virtual ~BattleClass166630();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot3C(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    s32 unk2f94;
    BattleObjectRef<BattleEffect> unk2f98[3];
    BattleObjectRef<BattleClass170160> unk2fc8;
    s32 unk2fd8;
    s32 unk2fdc;
    s32 unk2fe0[2];
    u8 unk2fe8;
    u8 unk2fe9[0x7];
};

/** Battle object with vtable D_166780 in main data. */
class BattleClass166780 : public BattleEnemyActor
{
public:
    BattleClass166780();

    virtual ~BattleClass166780();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    virtual void func_slot140(s32 value0, s32 value1);

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    s32 unk2fb4;
    u8 unk2fb8[0x8];
    FieldVec4A unk2fc0;
};

/** Battle object with vtable D_1668D0 in main data. */
class BattleClass1668D0 : public BattleEnemyActor
{
public:
    BattleClass1668D0();

    virtual ~BattleClass1668D0();

    virtual void func_slot1C();

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    u8 unk2f94[0xC];
};

/** Battle object with vtable D_166A20 in main data. */
class BattleClass166A20 : public BattleEnemyActor
{
public:
    BattleClass166A20();

    virtual ~BattleClass166A20();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_166B70 in main data. */
class BattleClass166B70 : public BattleEnemyActor
{
public:
    BattleClass166B70();

    virtual ~BattleClass166B70();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4[4];
    s32 unk2fe4[4];
    u8 unk2ff4[0xC];
};

/** Battle object with vtable D_166CC0 in main data. */
class BattleClass166CC0 : public BattleEnemyActor
{
public:
    BattleClass166CC0();

    virtual ~BattleClass166CC0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    void* unk2f98;
    BattleObjectRef<BattleClass170160> unk2f9c;
    s32 unk2fac;
    s32 unk2fb0;
    s32 unk2fb4;
    void* unk2fb8;
    u8 unk2fbc[0x4];
};

/** Battle object with vtable D_166E10 in main data. */
class BattleClass166E10 : public BattleEnemyActor
{
public:
    BattleClass166E10();

    virtual ~BattleClass166E10();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot12C(s32 value0);

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    u8 unk2fb4[0xC];
    FieldVec4A unk2fc0;
    u8 unk2fd0[0x10];
};

/** Battle object with vtable D_166F60 in main data. */
class BattleClass166F60 : public BattleEnemyActor
{
public:
    BattleClass166F60();

    virtual ~BattleClass166F60();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    u8 unk2fb4[0xC];
};

/** Battle object with vtable D_1670B0 in main data. */
class BattleClass1670B0 : public BattleClass170260
{
public:
    BattleClass1670B0()
    {
        unk2d0 = 0.0f;
        unk2d4 = 0.0f;
    }

    virtual ~BattleClass1670B0();

    virtual void update();

    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x8];
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

/** Battle object with vtable D_167140 in main data. */
class BattleClass167140 : public BattleEnemyActor
{
public:
    BattleClass167140();

    virtual ~BattleClass167140();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    float unk2f94;
    u8 unk2f98[0x8];
    FieldVec4A unk2fa0;
};

/** Battle object with vtable D_167290 in main data. */
class BattleClass167290 : public BattleEnemyActor
{
public:
    BattleClass167290();

    virtual ~BattleClass167290();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot120();

    virtual void func_slot128();

    virtual void func_slot12C(s32 value0);

    virtual void func_slot130();

    virtual void func_slot138();

    virtual void func_slot140(s32 value0, s32 value1);

    virtual void func_slot144();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    BattleObjectRef<BattleClass170160> unk2f98;
    u8 unk2fa8[0x4];
    float unk2fac;
    u8 unk2fb0[0x28];
    u8 unk2fd8;
    u8 unk2fd9[0x3];
    float unk2fdc;
    float unk2fe0;
    u8 unk2fe4[0xC];
};

/** Battle object with vtable D_1673E0 in main data. */
class BattleClass1673E0 : public BattleEnemyActor
{
public:
    BattleClass1673E0();

    virtual ~BattleClass1673E0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    BattleClass16F680* unk2f90;
    s32 unk2f94;
    u8 unk2f98[0x8];
};

/** Battle object with vtable D_167530 in main data. */
class BattleClass167530 : public BattleEnemyActor
{
public:
    BattleClass167530();

    virtual ~BattleClass167530();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    u8 unk2f90;
    u8 unk2f91[0x3];
    s32 unk2f94;
    s32 unk2f98;
    BattleObjectRef<BattleClass170160> unk2f9c;
    u8 unk2fac;
    u8 unk2fad[0x3];
};

/** Battle object with vtable D_167680 in main data. */
class BattleClass167680 : public BattleEnemyActor
{
public:
    BattleClass167680();

    virtual ~BattleClass167680();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    s32 unk2f90;
    void* unk2f94;
    s32 unk2f98;
    u8 unk2f9c[0x4];
};

/** Battle object with vtable D_1677D0 in main data. */
class BattleClass1677D0 : public BattleEnemyActor
{
public:
    BattleClass1677D0();

    virtual ~BattleClass1677D0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    u8 unk2f94[0xC];
    FieldVec4A unk2fa0;
    BattleObjectRef<BattleClass170160> unk2fb0;
    BattleObjectRef<BattleEffect> unk2fc0;
    s32 unk2fd0[2];
    u8 unk2fd8[0x8];
};

/** Battle object with vtable D_167920 in main data. */
class BattleClass167920 : public BattleEnemyActor
{
public:
    BattleClass167920();

    virtual ~BattleClass167920();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot3C(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    void* unk2f94;
    BattleClass16F680* unk2f98;
    u8 unk2f9c[0x4];
};

/** Battle object with vtable D_167A70 in main data. */
class BattleClass167A70 : public BattleClass1701D0
{
public:
    BattleClass167A70()
    {
        unk510 = 0;
        unk514 = 0;
        clear_vector((LibVector4*)&unk520);
        unk520.w = 1.0f;
        unk530 = 0.0f;
        unk534 = 0.0f;
    }

    virtual ~BattleClass167A70();

    virtual void update();

    virtual void owner_slot18();

    virtual void owner_slot20();

    void* unk510;
    void* unk514;
    u8 unk518[0x8];
    FieldVec4A unk520;
    float unk530;
    float unk534;
    u8 unk538[0x8];
};

/** Battle object with vtable D_167B00 in main data. */
class BattleClass167B00 : public BattleEnemyActor
{
public:
    BattleClass167B00();

    virtual ~BattleClass167B00();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4[4];
    s32 unk2fe4;
    u8 unk2fe8[0x8];
};

/** Battle object with vtable D_167C50 in main data. */
class BattleClass167C50 : public BattleClass170160
{
public:
    virtual ~BattleClass167C50();

    virtual void owner_slot18();
};

/** Battle object with vtable D_167CC0 in main data. */
class BattleClass167CC0 : public BattleClass1701D0
{
public:
    BattleClass167CC0()
    {
        unk510 = -20.0f;
        unk514 = 0;
    }

    virtual ~BattleClass167CC0();

    virtual void update();

    virtual void owner_slot18();

    virtual void owner_slot20();

    float unk510;
    u8 unk514;
    u8 unk515[0xB];
};

/** Battle object with vtable D_167D50 in main data. */
class BattleClass167D50 : public BattleEnemyActor
{
public:
    BattleClass167D50();

    virtual ~BattleClass167D50();

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

};

/** Battle object with vtable D_167EA0 in main data. */
class BattleClass167EA0 : public BattleEnemyActor
{
public:
    BattleClass167EA0();

    virtual ~BattleClass167EA0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot128();

    virtual void func_slot12C(s32 value0);

    virtual void func_slot130();

    virtual void func_slot138();

    virtual void func_slot140(s32 value0, s32 value1);

    virtual void func_slot144();

    s32 unk2f90;
    float unk2f94;
    float unk2f98;
    u8 unk2f9c[0x4];
    FieldVec4A unk2fa0;
    FieldVec4A unk2fb0;
    FieldVec4A unk2fc0;
    s32 unk2fd0;
    s32 unk2fd4;
    s32 unk2fd8;
    BattleEffect* unk2fdc;
    void* unk2fe0;
    u8 unk2fe4;
    u8 unk2fe5;
    u8 unk2fe6[0x2];
    float unk2fe8;
    float unk2fec;
};

/** Battle object with vtable D_167FF0 in main data. */
class BattleClass167FF0 : public BattleEnemyActor
{
public:
    BattleClass167FF0();

    virtual ~BattleClass167FF0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94[3];
    BattleObjectRef<BattleClass170160> unk2fc4;
    s32 unk2fd4;
    s32 unk2fd8;
    s32 unk2fdc;
    s32 unk2fe0;
    void* unk2fe4;
    void* unk2fe8;
    s32 unk2fec;
    float unk2ff0;
    float unk2ff4;
    s32 unk2ff8[3];
    u8 unk3004;
    u8 unk3005;
    u8 unk3006;
    u8 unk3007[0x1];
    float unk3008;
    float unk300c;
    u8 unk3010;
    u8 unk3011[0xB];
    u8 unk301c;
    u8 unk301d[0xB];
    u8 unk3028;
    u8 unk3029[0x37];
};

/** Battle object with vtable D_168140 in main data. */
class BattleClass168140 : public BattleEnemyActor
{
public:
    BattleClass168140();

    virtual ~BattleClass168140();

    virtual void func_slot1C();

    virtual void func_slot11C();

    s32 unk2f90;
    u8 unk2f94[0xC];
};

/** Battle object with vtable D_168290 in main data. */
class BattleClass168290 : public BattleEnemyActor
{
public:
    BattleClass168290();

    virtual ~BattleClass168290();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_1683E0 in main data. */
class BattleClass1683E0 : public BattleClass170260
{
public:
    virtual ~BattleClass1683E0();

    virtual void update();

    virtual void owner_slot20();

    u8 unk2d0[0x10];
    FieldVec4A unk2e0;
    float unk2f0;
    float unk2f4;
    float unk2f8;
    u8 unk2fc[0x4];
};

/** Battle object with vtable D_168470 in main data. */
class BattleClass168470 : public BattleEnemyActor
{
public:
    BattleClass168470();

    virtual ~BattleClass168470();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot3C(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot140(s32 value0, s32 value1);

    s32 unk2f90;
    float unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    void* unk2fa0;
    s32 unk2fa4;
    u8 unk2fa8[0x8];
};

/** Battle object with vtable D_1685C0 in main data. */
class BattleClass1685C0 : public BattleEnemyActor
{
public:
    BattleClass1685C0();

    virtual ~BattleClass1685C0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    u8 unk2f98[0x8];
};

/** Battle object with vtable D_168710 in main data. */
class BattleClass168710 : public BattleEnemyActor
{
public:
    BattleClass168710();

    virtual ~BattleClass168710();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_168860 in main data. */
class BattleClass168860 : public BattleEnemyActor
{
public:
    BattleClass168860();

    virtual ~BattleClass168860();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    float unk2f98;
    float unk2f9c;
    float unk2fa0;
    BattleObjectRef<BattleClass170160> unk2fa4;
    u8 unk2fb4;
    u8 unk2fb5[0x3];
    float unk2fb8;
    u8 unk2fbc[0x4];
};

/** Battle object with vtable D_1689B0 in main data. */
class BattleClass1689B0 : public BattleEnemyActor
{
public:
    BattleClass1689B0();

    virtual ~BattleClass1689B0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slotDC();

    virtual void func_slotFC();

    float unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_168B00 in main data. */
class BattleClass168B00 : public BattleEnemyActor
{
public:
    BattleClass168B00();

    virtual ~BattleClass168B00();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    float unk2f9c;
    BattleObjectRef<BattleEffect> unk2fa0;
    s32 unk2fb0;
    u8 unk2fb4[0xC];
};

/** Battle object with vtable D_168C50 in main data. */
class BattleClass168C50 : public BattleEnemyActor
{
public:
    BattleClass168C50();

    virtual ~BattleClass168C50();

    virtual void func_slot1C();

    virtual void func_slotDC();

    virtual void func_slot11C();

    s32 unk2f90;
    u8 unk2f94[0xC];
};

/** Battle object with vtable D_168DA0 in main data. */
class BattleClass168DA0 : public BattleEnemyActor
{
public:
    BattleClass168DA0();

    virtual ~BattleClass168DA0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    float unk2f94;
    BattleObjectRef<BattleClass170160> unk2f98;
    float unk2fa8;
    u8 unk2fac[0x4];
};

/** Battle object with vtable D_168EF0 in main data. */
class BattleClass168EF0 : public BattleEnemyActor
{
public:
    BattleClass168EF0();

    virtual ~BattleClass168EF0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    BattleClass16F680* unk2f90;
    s32 unk2f94;
    u8 unk2f98[0x8];
};

/** Battle object with vtable D_169040 in main data. */
class BattleClass169040 : public BattleEnemyActor
{
public:
    BattleClass169040();

    virtual ~BattleClass169040();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    s32 unk2f94;
    BattleObjectRef<BattleClass170160> unk2f98;
    u8 unk2fa8[0x8];
};

/** Battle object with vtable D_169190 in main data. */
class BattleClass169190 : public BattleEnemyActor
{
public:
    BattleClass169190();

    virtual ~BattleClass169190();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    BattleObjectRef<BattleEffect> unk2f98;
    u8 unk2fa8[0x8];
};

/** Battle object with vtable D_1692E0 in main data. */
class BattleClass1692E0 : public BattleEnemyActor
{
public:
    BattleClass1692E0();

    virtual ~BattleClass1692E0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
    FieldVec4A unk2fb0;
};

/** Battle object with vtable D_169430 in main data. */
class BattleClass169430 : public BattleEnemyActor
{
public:
    BattleClass169430();

    virtual ~BattleClass169430();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    u8 unk2f94[0x8];
    s32 unk2f9c;
    BattleEffect* unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    u8 unk2fac[0x4];
};

/** Battle object with vtable D_169580 in main data. */
class BattleClass169580 : public BattleEnemyActor
{
public:
    BattleClass169580();

    virtual ~BattleClass169580();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    BattleClass16F680* unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    s32 unk2fb4;
    u8 unk2fb8[0x8];
};

/** Battle object with vtable D_1696D0 in main data. */
class BattleClass1696D0 : public BattleEnemyActor
{
public:
    BattleClass1696D0();

    virtual ~BattleClass1696D0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90;
    s32 unk2f94[3];
    s32 unk2fa0;
    u8 unk2fa4[0xC];
    float unk2fb0;
    float unk2fb4;
    float unk2fb8;
    s32 unk2fbc;
};

/** Battle object with vtable D_169820 in main data. */
class BattleClass169820 : public BattleEnemyActor
{
public:
    BattleClass169820();

    virtual ~BattleClass169820();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleClass16F680* unk2f94;
    u8 unk2f98;
    u8 unk2f99[0x7];
};

/** Battle object with vtable D_169970 in main data. */
class BattleClass169970 : public BattleEnemyActor
{
public:
    BattleClass169970();

    virtual ~BattleClass169970();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    void* unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    BattleObjectRef<BattleEffect> unk2fa4;
    u8 unk2fb4[0xC];
};

/** Battle object with vtable D_169AC0 in main data. */
class BattleClass169AC0 : public BattleEnemyActor
{
public:
    BattleClass169AC0();

    virtual ~BattleClass169AC0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    void* unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    u8 unk2fb4[0xC];
};

/** Battle object with vtable D_169C10 in main data. */
class BattleClass169C10 : public BattleEnemyActor
{
public:
    BattleClass169C10();

    virtual ~BattleClass169C10();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    void* unk2f94;
    BattleObjectRef<BattleEffect> unk2f98;
    s32 unk2fa8;
    s32 unk2fac;
    s32 unk2fb0;
    BattleEffect* unk2fb4;
    BattleObjectRef<BattleClass170160> unk2fb8;
    void* unk2fc8;
    s32 unk2fcc;
    s32 unk2fd0;
    s32 unk2fd4;
    u8 unk2fd8[0x8];
};

/** Battle object with vtable D_169D60 in main data. */
class BattleClass169D60 : public BattleEnemyActor
{
public:
    BattleClass169D60();

    virtual ~BattleClass169D60();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    BattleObjectRef<BattleEffect> unk2f90;
    BattleObjectRef<BattleClass170160> unk2fa0;
};

/** Battle object with vtable D_169EB0 in main data. */
class BattleClass169EB0 : public BattleClass170160
{
public:
    BattleClass169EB0()
    {
        unk608 = 0;
    }

    virtual ~BattleClass169EB0();

    virtual void update();

    virtual void func_slot1C();

    void* unk600;
    s32 unk604;
    float unk608;
    u8 unk60c[0x4];
};

/** Battle object with vtable D_169F20 in main data. */
class BattleClass169F20 : public BattleEnemyActor
{
public:
    BattleClass169F20();

    virtual ~BattleClass169F20();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    BattleObjectRef<BattleEffect> unk2f90;
    BattleObjectRef<BattleClass170160> unk2fa0;
    BattleClass16F680* unk2fb0;
    s32 unk2fb4[2];
    u8 unk2fbc;
    u8 unk2fbd[0x3];
};

/** Battle object with vtable D_16A070 in main data. */
class BattleClass16A070 : public BattleClass170160
{
public:
    BattleClass16A070()
    {
        unk601 = 0;
        unk604 = 0;
        unk608 = 0;
        unk60c = 0;
        unk600 = 0;
    }

    virtual ~BattleClass16A070();

    virtual void update();

    virtual void owner_slot18();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    u8 unk600;
    u8 unk601;
    u8 unk602[0x2];
    void* unk604;
    void* unk608;
    void* unk60c;
    float unk610;
    float unk614;
    u8 unk618[0x8];
};

/** Battle object with vtable D_16A0E0 in main data. */
class BattleClass16A0E0 : public BattleEnemyActor
{
public:
    BattleClass16A0E0();

    virtual ~BattleClass16A0E0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    s32 unk2f90[3];
    s32 unk2f9c;
    BattleObjectRef<BattleClass170160> unk2fa0;
};

/** Battle object with vtable D_16A230 in main data. */
class BattleClass16A230 : public BattleEnemyActor
{
public:
    BattleClass16A230();

    virtual ~BattleClass16A230();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    virtual void func_slot140(s32 value0, s32 value1);

    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    void* unk2fa0;
    BattleClass16F680* unk2fa4;
    void* unk2fa8;
    u8 unk2fac[0x2C];
    u8 unk2fd8;
    u8 unk2fd9[0x3];
    float unk2fdc;
};

/** Battle object with vtable D_16A380 in main data. */
class BattleClass16A380 : public BattleEnemyActor
{
public:
    BattleClass16A380();

    virtual ~BattleClass16A380();

    virtual void update();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot128();

    virtual void func_slot12C(s32 value0);

    virtual void func_slot130();

    virtual void func_slot138();

    virtual void func_slot140(s32 value0, s32 value1);

    virtual void func_slot144();

    BattleObjectRef<BattleEffect> unk2f90;
    BattleClass16F680* unk2fa0;
    u8 unk2fa4[0x2C];
    u8 unk2fd0;
    u8 unk2fd1[0x3];
    float unk2fd4;
    float unk2fd8;
    u8 unk2fdc[0x4];
};

/** Battle object with vtable D_16A4D0 in main data. */
class BattleClass16A4D0 : public BattleEnemyActor
{
public:
    BattleClass16A4D0();

    virtual ~BattleClass16A4D0();

    virtual void update();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot104();

    float unk2f90;
    u8 unk2f94[0xC];
};

/** Battle object with vtable D_16A620 in main data. */
class BattleClass16A620 : public BattleEnemyActor
{
public:
    BattleClass16A620();

    virtual ~BattleClass16A620();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotD8();

    virtual void func_slotFC();

    virtual void func_slot100();

    BattleClass16F680* unk2f90;
    BattleClass16F680* unk2f94;
    void* unk2f98;
    u8 unk2f9c[0x4];
};

/** Battle object with vtable D_16A770 in main data. */
class BattleClass16A770 : public BattleEnemyActor
{
public:
    BattleClass16A770();

    virtual ~BattleClass16A770()
    {
    }

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    BattleObjectRef<BattleClass170160> unk2f90;
};

/** Battle object with vtable D_16A8C0 in main data. */
class BattleClass16A8C0 : public BattleEnemyActor
{
public:
    BattleClass16A8C0();

    virtual ~BattleClass16A8C0();

    virtual void func_slotFC();

    float unk2f90;
    float unk2f94;
    float unk2f98;
    s32 unk2f9c;
    u8 unk2fa0[0x20];
};

/** Battle object with vtable D_16AA10 in main data. */
class BattleClass16AA10 : public BattleEnemyActor
{
public:
    BattleClass16AA10();

    virtual ~BattleClass16AA10();

    virtual void func_slot1C();

    virtual void func_slotFC();

    s32 unk2f90;
    u8 unk2f94[0xC];
    FieldVec4A unk2fa0;
    u8 unk2fb0[0xC];
    s32 unk2fbc;
};

/** Battle object with vtable D_16AB60 in main data. */
class BattleClass16AB60 : public BattleClass16A770
{
public:
    BattleClass16AB60();

    virtual ~BattleClass16AB60();

    virtual void update();

    virtual void func_slot134();
};

/** Battle object with vtable D_16ACB0 in main data. */
class BattleClass16ACB0 : public BattleEnemyActor
{
public:
    BattleClass16ACB0();

    virtual ~BattleClass16ACB0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slot11C();

    BattleObjectRef<BattleClass170160> unk2f90;
    s32 unk2fa0;
    u8 unk2fa4;
    u8 unk2fa5[0xB];
};

/** Battle object with vtable D_16AE00 in main data. */
class BattleClass16AE00 : public BattleEnemyActor
{
public:
    BattleClass16AE00();

    virtual ~BattleClass16AE00();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    u8 unk2fa4[0xC];
};

/** Battle object with vtable D_16AF50 in main data. */
class BattleClass16AF50 : public BattleEnemyActor
{
public:
    BattleClass16AF50();

    virtual ~BattleClass16AF50();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObject* unk2f94[2];
    s32 unk2f9c;
    s32 unk2fa0;
    BattleObjectRef<BattleClass170160> unk2fa4;
    BattleObjectRef<BattleEffect> unk2fb4;
    u8 unk2fc4[0xC];
    FieldVec4A unk2fd0;
    FieldVec4A unk2fe0;
    float unk2ff0;
    u8 unk2ff4[0xC];
};

/** Battle object with vtable D_16B0A0 in main data. */
class BattleClass16B0A0 : public BattleEnemyActor
{
public:
    BattleClass16B0A0();

    virtual ~BattleClass16B0A0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    float unk2fa4[4];
    float unk2fb4;
    s32 unk2fb8;
    float unk2fbc;
    float unk2fc0;
    void* unk2fc4;
    void* unk2fc8;
    u8 unk2fcc[0x4];
};

/** Battle object with vtable D_16B1F0 in main data. */
class BattleClass16B1F0 : public BattleEnemyActor
{
public:
    BattleClass16B1F0();

    virtual ~BattleClass16B1F0();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot108();

    s32 unk2f90;
    u8 unk2f94[0xC];
    u8 unk2fa0[0x50];
    BattleObjectRef<BattleClass170160> unk2ff0;
    BattleObjectRef<BattleEffect> unk3000;
    BattleObjectRef<BattleEffect> unk3010;
    float unk3020[11];
    u8 unk304c[0x4];
};

/** Battle object with vtable D_16B340 in main data. */
class BattleClass16B340 : public BattleEnemyActor
{
public:
    BattleClass16B340();

    virtual ~BattleClass16B340();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleModelEffect> unk2fa4;
    BattleObjectRef<BattleClass170160> unk2fb4;
    BattleClass16F680* unk2fc4;
    void* unk2fc8;
    void* unk2fcc;
    FieldVec4A unk2fd0;
    float unk2fe0[11];
    u8 unk300c[0x4];
};

/** Battle object with vtable D_16B490 in main data. */
class BattleClass16B490 : public BattleEnemyActor
{
public:
    BattleClass16B490();

    virtual ~BattleClass16B490();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleClass170160> unk2f94;
    void* unk2fa4;
    float unk2fa8;
    float unk2fac;
    float unk2fb0;
    float unk2fb4;
    s32 unk2fb8;
    u8 unk2fbc[0x2C];
    u8 unk2fe8;
    u8 unk2fe9;
    u8 unk2fea[0x6];
};

/** Battle object with vtable D_16B5E0 in main data. */
class BattleClass16B5E0 : public BattleEnemyActor
{
public:
    BattleClass16B5E0();

    virtual ~BattleClass16B5E0();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot11C();

    BattleClass16F680* unk2f90;
    BattleClass16F680* unk2f94;
    void* unk2f98;
    BattleObjectRef<BattleEffect> unk2f9c;
    BattleObjectRef<BattleClass170160> unk2fac;
    u8 unk2fbc[0x4];
};

/** Battle object with vtable D_16B730 in main data. */
class BattleClass16B730 : public BattleClass170260
{
public:
    BattleClass16B730()
    {
        unk2d0 = 0;
        unk2d4 = 0;
        unk2d8 = 0;
    }

    virtual ~BattleClass16B730();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    s32 unk2d0;
    void* unk2d4;
    float unk2d8;
    u8 unk2dc[0x4];
};

/** Battle object with vtable D_16B7C0 in main data. */
class BattleClass16B7C0 : public BattleEnemyActor
{
public:
    BattleClass16B7C0();

    virtual ~BattleClass16B7C0();

    virtual void update();

    virtual void func_slot1C();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot11C();

    s32 unk2f90;
    BattleObjectRef<BattleEffect> unk2f94;
    BattleObjectRef<BattleClass170160> unk2fa4;
    BattleActor* unk2fb4[3];
    BattleObjectRef<BattleEffect> unk2fc0[3];
    s32 unk2ff0;
    u8 unk2ff4;
    u8 unk2ff5[0x3];
    float unk2ff8;
    u8 unk2ffc[0x4];
};

/** Battle object with vtable D_16B910 in main data. */
class BattleClass16B910 : public BattleEnemyActor
{
public:
    BattleClass16B910();

    virtual ~BattleClass16B910();

    virtual void func_slot38(u8 value0, u8 value1);

    virtual void func_slot40(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void func_slotDC();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    BattleEffectHandle<BattleClass170160> unk2f90;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    void* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
    BattleEffectHandle<BattleClass170160> unk2fcc;
    u8 unk2fd8[0x18];
    s32 unk2ff0;
    u8 unk2ff4;
    u8 unk2ff5[0x1];
    u8 unk2ff6;
    u8 unk2ff7;
    u8 unk2ff8[0x8];
};

/** Battle object with vtable D_16BEF0 in main data. */
class BattleClass16BEF0 : public BattleModelEffect, public BattleClass16BE80Part
{
public:
    virtual ~BattleClass16BEF0()
    {
    }

    virtual void update();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();
};

/** Battle object with vtable D_16BDA0 in main data. */
class BattleClass16BDA0 : public BattleClass16BEF0
{
public:
    virtual ~BattleClass16BDA0();

    virtual void update();

    virtual void func_slot48();

    float unk240;
    float unk244;
    u8 unk248[0x8];
};

/** Battle object with vtable D_16BE10 in main data. */
class BattleClass16BE10 : public BattleClass16BEF0
{
public:
    virtual ~BattleClass16BE10();

    virtual void func_slot3C();
};

/** Battle object with vtable D_16BF90 in main data. */
class BattleClass16BF90 : public BattleEffect
{
public:
    BattleClass16BF90()
    {
        unk470 = 0;
        unk474 = 0;
        unk478 = 0;
        unk47c = 0;
        unk480 = 0;
        unk494 = 0;
        unk36c = 0;
    }

    virtual ~BattleClass16BF90();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    void* unk470;
    void* unk474;
    void* unk478;
    void* unk47c;
    void* unk480;
    s32 unk484;
    u8 unk488[0xC];
    u8 unk494;
    u8 unk495;
    u8 unk496[0xA];
};

/** Battle object with vtable D_16C010 in main data. */
class BattleClass16C010 : public BattleEffect
{
public:
    BattleClass16C010()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C010();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    s32 unk460;
    u8 unk464[0xC];
};

/** Battle object with vtable D_16C070 in main data. */
class BattleClass16C070 : public BattleEffect
{
public:
    BattleClass16C070()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C070();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_16C0D0 in main data. */
class BattleClass16C0D0 : public BattleEffect
{
public:
    BattleClass16C0D0()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C0D0();

    virtual void update();
};

/** Battle object with vtable D_16C130 in main data. */
class BattleClass16C130 : public BattleEffect
{
public:
    BattleClass16C130()
    {
        unk36c = 0;
        unk470 = 0.017453292f;
        unk478 = 0;
    }

    virtual ~BattleClass16C130();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    float unk470;
    u8 unk474[0x4];
    u8 unk478;
    u8 unk479[0x7];
};

/** Battle object with vtable D_16C190 in main data. */
class BattleClass16C190 : public BattleEffect
{
public:
    BattleClass16C190()
    {
        unk36c = 0;
        unk464 = 0;
        unk468 = 0;
    }

    virtual ~BattleClass16C190();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void owner_slot18();

    s32 unk460;
    void* unk464;
    void* unk468;
    u8 unk46c[0x4];
    u8 unk470;
    u8 unk471[0xF];
};

/** Battle object with vtable D_16C200 in main data. */
class BattleClass16C200 : public BattleEffect
{
public:
    BattleClass16C200()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C200();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_16C260 in main data. */
class BattleClass16C260 : public BattleEffect
{
public:
    BattleClass16C260()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C260();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    s32 unk460;
    s32 unk464;
    u8 unk468[0x8];
};

/** Battle object with vtable D_16C2C0 in main data. */
class BattleClass16C2C0 : public BattleEffect
{
public:
    BattleClass16C2C0()
    {
        unk478 = 0;
        unk479 = 0;
        unk47a = 0;
    }

    virtual ~BattleClass16C2C0();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    float unk470;
    float unk474;
    u8 unk478;
    u8 unk479;
    u8 unk47a;
    u8 unk47b[0x5];
};

/** Battle object with vtable D_16C320 in main data. */
class BattleClass16C320 : public BattleClass170260
{
public:
    virtual ~BattleClass16C320();

    virtual void update();

    virtual void owner_slot18();

    s32 unk2d0;
    u8 unk2d4[0xC];
};

/** Battle object with vtable D_16C3E0 in main data. */
class BattleClass16C3E0 : public BattleModelEffect
{
public:
    BattleClass16C3E0()
    {
        unk36c = 0;
        unk230 = 0;
        unk234 = 0;
    }

    virtual ~BattleClass16C3E0();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    FieldVec4A unk220;
    void* unk230;
    u8 unk234;
    u8 unk235[0xB];
};

/** Battle object with vtable D_16C440 in main data. */
class BattleClass16C440 : public BattleEffect
{
public:
    BattleClass16C440()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C440();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_16C4A0 in main data. */
class BattleClass16C4A0 : public BattleClass170160
{
public:
    BattleClass16C4A0()
    {
        unk608 = 0;
        unk60c = 0;
        unk610 = 1.0f;
        unk614 = 0;
    }

    virtual ~BattleClass16C4A0();

    virtual void update();

    virtual void func_slot1C();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    void* unk600;
    s32 unk604;
    s32 unk608;
    s32 unk60c;
    float unk610;
    s32 unk614;
    s32 unk618;
    float unk61c;
};

/** Battle object with vtable D_16C600 in main data. */
class BattleClass16C600 : public BattleEffect
{
public:
    virtual ~BattleClass16C600();

    virtual void update();

    s32 unk460;
    void* unk464;
    u8 unk468[0x4];
    s32 unk46c;
    float unk470;
    u8 unk474[0xC];
};

/** Battle object with vtable D_16C660 in main data. */
class BattleClass16C660 : public BattleModelEffect
{
public:
    BattleClass16C660()
    {
        unk230 = 0;
        unk234 = 0;
        unk238 = 0;
        unk23c = 0;
        unk36c = 0;
        unk248 = 0;
    }

    virtual ~BattleClass16C660();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    FieldVec4A unk220;
    void* unk230;
    void* unk234;
    void* unk238;
    void* unk23c;
    s32 unk240;
    s32 unk244;
    s32 unk248;
    u8 unk24c[0x4];
};

/** Battle object with vtable D_16C6C0 in main data. */
class BattleClass16C6C0 : public BattleEffect
{
public:
    virtual ~BattleClass16C6C0();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    FieldVec4A unk470;
    FieldVec4A unk480;
    void* unk490;
    void* unk494;
    void* unk498;
    void* unk49c;
    void* unk4a0;
    void* unk4a4;
    s32 unk4a8;
    float unk4ac;
    u8 unk4b0;
    u8 unk4b1[0xF];
};

/** Battle object with vtable D_16C720 in main data. */
class BattleClass16C720 : public BattleEffect
{
public:
    virtual ~BattleClass16C720();

    virtual void update();

    virtual void func_slot1C();

    virtual void owner_slot28();

    virtual void owner_slot18();

    u8 unk460[0x2C];
    void* unk48c;
    s16 unk490;
    s16 unk492;
    s32 unk494;
    void* unk498;
    float unk49c;
    s32 unk4a0;
    u8 unk4a4;
    u8 unk4a5;
    u8 unk4a6;
    u8 unk4a7[0x9];
};

/** One of the objects a BattleClass16C790 keeps, with its place in the pool. */
struct BattleClass16C790Entry
{
    void* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

/** Battle object with vtable D_16C790 in main data. */
class BattleClass16C790 : public BattleClass170160
{
public:
    BattleClass16C790()
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            unk604[i].unk00 = 0;
        }

        unk688 = 0;
    }

    virtual ~BattleClass16C790();

    virtual void update();

    s32 unk600;
    BattleClass16C790Entry unk604[11];
    s32 unk688;
    u8 unk68c[0x4];
};

/** Battle object with vtable D_16C800 in main data. */
class BattleClass16C800 : public BattleEffect
{
public:
    BattleClass16C800()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C800();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_16C860 in main data. */
class BattleClass16C860 : public BattleEffect
{
public:
    BattleClass16C860()
    {
        unk36c = 0;
        unk470 = 0;
        unk4c4 = 0;
        unk4c0 = 0;
    }

    virtual ~BattleClass16C860();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A unk460;
    void* unk470;
    void* unk474;
    float unk478;
    u8 unk47c[0x38];
    s32 unk4b4;
    s32 unk4b8;
    s32 unk4bc;
    s32 unk4c0;
    s32 unk4c4;
    u8 unk4c8[0x8];
};

/** Battle object with vtable D_16C8C0 in main data. */
class BattleClass16C8C0 : public BattleEffect
{
public:
    BattleClass16C8C0()
    {
        unk36c = 0;
    }

    virtual ~BattleClass16C8C0();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_16C920 in main data. */
class BattleClass16C920 : public BattleEffect
{
public:
    BattleClass16C920()
    {
        unk36c = 0;
        unk460 = 0;
    }

    virtual ~BattleClass16C920();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    void* unk460;
    u8 unk464[0xC];
};

/** Battle object with vtable D_16C980 in main data. */
class BattleClass16C980 : public BattleModelEffect
{
public:
    BattleClass16C980()
    {
        unk36c = 0;
        unk250 = 0;
        unk24c = 0;
    }

    virtual ~BattleClass16C980();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    u8 unk220[0x2C];
    s32 unk24c;
    void* unk250;
    u8 unk254[0x4];
    void* unk258;
    float unk25c;
};

/** Battle object with vtable D_16E720 in main data. */
class BattleClass16E720 : public BattleModelEffect
{
public:
    BattleClass16E720();

    virtual ~BattleClass16E720();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    virtual void func_slot3C();

    void* unk220;
    void* unk224;
    void* unk228;
    s32 unk22c;
    float unk230;
    u8 unk234[0xC];
};

/** Battle object with vtable D_16E6C0 in main data. */
class BattleClass16E6C0 : public BattleClass16E720
{
public:
    BattleClass16E6C0()
    {
        unk260 = 40;
        unk270 = 1;
        unk240 = operator new[](160, 0);

        if (unk240 != 0)
        {
            for (s32 i = 0; i < 40; i++)
            {
                ((s32*)unk240)[i] = 0;
            }
        }
    }

    virtual ~BattleClass16E6C0();

    virtual void update();

    virtual void func_slot3C();

    void* unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    float unk268;
    float unk26c;
    s32 unk270;
    u8 unk274[0xC];
};

/** Battle object with vtable D_16F1D0 in main data. */
class BattleClass16F1D0 : public BattleModelEffect
{
public:
    virtual ~BattleClass16F1D0();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2);

    u8 unk220[0x10];
};

/** Battle object with vtable D_16F520 in main data. */
class BattleClass16F520 : public BattleEffect
{
public:
    virtual ~BattleClass16F520();

    virtual void update();

    void* unk460;
    u8 unk464[0xC];
};

/** Battle object with vtable D_16F8E0 in main data. */
class BattleClass16F8E0 : public BattleClass1701D0
{
public:
    BattleClass16F8E0()
    {
        unk510 = 0;
    }

    virtual ~BattleClass16F8E0();

    virtual void update();

    virtual void owner_slot18();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void owner_slot14();

    s32 unk510;
    u8 unk514[0x1C];
};

/** Battle object with vtable D_16FA10 in main data. */
class BattleClass16FA10 : public BattleClass16E720
{
public:
    BattleClass16FA10()
    {
        unk248 = 0;
        unk250 = 0;
    }

    virtual ~BattleClass16FA10();

    virtual void update();

    void* unk240;
    float unk244;
    float unk248;
    float unk24c;
    u8 unk250;
    u8 unk251[0xF];
};

/** Battle object with vtable D_16FA70 in main data. */
class BattleClass16FA70 : public BattleClass16E720
{
public:
    BattleClass16FA70()
    {
        unk24c = 0;
    }

    virtual ~BattleClass16FA70();

    virtual void update();

    void* unk240;
    float unk244;
    float unk248;
    u8 unk24c;
    u8 unk24d[0x3];
};

/** Battle object with vtable D_16FB00 in main data. */
class BattleClass16FB00 : public BattleClass16E720
{
public:
    BattleClass16FB00()
    {
        unk240 = 0;
    }

    virtual ~BattleClass16FB00();

    virtual void update();

    void* unk240;
    u8 unk244[0xC];
};

/** Battle object with vtable D_16FD60 in main data. */
class BattleClass16FD60 : public BattleEffect
{
public:
    BattleClass16FD60()
    {
        unk475 = 0;
        unk476 = 0;
    }

    virtual ~BattleClass16FD60();

    virtual void update();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);

    float unk460;
    float unk464;
    float unk468;
    u8 unk46c[0x4];
    float unk470;
    u8 unk474;
    u8 unk475;
    u8 unk476;
    u8 unk477[0x9];
};

/** Battle object with vtable D_16FDC0 in main data. */
class BattleClass16FDC0 : public BattleModelEffect
{
public:
    BattleClass16FDC0()
    {
        unk220 = 0;
    }

    virtual ~BattleClass16FDC0()
    {
    }

    virtual void update();

    void* unk220;
    u8 unk224[0xC];
};

/** Battle object with vtable D_16FE20 in main data. */
class BattleClass16FE20 : public BattleEffect
{
public:
    virtual ~BattleClass16FE20()
    {
    }

    virtual void update();

    float unk460;
    u8 unk464[0xC];
};

/** Battle object with vtable D_16FE80 in main data. */
class BattleClass16FE80 : public BattleClass15EDC0
{
public:
    virtual ~BattleClass16FE80();

    virtual void update();

    u8 unk240[0x10];
    FieldVec4A unk250;
    void* unk260;
    void* unk264;
    void* unk268;
    float unk26c;
    float unk270;
    u8 unk274;
    u8 unk275;
    u8 unk276[0x8A];
};

/** Battle object with vtable D_16FEE0 in main data. */
class BattleClass16FEE0 : public BattleClass15EDC0
{
public:
    virtual ~BattleClass16FEE0();

    virtual void update();

    FieldVec4A unk240;
    FieldVec4A unk250;
    void* unk260;
    float unk264;
    float unk268;
    float unk26c;
    float unk270;
    u8 unk274;
    u8 unk275;
    u8 unk276;
    u8 unk277[0x109];
    void* unk380;
    u8 unk384[0xC];
};

/** Battle object with vtable D_16FF40 in main data. */
class BattleClass16FF40 : public BattleClass15EDC0
{
public:
    virtual ~BattleClass16FF40();

    virtual void update();

    FieldVec4A unk240;
    void* unk250;
    void* unk254;
    float unk258;
    float unk25c;
    s32 unk260;
    u8 unk264;
    u8 unk265;
    u8 unk266[0x15A];
    s32 unk3c0;
    u8 unk3c4;
    u8 unk3c5[0xB];
};

/** Battle object with vtable D_16FFA0 in main data. */
class BattleClass16FFA0 : public BattleClass15EDC0
{
public:
    virtual ~BattleClass16FFA0();

    virtual void update();

    u8 unk240[0x24];
    void* unk264;
    u8 unk268[0x98];
    s32 unk300;
    u8 unk304[0xC];
};

/** Battle object with vtable D_170000 in main data. */
class BattleClass170000 : public BattleClass15EDC0
{
public:
    BattleClass170000()
    {
        unk250 = 0;
    }

    virtual ~BattleClass170000();

    virtual void update();

    FieldVec4A unk240;
    s32 unk250;
    u8 unk254[0xC];
};

/** Battle object with vtable D_170060 in main data. */
class BattleClass170060 : public BattleClass15EDC0
{
public:
    virtual ~BattleClass170060();

    virtual void update();

    void* unk240;
    float unk244;
    u8 unk248[0x8];
};

/** Battle object with vtable D_1702F0 in main data. */
class BattleClass1702F0 : public BattleEffect
{
public:
    virtual ~BattleClass1702F0();

    virtual void update();

    virtual void owner_slot28();

    virtual u8 func_slot30(void* value0, s32 value1, s32 value2, s32 value3);
};

/** Battle object with vtable D_170350 in main data. */
class BattleClass170350 : public BattleModelEffect
{
public:
    BattleClass170350()
    {
        unk220 = 0;
    }

    virtual ~BattleClass170350();

    virtual void update();

    void* unk220;
    u8 unk224[0xC];
};

/** Battle list node with vtable D_15FA70 in main data. */
class BattleClass15FA70 : public LibListSentinel
{
public:
    BattleClass15FA70()
    {
        unk24 = 0;
        unk30 = 0;
        unk40 = 0;
        unk4c = 0;
    }

    virtual ~BattleClass15FA70();

    FieldVec4A unk10;
    float unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    u8 unk44[0x8];
    u8 unk4c;
    u8 unk4d[0x3];
};

/** Battle list node holding one model effect, with vtable D_160120 in main data. */
class BattleClass160120 : public LibListSentinel
{
public:
    BattleClass160120()
    {
        unk34 = 0;
        unk38 = 0;
    }

    /** @brief Delete the held effect. */
    virtual ~BattleClass160120();

    FieldVec4A unk10;
    FieldVec4A unk20;
    void* unk30;
    BattleModelEffect* unk34;
    s32 unk38;
    s32 unk3c;
};

/** Base of the battle objects with vtable D_16BB00 in main data. */
class BattleClass16BB00
{
public:
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    u8 unk2c;
    u8 unk2d;
    u8 unk2e;
    u8 unk2f[0x1];
    void* unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;

    BattleClass16BB00()
    {
        unk2c = 0;
        unk2d = 0;
        unk2e = 0;
        unk34 = 0;
        unk3c = 1.0f;
        unk40 = 1.0f;
        unk30 = 0;
    }

    /** @brief Delete the array at unk30. */
    virtual ~BattleClass16BB00();

    virtual void* func_slot0C() = 0;

    virtual float func_slot10() = 0;
};

/** Battle object with vtable D_16BAE0 in main data. */
class BattleClass16BAE0 : public BattleClass16BB00
{
public:
    virtual ~BattleClass16BAE0();

    virtual void* func_slot0C();

    virtual float func_slot10();

    BattleObject* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
};

/** Battle object with vtable D_16CB30 in main data. */
class BattleClass16CB30 : public BattleClass16BB00
{
public:
    virtual ~BattleClass16CB30();

    virtual void* func_slot0C();

    virtual float func_slot10();

    void* unk50;
    void* unk54;
    u8 unk58[0x18];
};

/** Battle object with vtable D_16D650 in main data. */
class BattleClass16D650 : public BattleClass16BB00
{
public:
    virtual ~BattleClass16D650();

    virtual void* func_slot0C();

    virtual float func_slot10();

    void* unk50;
    u8 unk54[0xC];
};

/** Battle object with vtable D_16D690 in main data. */
class BattleClass16D690 : public BattleClass16BB00
{
public:
    virtual ~BattleClass16D690();

    virtual void* func_slot0C();

    virtual float func_slot10();

    void* unk50;
    void* unk54;
    s32 unk58;
    u8 unk5c[0x14];
};

/**
 * Base of the queues that play up to four voice lines one after the other, each after a delay, with vtable D_15BF40 in
 * main data. The queue deletes itself once every line has finished.
 */
class BattleClass15BF40 : public LibListObject
{
public:
    /** @brief Start with an empty queue and count it as running. */
    BattleClass15BF40();

    /** @brief Take the queue off the count of running ones. */
    virtual ~BattleClass15BF40();

    /** @brief Start the lines whose turn it is, and delete the queue when all have finished. */
    virtual void update();

    /**
     * @brief Start one line and keep its voice.
     * @param index Which line.
     */
    virtual void start_line(s32 index) = 0;

    s32 line_count;
    s32 unk18;
    s32 finished_count;
    s32 turn;
    float delay_scale;
    s32 files[4];
    s32 data[4];
    BattleActor* actors[4];
    s32 states[4];
    s32 voices[4];
    float delays[4];
    u8 has_length[4];
};

/** Voice line queue with vtable D_15BF00 in main data. */
class BattleClass15BF00 : public BattleClass15BF40
{
public:
    /** @brief Wait 0.18 of each line's length before the next. */
    BattleClass15BF00()
    {
        delay_scale = 0.18f;
    }

    virtual ~BattleClass15BF00();

    virtual void start_line(s32 index);
};

/** Voice line queue with vtable D_15BF20 in main data. */
class BattleClass15BF20 : public BattleClass15BF40
{
public:
    /** @brief Wait three quarters of each line's length before the next. */
    BattleClass15BF20()
    {
        delay_scale = 0.75f;
    }

    virtual ~BattleClass15BF20();

    virtual void start_line(s32 index);
};

#endif
