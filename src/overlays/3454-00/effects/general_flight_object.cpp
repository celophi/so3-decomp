#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/enemies/succubus.h"
#include "overlays/3454-00/skills/sophia_attack_long_effect.h"
#include "overlays/3454-00/battle_tail_line_grid.h"

/**
 * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
 * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
 */
void BattleGeneralFlight::count_flight_miss()
{
    if (counts_miss != 0)
    {
        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0)
        {
            func_00234420(trophies, (s32)attacker);
        }

        counts_miss = 0;
    }
}

struct BattlePartSet;

struct Battle3C8A10Object;
struct Battle3C8A10Object2;
struct Battle3C8A10Object3;
struct Battle3C9360Object;
struct Battle3C9360Object2;
struct Battle3C9360Object3;
struct BattleGeneralFlightModel;
class Battle3C9480Object;
struct Battle3C9480Object3;
struct Battle3C9480Object5;
struct Battle3C9480Object6;
class Battle3C9480Object7;
class BattleFlightState;
extern u8 D_15EE20[];
extern u8 D_16CB10[];

/**
 * @brief Let a tail line follow the flight.
 * @param settings BattleFlightTailSettings of the line.
 */
void BattleGeneralFlight::create_tail_line(const BattleFlightTailSettings* settings)
{
    BattleFlightTailSource* source;
    BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

    if (tail_lines != 0)
    {
        source = new (0) BattleFlightTailSource;

        if (source != 0)
        {
            source->flight = this;
            source->start_color = settings->start_color;
            source->end_color = settings->end_color;
            source->start_width = settings->start_width;
            source->end_width = settings->end_width;
            source->point_count = settings->point_count;

            if (settings->has_delay > 0)
            {
                if (source->set_delay(1))
                {
                    tail_line = tail_lines->get_model()->add_line(source);
                }
                else
                {
                    delete source;
                }
            }
            else
            {
                tail_line = tail_lines->get_model()->add_line(source);
            }
        }
    }
}

struct Battle3C8990Object
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0xE];
    s8 unk3ac;
    u8 unk3ad[0xC3];
    FieldVec4A unk470;
    u8 unk480[0x40];
    s32 unk4c0;
    u8 unk4c4[0x32];
    u8 unk4f6;
    u8 unk4f7[0x1];
    s8 unk4f8;
    u8 unk4f9[0x4];
    u8 unk4fd;
};

struct Battle3C8990Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_flight(BattleGeneralFlight* self, s32 origin, Battle3C8990Object2* point, void* hit_actor)
{
    if (self->homing_mode == 0)
    {
        self->unk3ac = 1;
    }

    self->end_position = point->unk00;
    hit_actor_with_effect((Battle3B41F0Object2*)&self->pool, origin, (s32)point, (s32)hit_actor);

    if (self->pierces == 0)
    {
        if (self->ends_at_hit != 0)
        {
            self->finish_flight();
            return;
        }

        self->can_hit = 0;
        self->is_finished = 0;
        return;
    }

    self->is_finished = 0;
}

struct Battle3C8A10Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
    u8 unk290[84];
    Battle3C8A10Object* unk2e4;
    u8 unk2e8[0xB1];
    u8 unk399;
    u8 unk39a[0x3];
    s8 unk39d;
    u8 unk39e[0xD2];
    FieldVec4A unk470;
    u8 unk480[0x48];
    Battle3C8A10Object3* unk4c8;
    u8 unk4cc[0x20];
    s32 unk4ec;
    u8 unk4f0[0x5];
    u8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x3];
    s8 unk4fc;
};

struct Battle3C8A10Object
{
    Battle3C8A10Object2* unk00[1];
};

