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
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

s32 func_00473940(void* object0, const char* name);

/** @brief Find the nodes of the effect that turn and scroll. */
void BattleStrayerVoidEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    spin_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E06F0);
    aura_shape = func_00473940(model, (const char*)D_3E0700);
    aura_ball_shape = func_00473940(model, (const char*)D_3E0710);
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

float func_004CE4C0(void* object0, const void* object1);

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
        func_003C83D0((Battle3C83D0Object6*)self);
        s32 i = 0;

        while (i < 2)
        {
            Battle2B64D0Object2* aura = self->unk600[i];

            if (aura != 0)
            {
                float scroll_time = self->unk608[i] + D_1B6688;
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
            float angle = angles.y + 0.12566371f * D_1B6688;
            angles.y = angle;

            if (!(angle < 6.2831855f))
            {
                angles.y = angle - 6.2831855f;
            }

            func_004CE4C0(spin_rotation, &angles);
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
                        if (hit_timer->unk00 <= 0.0f && (func_0010CF80() & 0xFF) <= 0x12)
                        {
                            hit_timer->unk00 = self->unk350 + 25.0f * func_0010C8E0();
                            hit_origin = self->unk60;
                            hit_point = target->position;
                            float height = target->height;
                            hit_point.y -= 0.3f * height;
                            vu0_subtract_xyz(&offset, &hit_origin, &hit_point);
                            offset.y = 0.0f;
                            func_004CF5E0(&offset);
                            float reach = target->radius;
                            float distance = 1.15f;
                            distance *= reach;
                            hit_point.x += offset.x * distance;
                            hit_point.z += offset.z * distance;
                            self->unk338->overrides_silent_hit = 1;
                            self->unk338->silent_hit = 1;
                            battle_apply_attack_hit(self->unk338, target, &hit_point, self->unk358, self->unk35c, &hit_origin,
                                                    (s32)(self->unk394 * (32.0f + 32.0f * func_0010C8E0())), 0, 0);
                            self->unk338->overrides_silent_hit = 0;
                        }

                        if (!((BattleActor*)((Battle290B90Object*)target))->get_actor_disable_flags() && target->is_actor_invincible() == 0)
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
        sequencer->signal7 = 1;
    }

    BattleSequencer* sequencer2 = this->sequencer;

    if (sequencer2 != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 0xC);
        this->sequencer = 0;
    }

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
class BattlePlayerActor;

float func_004CCBE0(void* object0, void* object1);

struct Battle2B6A60Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    void* unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    void* unk20;
    void* unk24;
    u8 unk28[0x8];
    u8 unk30;
    u8 unk31[0xF];
};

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
    effect->attack_kind = kind;
    effect->attack_index = index;
}

/**
 * @brief Update the ability that strikes a wide area and ends next to the target.
 *
 * The first part can be kept up with the button and fury. Then Fayt fades away, appears again beside his target and strikes once more.
 *
 * @param self Fayt.
 */
