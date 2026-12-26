#include "overlays/3454-00/skills/shisentou.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop the hits and the emitters of the shock wave. It is released once its particles are gone.
 * @param self Shock wave effect.
 */
void fade_out_shisentou(BattleShisentouEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        self->is_ending = 1;
        stop_effect_emitters(&self->pool);
        self->advances_motion = 0;
    }

    self->fade_timer += g_frame_ticks;
}

/** @brief Find the node the hits are tested at. */
void BattleShisentouEffect::on_model_created()
{
    hit_node = (LibTransform*)lib_find_named_entry(model, (const char*)D_3E06E0);
}

/** @brief Update the shock wave: it can hit from tick 39 to 69, and is released after its last particle. */
void BattleShisentouEffect::update()
{
    FieldVec4A hit_position;
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    {
        {
            BattleEffect::update();

            if (!battle_part_is_finished(&part_set) && is_ending == 0)
            {
                float time = timer;

                if (39.0f <= time && time <= 69.0f && (s32)((BattleActor*)this->target)->owner != 0)
                {
                    LibTransform* node = this->hit_node;

                    if (node != 0)
                    {
                        if (node->matrix_ready == 0)
                        {
                            node->update_transform_matrix();
                        }

                        LibTransform* hit_node = this->hit_node;
                        hit_position.x = hit_node->transform.m[0][3];
                        hit_position.y = hit_node->transform.m[1][3];
                        hit_position.z = hit_node->transform.m[2][3];
                        hit_position.w = 1.0f;
                    }
                    else
                    {
                        hit_position = position;
                    }

                    test_effect_hit((BattleEffectOwner*)&pool, &hit_position, 0xF, 4);
                }

                time += g_frame_ticks;
                timer = time;
                return;
            }

            if (!((BattleEffectOwner*)(&pool))->has_live_particles())
            {
                is_finished = 1;
                ((BattleModelSettings*)&pool)->release();
            }
        }
    }
}

/** @brief Destroy the object. */
BattleShisentouEffect::~BattleShisentouEffect()
{
}

struct BattleIndexedData;

class BattleShisentouEffect;

/**
 * @brief Stop Shisentou: release its sounds and end the shock wave.
 */
void BattleNelActor::stop_shisentou()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleShisentouEffect* effect = (BattleShisentouEffect*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_ending = 1;
                stop_effect_emitters(&effect->pool);
                effect->advances_motion = 0;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Shisentou: create the shock wave at Nel's place and wait for the end of the motion.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleNelActor::update_shisentou_skill()
{
    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        BattleShisentouEffect* made = new (0) BattleShisentouEffect;
        BattleShisentouEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            FieldVec4A start_position = position;
            effect->position = start_position;
            FieldVec4A start_rotation = *(FieldVec4A*)&sound_emitter->orientation;
            effect->rotation = start_rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            void* manager = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (manager != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), (s32)manager, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    effect_slot = effects->add(effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (char*)D_3E06E0);
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        has_failed = 0;
                        ability_effect.pool = 2;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = effects->get_serial(2, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = effect;
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