struct Battle3C8A10Object2
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle3C8A10Object3
{
    u8 unk00[0x22C];
    s32 unk22c;
};

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 */
void BattleGeneralFlight::finish_flight()
{
    FieldVec4A hidden_position;
    s32 count;
    is_finished = 1;
    can_hit = 0;
    has_ended = 1;
    end_position = hidden_position = position;
    hidden_position.y = 10000.0f;
    position = hidden_position;
    LibParticleEmitter** emitters = this->emitters;

    if (emitters != 0)
    {
        count = emitter_count;

        for (s32 i = 0; i < count; i++)
        {
            LibParticleEmitter* emitter = emitters[i];

            if (emitter != 0)
            {
                emitter->emission_rate = 0;
            }
        }
    }

    BattleRootParticle* trail = this->trail;

    if (trail != 0)
    {
        trail->user_count--;
        this->trail = 0;
    }

    s32 tail_index = tail_line;

    if (tail_index >= 0)
    {
        BattleTailLineEmitter* tail_pool = g_battle->app->tail_lines;

        if (tail_pool != 0)
        {
            tail_pool->get_lines()->cells[tail_index].fade_out();
        }

        tail_line = -1;
    }

    if (deletes_itself != 0 && !has_live_particles())
    {
        release();
    }
}

/** @brief Move the flight on, turn it toward its goal, test for hits and end it when its time, range or distance is reached. */
void BattleGeneralFlight::update()
{
    FieldVec4A new_position;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A faded_color;
    FieldVec4A trail_position;
    FieldVec4A distance_vector;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();

    if (is_finished == 0)
    {
        new_position = position;

        if (has_fixed_goal != 0)
        {
            goal = fixed_goal;
        }
        else
        {
            LibTransform* node = goal_node;
            node = node == 0 ? ((BattleActor*)target)->body_joint : node;

            if (node->matrix_ready == 0)
            {
                node->update_transform_matrix();
            }

            goal.x = node->transform.m[0][3];
            goal.y = node->transform.m[1][3];
            goal.z = node->transform.m[2][3];
            goal.w = 1.0f;
        }

        direction = this->direction;

        if (is_moving != 0)
        {
            move(&new_position, &goal, &direction);
            position = new_position;
            this->direction = direction;
            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
        }

        bool is_visible = true;

        if (is_ending == 0)
        {
            switch (end_mode)
            {
            case 1:
                if (!(distance < end_limit))
                {
                    is_ending = 1;
                    set_model_render_mode(2);
                }

                break;
            case 2:
                float time = timer + g_frame_ticks;
                timer = time;

                if (!(time < end_limit))
                {
                    is_ending = 1;
                    timer = 0.0f;
                    set_model_render_mode(2);
                }

                break;
            case 3:
                vu0_distance_xyz(&new_position, &distance_vector, &goal);

                float goal_distance = distance_vector.x;

                if (goal_distance <= end_limit)
                {
                    is_ending = 1;
                    timer = 0.0f;
                    set_model_render_mode(2);
                    position = goal;
                    is_moving = 0;
                }

                break;
            }

            if (is_ending != 0)
            {
                float fade_rate = end_fade_rate;

                if (fade_rate != 0.0f)
                {
                    sound_fade_time = (s32)(1.0f / fade_rate);
                }
                else
                {
                    sound_fade_time = 1;
                }

                release_sequencer(0);

                s32 sound_index = 0;

                if (sounds != 0)
                {
                    while (sound_index < sound_count)
                    {
                        s32 sound = sounds[sound_index];

                        if (sound >= 0)
                        {
                            resident_sound_stop(g_sound, sound, sound_fade_time);
                            sounds[sound_index] = -1;
                        }

                        sound_index++;
                    }

                    operator delete[](sounds);
                    sounds = 0;
                }
            }
        }
        else
        {
            float fade_time = timer + g_frame_ticks;
            timer = fade_time;
            float opacity = 1.0f - end_fade_rate * fade_time;

            if (opacity < 0.5f)
            {
                is_visible = false;

                if (counts_miss != 0)
                {
                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0)
                    {
                        func_00234420(trophies, (s32)attacker);
                    }

                    counts_miss = 0;
                }

                if (opacity <= 0.0f)
                {
                    opacity = 0.0f;
                    finish_flight();
                }
            }

            faded_color = scale;
            faded_color.w *= opacity;
            battle_effect_body_set_color((Battle270810Object6*)this, &faded_color);
            LibLight** light = (LibLight**)&lights;

            for (s32 i = 0; i < 4; light++, i++)
            {
                if (*light != 0)
                {
                    (*light)->color.w = ee_max(opacity * (*light)->color.w, 0.0f);
                }
            }
        }

        if (is_visible && can_hit != 0)
        {
            if (g_battle->status->phase <= 4)
            {
                has_ended = 0;
                test_effect_hit((BattleEffectOwner*)&pool, &new_position, hit_target_flags, 4);

                if (hits_along_path != 0 && has_ended == 0)
                {
                    test_effect_line_hit((BattleEffectOwner*)&pool, &new_position, &previous_position, &new_position, hit_target_flags, hit_line_radius);
                }
            }

            if (trail != 0)
            {
                float elapsed_time = trail_time + g_frame_ticks;
                trail_time = elapsed_time;

                if (!(elapsed_time < trail_interval))
                {
                    trail_time = 0.0f;
                    trail_position = position;

                    if (sets_trail_unk270 != 0)
                    {
                        LibParticleEmitter* trail_emitter = trail->emitter;

                        if (trail_emitter != 0)
                        {
                            trail_emitter->unk270 = trail_unk270;
                        }
                    }

                    trail->queue_particle_request(&trail_position, trail_kind);
                }
            }
        }
    }
    else
    {
        finish_flight();
    }
}

