#ifndef SO3_OVERLAYS_3454_00_BATTLE_ATTACK_H
#define SO3_OVERLAYS_3454_00_BATTLE_ATTACK_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_170160 in main data. */
class BattleGeneralAttack : public BattleEffect
{
public:
    BattleGeneralAttack();

    virtual ~BattleGeneralAttack()
    {
    }

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor();

    /** @brief End the hit test of the cord when it touches the ground. It counts as a hit without an actor. */
    void end_beyond_lure_on_ground();

    /** @brief End the hit test of the cord when it touches a field object. It counts as a hit without an actor. */
    void end_beyond_lure_on_object();

    /**
     * @brief Load the attack and choose how it hits.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_been_bugger_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load the attack so that it hits one target only, of any kind.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_beyond_lure(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load the attack so that it can hit several actors.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the attack.
     * @return Whether loading worked.
     */
    u8 load_general_attack(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load a motion into a slot of a body.
     * @param data Motion data, or 0.
     * @param slot Slot to fill.
     * @param motion Motion number for the slot.
     * @param replace Nonzero to free the old motion first.
     * @return Nonzero if it was loaded.
     */
    u8 load_motion(s32 data, u32 slot, u8 motion, s32 replace);

    /**
     * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
     * @param index Distance to use.
     */
    void place_uraouka_sakkou(s32 index);

    /**
     * @brief Start a sequence that belongs to the effect.
     * @param data Sequence data.
     * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
     */
    void start_effect_sequencer(void* data, s32 stays_in_place);

    u8 unk460[0x1C];
    float unk47c;
    float unk480;
    u8 unk484[0x1];
    u8 unk485;
    u8 unk486;
#ifdef SO3_BATTLE_3253
    u8 unk487[0x3D];
#else
    u8 unk487[0x5];
    void* unk48c;
    void* unk490;
    u8 unk494[0x4];
    s32 unk498;
    s32 unk49c;
    s32 unk4a0;
    s8 unk4a4;
    u8 unk4a5[0x1];
    s8 unk4a6;
    u8 unk4a7[0x7];
    s8 unk4ae;
    u8 unk4af[0x21];
#endif
    float unk4d0;
#ifdef SO3_BATTLE_3253
    u8 unk4d4[0x20];
#else
    u8 unk4d4[0x24];
#endif
    float unk4f8;
#ifdef SO3_BATTLE_3253
    u8 unk4fc[0x68];
#else
    u8 unk4fc[0x74];
#endif
    float unk570;
#ifdef SO3_BATTLE_3253
    u8 unk574[0x70];
#else
    u8 unk574[0x7C];
#endif
    s32 window_count;
    u8 hit_target_flags;
    u8 window_index;
    u8 has_hit;
#ifndef SO3_BATTLE_3253
    u8 unk5f7;
#endif
    u8 ends_with_animation;
    u8 releases_at_end;
#ifdef SO3_BATTLE_3253
    u8 unk5fa[0xF];
#else
    u8 unk5fa[0x6];
#endif
};

#endif
