class LibScene;

#include "overlays/3454-00/skills/laser_emission.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2D8420Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Fade out the beam and its three extra nodes.
 */
void BattleLaserEmissionEffect::fade_out_laser_emission()
{
    s32 index;
    Battle2D8420Object2* node;
    float opacity;
    float new_opacity;
    fade_out_effect((Battle3B24E0Object6*)this);

    if (has_started_fading != 0)
    {
        state = 4;
    }

    index = 0;

    while (index < 3)
    {
        node = (Battle2D8420Object2*)fade_nodes[index];
        opacity = 1.0f - 0.035714287f * fade_timer;
        opacity = ee_max(opacity, 0.0f);
        new_opacity = ee_min(node->unk22c, opacity);
        index++;
        node->unk22c = new_opacity;
    }

    if (is_finished != 0)
    {
        advances_motion = 0;
        state = 5;
    }
}

/**
 * @brief Hit an actor with four times the normal power.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void BattleLaserEmissionEffect::hit_actor_with_laser_emission(void* origin, void* contact_point, void* actor)
{
    battle_apply_attack_hit(attacker, actor, contact_point, attack_kind, attack_index, origin, 256.0f * power_rate, 0, 0);
}

struct Battle2D8520Object2
{
    u8 unk00[0x10];
};

/** @brief Find the two ends of the beam and the three nodes that fade with it. */
void BattleLaserEmissionEffect::on_model_created()
{
    Battle2D8520Object2 name;
    BattleLaserEmissionEffect* self = this;
    void* model_scene = self->model;
    self->beam_start_node = (void*)lib_find_renderable_entry((LibEntryManager*)model_scene, (const char*)D_3E0BB0);
    self->beam_end_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E0C50);

    for (s32 i = 0; i < 3; i++)
    {
        sprintf((char*)&name, (const char*)D_3E0C68, i);
        self->fade_nodes[i] = (void*)((LibScene*)model_scene)->lib_find_light_entry((const char*)&name);
    }
}

struct Battle2D85C0Object
{
    u8 unk00[0x368];
    s32 unk368;
    u8 unk36c;
};

/**
 * @brief End the beam quickly if it has not finished its first hits yet.
 * @param self Beam effect.
 */
void cancel_laser_emission(Battle2D85C0Object* self)
{
    if (self->unk36c < 2)
    {
        self->unk36c = 6;
        self->unk368 = 0;
    }
}

struct Battle2D85E0Object4
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Update the beam: it hits along its line from frame 23 to 35, then around its base from frame 60 to 84, and is released after its last particle.
 */
void BattleLaserEmissionEffect::update()
{
    FieldVec4A beam_start;
    FieldVec4A beam_end;
    FieldVec4A blast_center;

    if (!!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();

    switch (this->state)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 23.0f))
        {
            this->state = 1;
            hit_interval = 12.0f;
        }

        break;
    case 1:
        LibTransform* start_transform = (LibTransform*)beam_start_node;

        if (!start_transform->matrix_ready)
        {
            start_transform->update_transform_matrix();
        }

        LibTransform* start_node = (LibTransform*)beam_start_node;
        beam_start.x = start_node->transform.m[0][3];
        beam_start.y = start_node->transform.m[1][3];
        beam_start.z = start_node->transform.m[2][3];
        beam_start.w = 1.0f;
        LibTransform* end_transform = (LibTransform*)beam_end_node;

        if (!end_transform->matrix_ready)
        {
            end_transform->update_transform_matrix();
        }

        LibTransform* end_node = (LibTransform*)beam_end_node;
        beam_end.x = end_node->transform.m[0][3];
        beam_end.y = end_node->transform.m[1][3];
        beam_end.z = end_node->transform.m[2][3];
        beam_end.w = 1.0f;
        test_effect_line_hit((BattleEffectOwner*)&pool, &beam_start, &beam_start, &beam_end, 3, 12.0f);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 35.0f))
        {
            this->state = 2;
            return;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 60.0f))
        {
            this->state = 3;
            timer = 12.0f;
            return;
        }

        break;
    case 3:
        blast_center = position;
        blast_center.y -= 80.0f;
        test_effect_hit((BattleEffectOwner*)&pool, &blast_center, 0xF, 8);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 84.0f))
        {
            this->state = 4;
            return;
        }

        break;
    case 4:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->state = 5;
            return;
        }

        break;
    case 5:
        if (!((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        break;
    case 6:
        stop_effect_emitters(&pool);
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < 20.0f))
        {
            timer = 20.0f;
            this->state = 5;
            advances_motion = 0;
        }

        s32 index = 0;

        while (index < 3)
        {
            Battle2D85E0Object4* node = (Battle2D85E0Object4*)fade_nodes[index];
            float opacity = node->unk22c;
            opacity = ee_min(opacity, 1.0f - 0.05f * timer);
            index++;
            node->unk22c = opacity;
        }

        break;
    default:
        static_cast<BattleEffectOwner&>(*this).release();
        break;
    }
}

/** @brief Destroy the object. */
BattleLaserEmissionEffect::~BattleLaserEmissionEffect()
{
}

struct Battle2D89B0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
};

/**
 * @brief Construct the beam effect in its first step.
 * @param self Memory of the effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002D89B0(Battle2D89B0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160DE0;
    self->unk2a8 = (s32)D_160E04;
    self->unk36c = 0;
    return self;
}

/**
 * @brief Stop Laser Emission: release its sounds and end the beam quickly if it has just started.
 */
void BattleMariaActor::stop_laser_emission()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded && effect->state <= 1)
            {
                effect->state = 6;
                effect->timer = 0.0f;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/** @brief Update Laser Emission: create the beam at Maria's place and wait for the end of the motion. */
void BattleMariaActor::update_laser_emission_skill()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    switch (action_step)
    {
    case 0:
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, (u8)0);
        action_step++;
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5)));
        BattleLaserEmissionEffect* made = new (0) BattleLaserEmissionEffect;
        BattleLaserEmissionEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->unk458[0] = 0;
            effect->model->linked = (LibEntryManager*)model;
            effect->position = start_position = position;
            effect->rotation = start_rotation = rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0)),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    effect_slot = manager->add(effect, 1, 4);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_bonus;
                        effect->hit_mode = 2;
                        effect->pool = 4;
                        effect->slot = effect_slot;
                        ability_effect.pool = 4;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = manager->get_serial(4, effect_slot);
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

        ability_effect.object = (BattleEffect*)effect;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(300);
        }

        break;
    }
}
