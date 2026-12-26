#include "overlays/3454-00/skills/strayer_void.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2B64D0Object2;
struct Battle2B64D0Object9;

/** @brief Find the nodes of the effect that turn and scroll. */
void BattleStrayerVoidEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    spin_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E06F0);
    aura_shape = (s32)lib_find_renderable_entry((LibEntryManager*)model, (const char*)D_3E0700);
    aura_ball_shape = (s32)lib_find_renderable_entry((LibEntryManager*)model, (const char*)D_3E0710);
}

struct Battle2B64D0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0x63];
    u8 unk308[44];
    BattleActor* unk334;
    Battle2B64D0Object9* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xF];
    u8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0x268];
    Battle2B64D0Object2* unk600[2];
    float unk608[2];
    s32 unk610;
    u8 unk614;
};

struct Battle2B64D0Object2
{
    u8 unk00[0x7D0];
    float unk7d0;
    float unk7d4;
};

struct Battle2B64D0Object3
{
    float unk00;
};

struct Battle2B64D0Object9
{
    u8 unk00[0x543];
    u8 unk543_0 : 1;
    u8 overrides_silent_hit : 1;
    u8 silent_hit : 1;
    u8 skips_push_turn : 1;
    u8 has_attack_connected : 1;
    u8 is_countered : 1;
    u8 has_neck_joint : 1;
    u8 is_strengthened : 1;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Update the field of strikes.
 *
 * While it is held, every opponent within range is hit at random moments and cannot act.
 *
 */
void BattleStrayerVoidEffect::update()
{
    Battle2B64D0Object6* self = (Battle2B64D0Object6*)this;
    s32 marker;
    FieldVec4A angles;
    FieldVec4A position;
    FieldVec4A hit_origin;
    FieldVec4A hit_point;
    FieldVec4A offset;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        ((BattleGeneralAttack*)self)->BattleGeneralAttack::update();
        s32 i = 0;

        while (i < 2)
        {
            Battle2B64D0Object2* aura = self->unk600[i];

            if (aura != 0)
            {
                float scroll_time = self->unk608[i] + g_frame_ticks;
                float phase = scroll_time * D_1B6158[i];

                if (!(phase <= 1.0f))
                {
                    phase -= 1.0f;
                    scroll_time = phase * D_1B6150[i];
                }

                self->unk608[i] = scroll_time;

                if (i == 0)
                {
                    aura->unk7d4 = phase;
                }
                else
                {
                    aura->unk7d0 = phase;
                }
            }

            i++;
        }

        s32 spin_node = self->unk610;
        void* spin_rotation = (void*)(spin_node + 0x30);

        if (spin_node != 0)
        {
            func_004CDA40(&angles, spin_rotation);
            float angle = angles.y + 0.12566371f * g_frame_ticks;
            angles.y = angle;

            if (!(angle < 6.2831855f))
            {
                angles.y = angle - 6.2831855f;
            }

            lib_quaternion_from_euler((FieldVec4B*)spin_rotation, (const float*)&angles);
        }

        switch (self->unk36f)
        {
        case 0:
            if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk36f++;
                return;
            }

            break;
        case 1:
            position = self->unk60;
            s32 side = battle_get_side(self->unk334, self->unk338) & 0xFF;

            if (g_battle->status->phase <= 4)
            {
                Battle2B64D0Object3* hit_timer = (Battle2B64D0Object3*)self->unk308;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 j = 0;

                while (j < 0xB)
                {
                    BattleActor* target = characters->actors[j];

                    if (target != 0 && (side & 0xFF) == (battle_get_side(target, self->unk338) & 0xFF) && !target->is_down() &&
                        !is_out_of_battle((const BattleObjectB84*)target) && is_actor_in_range(&position, target, 1000.0f))
                    {
                        if (hit_timer->unk00 <= 0.0f && (resident_next_random_word() & 0xFF) <= 0x12)
                        {
                            hit_timer->unk00 = self->unk350 + 25.0f * resident_random_fraction();
                            hit_origin = self->unk60;
                            hit_point = target->position;
                            float height = target->height;
                            hit_point.y -= 0.3f * height;
                            vu0_subtract_xyz(&offset, &hit_origin, &hit_point);
                            offset.y = 0.0f;
                            lib_normalize_vector3((float*)&offset);
                            float reach = target->radius;
                            float distance = 1.15f;
                            distance *= reach;
                            hit_point.x += offset.x * distance;
                            hit_point.z += offset.z * distance;
                            self->unk338->overrides_silent_hit = 1;
                            self->unk338->silent_hit = 1;
                            battle_apply_attack_hit(self->unk338, target, &hit_point, self->unk358, self->unk35c, &hit_origin,
                                                    (s32)(self->unk394 * (32.0f + 32.0f * resident_random_fraction())), 0, 0);
                            self->unk338->overrides_silent_hit = 0;
                        }

                        if (!((BattleActor*)target)->get_actor_disable_flags() && target->is_actor_invincible() == 0)
                        {
                            target->func_002AA980();
                        }
                    }

                    hit_timer++;
                    j++;
                }
            }

            if (self->unk614 != 0)
            {
                self->unk36f++;
            }

            break;
        }
    }
}

