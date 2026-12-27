#include "overlays/3253-00/enemies/dorado.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"

struct Battle338840Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle338840Object8
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle338840Object6
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle338840Object9
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/**
 * @brief Rush at the nearest opponents, one after another.
 * @param rush_count Number of rushes.
 */
void BattleDoradoActor::update_rush(s32 rush_count)
{
    FieldVec4A position;
    FieldVec4A position2;
    Battle338840Object8 direction;
    Battle338840Object9 direction2;

    if (g_battle->status->phase >= 5)
    {
        this->effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(40, 0.0f, 0, 0);
        BattleMotionPlayer* slots = &motion_player;
        slots->motions[slots->index]->is_looping = 1;
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        Battle338840Object2* timing = (Battle338840Object2*)((u8*)action_data[action] + 0x20);

        if (!(motion_player.get_frame() < (float)(u32)timing->unk02))
        {
            get_direction_between_nodes(this, this->sound_emitter, target->sound_emitter, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            turn_to(&direction, 0.1f);
            clear_vector((LibVector4*)&position);
            clear_vector((LibVector4*)&position2);
            position2.w = 1.0f;
            this->effect.object =
                (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E5F58, &position,
                                                                &position2, 0, (Battle27BD10Object6*)&this->effect.slot, -1.0f);

            if (g_battle->app->effects->is_loaded(this->effect.pool, this->effect.slot, this->effect.serial) == 0)
            {
                this->effect.slot = -1;
                this->effect.serial = -1;
                this->effect.pool = -1;
                this->effect.object = 0;
            }

            if (is_other_object(this->effect.object, 0) != 0)
            {
                LibTransform* joint = control_joint3;
                position.x = 0.75f;
                position.y = 0.57f;
                position.z = 1.07f;
                this->effect.object->model_scale = position;
                this->effect.object->sound_emitter->parent_transform = joint;
                resident_sound_play_at(g_sound, 0x1D6, this->effect.object->sound_emitter, 0, 0, 0x7F, 0x7D0);
            }

            action_step++;
        }

        break;
    case 2:
        Battle338840Object6* timing2 = (Battle338840Object6*)((u8*)action_data[action] + 0x20);

        if (!(motion_player.get_frame() <= (float)(u32)timing2->unk04))
        {
            if (g_battle->app->effects->is_loaded(this->effect.pool, this->effect.slot, this->effect.serial) == 0)
            {
                this->effect.slot = -1;
                this->effect.serial = -1;
                this->effect.pool = -1;
                this->effect.object = 0;
            }

            BattleEffect* effect = this->effect.object;

            if (is_other_object(effect, 0) != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
                this->effect.object = 0;
            }
        }

        if (motion_player.get_frame() < (float)(u32)timing2->unk02)
        {
            if (action_counter2 >= rush_count)
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
            }
            else
            {
                void* world = g_battle->app->characters;
                find_nearest_actor((BattleCharacterManager*)world, (BattleActor*)this, (BattleActor**)&target,
                                   (character_flags(record) & 0x10) != 0);
                BattleActor* opponent = target;

                if (opponent == 0)
                {
                    action_step = 100;
                    battle_actor_set_state((Battle2A0720Object4*)this, 0);
                }
                else
                {
                    get_direction_between_nodes(this, this->sound_emitter, opponent->sound_emitter, (FieldVec4A*)&direction2);
                    direction2.unk04 = 0;
                    turn_to(&direction2, 0.5f);
                    hit_counts = 0;
                    action_step = 1;
                    action_counter2++;
                }
            }
        }

        break;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/**
 * @brief Fade out the effect.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleDoradoActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        effect.object = 0;
    }

    reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleDoradoActor::on_model_created()
{
    switch (record->character_id)
    {
    case 6:
        variant = 0;
        break;
    case 0x7A:
        variant = 1;
        break;
    case 0x7B:
        variant = 2;
        break;
    case 0x7C:
        variant = 3;
        break;
    case 0x7D:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
