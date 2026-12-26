#include "overlays/3454-00/skills/adray_sea_gate.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Find the wave of the effect, once its model exists. */
void BattleSeaGateEffect::on_model_created()
{
    N57Owner600text_002EF9F0* effect = (N57Owner600text_002EF9F0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk600 = func_473940(effect->unk50, D_3E1018);
}

/**
 * @brief Get the dot product of a vector and three components.
 * @param v First vector.
 * @param x X of the second vector.
 * @param y Y of the second vector.
 * @param z Z of the second vector.
 * @return The dot product.
 */
static inline float dot(const FieldVec4A& v, float x, float y, float z)
{
    return x * v.x + y * v.y + z * v.z;
}

/** @brief Update the attack: turn it to the target, spin its wave and start its two sequences. */
void BattleSeaGateEffect::update()
{
    BattleSeaGateEffect* self = (BattleSeaGateEffect*)this;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A wave_angles;
    FieldVec4A node_position;
    u8 pause_mask = self->effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)self);

    switch (self->third_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 32.0f))
        {
            position = self->position;
            direction = ((BattleActor*)self->target)->position;
            direction.y = 0.0f;
            direction.x -= position.x;
            float position_z = position.z;
            direction.z -= position_z;

            if (direction.x == 0.0f && direction.z == 0.0f)
            {
                if (position.x != 0.0f || position_z != 0.0f)
                {
                    clear_vector((LibVector4*)&direction);
                    direction.x -= position.x;
                    direction.z -= position.z;
                }
                else
                {
                    direction.x = 1.0f - battle_random_scaled(0.5f);
                    direction.z = 1.0f - battle_random_scaled(0.5f);
                }
            }

            func_004CF5E0(&direction);
            self->turn_angle = func_004CD010(dot(direction, 0.0f, 0.0f, 1.0f));
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
            self->third_step++;
            self->start_effect_sequencer((void*)self->spin_sequence, 0);
        }

        break;
    case 1:
        void* wave_rotation = (void*)(self->wave_node + 0x30);
        ((LibVector4*)&wave_angles)->func_004CDA40((LibVector4*)wave_rotation);
        wave_angles.y += self->turn_angle;
        lib_quaternion_from_euler((FieldVec4B*)wave_rotation, (float*)&wave_angles);

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 75.0f))
        {
            self->third_step++;
            return;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 120.0f))
        {
            Battle2B8150Object6* transform = (Battle2B8150Object6*)operator new(0x210, 0);

            if (transform != 0)
            {
                transform = (Battle2B8150Object6*)func_004DAD90(transform);
            }

            if (transform != 0)
            {
                void* sequencer = (void*)(s32)self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 30);
                    self->sequencer = 0;
                }

                if (!get_emitter_position((BattleEffectOwner*)&self->pool, &node_position, 3))
                {
                    node_position = self->position;
                }

                transform->func_slot20(&node_position);
                self->sequencer = (BattleSequencer*)((s32)start_transform_sequencer((Battle3ACD10Object2*)transform, (void*)self->end_sequence, 1));
            }

            self->third_step++;
        }

        break;
    }
}

struct Battle2F0E00Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleAdrayActor* unk20;
    BattleAdrayActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

/**
 * @brief Run Adray's Sea Gate: an effect while he prepares, then an attack on the ground under the target.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_adray_sea_gate(BattleAdrayActor* self)
{
    float marker;
    Battle2F0E00Object4 settings;
    FieldVec4A target_position;

    switch (self->action_step)
    {
    case 0:
        ((BattleAdrayActor*)self)->reset_adray_skill_effects();
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot(self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        ((BattleActor*)self)->loop_motion_section(5, 1, 1, 0);
        self->action_step++;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 7)));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)&self->position;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)&self->rotation;
        settings.unk18 = (s32)self->model;
        settings.unk20 = self;
        settings.unk24 = self;
        void* start_effect = create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            ((BattleActor*)start_effect)->loop_motion_section(5, 1, 1, 0);
            self->skill_effect.pool = settings.unk2a;
            self->skill_effect.slot = settings.unk28;
            self->skill_effect.serial = settings.unk2c;
        }

        self->skill_effect.object = (BattleGeneralAttack*)((s32)start_effect);
        break;
    case 1:
        get_motion_marker((BattlePartSet*)&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            battle_set_part_frame((BattlePartSet*)&self->part_set, 30.0f);
            BattleSeaGateEffect* new_effect = (BattleSeaGateEffect*)new (0) BattleSeaGateEffect;
            BattleSeaGateEffect* effect = new_effect;

            if (effect != 0)
            {
                effect->target = (void*)self->target;
                effect->attacker = (void*)self;
                ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
                s32 ability = self->ability;
                effect->attack_kind = 2;
                effect->attack_index = ability;
                target_position = self->target->position;
                target_position.y = get_ground_height(&target_position);
                effect->position = target_position;
                void* attack_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
                void* shape_start = (void*)battle_get_indexed_entry((BattleIndexedData*)attack_data, 4);
                s32 shape_data = battle_copy_aligned((s32)shape_start, battle_get_indexed_entry((BattleIndexedData*)attack_data, 5) - (s32)shape_start);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)attack_data, 2)),
                                            battle_get_indexed_entry((BattleIndexedData*)attack_data, 3), shape_data, 1) &
                        0xFF)
                    {
                        shape_start = g_battle->app->effects;
                        s32 slot = battle_add_effect((Battle243E90Object3*)shape_start, effect, 1, 2);

                        if (slot >= 0)
                        {
                            effect->power_rate = from_sixteenths(self->get_chain_bonus());
                            effect->pool = 2;
                            effect->slot = slot;
                            effect->shape_follows_node = 1;
                            has_failed = 0;
                            effect->shape_node = (void*)((s32)lib_find_named_entry((LibEntryManager*)effect->model, (char*)D_3E05D0));
                            effect->hit_interval = 60.0f;
                            add_attack_window((Battle3C8390Object2*)effect, 4, 42.0f, 140.0f);
                            s32 second_window = add_attack_window((Battle3C8390Object2*)effect, 8, 50.0f, 75.0f);
                            s32 third_window = add_attack_window((Battle3C8390Object2*)effect, 8, 130.0f, 160.0f);
                            set_attack_window_power_rate((Battle3C80E0Object2*)effect, second_window, 0.5f);
                            set_attack_window_power_rate((Battle3C80E0Object2*)effect, third_window, 0.5f);
                            s32 end_sequence = battle_get_indexed_entry((BattleIndexedData*)attack_data, 9);
                            effect->spin_sequence = battle_get_indexed_entry((BattleIndexedData*)attack_data, 8);
                            effect->end_sequence = end_sequence;
                            self->sea_gate_effect.object = (BattleEffect*)effect;
                            self->sea_gate_effect.pool = 2;
                            self->sea_gate_effect.slot = slot;
                            self->sea_gate_effect.serial = battle_get_effect_serial((Battle243E00Object2*)shape_start, 2, slot);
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

            self->sea_gate_effect.object = (BattleEffect*)effect;
            self->action_step++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->has_placed_object = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