/**
 * @brief Load the flight and make its hits silent.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 BattleSophiaPachinkoShot::func_003C90A0(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    hit_override_flags |= HIT_IS_SILENT;
    return load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data);
}

/**
 * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
 * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
 */
void BattleGeneralFlightModel::count_model_flight_miss()
{
    if (counts_miss != 0)
    {
        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0)
        {
            func_00234420(trophies, (s32)attacker);
        }

        counts_miss = 0;
    }
}

/**
 * @brief Let a tail line follow the flight.
 * @param settings BattleFlightTailSettings of the line.
 */
void BattleGeneralFlightModel::create_tail_line(const BattleFlightTailSettings* settings)
{
    BattleFlightTailSource* source;
    BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

    if (tail_lines != 0)
    {
        source = new (0) BattleFlightTailSource;

        if (source != 0)
        {
            source->flight = this;
            source->start_color = settings->start_color;
            source->end_color = settings->end_color;
            source->start_width = settings->start_width;
            source->end_width = settings->end_width;
            source->point_count = settings->point_count;

            if (settings->has_delay > 0)
            {
                if (source->set_delay(1))
                {
                    tail_line = tail_lines->get_model()->add_line(source);
                }
                else
                {
                    delete source;
                }
            }
            else
            {
                tail_line = tail_lines->get_model()->add_line(source);
            }
        }
    }
}

struct Battle3C92E0Object
{
    u8 unk00[0xD0];
    u8 unkd0[269];
    s8 unk1dd;
    u8 unk1de[0xE];
    s8 unk1ec;
    u8 unk1ed[0x43];
    FieldVec4A unk230;
    u8 unk240[0x40];
    s32 unk280;
    u8 unk284[0x32];
    u8 unk2b6;
    u8 unk2b7[0x1];
    s8 unk2b8;
    u8 unk2b9[0x4];
    u8 unk2bd;
};

struct Battle3C92E0Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_model_flight(BattleGeneralFlightModel* self, s32 origin, Battle3C92E0Object2* point, void* hit_actor)
{
    if (self->homing_mode == 0)
    {
        self->unk3ac = 1;
    }

    self->end_position = point->unk00;
    hit_actor_with_effect((Battle3B41F0Object2*)&self->pool, origin, (s32)point, (s32)hit_actor);

    if (self->pierces == 0)
    {
        if (self->ends_at_hit != 0)
        {
            self->finish_model_flight();
            return;
        }

        self->can_hit = 0;
        self->is_finished = 0;
        return;
    }

