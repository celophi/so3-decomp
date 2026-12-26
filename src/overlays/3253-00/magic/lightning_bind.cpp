#include "overlays/3253-00/magic/lightning_bind.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/lightning_blast_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Shoot the lightning of Lightning Blast from the hand of the caster toward the first target.
 */
void BattleMagicScript::create_lightning_blast()
{
    FieldVec4A position;
    FieldVec4A goal;
    FieldVec4A direction;
    BattleLightningBlast* blast = new (133, D_3E88F0) BattleLightningBlast;

    if (blast != 0)
    {
        LibTransform* hand = (LibTransform*)caster->control_joint2;

        if (hand == 0)
        {
            func_115C20(136, D_3E88F0, 0x18A88, 0, 0, 0, 0);
        }

        if (hand->matrix_ready == 0)
        {
            hand->update_transform_matrix();
        }

        position.x = hand->transform.m[0][3];
        position.y = hand->transform.m[1][3];
        position.z = hand->transform.m[2][3];
        position.w = 1.0f;
        BattleActorBody* target_actor = (BattleActorBody*)targets[0];
        goal = target_actor->position;
        goal.y -= 0.5f * target_actor->height;
        func_004E7600(((u8*)&caster->rotation), &direction);
        turn_direction_by_yaw_pitch(&position, &goal, &direction, 0.5235988f, 0.7853982f);
        direction.w = 0.0f;
        position.x += 20.0f * direction.x;
        position.z += 20.0f * direction.z;
        blast->direction = direction;
        blast->position = position;
        blast->target = (BattleActor*)target_actor;
        blast->caster = caster;
        blast->attack_kind = 0;
        blast->attack_index = 4;
        blast->texture = battle_get_indexed_entry(&data, 0);
        bool has_failed = true;

        if (((BattleLightningBlast*)blast)->create() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), blast, 1, 2);

            if (slot >= 0)
            {
                effects[0].slot = slot;
                has_failed = false;
                effects[0].pool = 2;
            }
        }

        if (has_failed)
        {
            blast->destroy();
            blast = 0;
            FlushCache(0);
        }
    }

    effects[0].effect = (BattleEffect*)blast;

    if (blast == 0)
    {
        battle_show_debug_text(new (185, D_3E88F0) BattleDebugText, D_3E8910);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 1));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (189, D_3E88F0) BattleDebugText, D_3E8930);
    }
}

/**
 * @brief Run the spell Lightning Blast. It ends when the lightning is over; the caster is free after 45 ticks.
 */
void BattleMagicScript::update_lightning_blast_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            step = 1;

            if (state.is_file_borrowed == 0)
            {
                ::create_magic_start_rings(this, 0.75f);
            }
            else
            {
                state.is_caster_free = 1;
            }

            create_lightning_blast();
            break;
        case 1:
            if (this->sequencer != 0)
            {
                float sequence_time = second_timer + g_frame_ticks;
                second_timer = sequence_time;

                if (!(sequence_time < 35.0f))
                {
                    void* sequencer = this->sequencer;

                    if (sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
                        this->sequencer = 0;
                    }
                }
            }

            BattleLightningBlast* blast = (BattleLightningBlast*)effects[0].effect;

            if (blast != 0 && blast->is_finished != 0)
            {
                battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, effects[0].pool, effects[0].slot);
                effects[0].effect = 0;
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_index = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer + g_frame_ticks;
            timer = time;

            if (!(time < 45.0f))
            {
                state.is_caster_free = 1;
            }
        }
    }
}
