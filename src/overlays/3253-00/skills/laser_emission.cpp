#include "overlays/3253-00/skills/laser_emission.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle2D8420Object2;

struct Battle2D8420Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x278];
    float unk364;
    u8 unk368[0x4];
    s8 unk36c;
    u8 unk36d[0x24];
    u8 unk39d;
    u8 unk39e;
    u8 unk39f[0xC5];
    Battle2D8420Object2* unk468[1];
};

struct Battle2D8420Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Fade out the beam and its three extra nodes.
 * @param self Beam effect.
 */
void fade_out_laser_emission(Battle2D8420Object* self)
{
    s32 index;
    Battle2D8420Object2* node;
    float opacity;
    float new_opacity;
    fade_out_effect((Battle3B24E0Object6*)self);

    if (self->unk39e != 0)
    {
        self->unk36c = 4;
    }

    index = 0;

    while (index < 3)
    {
        node = self->unk468[index];
        opacity = 1.0f - 0.035714287f * self->unk364;
        opacity = ee_max(opacity, 0.0f);
        new_opacity = ee_min(node->unk22c, opacity);
        index++;
        node->unk22c = new_opacity;
    }

    if (self->unk39d != 0)
    {
        self->unkeb = 0;
        self->unk36c = 5;
    }
}

/**
 * @brief Hit an actor.
 * @param self Beam effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_laser_emission(BattleLaserEmissionEffect* self, void* origin, void* contact_point, void* actor)
{
    check_attacker(self->unk338, 251, D_3E3B10);
    check_attack_number(self->attack_kind, 252, D_3E3B10);
    check_attack_number(self->attack_index, 253, D_3E3B10);
    battle_apply_attack_hit(self->unk338, actor, contact_point, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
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
    self->beam_start_node = (void*)func_004A1120(model_scene, (const char*)D_3E38D8);
    self->beam_end_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E3B30);

    for (s32 i = 0; i < 3; i++)
    {
        sprintf((char*)&name, (const char*)D_3E3B48, i);
        self->fade_nodes[i] = (void*)func_004A0FC0((s32)model_scene, &name);
    }
}

struct Battle2D85C0Object
{
    u8 unk00[0x368];
    s32 unk368;
    u8 unk36c;
};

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

    if (!!has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)this);
    update_effect_shape_lines((BattleEffectOwner*)&unk290);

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

        Battle2B2050Object* start_node = (Battle2B2050Object*)beam_start_node;
        beam_start.x = start_node->unk9c;
        beam_start.y = start_node->unkac;
        beam_start.z = start_node->unkbc;
        beam_start.w = 1.0f;
        LibTransform* end_transform = (LibTransform*)beam_end_node;

        if (!end_transform->matrix_ready)
        {
            end_transform->update_transform_matrix();
        }

        Battle2B2050Object* end_node = (Battle2B2050Object*)beam_end_node;
        beam_end.x = end_node->unk9c;
        beam_end.y = end_node->unkac;
        beam_end.z = end_node->unkbc;
        beam_end.w = 1.0f;
        test_effect_line_hit((Battle3B4C50Object*)&unk290, &beam_start, &beam_start, &beam_end, 3, 12.0f);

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
        test_effect_hit((Battle3B5870Object*)&unk290, &blast_center, 0xF, 8);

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
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        break;
    case 6:
        stop_effect_emitters(&unk290);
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
/**
 * @brief Stop Laser Emission: release its sounds and end the beam quickly if it has just started.
 * @param self Maria.
 */
void stop_laser_emission(BattleMariaActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded && effect->state <= 1)
            {
                effect->state = 6;
                effect->timer = 0.0f;
            }

            self->ability_effect.clear();
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

/**
 * @brief Update Laser Emission: create the beam at Maria's place and wait for the end of the motion.
 * @param self Maria.
 */
void update_laser_emission_skill(BattleMariaActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (60, D_3E3B80) BattleDebugText, D_3E3BA0);
        }

        BattleLaserEmissionEffect* effect = new (65, D_3E3B80) BattleLaserEmissionEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            effect->unk458[0] = 0;
            effect->model->linked = self->model;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->hit_mode = 2;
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
            battle_show_debug_text(new (112, D_3E3B80) BattleDebugText, D_3E3BC0);
        }

        break;
    }
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 300);
                self->sequencer = 0;
            }
        }

        break;
    }
}
