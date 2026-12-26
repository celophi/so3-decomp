#include "overlays/3253-00/skills/sophia_attack_long_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/skill_rings.h"
#include "overlays/3253-00/system/battle_setup.h"

/** @brief Update the shot's flight. One kind of shot leaves a ring behind every ten ticks. */
void BattleSophiaPachinkoShot::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        BattleGeneralFlight::update();

        if (leaves_rings != 0)
        {
            ring_timer += g_frame_ticks;

            if (!(ring_timer < 10.0f))
            {
                ring_timer -= 10.0f;
                BattleShockWaveModel* ring = new (271, D_3E4AF0) BattleShockWaveModel;

                if (ring != 0)
                {
                    set_shared_texture((Battle39B040Object2*)ring, 0x1B, 10);
                    ring->facing = direction;
                    FieldVec4A ring_position = position;
                    ring->set_translation_vector((const LibVector4*)&ring_position);
                    set_skill_ring_shape(ring, 0x80808080, 0x80808080, 15.0f, 25.0f, 18.0f);
                    ring->set_range(0, 0);
                    FieldVec4A speed;
                    clear_vector((LibVector4*)&speed);
                    speed.y = 200.0f;
                    speed.x = 200.0f;
                    FieldVec4A acceleration;
                    clear_vector((LibVector4*)&acceleration);
                    acceleration.y = -50.0f;
                    acceleration.x = -50.0f;
                    SkillRingGrowth* outer_growth = (SkillRingGrowth*)&ring->outer_velocity;
                    outer_growth->set(speed, acceleration, -400.0f, -250.0f);
                    SkillRingGrowth* inner_growth = (SkillRingGrowth*)&ring->inner_velocity;
                    inner_growth->set(speed, acceleration, -400.0f, -250.0f);
                    bool is_added = 0;

                    if (ring->owner_slot08() != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                        if (slot >= 0)
                        {
                            is_added = 1;
                            ring->unk290 = 2;
                            ring->unk294 = slot;
                        }
                    }

                    if (!is_added)
                    {
                        ring->destroy();
                        ring = 0;
                        FlushCache(0);
                    }
                }

                if (ring == 0)
                {
                    battle_show_debug_text(new (306, D_3E4AF0) BattleDebugText, D_3E4B10);
                }
            }
        }
    }
}