    self->is_finished = 0;
}

struct Battle3C9360Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x60];
    u8 unkd0[84];
    Battle3C9360Object* unk124;
    u8 unk128[0xB1];
    u8 unk1d9;
    u8 unk1da[0x3];
    s8 unk1dd;
    u8 unk1de[0x52];
    FieldVec4A unk230;
    u8 unk240[0x48];
    Battle3C9360Object3* unk288;
    u8 unk28c[0x20];
    s32 unk2ac;
    u8 unk2b0[0x5];
    u8 unk2b5;
    u8 unk2b6[0x2];
    s8 unk2b8;
    u8 unk2b9[0x3];
    s8 unk2bc;
};

struct Battle3C9360Object
{
    Battle3C9360Object2* unk00[1];
};

struct Battle3C9360Object2
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle3C9360Object3
{
    u8 unk00[0x22C];
    s32 unk22c;
};

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 */
void BattleGeneralFlightModel::finish_model_flight()
{
    FieldVec4A hidden_position;
    s32 count;
    is_finished = 1;
    can_hit = 0;
    has_ended = 1;
    end_position = hidden_position = position;
    hidden_position.y = 10000.0f;
    position = hidden_position;
    LibParticleEmitter** emitters = this->emitters;

    if (emitters != 0)
    {
        count = emitter_count;

        for (s32 i = 0; i < count; i++)
        {
            LibParticleEmitter* emitter = emitters[i];

            if (emitter != 0)
            {
                emitter->emission_rate = 0;
            }
        }
    }

    BattleRootParticle* trail = this->trail;

    if (trail != 0)
    {
        trail->user_count--;
        this->trail = 0;
    }

    s32 tail_index = tail_line;

    if (tail_index >= 0)
    {
        BattleTailLineEmitter* tail_pool = g_battle->app->tail_lines;

        if (tail_pool != 0)
        {
            tail_pool->get_lines()->cells[tail_index].fade_out();
        }

        tail_line = -1;
    }

    if (deletes_itself != 0 && !has_live_particles())
    {
        release();
    }
}

struct Battle3C9480Object4
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x4];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x38];
    u8 unk138[60];
    Battle3C9480Object5* unk174;
    s32 unk178;
    u8 unk17c[0x4];
    s32 unk180;
    Battle3C9480Object6* unk184;
    s32 unk188;
    s32 unk18c;
    u8 unk190[0x18];
    float unk1a8;
    u8 unk1ac[0x31];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[32];
    FieldVec4A unk240;
    FieldVec4A unk250;
    u8 unk260[36];
    Battle3C9480Object* unk284;
    Battle3C9480Object7* unk288;
    s32 unk28c;
    float unk290;
    float unk294;
    u8 unk298[0x8];
    float unk2a0;
    float unk2a4;
    float unk2a8;
    u8 unk2ac[0x4];
    u8 unk2b0;
    u8 unk2b1;
    u8 unk2b2[0x2];
    u8 unk2b4;
    u8 unk2b5[0x2];
    u8 unk2b7;
    u8 unk2b8;
    u8 unk2b9;
    u8 unk2ba;
    u8 unk2bb;
    u8 unk2bc;
};

class Battle3C9480Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3C9480Object5
{
    u8 unk00[0x28C];
    Battle3C9480Object* unk28c;
};

struct Battle3C9480Object6
{
    s32 unk00[1];
};

class Battle3C9480Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0x220];
    Battle3C9480Object3* unk224;
};

struct Battle3C9480Object3
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

