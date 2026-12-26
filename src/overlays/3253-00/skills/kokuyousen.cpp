#include "overlays/3253-00/skills/kokuyousen.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Hit an actor without ending the flight.
 * @param effect Flying blade.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_kokuyousen(BattleKokuyousenEffect* effect, s32 origin, void* contact_point, void* actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)&effect->unk290, origin, (s32)contact_point, (s32)actor);
    effect->is_finished = 0;
}

/** @brief Find the node that stays on the ground below the blade, and set whom the blade can hit. */
void BattleKokuyousenEffect::on_model_created()
{
    ground_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E28B8);
    hit_target_flags = 3;
}

struct Battle2D2660Object2;

struct Battle2D2660Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    BattleActor* unk338;
    u8 unk33c[0x33];
    u8 unk36f;
    u8 unk370[0x21];
    u8 unk39d;
    u8 unk39e[0xA];
    u8 unk3a9;
    u8 unk3aa[0xB3];
    FieldVec4A unk460;
    u8 unk470[0x40];
    s32 unk4b0;
    s32 unk4b4;
    s32 unk4b8;
    s32 unk4bc;
    s32 unk4c0;
    u8 unk4c4[0x14];
    s32 unk4d8;
    u8 unk4dc[0x4];
    float unk4e0;
    u8 unk4e4[0xC];
    s8 unk4f0;
    u8 unk4f1[0x2];
    u8 unk4f3;
    u8 unk4f4[0x1C];
    Battle2D2660Object2* unk510;
    float unk514;
};

struct Battle2D2660Object2
{
    u8 unk00[0x24];
    float unk24;
};

/**
 * @brief Update the flying blade: it slows down after 700 units, turns around and comes back to Nel, who ends it when it reaches her.
 *
 * It stays at least 40 units above the ground. Its dust gets weaker with the height.
 *
 */
void BattleKokuyousenEffect::update()
{
    Battle2D2660Object5* self = (Battle2D2660Object5*)this;
    FieldVec4A previous_direction;
    FieldVec4A speed_settings;
    FieldVec4A zero;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A current_position;
    FieldVec4A caster_position;
    FieldVec4A new_position;
    FieldVec4A level_direction;
    FieldVec4A level_angles;
    float emission;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        previous_direction = self->unk2b0;
        func_003C40E0((Battle3C8B30Object4*)self);

        if (g_battle->status->phase <= 6)
        {
            if (self->unk39d != 0)
            {
                goto block_8;
            }

            goto block_11;
        }

    block_8:

        if (self->unk36f <= 2)
        {
            finish_flight((Battle3C8A10Object6*)self);
            self->unk36f = 3;
            return;
        }

    block_11:
        u8 step = self->unk36f;

        switch (step)
        {
        case 0:
            if (!(self->unk4e0 < 1500.0f))
            {
                self->unk36f = step + 1;
                self->unk514 = self->unk460.x;
            }

            break;
        case 1:
            speed_settings = self->unk460;
            float speed = speed_settings.x * func_001333D0(0.9f, g_frame_ticks);
            speed_settings.x = speed;

            if (speed <= 5.0f)
            {
                float start_speed = self->unk514;
                speed_settings.y = 0.5f;
                speed_settings.z = start_speed;
                speed_settings.x = 0.0f;
                speed_settings.w = 0.0f;
                self->unk4c0 = 1;
                self->unk4b0 = 0x3DB2B8C2;
                self->unk4b4 = 0x3E567750;
                self->unk4b8 = 0x3C0EFA35;
                self->unk4bc = 0x3EB2B8C2;
                self->unk4e0 = 0.0f;
                self->unk4d8 = 0x48F42400;
                self->unk4f3 = 1;
                self->unk334 = self->unk338;
                self->unk4f0 = 2;
                self->unk2b0.x = -self->unk2b0.x;
                self->unk2b0.z = -self->unk2b0.z;
                self->unk36f++;
            }

            self->unk460 = speed_settings;
            break;
        case 2:
            clear_vector((LibVector4*)&zero);
            direction = self->unk2b0;
            float previous_yaw = battle_get_angle_between(&zero, &previous_direction, 0);
            float yaw = battle_get_angle_between(&zero, &direction, 0);
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &direction, 0.0f);
            angles.z = ee_min(3.0f * (yaw - previous_yaw), 0.43633232f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
            BattleActor* caster = self->unk338;
            current_position = self->unk60;

            if (is_actor_in_range(&current_position, caster, 100.0f) != 0)
            {
                caster_position = caster->position;
                float height = caster->height;

                if ((!(caster_position.y < current_position.y) && caster_position.y - height <= 40.0f + current_position.y) ||
                    (!(current_position.y <= caster_position.y) && current_position.y - 40.0f <= caster_position.y))
                {
                    finish_flight((Battle3C8A10Object6*)self);
                    self->unk36f++;
                }
            }

            break;
        }

        new_position = self->unk60;
        float ground_height = get_ground_height(&new_position);
        float ground_level = ground_height;
        float height_above_ground = ground_height - new_position.y;

        if (self->unk4f3 == 0 && height_above_ground <= 40.0f)
        {
            level_direction = self->unk2b0;
            level_direction.y = 0.0f;
            func_004EA000(&level_direction);
            self->unk2b0 = level_direction;
            clear_vector((LibVector4*)&level_angles);
            func_004E9850(&level_angles, &level_direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&level_angles);
            new_position.y = ground_level - 40.0f;
            self->unk60 = new_position;
        }

        Battle2D2660Object2* ground_node = self->unk510;

        if (ground_node != 0)
        {
            ground_node->unk24 = height_above_ground;
        }

        if (self->unk39d == 0 && self->unk3a9 == 0)
        {
            if (height_above_ground <= 200.0f)
            {
                emission = 1.0f;
            }
            else if (height_above_ground <= 350.0f)
            {
                emission = 1.0f - 0.006666667f * (height_above_ground - 200.0f);
            }
            else
            {
                emission = 0.0f;
            }

            Battle2B7510Object4* first_emitter = (Battle2B7510Object4*)get_effect_emitter(self->unk290, 1);

            if (first_emitter != 0)
            {
                first_emitter->unk3ec = 40.0f * emission;
            }

            Battle2B7510Object4* second_emitter = (Battle2B7510Object4*)get_effect_emitter(self->unk290, 2);

            if (second_emitter != 0)
            {
                second_emitter->unk3ec = 120.0f * emission;
            }
        }
    }
}

