#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ROCK_EMITTER_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ROCK_EMITTER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_stage.h"

struct Battle267810Object;
struct Battle267990Owner;
class Battle268550Object4;

/** Battle effect with vtable D_15F0C0 in main data. */
class BattleContactEffect : public BattleEffect, public BattleContactHandler
{
public:
    virtual ~BattleContactEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual s32 func_slot0C();

    /**
     * @brief Create the model of the effect, register it and take its radius from its shape.
     * @param model Model data.
     * @param motion Motion data.
     * @param shape Collision shape data.
     * @param extra Passed on to the effect base.
     * @return 1 on success, otherwise 0.
     */
    s32 func_002686C0(void* model, s32 motion, s32 shape, s32 extra);

    float radius;
    u8 unk484;
    u8 unk485[0xB];
    u8 contact_flags;
    u8 pad491[0x3];
    float unk494;
    float unk498;
    u8 unk49c;
    s8 unk49d;
    u8 unk49e[0x2];
    float unk4a0;
    float unk4a4;
    float unk4a8;
    s32 unk4ac;
    s32 unk4b0;
    s32 unk4b4;
    float unk4b8;
    u8 unk4bc[0x4];
    FieldVec4A velocity;
};

/**
 * @brief Set up a rock emitter without paths.
 * @param self Rock emitter.
 * @param file Rock file of the stage.
 * @param kind 0 for no rocks, 1 for few rocks, 2 for many rocks.
 */
void reset_rock_emitter(Battle267810Object* self, s32 file, s32 kind);

/**
 * @brief Create a falling rock and launch it along one of the emitter's paths.
 * @param owner Rock emitter.
 * @param kind Size of the rock, from 0 to 2.
 */
void emit_falling_rock(Battle267990Owner* owner, s32 kind);

/**
 * @brief Take a ball out of the table of active balls.
 * @param self Ball that goes away.
 */
void unregister_ball(void* self);

s32 construct_attack_ball(void* memory);

/**
 * @brief Hit the actors a ball touches, each one again only after an interval.
 * @param self Ball or other effect with a hit callback.
 */
void hit_touched_actors(Battle268550Object4* self);

#endif