void update_strayer_void_skill(BattleFaytActor* self)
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
    Battle2B6A60Object9 settings;
    FieldVec4A effect_position;
    FieldVec4A color2;

    switch (self->action_step)
    {
    case 0:
        ((BattleFaytActor*)self)->end_enchant_weapon();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->unk2ee8 = 0;
        void* record = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        BattleSequencer* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        BattleStrayerVoidEffect* new_effect = (BattleStrayerVoidEffect*)new (0) BattleStrayerVoidEffect;
        BattleStrayerVoidEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->target = (void*)self->target;
            effect->attacker = (void*)self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            set_origin(effect, 2, self->ability);
            position = self->position;
            effect->position = position;
            rotation = self->rotation;
            effect->rotation = rotation;
            effect->emitter_count = 0xD;
            void* record2 = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record2, (s32)3);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record2, (s32)4) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record2, (s32)2)),
                                        battle_get_indexed_entry((BattleIndexedData*)record2, (s32)4), copy, 1) &
                    0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)func_00473390(effect->model, D_3E06E0);
                        effect->hit_mode = 2;
                        effect->hit_interval = 24.0f;
                        effect->pool = 2;
                        effect->slot = slot;
                        has_failed = 0;
                        self->unk2ee8 = 1;
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)&self->part_set, (float*)&marker))
        {
            self->action_step++;
            set_motion_repeat((BattlePartSet*)&self->part_set, (u8)1);
            self->strayer_void_timer = 0.0f;
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && ((BattlePlayerActor*)self)->check_chain_input((s32)0x1A, (s32)0, -100) != 0)
        {
            self->action_counter2 = 1;
        }

        bool has_ended = 0;
        float timer = self->strayer_void_timer + D_1B6688;
        self->strayer_void_timer = timer;

        if (!(timer < 4.0f))
        {
            self->strayer_void_timer = 0.0f;

            if (self->action_counter2 != 0 && ((BattlePlayerActor*)self)->pay_skill_step_fury((s32)0x1A, (s32)0, (s32)1) != 0)
            {
                self->action_counter2 = 0;
            }
            else
            {
                has_ended = 1;
            }
        }

        if (g_battle->status->phase <= 5 && has_ended)
        {
            set_motion_repeat((BattlePartSet*)&self->part_set, (u8)0);
            set_motion_hold((BattlePartSet*)&self->part_set, (u8)1);
            battle_set_part_frame((BattlePartSet*)&self->part_set, (float)128.0f);
            BattleStrayerVoidEffect* effect2 = (BattleStrayerVoidEffect*)self->ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->ability_effect.pool, (s32)self->ability_effect.slot, self->ability_effect.serial);

                if (alive)
                {
                    set_motion_repeat((BattlePartSet*)&effect2->part_set, (u8)0);
                    set_motion_hold((BattlePartSet*)&effect2->part_set, (u8)1);
                    battle_set_part_frame((BattlePartSet*)&effect2->part_set, (float)128.0f);
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            self->action_step++;
            BattleSequencer* sequencer2 = self->sequencer;

            if (sequencer2 != 0)
            {
                sequencer2->signal7 = 1;
                BattleSequencer* sequencer3 = self->sequencer;

                if (sequencer3 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 20);
                    self->sequencer = 0;
                    return;
                }
            }
        }

        break;
    case 3:
        float frame = battle_get_part_frame((BattlePartSet*)&self->part_set);

        if (!(frame < 146.0f))
        {
            ((BattleModelObject*)self)->set_model_render_mode((s32)2);
            color = self->scale;
            float frames_left = 151.0f - frame;
            frames_left = ee_max(frames_left, 0.0f);
            color.w = 0.2f * frames_left;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);
        }

        if (is_motion_held((BattlePartSet*)&self->part_set) != 0)
        {
            battle_set_part_frame((BattlePartSet*)&self->part_set, (float)154.0f);
            set_motion_hold((BattlePartSet*)&self->part_set, (u8)0);
            resume_motion((BattlePartSet*)&self->part_set);
            BattleStrayerVoidEffect* effect3 = (BattleStrayerVoidEffect*)self->ability_effect.object;

            if (effect3 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->ability_effect.pool, (s32)self->ability_effect.slot, self->ability_effect.serial);

                if (alive)
                {
                    battle_set_part_frame((BattlePartSet*)&effect3->part_set, (float)154.0f);
                    effect3->is_ending = 1;
                    set_motion_repeat((BattlePartSet*)&effect3->part_set, (u8)0);
                    set_motion_hold((BattlePartSet*)&effect3->part_set, (u8)0);
                    resume_motion((BattlePartSet*)&effect3->part_set);
                    effect3->hit_interval = 100.0f;
                    add_attack_window((Battle3C8390Object2*)effect3, (s32)4, (float)170.0f, (float)184.0f);
                }

                self->ability_effect.object = 0;
            }

            self->action_step++;
            self->strayer_void_timer = 0.0f;
            float saved_reach = self->max_reach;

            if (self->unk2ee8 != 0)
            {
                self->max_reach = 300.0f;
            }
            else
            {
                self->max_reach = 120.0f;
            }

            LibTransform* body_node = (LibTransform*)self->target->body_joint;

            if (body_node->matrix_ready == 0)
            {
                body_node->update_transform_matrix();
            }

            target_position.x = body_node->transform.m[0][3];
            target_position.y = body_node->transform.m[1][3];
            target_position.z = body_node->transform.m[2][3];
            target_position.w = 1.0f;
            func_004CCBE0(&self->target->rotation, &target_forward);
            vu0_scale_and_subtract_xyz(&self->destination, &target_forward, &target_position, attack_range(self) + (self->radius + body_radius(self->target)));
            bool has_place = 0;
            BattleActor* target = self->target;
            self->target = 0;

            if (((BattleActor*)self)->find_reachable_place(&place, 1))
            {
                self->target = target;
                has_place = 1;
            }
            else
            {
                self->target = target;

                if (((BattleActor*)self)->find_reachable_place(&place, 1))
                {
                    has_place = 1;
                }
            }

            self->max_reach = saved_reach;

            if (has_place)
            {
                skip_motion_movement((BattlePartSet*)&self->part_set);
                vu0_difference_xyz_vf1(&direction, &place, &self->target->position);
                direction.y = 0.0f;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(&new_rotation, &angles);
                self->position = place;
                self->rotation = new_rotation;

                if (effect3 != 0)
                {
                    effect3->position = place;
                    effect3->rotation = new_rotation;
                }

                LibTransform* transform = self->sound_emitter;
                transform->set_translation_vector((const LibVector4*)((s32)&place));
                transform->update_transform_matrix();
                transform->unk20e_0 = 1;
                transform->unk20e_1 = 0;
                ee_transpose_matrix(&transform->transposed_transform, &transform->transform);
                void* record3 = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
                settings.unk1c = 0;
                settings.unk18 = 0;
                settings.unk10 = 0;
                settings.unk14 = 0;
                settings.unk30 = 0;
                settings.unk00 = (s32)record3;
                settings.unk04 = 0;
                settings.unk08 = 1;
                effect_position = place;
                effect_position.y -= 150.0f;
                settings.unk0c = &effect_position;
                settings.unk20 = self;
                settings.unk24 = self;
                create_effect_from_settings((Battle3AC3F0Object5*)&settings);
                self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record3, (s32)8));
                return;
            }
        }

        break;
    case 4:
        float timer2 = self->strayer_void_timer + D_1B6688;
        self->strayer_void_timer = timer2;

        if (!(timer2 < 5.0f))
        {
            ((BattleModelObject*)self)->set_model_render_mode((s32)0);
            timer2 = 5.0f;
            self->action_step++;
        }

        float height = 0.2f * timer2;
        color2 = self->scale;
        color2.w = height;
        battle_effect_body_set_color((Battle270810Object6*)self, &color2);
        break;
    default:
        if (self->unk2ee8 == 0)
        {
            ((BattleActor*)self)->update_player_action();
        }

        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (s32)0);
            BattleSequencer* sequencer4 = self->sequencer;

            if (sequencer4 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