/** @brief Move the flight on, turn it toward its goal, test for hits and end it when its time, range or distance is reached. */
void BattleGeneralFlightModel::update()
{
    FieldVec4A new_position;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A faded_color;
    FieldVec4A trail_position;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleModelEffect::update();

    if (is_finished == 0)
    {
        new_position = position;

        if (has_fixed_goal != 0)
        {
            goal = fixed_goal;
        }
        else
        {
            LibTransform* node = goal_node;
            node = node == 0 ? ((BattleActor*)target)->body_joint : node;

            if (node->matrix_ready == 0)
            {
                node->update_transform_matrix();
            }

            goal.x = node->transform.m[0][3];
            goal.y = node->transform.m[1][3];
            goal.z = node->transform.m[2][3];
            goal.w = 1.0f;
        }

        direction = this->direction;

        if (is_moving != 0)
        {
            move(&new_position, &goal, &direction);
            position = new_position;
            this->direction = direction;
            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
        }

        bool is_visible = true;

        if (is_ending == 0)
        {
            switch (end_mode)
            {
            case 1:
                if (!(distance < end_limit))
                {
                    is_ending = 1;
                    timer = 0.0f;
                    set_model_render_mode(2);
                }

                break;
            case 2:
                float time = timer + g_frame_ticks;
                timer = time;

                if (!(time < end_limit))
                {
                    is_ending = 1;
                    timer = 0.0f;
                    set_model_render_mode(2);
                }

                break;
            case 3:

                if (vector_distance(&new_position, &goal) <= end_limit)
                {
                    is_ending = 1;
                    timer = 0.0f;
                    set_model_render_mode(2);
                    position = goal;
                    is_moving = 0;
                }

                break;
            }

            if (is_ending != 0)
            {
                float fade_rate = end_fade_rate;

                if (fade_rate != 0.0f)
                {
                    sound_fade_time = (s32)(1.0f / fade_rate);
                }
                else
                {
                    sound_fade_time = 1;
                }

                release_sequencer(0);

                s32 sound_index = 0;

                if (sounds != 0)
                {
                    while (sound_index < sound_count)
                    {
                        s32 sound = sounds[sound_index];

                        if (sound >= 0)
                        {
                            resident_sound_stop(g_sound, sound, sound_fade_time);
                            sounds[sound_index] = -1;
                        }

                        sound_index++;
                    }

                    operator delete[](sounds);
                    sounds = 0;
                }
            }
        }
        else
        {
            float fade_time = timer + g_frame_ticks;
            timer = fade_time;
            float opacity = 1.0f - end_fade_rate * fade_time;

            if (opacity < 0.5f)
            {
                is_visible = false;

                if (counts_miss != 0)
                {
                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0)
                    {
                        func_00234420(trophies, (s32)attacker);
                    }

                    counts_miss = 0;
                }

                if (opacity <= 0.0f)
                {
                    opacity = 0.0f;
                    finish_model_flight();
                }
            }

            faded_color = scale;
            faded_color.w *= opacity;
            battle_effect_body_set_color((Battle270810Object6*)this, &faded_color);
            LibLight** light = (LibLight**)&lights;

            for (s32 i = 0; i < 4; light++, i++)
            {
                if (*light != 0)
                {
                    (*light)->color.w = ee_max(opacity * (*light)->color.w, 0.0f);
                }
            }
        }

        if (is_visible && can_hit != 0)
        {
            if (g_battle->status->phase <= 4)
            {
                has_ended = 0;
                test_effect_hit((BattleEffectOwner*)&pool, &new_position, hit_target_flags, 4);

                if (hits_along_path != 0 && has_ended == 0)
                {
                    test_effect_line_hit((BattleEffectOwner*)&pool, &new_position, &previous_position, &new_position, hit_target_flags, hit_line_radius);
                }
            }

            if (trail != 0)
            {
                float elapsed_time = trail_time + g_frame_ticks;
                trail_time = elapsed_time;

                if (!(elapsed_time < trail_interval))
                {
                    trail_time = 0.0f;
                    trail_position = position;

                    if (sets_trail_unk270 != 0)
                    {
                        LibParticleEmitter* trail_emitter = trail->emitter;

                        if (trail_emitter != 0)
                        {
                            trail_emitter->unk270 = trail_unk270;
                        }
                    }

                    trail->queue_particle_request(&trail_position, trail_kind);
                }
            }
        }
    }
    else
    {
        finish_model_flight();
    }
}

