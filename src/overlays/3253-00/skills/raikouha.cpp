#include "overlays/3253-00/skills/raikouha.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Let the lightning look for its next target: a random other opponent within 750 units, or else the nearest one.
 * @param self Lightning effect.
 */
void find_next_raikouha_target(BattleRaikouhaEffect* self)
{
    FieldVec4A center;
    BattleActor* near_actors[11];
    FieldVec4A actor_center;

    if (g_battle->status->phase <= 5)
    {
        s32 near_count = 0;
        center = self->position;
        float nearest_distance = 500000.0f;
        BattleActor* nearest = (BattleActor*)self->target;
        s32 side = get_actor_side(nearest);
        BattleCharacterManager* characters = g_battle->app->characters;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor != self->target && (side & 0xFF) == get_actor_side(actor) && !battle_actor_is_down(actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                actor_center = actor->position;
                float height = actor->height;
                actor_center.y -= 0.5f * height;
                float distance = vector_distance(&center, &actor_center);

                if (distance < 750.0f)
                {
                    near_actors[near_count++] = actor;
                }

                if (distance < nearest_distance)
                {
                    nearest = actor;
                    nearest_distance = distance;
                }
            }

            index++;
        }

        if (near_count > 0)
        {
            self->target = near_actors[func_0010DA50() % near_count];
            return;
        }

        self->target = nearest;
    }
}

/**
 * @brief Hit an actor without ending the flight, and go on to the next target if it was the one the lightning was after.
 * @param self Lightning effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_raikouha(BattleRaikouhaEffect* self, s32 origin, void* contact_point, BattleActor* actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)&self->unk290, origin, (s32)contact_point, (s32)actor);
    self->is_finished = 0;

    if (actor == self->target)
    {
        find_next_raikouha_target(self);
    }
}

struct GroundLevel
{
    float y;
};

/**
 * @brief Update the lightning: let it bounce off the ground, look for a new target when the old one is down, and finish it once it stops homing.
 */
void BattleRaikouhaEffect::update()
{
    FieldVec4A current_position;
    FieldVec4A direction;
    FieldVec4A angles;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C4A60((Battle3C9480Object4*)this);
        current_position = position;
        GroundLevel* ground_level = (GroundLevel*)&g_battle->ground_y;

        if (!(current_position.y < ground_level->y))
        {
            float ground_height = get_ground_height(&current_position);

            if (!(current_position.y < ground_height))
            {
                current_position.y = ground_height;
                direction = this->direction;
                direction.y = -battle_random_fraction();
                func_004EA000(&direction);
                this->direction = direction;
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
            }
        }

        if (is_homing != 0)
        {
            void* target_actor = this->target;

            if (battle_actor_is_down((BattleActor*)target_actor) || is_out_of_battle((const BattleObjectB84*)target_actor))
            {
                find_next_raikouha_target(this);
            }
        }
        else
        {
            if (is_finished == 0)
            {
                BattleSequencer* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    sequencer->signal7 = 1;
                }
            }

            is_finished = 1;
        }
    }
}

/**
 * @brief Stop Raikouha if Nel is interrupted before the lightning has left her.
 * @param self Nel.
 */
void cancel_raikouha(BattleNelActor* self)
{
    if (g_battle->status->phase <= 5 && self->unk2f40 < 0.0f)
    {
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }

        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }
    }
}

/**
 * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
 * @param self Nel.
 */