float func_004E7600(void* object0, void* object1);

/**
 * @brief Update Kokuyousen: throw the blade at frame 41 and hold the motion until it is over.
 * @param self Nel.
 */
void update_kokuyousen_skill(BattleNelActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
    {
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->unkcda = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold(&self->part_set, 1);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (70, D_3E36B8) BattleDebugText, D_3E36D0);
        }

        BattleEffect* effect = new (73, D_3E36B8) BattleEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            effect->model->linked = self->model;
            effect->unk458[0] = 0;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (114, D_3E36B8) BattleDebugText, D_3E36F0);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 41.0f))
        {
            BattleKokuyousenEffect* blade = new (125, D_3E36B8) BattleKokuyousenEffect;

            if (blade != 0)
            {
                BattleActor* target = self->target;
                set_effect_actors(*blade, target, self);
                set_effect_attack(*blade, 2, self->ability);
                get_flight_settings(blade)->homing_mode = 0;
                get_flight_settings(blade)->homing_time = 0;
                get_flight_settings(blade)->unk95 = 1;
                FieldVec4A start_position;
                FieldVec4A direction;
                func_004E7600(&self->rotation, &direction);
                start_position = self->position;
                start_position.x += 50.0f * direction.x;
                start_position.y -= 0.5f * self->height;
                start_position.z += 50.0f * direction.z;
                blade->position = start_position;
                FieldVec4A goal = target->position;
                goal.y -= 0.5f * target->height;
                turn_direction_by_yaw_pitch(&start_position, &goal, (Battle3AE190Object*)&direction, 0.0f, 0.20943952f);
                blade->direction = direction;
                blade->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                func_004E8EE0(&blade->rotation, &angles);
                FieldVec4A speed(38.87f, 0.0f, 38.87f, 0.0f);
                get_flight_settings(blade)->speed = speed;
                BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
                s32 shape_source = battle_get_indexed_entry(data, 3);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 4) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && blade->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 4), shape_data, 1) & 0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, blade, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        blade->hit_interval = 16.0f;
                        blade->hit_mode = 2;
                        blade->unk290 = 2;
                        blade->unk294 = slot;
                        self->kokuyousen_effect_pool = 2;
                        self->kokuyousen_effect_slot = slot;
                        self->kokuyousen_effect_serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    }
                }

                if (has_failed)
                {
                    blade->destroy();
                    blade = 0;
                    FlushCache(0);
                    FlushCache(0);
                }
            }

            self->kokuyousen_effect = blade;

            if (blade == 0)
            {
                battle_show_debug_text(new (204, D_3E36B8) BattleDebugText, D_3E3710);
            }

            self->ability_effect.object = 0;
            self->action_step++;
        }

        break;
    default:
        if (is_motion_held(&self->part_set) != 0)
        {
            set_motion_hold(&self->part_set, 0);
            resume_motion(&self->part_set);
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