/**
 * @brief Load the flight and make its hits silent.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 BattleSuccubusShot::func_003C9A00(void* model_data, s32 shape_data, s32 owns_shape_data)
{
    hit_override_flags |= HIT_IS_SILENT;
    return load_model_effect((Battle3B3C00Object2*)this, model_data, shape_data, owns_shape_data);
}

struct Battle3C9A30Object
{
    u8 unk00[0x50];
    FieldVec4A unk50;
    s32 unk60;
    u8 unk64[0x14];
    float unk78;
    u8 unk7c[0x17];
    s8 unk93;
};

/**
 * @brief Choose how the flight turns toward its goal.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode, or null to keep them.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
void BattleFlightState::set_homing(s32 mode, const FieldVec4A* settings, float duration)
{
    homing_mode = mode;

    if (settings != 0)
    {
        homing_settings = *settings;
    }

    homing_duration = duration;

    if (!(duration <= 0.0f))
    {
        is_homing = 1;
    }
}

class Battle3C9A70Object
{
public:
    FieldVec4A unk00;
    u8 unk10[0x30];
    FieldVec4A unk40;
    FieldVec4A unk50;
    s32 unk60;
    u8 unk64[0x14];
    float unk78;
    float unk7c;
    float unk80;
    u8 unk84[0xF];
    u8 unk93;
    u8 unk94[0xC];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual float func_slot10(s32 value0, s32 value1, s32 value2);
};

/**
 * @brief Turn a flight by its homing mode and move it on for this frame, with its acceleration.
 *
 * Mode 1 turns sideways and up at two speeds, mode 2 turns at one speed that can change, mode 3 turns by a
 * random angle now and then. Other modes are left to the flight's own function.
 *
 * @param position Position, updated.
 * @param goal Point it flies to.
 * @param direction Direction, updated.
 */
void BattleFlightState::move(FieldVec4A* position, const FieldVec4A* goal, FieldVec4A* direction)
{
    FieldVec4A turn_settings;
    FieldVec4A direct_settings;
    FieldVec4A scatter_settings;
    FieldVec4A new_speed;
    FieldVec4A new_direction;
    previous_position = (*position);

    if (is_homing != 0)
    {
        float new_homing_time = homing_time + g_frame_ticks;
        homing_time = new_homing_time;

        if (!(new_homing_time < homing_duration))
        {
            is_homing = 0;
        }

        switch (homing_mode)
        {
        case HOMING_YAW_AND_PITCH:
            turn_settings = homing_settings;
            float turn = turn_settings.x * g_frame_ticks;
            float lift = turn_settings.y * g_frame_ticks;
            new_direction = (*direction);
            turn_yaw_toward(position, goal, &new_direction, turn);
            new_direction.y = turn_pitch_toward(position, goal, direction, lift);
            lib_normalize_vector3((float*)&new_direction);
            (*direction) = new_direction;
            turn_settings.x += turn_settings.z * g_frame_ticks;

            if (!(turn_settings.z < 0.0f))
            {
                float yaw_speed = turn_settings.x;
                turn_settings.x = ee_min(yaw_speed, turn_settings.w);
            }
            else
            {
                float falling_yaw_speed = turn_settings.x;
                turn_settings.x = ee_max(falling_yaw_speed, turn_settings.w);
            }

            homing_settings = turn_settings;
            break;
        case HOMING_DIRECT:
            direct_settings = homing_settings;
            turn_direction_toward(position, goal, direction, direct_settings.x * g_frame_ticks, 0);
            direct_settings.x += direct_settings.y * g_frame_ticks;

            if (!(direct_settings.y < 0.0f))
            {
                float turn_speed = direct_settings.x;
                direct_settings.x = ee_min(turn_speed, direct_settings.z);
            }
            else
            {
                float falling_turn_speed = direct_settings.x;
                direct_settings.x = ee_max(falling_turn_speed, direct_settings.z);
            }

            homing_settings = direct_settings;
            break;
        case HOMING_SCATTER:
            scatter_settings = homing_settings;
            float scatter_time = scatter_settings.w + g_frame_ticks;
            scatter_settings.w = scatter_time;

            if (!(scatter_time < scatter_settings.z))
            {
                scatter_settings.w = scatter_time - scatter_settings.z;
                turn_direction_toward(position, goal, direction,
                                      scatter_settings.x + g_frame_ticks * ((scatter_settings.y - scatter_settings.x) * battle_random_fraction()), 1);
            }

            homing_settings = scatter_settings;
            break;
        default:
            update_homing(position, goal, direction);
            break;
        }
    }

    new_speed = speed;
    distance += new_speed.x * g_frame_ticks;
    vu0_move_accelerated_xyz(position, direction, &new_speed, g_frame_ticks);

    if (!(new_speed.y < 0.0f))
    {
        float raised_speed = new_speed.x;
        new_speed.x = ee_min(raised_speed, new_speed.z);
    }
    else
    {
        float lowered_speed = new_speed.x;
        new_speed.x = ee_max(lowered_speed, new_speed.z);
    }

    speed = new_speed;
}

