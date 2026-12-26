#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_BOSS_DYING_EFFECT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_BOSS_DYING_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_item_effects.h"

struct Battle26E1D0Object2;
struct Battle26E1D0Object3;
struct Battle26E380Object2;
struct Battle26E450Object5;
struct Battle26E450Object6;
struct Battle26FA20Object;
class BattleActor;

/** Battle object with vtable D_15AB90 in main data. */
class BattleBossDyingEffect : public BattleItemEffect
{
public:
    BattleBossDyingEffect()
    {
        model_owner = 0;
        unk488 = 0;
        eyes = 0;
        is_start_requested = 0;
        is_started = 0;
        shrinks_boss = 1;
        unk4b0 = 0;
        sequencer_data = 0;
        noise = 0;
        boss = 0;
        file = 0;
        unk4a3 = 0;
        is_release_allowed = 0;
    }

    virtual ~BattleBossDyingEffect();

    virtual void update();

    virtual void set_up();

    virtual void release();

    void* boss;
    void* model_owner;
    s32 unk488;
    s32 unk48c;
    s32 eyes;
    s32 eye_count;
    s32 file;
    void* noise;
    u8 is_start_requested;
    u8 is_started;
    u8 shrinks_boss;
    u8 unk4a3;
    u8 is_release_allowed;
    u8 unk4a5[0x3];
    float shrink_time;
    s32 sequencer_data;
    Battle26FA20Object* unk4b0;
    u8 unk4b4[0xC];
};

/**
 * @brief Scale the model of a dying boss, and fade its parts and emitters along with it.
 * @param self Lists of the model's emitters and eyes.
 * @param model_scale New scale.
 */
void scale_dying_model(Battle26E1D0Object2* self, Battle26E1D0Object3* model_scale);

/**
 * @brief List the particle emitters of a dying boss.
 * @param self Receives the list.
 * @return 1 on success, 0 without memory.
 */
s32 collect_model_emitters(Battle26E380Object2* self);

/**
 * @brief Collect the parts of a boss that have to shrink with its model.
 * @param self Receives the boss and the lists.
 * @param actor Dying boss.
 * @return 1 on success, 0 without memory.
 */
s32 prepare_dying_model(Battle26E450Object6* self, Battle26E450Object5* actor);

/**
 * @brief Choose the dying effect for a boss by its enemy kind, or by its radius.
 * @param self Dying boss.
 * @return Number of the effect file, 0 for the largest boss to 3 for the smallest, or 4 for the effect with noise.
 */
s32 get_dying_effect_kind(BattleActor* self);

#endif