void update_raikouha_skill(BattleNelActor* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A position_of_node;
    FieldVec4A direction;
    FieldVec4A speed_settings;
    FieldVec4A homing;

    switch (self->action_step)
    {
    case 0:
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->unkcda = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->unk2f40 = -1.0f;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 6));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (65, D_3E32E8) BattleDebugText, D_3E3300);
        }

        BattleEffect* start_effect = new (68, D_3E32E8) BattleEffect;

        if (start_effect != 0)
        {
            start_position = self->position;
            start_effect->position = start_position;
            start_rotation = *(FieldVec4A*)&((LibTransform*)self->sound_emitter)->orientation;
            start_effect->rotation = start_rotation;
            start_effect->model->linked = (LibEntryManager*)self->model;
            start_effect->target = self;
            start_effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*start_effect).link_owner();
            s32 start_ability = self->ability;
            start_effect->attack_kind = 2;
            start_effect->attack_index = start_ability;
            start_effect->unk458[0] = 0;
            start_effect->ends_itself = 1;
            start_effect->waits_for_particles = 1;
            start_effect->follows_owner_position = 1;
            start_effect->follows_owner_rotation = 1;
            bool has_start_failed = 1;

            if (start_effect->load((void*)battle_get_indexed_entry(ability_data, 2), battle_get_indexed_entry(ability_data, 3), 0, 0) & 0xFF)
            {
                Battle243E90Object3* start_effects = get_effect_manager();
                s32 start_slot = battle_add_effect(start_effects, start_effect, 1, 4);

                if (start_slot >= 0)
                {
                    start_effect->unk290 = 4;
                    start_effect->unk294 = start_slot;
                    start_effect->unk298 = 3;
                    has_start_failed = 0;
                    start_effect->unk29c = 0;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = start_slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)start_effects, 4, start_slot);
                }
            }

            if (has_start_failed)
            {
                delete start_effect;
                start_effect = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = start_effect;

        if (start_effect == 0)
        {
            battle_show_debug_text(new (112, D_3E32E8) BattleDebugText, D_3E3320);
        }

        s32 level = self->get_ability_level(0x42);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->raikouha_duration = 0.0f;
            return;
        case 3:
        case 2:
        case 1:
            self->raikouha_duration = 120.0f;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            self->raikouha_duration = 210.0f;
            return;
        default:
            self->raikouha_duration = 300.0f;
            return;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 48.0f))
        {
            self->action_step++;
            self->ability_effect.object = 0;
            self->unk2f40 = 0.0f;
            BattleRaikouhaEffect* effect = new (151, D_3E32E8) BattleRaikouhaEffect;

            if (effect != 0)
            {
                effect->target = self->target;
                effect->unk338 = self;
                static_cast<BattleEffectOwner&>(*effect).link_owner();
                s32 ability = self->ability;
                effect->attack_kind = 2;
                effect->attack_index = ability;
                get_skill_flight(effect)->unk95 = 1;
                LibTransform* node = (LibTransform*)func_4A0B70((u32)self->model, D_3E3338);

                if (node == 0)
                {
                    func_115C20(160, D_3E32E8, 0x18A9A, 0, 0, 0, 0);
                }

                if (!node->matrix_ready)
                {
                    node->update_transform_matrix();
                }

                position_of_node.x = node->transform.m[0][3];
                position_of_node.y = node->transform.m[1][3];
                position_of_node.z = node->transform.m[2][3];
                position_of_node.w = 1.0f;
                func_004E7600(&self->rotation, &direction);
                position_of_node.x += 20.0f * direction.x;
                position_of_node.z += 20.0f * direction.z;
                effect->position = position_of_node;
                effect->rotation = self->rotation;
                effect->direction = direction;
                effect->takes_rotation_direction = 0;
                speed_settings.x = 50.0f;
                speed_settings.y = 0.0f;
                speed_settings.z = 50.0f;
                speed_settings.w = 0.0f;
                *(FieldVec4A*)effect->unk460 = speed_settings;
                homing.x = 1.0471976f;
                homing.y = 2.0943952f;
                homing.z = 10.0f;
                homing.w = 0.0f;
                set_skill_flight_homing(effect, 3, &homing, self->raikouha_duration);
                BattleIndexedData* flight_data = &self->ability_data[find_ability_slot(self, self->ability)];
                s32 shape_source = battle_get_indexed_entry(flight_data, 1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(flight_data, 2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(flight_data, 0), shape_data, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 effect_slot = battle_add_effect(effects, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        effect->hit_interval = 12.0f;
                        effect->hit_mode = 2;
                        effect->unk290 = 2;
                        effect->unk294 = effect_slot;
                        has_failed = 0;
                        start_model_effect_sequencer((BattleFireBoltEffect*)effect, (void*)battle_get_indexed_entry(flight_data, 7), 0);
                        self->raikouha_effect.pool = 2;
                        self->raikouha_effect.slot = effect_slot;
                        self->raikouha_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, effect_slot);
                    }
                }

                if (has_failed)
                {
                    delete effect;
                    effect = 0;
                    FlushCache(0);
                }
            }

            self->raikouha_effect.object = effect;

            if (effect == 0)
            {
                battle_show_debug_text(new (225, D_3E32E8) BattleDebugText, D_3E3350);
            }
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRaikouhaEffect::~BattleRaikouhaEffect()
{
}