struct Battle3C9DF0Object
{
    u8 unk00[0x64];
    s32 unk64;
    s32 unk68;
    u8 unk6c[0x8];
    s32 unk74;
    u8 unk78[0x4];
    s32 unk7c;
    s32 unk80;
    s32 unk84;
    u8 unk88[0x4];
    s32 unk8c;
    s8 unk90;
    s8 unk91;
    u8 unk92[0x2];
    s8 unk94;
    s8 unk95;
    s8 unk96;
    s8 unk97;
    s8 unk98;
    s8 unk99;
    s8 unk9a;
    s8 unk9b;
    u8 unk9c[0x1];
    s8 unk9d;
    u8 unk9e[0x2];
    s32 unka0;
};

/** @brief Start without homing, trail or tail line. */
BattleFlightState::BattleFlightState()
{
    trail = 0;
    goal_node = 0;
    trail_time = 0.0f;
    homing_time = 0.0f;
    distance = 0.0f;
    end_fade_rate = 0.033333335f;
    tail_line = -1;
    hit_target_flags = 0xF;
    has_fixed_goal = 0;
    is_ending = 0;
    deletes_itself = 0;
    ends_at_hit = 1;
    sets_trail_unk270 = 0;
    can_hit = 1;
    hits_along_path = 0;
    is_moving = 1;
    counts_miss = 0;
    pierces = 0;
}

/**
 * @brief Go on to the next step if the effect has not started yet.
 * @param self Effect.
 */
void func_003C9E60(u8* self)
{
    if (self[0x36C] == 0)
    {
        self[0x36C] = 1;
    }
}

/** @brief Play the sound, hit everything around at frame 12 of the animation, and end with it. */
void BattleFlightExplosion::update()
{
    BattleFlightExplosion* self = (BattleFlightExplosion*)this;
    u8 ignored_pauses = self->effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, ignored_pauses) || status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();

    switch (self->state)
    {
    case 0:
        s32 sound_index = find_free_sound(self->sounds, self->sound_count);

        if (sound_index >= 0)
        {
            s32 sound = resident_sound_play_at(g_sound, 440, self->sound_emitter, 0, 0, 0x7F, 0);

            if (self->sounds != 0)
            {
                self->sounds[sound_index] = sound;
            }
        }

        self->state++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 12.0f))
        {
            self->state++;

            if (g_battle->status->phase <= 4)
            {
                FieldVec4A hit_origin = self->position;
                test_effect_hit((BattleEffectOwner*)&self->pool, &hit_origin, 3, 4);
            }
        }

        break;
    case 2:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            stop_emitters(self->emitters, self->emitter_count);
            self->state++;
        }

        break;
    default:
        if (!((BattleEffectOwner*)(&self->pool))->has_live_particles())
        {
            if (!has_playing_sound(self->sounds, self->sound_count))
            {
                ((BattleModelSettings*)&self->pool)->release();
            }
        }

        break;
    }
}