/**
 * @brief Load the shot and set the time until its first ring. Only the shot of attack 8 leaves rings.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_pachinko_shot(BattleSophiaPachinkoShot* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(func_003C4680(self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    if (self->attack_index == 8)
    {
        self->leaves_rings = 1;
    }
    else
    {
        self->leaves_rings = 0;
    }

    self->ring_timer = 5.0f;
    return 1;
}

/** @brief Update the charge and fire the shot at the right frame. The attack number sets its range and homing. */
void BattleSophiaPachinkoCharge::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        return;
    }

    BattleEffect::update();

    if (is_fading != 0)
    {
        return;
    }

    switch (state)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 50.0f))
        {
            resident_sound_play_at(g_sound, 0x129, ((BattleActor*)unk338)->sound_emitter, 0, 0, 0x7F, 0);
            state++;
        }

        break;
    case 1:
    {
        float frame = battle_get_part_frame(&part_set);
        bool is_dash_shot = 0;
        float fire_frame;
        float range;

        if (attack_index == 2)
        {
            fire_frame = 82.0f;
            range = 750.0f;
        }
        else if (attack_index == 8)
        {
            fire_frame = 102.0f;
            range = 1000.0f;
        }
        else
        {
            fire_frame = 50.0f;
            is_dash_shot = 1;
        }

        if (!(frame < fire_frame))
        {
            state++;
            BattleSophiaPachinkoShot* shot = new (99, D_3E4AF0) BattleSophiaPachinkoShot;

            if (shot != 0)
            {
                BattleActor* shot_target = (BattleActor*)target;
                BattleActor* owner = (BattleActor*)unk338;
                set_effect_actors(*shot, shot_target, owner);
                set_effect_attack(*shot, attack_kind, attack_index);
                get_flight_settings(shot)->unk95 = 1;
                set_hit_flash((Battle3B4160Object*)&shot->unk290, 0x16, 0);
                float turn_limit;

                if (!is_dash_shot)
                {
                    FieldVec4A homing;
                    homing.x = 0.0f;
                    homing.w = 0.0f;
                    turn_limit = 0.08726646f;
                    homing.y = 0.0010471975f;
                    homing.z = 0.02617994f;
                    set_homing(shot, 2, homing, 50.0f);
                    shot->unk298 = 1;
                    *(float*)&shot->unk29c = range;
                    shot->hit_mode = 1;
                }
                else
                {
                    FieldVec4A homing;
                    turn_limit = 0.0f;
                    homing.x = 0.020943951f;
                    homing.w = 0.0f;
                    homing.y = 0.0045378557f;
                    homing.z = 0.34906584f;
                    set_homing(shot, 2, homing, 42.0f);
                    shot->unk298 = 1;
                    *(float*)&shot->unk29c = 850.0f;
                    void* weapon = lib_find_named_entry(owner->model, D_3E4B28);

                    if (weapon != 0)
                    {
                        get_flight_settings(shot)->tail_node = weapon;
                    }

                    get_flight_settings(shot)->unk9c = 1;
                    get_flight_settings(shot)->hit_target_flags = 3;
                    shot->hit_mode = 2;
                    shot->hit_interval = 12.0f;
                }

                FieldVec4A shot_position;

                if (get_emitter_position((Battle3B5BE0Object3*)&unk290, &shot_position, 2) == 0)
                {
                    shot_position = owner->position;

                    if (!is_dash_shot)
                    {
                        shot_position.y -= 175.0f;
                    }
                    else
                    {
                        shot_position.y -= 50.0f;
                    }
                }

                shot->position = shot_position;
                FieldVec4A shot_direction = direction;
                Battle2B2050Object* body_node = (Battle2B2050Object*)shot_target->body_joint;

                if (body_node->unk61 == 0)
                {
                    body_node->func_slot60();
                }

                FieldVec4A target_position;
                target_position.x = body_node->unk9c;
                target_position.y = body_node->unkac;
                target_position.z = body_node->unkbc;
                target_position.w = 1.0f;
                turn_direction_toward(&shot_position, &target_position, (Battle3ADD30Object*)&shot_direction, turn_limit, 0);
                shot->direction = shot_direction;
                shot->takes_rotation_direction = 0;
                FieldVec4A speed;
                clear_vector((LibVector4*)&speed);
                speed.x = 32.0f;
                speed.z = 32.0f;
                get_flight_settings(shot)->speed = speed;
                BattleIndexedData data;
                set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[owner->battle_slot]));
                s32 shape_data = battle_get_indexed_entry(&data, 0x22);
                shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 0x23) - shape_data);
                s32 model_data = battle_get_indexed_entry(&data, 0x21);
                s32 animation_data;

                if (attack_index == 2)
                {
                    animation_data = battle_get_indexed_entry(&data, 0x23);
                }
                else
                {
                    animation_data = battle_get_indexed_entry(&data, 0x24);
                }

                bool has_failed = 1;

                if (shot->load((void*)model_data, animation_data, shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

                    if (slot >= 0)
                    {
                        get_flight_settings(shot)->unk88 = 10.0f;
                        get_flight_settings(shot)->unk99 = 1;
                        shot->unk290 = 2;
                        shot->unk294 = slot;
                        has_failed = 0;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    shot = 0;
                    FlushCache(0);
                }
            }

            if (shot == 0)
            {
                battle_show_debug_text(new (203, D_3E4AF0) BattleDebugText, D_3E4B40);
            }

            resident_sound_play_at(g_sound, 0x12A, ((BattleActor*)unk338)->sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }
    }
}
