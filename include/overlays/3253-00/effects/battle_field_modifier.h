#ifndef SO3_OVERLAYS_3253_00_EFFECTS_BATTLE_FIELD_MODIFIER_H
#define SO3_OVERLAYS_3253_00_EFFECTS_BATTLE_FIELD_MODIFIER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class BattleFieldModifier;
class BattleRisingGround;
class BattleFieldModifier;
struct Battle3B02D0Object;
struct Battle3B1590Object2;
struct Battle3B19C0Object;
struct Battle3B1BB0Object7;
struct Battle3B2210Object;
struct Battle3B22B0Object;

/** Disc of ground that is raised or tinted for a while, with vtable D_169250 in main data. */
class BattleFieldModifier : public LibListSentinel
{
public:
    BattleFieldModifier();

    virtual ~BattleFieldModifier();

    virtual void func_slot0C(void* mesh);

    virtual void func_slot10() = 0;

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

/** Field modifier with vtable D_169230 in main data. */
class BattleSinkingGround : public BattleFieldModifier
{
public:
    virtual ~BattleSinkingGround();

    virtual void func_slot0C(void* mesh);

    virtual void func_slot10();

    FieldVec4A unk60;
};

/** Field modifier with vtable D_169210 in main data. */
class BattleRisingGround : public BattleFieldModifier
{
public:
    virtual ~BattleRisingGround();

    virtual void func_slot0C(void* mesh);

    virtual void func_slot10();

    FieldVec4A unk60;
};

/**
 * @brief Subtract from the heights of the ground model and of the ground grid. Each vertex moves by its own weight.
 * @param self Modifier with the weights.
 * @param rate Change per tick at full weight.
 */
void subtract_from_field_heights(BattleRisingGround* self, float rate);

/**
 * @brief Add to the heights of the ground model and of the ground grid. Each vertex moves by its own weight.
 * @param self Modifier with the weights.
 * @param rate Change per tick at full weight.
 */
void add_to_field_heights(BattleFieldModifier* self, float rate);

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

/**
 * @brief Construct the list of field modifiers. It attaches an entry to every ground part and remembers the original heights of the ground grid and how far each object stands above it.
 * @param self List to construct.
 * @return The list.
 */
s32 func_003AC6F0(Battle3B1BB0Object7* self);

void* func_003ACE70(Battle3B2210Object* self, s16 flags);

void* func_003ACF10(Battle3B22B0Object* self);

#endif