/**
 * @brief Stop the ability, fade its effect out and make Fayt visible again.
 */
void BattleFaytActor::stop_strayer_void()
{
    ability_active = 0;
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        sequencer->signals[7] = 1;
    }

    release_sequencer(0xC);

    if (g_battle->status->phase <= 5)
    {
        ability_effect.release(0.035714287f);
    }
    else
    {
        ability_effect.object = 0;
    }

    set_model_render_mode(0);
    FieldVec4A color = scale;
    color.w = 1.0f;
    battle_effect_body_set_color((Battle270810Object6*)this, &color);
}

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;

/**
 * @brief Get the reach of an attack.
 * @param actor Attacker.
 * @return Reach.
 */
static inline float attack_range(const BattleFaytActor* actor)
{
    return actor->max_reach;
}

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(BattleStrayerVoidEffect* effect, s32 kind, s32 index)
{
    effect->set_attack(kind, index);
}

/**
 * @brief Update the ability that strikes a wide area and ends next to the target.
 *
 * The first part can be kept up with the button and fury. Then Fayt fades away, appears again beside his target and strikes once more.
 *
 */
void BattleFaytActor::update_strayer_void_skill()
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A color;
    FieldVec4A target_position;
    FieldVec4A target_forward;
    FieldVec4A place;
    FieldVec4A new_rotation;
    FieldVec4A direction;
    FieldVec4A angles;

    switch (action_step)
    {
    case 0:
        end_enchant_weapon();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        unk2ee8 = 0;
        void* record = &ability_data[find_ability_slot(ability)];
        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        BattleStrayerVoidEffect* new_effect = new (0) BattleStrayerVoidEffect;
        BattleStrayerVoidEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(this->target, this);
            set_origin(effect, 2, ability);
            position = this->position;
            effect->position = position;
            rotation = this->rotation;
            effect->rotation = rotation;
            effect->emitter_count = 0xD;
            void* record2 = &ability_data[find_ability_slot(ability)];
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record2, (s32)3);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record2, (s32)4) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record2, (s32)2)),
                                        battle_get_indexed_entry((BattleIndexedData*)record2, (s32)4), copy, 1) &
                    0xFF)
                {
                    BattleEffectManager* manager = g_battle->app->effects;
                    s32 slot = manager->add(effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (const char*)D_3E06E0);
                        effect->hit_mode = 2;
                        effect->hit_interval = 24.0f;
                        effect->pool = 2;
                        effect->slot = slot;
                        has_failed = 0;
                        unk2ee8 = 1;
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = manager->get_serial((s32)2, slot);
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

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            action_step++;
            set_motion_repeat(&part_set, (u8)1);
            strayer_void_timer = 0.0f;
        }

        break;
    case 2:
        if (action_counter2 == 0 && check_chain_input((s32)0x1A, (s32)0, -100) != 0)
        {
            action_counter2 = 1;
        }

        bool has_ended = 0;
        float timer = strayer_void_timer + g_frame_ticks;
        strayer_void_timer = timer;

        if (!(timer < 4.0f))
        {
            strayer_void_timer = 0.0f;

            if (action_counter2 != 0 && pay_skill_step_fury((s32)0x1A, (s32)0, (s32)1) != 0)
            {
                action_counter2 = 0;
            }
            else
            {
                has_ended = 1;
            }
        }

        if (g_battle->status->phase <= 5 && has_ended)
        {
            set_motion_repeat(&part_set, (u8)0);
            set_motion_hold(&part_set, (u8)1);
            battle_set_part_frame(&part_set, (float)128.0f);
            BattleStrayerVoidEffect* effect2 = (BattleStrayerVoidEffect*)ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = ability_effect.is_registered();

                if (alive)
                {
                    set_motion_repeat((BattlePartSet*)&effect2->part_set, (u8)0);
                    set_motion_hold((BattlePartSet*)&effect2->part_set, (u8)1);
                    battle_set_part_frame((BattlePartSet*)&effect2->part_set, (float)128.0f);
                }
                else
                {
                    ability_effect.object = 0;
                }
            }

            action_step++;
            BattleSequencer* sequencer2 = sequencer;

            if (sequencer2 != 0)
            {
                sequencer2->signals[7] = 1;
                BattleSequencer* sequencer3 = sequencer;

                if (sequencer3 != 0)
                {
                    g_battle->app->sequencers->schedule_release(sequencer3, 20);
                    sequencer = 0;
                    return;
                }
            }
        }

        break;
    case 3:
        float frame = battle_get_part_frame(&part_set);

        if (!(frame < 146.0f))
        {
            ((BattleModelObject*)this)->set_model_render_mode((s32)2);
            color = scale;
            float frames_left = 151.0f - frame;
            frames_left = ee_max(frames_left, 0.0f);
            color.w = 0.2f * frames_left;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);
        }

        if (is_motion_held(&part_set) != 0)
        {
            battle_set_part_frame(&part_set, (float)154.0f);
            set_motion_hold(&part_set, (u8)0);
            resume_motion(&part_set);
            BattleStrayerVoidEffect* effect3 = (BattleStrayerVoidEffect*)ability_effect.object;

            if (effect3 != 0)
            {
                bool alive = ability_effect.is_registered();

                if (alive)
                {
                    battle_set_part_frame((BattlePartSet*)&effect3->part_set, (float)154.0f);
                    effect3->is_ending = 1;
                    set_motion_repeat((BattlePartSet*)&effect3->part_set, (u8)0);
                    set_motion_hold((BattlePartSet*)&effect3->part_set, (u8)0);
                    resume_motion((BattlePartSet*)&effect3->part_set);
                    effect3->hit_interval = 100.0f;
                    effect3->add_window((s32)4, (float)170.0f, (float)184.0f);
                }

                ability_effect.object = 0;
            }

            action_step++;
            strayer_void_timer = 0.0f;
            float saved_reach = max_reach;

            if (unk2ee8 != 0)
            {
                max_reach = 300.0f;
            }
            else
            {
                max_reach = 120.0f;
            }

            LibTransform* body_node = (LibTransform*)this->target->body_joint;

            if (body_node->matrix_ready == 0)
            {
                body_node->update_transform_matrix();
            }

            target_position.x = body_node->transform.m[0][3];
            target_position.y = body_node->transform.m[1][3];
            target_position.z = body_node->transform.m[2][3];
            target_position.w = 1.0f;
            ((FieldVec4B*)&this->target->rotation)->lib_quaternion_inverse_z_direction(&target_forward);
            vu0_scale_and_subtract_xyz(&destination, &target_forward, &target_position, attack_range(this) + (radius + body_radius(this->target)));
            bool has_place = 0;
            BattleActor* target = this->target;
            this->target = 0;

            if (find_reachable_place(&place, 1))
            {
                this->target = target;
                has_place = 1;
            }
            else
            {
                this->target = target;

                if (find_reachable_place(&place, 1))
                {
                    has_place = 1;
                }
            }

            max_reach = saved_reach;

            if (has_place)
            {
                skip_motion_movement(&part_set);
                vu0_difference_xyz_vf1(&direction, &place, &this->target->position);
                direction.y = 0.0f;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&new_rotation, (const float*)&angles);
                this->position = place;
                this->rotation = new_rotation;

                if (effect3 != 0)
                {
                    effect3->position = place;
                    effect3->rotation = new_rotation;
                }

                LibTransform* transform = sound_emitter;
                transform->set_translation_vector((const LibVector4*)((s32)&place));
                transform->update_transform_matrix();
                transform->unk20e_0 = 1;
                transform->unk20e_1 = 0;
                ee_transpose_matrix(&transform->transposed_transform, &transform->transform);
                BattleIndexedData* record3 = &ability_data[find_ability_slot(ability)];
                BattleEffectSettings settings;
                settings.data = record3;
                settings.model_entry = 0;
                settings.animation_entry = 1;
                FieldVec4A effect_position;
                effect_position = place;
                effect_position.y -= 150.0f;
                settings.position = &effect_position;
                settings.attacker = this;
                settings.target = this;
                create_effect_from_settings(&settings);
                sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record3, (s32)8));
                return;
            }
        }

        break;
    case 4:
        float timer2 = strayer_void_timer + g_frame_ticks;
        strayer_void_timer = timer2;

        if (!(timer2 < 5.0f))
        {
            ((BattleModelObject*)this)->set_model_render_mode((s32)0);
            timer2 = 5.0f;
            action_step++;
        }

        float height = 0.2f * timer2;
        FieldVec4A color2;
        color2 = scale;
        color2.w = height;
        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        break;
    default:
        if (unk2ee8 == 0)
        {
            update_player_action();
        }

        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (s32)0);
            release_sequencer(3);
        }

        break;
    }
}
