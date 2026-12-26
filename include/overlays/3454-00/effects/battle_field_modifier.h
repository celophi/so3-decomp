#ifndef SO3_OVERLAYS_3454_00_EFFECTS_BATTLE_FIELD_MODIFIER_H
#define SO3_OVERLAYS_3454_00_EFFECTS_BATTLE_FIELD_MODIFIER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/model.h"

class BattleFieldModifier;
class BattleRisingGround;
class BattleFieldModifier;
struct Battle3B02D0Object;
struct Battle3B1590Object2;
struct Battle3B19C0Object;
class BattleFieldModifiers;
struct Battle3B2210Object;
class BattleFieldModifierShape;
struct Battle3B15E0Object;
struct Battle3B15E0Object2;
struct Battle3B15E0Object5;
struct Battle3B15E0Object6;
class Battle3B1AA0Object;
struct Battle3B1BB0Object2;
struct Battle3B1BB0Object4;

struct LibEntryOutput;
class LibTransform;

/** Model entry that offsets the vertices of the ground, with vtable D_16F4F0 in main data. */
class BattleFieldModifierShape : public LibClass1734B0
{
public:
    BattleFieldModifierShape();

    virtual ~BattleFieldModifierShape();

    /** Apply the height changes to the vertices of a ground part. The first pass only counts the vertices and the second one stores where they are. */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /** Return one. */
    virtual s32 func_slot14();

    /** Return one. */
    virtual s32 func_slot1C(LibTransform* root);

    /** Do nothing. */
    virtual void func_003CB180();

    BattleFieldModifiers* unk30;
    void* unk34;
    float* unk38;
    s32 unk3c;
    s32 unk40;
    s8 unk44;
};

/** List of the modifiers that bend the ground, with vtable D_16F4D0 in main data. */
class BattleFieldModifiers : public LibListObject
{
public:
    BattleFieldModifiers();

    virtual ~BattleFieldModifiers();

    /** Run all modifiers of the battle field. The ground grid gets the new heights, the objects on the ground move with it, and finished modifiers are */
    virtual void update();

    Battle3B1AA0Object* unk14;
    Battle3B1BB0Object2* unk18;
    s32 unk1c;
    Battle3B1BB0Object4* unk20;
    Battle3B15E0Object6* unk24;
    Battle3B15E0Object5* unk28;
    s32 unk2c;
    s32 unk30;
    Battle3B15E0Object* unk34;
    Battle3B15E0Object2* unk38;
    s8 unk3c;
    u8 unk3d[0x3];
};

/** Disc of ground that is raised or tinted for a while, with vtable D_16F4B0 in main data. */
class BattleFieldModifier : public LibListSentinel
{
public:
    BattleFieldModifier();

    virtual ~BattleFieldModifier();

    virtual void func_slot0C(void* mesh);

    virtual void func_slot10() = 0;

    /**
     * @brief Add to the heights of the ground model and of the ground grid. Each vertex moves by its own weight.
     * @param rate Change per tick at full weight.
     */
    void add_to_field_heights(float rate);

    s32* unk0c;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    void* unk40;
    void** unk44;
    u8 unk48[0x8];
    float unk50;
    u8 unk54;
    u8 unk55;
    u8 unk56;
};

/** Field modifier with vtable D_16F490 in main data. */
class BattleSinkingGround : public BattleFieldModifier
{
public:
    virtual ~BattleSinkingGround();

    virtual void func_slot0C(void* mesh);

    virtual void func_slot10();

    FieldVec4A unk60;
};

/** Field modifier with vtable D_16F470 in main data. */
class BattleRisingGround : public BattleFieldModifier
{
public:
    virtual ~BattleRisingGround();

    virtual void func_slot0C(void* mesh);

    virtual void func_slot10();

    /**
     * @brief Subtract from the heights of the ground model and of the ground grid. Each vertex moves by its own weight.
     * @param rate Change per tick at full weight.
     */
    void subtract_from_field_heights(float rate);

    FieldVec4A unk60;
};

/**
 * @brief Let the ground swing up and down. The swing grows at the start and dies down at the end.
 * @param self Modifier with the weights.
 * @param angular_speed Speed of the swing in radians per tick.
 * @param fade_in Time at which the swing has its full strength.
 * @param fade_out Time from which the swing gets weaker.
 */
void swing_field_heights(Battle3B02D0Object* self, float angular_speed, float fade_in, float fade_out);

/**
 * @brief Add a modifier to the battle field and start it.
 * @param self Object that keeps the list.
 * @param modifier Modifier to add.
 */
void add_field_modifier(Battle3B1590Object2* self, BattleFieldModifier* modifier);

/**
 * @brief Allocate the vertex tables of every ground part that has counted its vertices.
 * @param self List of modifiers that owns the parts.
 */
void allocate_height_offsets(Battle3B19C0Object* self);

#endif
