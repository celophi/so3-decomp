#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_spark_settings.h"

struct Battle3B41F0Object;
struct Battle3B52A0Object;
struct Battle3B5E00Object;
struct Battle3B5E00Object2;
struct Battle3B5F70Object2;

class Battle3B3DF0Task
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x3];
    s32 unk3c;
};

class Battle3B3DF0Emitter
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(BattleSparkSettings* params);

    virtual void func_slot10(BattleSparkSettings* params);
};

/**
 * @brief Create an empty task.
 * @return The task.
 */
static inline Battle3B3DF0Task* create_task()
{
    return (Battle3B3DF0Task*)new (0) BattleTimedSparkEmitter;
}

/**
 * @brief Show a burst of sparks where the effect hit something.
 * @param self Effect to work on.
 * @param position Position of the hit.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleEffectOwner::show_hit_flash(const FieldVec4A* position)
{
    if (hit_flash_kind == 0)
    {
        return;
    }

    Battle3B3DF0Task* task = create_task();

    if (task != 0)
    {
        BattleSparkSettings params;
        ((Battle3B3DF0Emitter*)&task->unk30)->func_slot10(&params);
        u8 size = hit_flash_kind & 0xF0;
        u8 kind = hit_flash_kind & 0xF;
        s32 type;

        if (kind != 8)
        {
            type = kind + 0x3C;
        }
        else
        {
            type = 0x31;
            params.color = hit_flash_color;
        }

        switch (size)
        {
        case 0:
            params.emission_rate = 6.0f;
            params.offscreen_emission_rate = 3.0f;
            params.velocity.x = 400.0f;
            params.velocity.y = 400.0f;
            params.velocity.z = 400.0f;
            params.acceleration.x = -300.0f;
            params.acceleration.y = -300.0f;
            params.acceleration.z = -300.0f;
            params.width = 0.75f;
            params.height = 0.75f;
            params.size_spread = 0.45f;
            params.spark_count = 30;
            params.alpha_speed = -85.0f;
            params.alpha_acceleration = -1100.0f;
            break;
        case 0x10:
            params.emission_rate = 10.0f;
            params.offscreen_emission_rate = 5.0f;
            params.velocity.x = 450.0f;
            params.velocity.y = 450.0f;
            params.velocity.z = 450.0f;
            params.acceleration.x = -300.0f;
            params.acceleration.y = -300.0f;
            params.acceleration.z = -300.0f;
            params.width = 1.0f;
            params.height = 1.0f;
            params.size_spread = 0.5f;
            params.spark_count = 50;
            params.alpha_speed = -50.0f;
            params.alpha_acceleration = -750.0f;
            break;
        default:
            params.emission_rate = 16.0f;
            params.offscreen_emission_rate = 8.0f;
            params.velocity.x = 580.0f;
            params.velocity.y = 580.0f;
            params.velocity.z = 580.0f;
            params.acceleration.x = -200.0f;
            params.acceleration.y = -200.0f;
            params.acceleration.z = -200.0f;
            params.width = 1.3f;
            params.height = 1.3f;
            params.size_spread = 0.7f;
            params.spark_count = 80;
            params.alpha_speed = -40.0f;
            params.alpha_acceleration = -600.0f;
            break;
        }

        params.position = *position;
        params.emission_flags = 3;
        params.primitive = 3;
        params.start_radius = 10.0f;
        params.image_file = g_battle->app->effect_textures->model->texture;
        params.image_index = type;
        params.velocity_spread = 0.2f;
        params.trail_kind = 3;
        params.trail_step = 1.0f;
        params.trail_length = 1;
        task->unk1c = 5.0f;
        bool failed = true;

        if (((Battle3B3DF0Emitter*)&task->unk30)->func_slot0C(&params) != 0)
        {
            s32 slot = g_battle->app->effects->add(task, (s32)1, (s32)2);

            if (slot >= 0)
            {
                failed = false;
                task->unk14 = 2;
                task->unk18 = slot;
            }
        }

        if (failed)
        {
            task->func_slot10();
            FlushCache(0);
        }
    }
}

struct Battle3B4160Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Choose the sparks that the effect shows on a hit.
 * @param self Effect to work on.
 * @param kind Color in the low digit and size in the high digit. Zero shows nothing.
 * @param color Color for the custom kind, or null to keep it.
 */
void set_hit_flash(BattleEffectOwner* self, u8 kind, Battle3B4160Object2* color)
{
    self->hit_flash_kind = kind;

    if (color != 0)
    {
        self->hit_flash_color = color->unk00;
    }
}

struct Battle3B4180Object
{
    LibParticleEmitter* unk00[1];
};

/**
 * @brief Push the particles of every emitter up, unless the effect is fading.
 * TODO: My guess is that the two values are a speed and an acceleration, because both are negative and up is negative.
 */
void BattleEffectOwner::fade_out()
{
    BattleEffectOwner* self = this;
    s32 emitter_count;

    if (self->fade_timer == 0.0f)
    {
        Battle3B4180Object* emitters = (Battle3B4180Object*)self->emitters;
        emitter_count = self->emitter_count;

        if (emitters != 0)
        {
            for (s32 i = 0; i < emitter_count; i++)
            {
                LibParticleEmitter* emitter = emitters->unk00[i];

                if (emitter != 0)
                {
                    emitter->unk290.w = -256.0f;
                    emitters->unk00[i]->unk2b0.w = -128.0f;
                }
            }
        }
    }
}

struct Battle3B41F0Object2
{
    u8 unk00[0xA8];
    Battle3B41F0Object* unka8;
    u8 unkac[0x1C];
    s32 unkc8;
    s32 unkcc;
    u8 unkd0[0x18];
    float unke8;
    float unkec;
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    s32 unk100;
    float unk104;
    u8 unk108;
    u8 unk109[0x4];
    s8 unk10d;
    u8 unk10e[0xE];
    u8 unk11c;
};

struct Battle3B41F0Object
{
    u8 unk00[0x541];
    u8 has_played_escape_voice : 1;
    u8 is_defeat_handled : 1;
    u8 tracks_with_head : 1;
    u8 has_experience_bonus : 1;
    u8 has_aura : 1;
    u8 unk541_5 : 1;
    u8 overrides_knockback : 1;
    u8 overrides_hit_sound : 1;
    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 unk542_2 : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;
    u8 unk543_0 : 1;
    u8 overrides_silent_hit : 1;
    u8 silent_hit : 1;
    u8 skips_push_turn : 1;
    u8 has_attack_connected : 1;
    u8 is_countered : 1;
    u8 has_neck_joint : 1;
    u8 is_strengthened : 1;
    u8 unk544[0x78];
    s32 unk5bc;
    s32 unk5c0;
    s32 unk5c4;
    s32 unk5c8;
    u8 unk5cc[0x168];
    float unk734;
    float unk738;
};

/**
 * @brief Hit an actor with the effect. The overrides only last for this hit.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_effect(Battle3B41F0Object2* self, s32 origin, s32 point, s32 hit_actor)
{
    ((BattleEffectOwner*)((void*)((s32)self)))->show_hit_flash((const FieldVec4A*)point);
    void* hit_origin = (void*)origin;
    s32 overrides = self->unk108;
    Battle3B41F0Object* attacker = self->unka8;

    if (overrides & HIT_IS_SILENT)
    {
        attacker->overrides_silent_hit = 1;
        attacker->silent_hit = 1;
    }

    if (overrides & HIT_OVERRIDES_KNOCKBACK)
    {
        attacker->overrides_knockback = 1;
        float up = self->unkec;
        attacker->unk734 = self->unke8;
        attacker->unk738 = up;
    }

    if (overrides & HIT_OVERRIDES_SOUND)
    {
        attacker->overrides_hit_sound = 1;
        attacker->unk5bc = self->unkf0;
    }

    if (overrides & HIT_OVERRIDES_KNOCKBACK_POWER)
    {
        attacker->overrides_knockback_power = 1;
        attacker->unk5c0 = self->unkf4;
    }

    if (overrides & HIT_OVERRIDES_KNOCKBACK_RESISTANCE)
    {
        attacker->overrides_knockback_resistance = 1;
        attacker->unk5c4 = self->unkf8;
    }

    if (overrides & HIT_OVERRIDES_DOWN_CHANCE)
    {
        attacker->unk542_2 = 1;
        attacker->unk5c8 = self->unkfc;
    }

    battle_apply_attack_hit(attacker, (void*)hit_actor, (void*)point, self->unkc8, self->unkcc, self->unk11c != 0 ? 0 : hit_origin,
                            (s32)(self->unk104 * self->unk100), 0, 0);
    self->unk10d = 1;
    attacker->overrides_silent_hit = 0;
    attacker->overrides_knockback = 0;
    attacker->overrides_hit_sound = 0;
    attacker->overrides_knockback_power = 0;
    attacker->overrides_knockback_resistance = 0;
    attacker->unk542_2 = 0;
}

class Battle3B4460Object8
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual float func_slot18(s32 value0, void* value1, void* value2);

    u8 unk1c[0x38];
    LibParticleEmitter** unk54;
    u8 unk58[0x20];
    u8 unk78[44];
    BattleActor* unka4;
    void* unka8;
    u8 unkac[0x14];
    float unkc0;
    u8 unkc4[0x1C];
    u8 unke0;
    u8 unke1[0x3];
    float unke4;
};

struct Battle3B4460Object7
{
    float unk00;
};

/**
 * @brief Get a part of a list.
 * @param list The list, or null.
 * @param index Number of the part.
 * @return The part, or null without a list.
 */
static inline LibParticleEmitter* get_part(LibParticleEmitter** list, u8 index)
{
    if (list == 0)
    {
        return 0;
    }

    return list[index];
}

/**
 * @brief Hit the actors of the target's side that touch a live particle of the effect.
 * @param self Effect to test.
 */
void test_particle_hits(Battle3B4460Object8* self)
{
    FieldVec4A particle_position;
    s32 particle_count;

    if (g_battle->status->phase <= 5)
    {
        LibParticleEmitter* emitter = get_part(self->unk54, self->unke0);

        if (emitter != 0)
        {
            LibImageModel* image_model = emitter->source;

            if (image_model != 0)
            {
                LibGridEmitter* grid = (LibGridEmitter*)image_model->reference;

                if (grid != 0 && grid->func_slotc0() != 0)
                {
                    LibGridBitset* live_cells = grid->get_live_cells();

                    if (live_cells != 0)
                    {
                        particle_count = live_cells->count;
                        BattleCharacterManager* actors = (BattleCharacterManager*)g_battle->app->characters;
                        Battle3B4460Object7* hit_timer = (Battle3B4460Object7*)self->unk78;
                        s32 side = battle_get_side(self->unka4, self->unka8) & 0xFF;
                        s32 actor_index = 0;

                        while (actor_index < 0xB)
                        {
                            void* actor = (void*)(int)actors->actors[actor_index];

                            if (actor == 0 || (side & 0xFF) != (battle_get_side((BattleActor*)actor, self->unka8) & 0xFF) || !(hit_timer->unk00 <= 0.0f) ||
                                ((BattleActor*)actor)->is_down() || is_out_of_battle((const BattleObjectB84*)actor))
                            {
                                hit_timer++;
                            }
                            else
                            {
                                s32 particle_index = 0;

                                while (particle_index < particle_count)
                                {
                                    u32 word = (u32)particle_index >> 6;
                                    u32 bit = particle_index & 0x3F;

                                    if ((live_cells->bits[word] >> bit) & 1)
                                    {
                                        vu0_apply_matrix(&grid->unk60, &grid->func_slot1c(particle_index)->position, &particle_position);

                                        if (battle_point_near_actor((Battle3ACC50Object*)&particle_position, (BattleActor*)actor, self->unke4))
                                        {
                                            self->func_slot18(0, &particle_position, actor);
                                            hit_timer->unk00 = self->unkc0;
                                            break;
                                        }
                                    }

                                    particle_index++;
                                }

                                hit_timer++;
                            }

                            actor_index++;
                        }
                    }
                }
            }
        }
    }
}

// TODO: this one only matches with changed optimizer settings; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(6)

struct Battle3B46E0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x224];
    u8 unk294[0x28C];
    float unk520;
};

class Battle3B46E0Object
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14(FieldVec4A* value0);

    virtual void func_slot18(FieldVec4A* value0, FieldVec4A* value1, BattleActor* value2);

    virtual void func_slot1C(FieldVec4A* value0, FieldVec4A* value1);

    virtual void func_slot20(FieldVec4A* value0, FieldVec4A* value1);

    u8 unk1c[0x5C];
    float unk78[11];
    BattleActor* unka4;
    BattleActor* unka8;
    u8 unkac[0x14];
    float unkc0;
    float unkc4;
    u8 unkc8[0x42];
    u8 unk10a;
    u8 unk10b;
    u8 unk10c;
    u8 unk10d[0x23];
    FieldVec4A* unk130;
    FieldVec4A* unk134;
    FieldVec4A* unk138;
    float unk13c;
    u8 unk140;
};

/**
 * @brief Negate a flag.
 * @param value The flag.
 * @return 1 for 0, otherwise 0.
 */
static inline u8 is_not(u8 value)
{
    s32 result;

    if (value == 0)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Check whether an object is within a distance on the ground, less its own radius.
 * @param center Point to measure from.
 * @param limit The distance.
 * @param object The object.
 * @return Whether it is.
 */
static inline bool is_in_reach(const FieldVec4A* center, float limit, const Battle3B46E0Actor* object)
{
    FieldVec4A offset = object->unk60;
    offset.x = offset.x - center->x;
    offset.z = offset.z - center->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= object->unk520;
    return distance <= limit ? (u8) true : (u8) false;
}

/**
 * @brief Test the line that an effect moved along. In mode 1 the first thing touched counts, in mode 2 every actor on the line can be hit.
 * @param self Effect that stored the line.
 */
void trace_effect_line(Battle3B46E0Object* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->func_slot14(self->unk130);
        return;
    }

    FieldVec4A start = *self->unk134;
    FieldVec4A end = *self->unk138;
    g_ground_test_radius = self->unk13c;
    g_shape_test_mask = 1;
    g_second_shape_test_mask = 1;
    BattleCharacterManager* actors = g_battle->app->characters;
    u8 target_flags = self->unk140;

    switch (self->unk10a)
    {
    case 1:
    {
        bool hit = false;

        if (target_flags & 2)
        {
            u8 side;

            if (target_flags & 1)
            {
                side = battle_get_side(self->unka4, self->unka8);
            }
            else
            {
                side = is_not(battle_get_side(self->unka4, self->unka8));
            }

            bool hits_near_only = self->unk10c != 0;

            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* actor = actors->actors[i];

                if (actor != 0 && side == battle_get_side(actor, self->unka8) && !actor->is_down() &&
                    !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    if (!hits_near_only || is_in_reach(self->unk130, self->unkc4, (Battle3B46E0Actor*)actor))
                    {
                        FieldVec4A hits[2];

                        if (collision_hits_segment(((Battle3B46E0Actor*)actor)->unk294, &start, &end))
                        {
                            s32 index = find_nearest_point(&start, hits, shape_hit_contact_points((LibVector4*)hits), 0);
                            self->func_slot18(self->unk130, &hits[index], actor);
                            hit = true;
                            break;
                        }
                    }
                }
            }
        }

        if (!hit && target_flags & 4)
        {
            FieldVec4A hits[2];

            if (collision_hits_segment(g_battle->app->stage_holder->stage->ground, &start, &end))
            {
                s32 index = find_nearest_point(&start, hits, shape_hit_contact_points((LibVector4*)hits), 0);
                self->func_slot1C(self->unk130, &hits[index]);
                hit = true;
            }
        }

        if (!hit && target_flags & 8)
        {
            FieldVec4A position = *self->unk130;
            BattleState* data = g_battle;

            if (data->ground_y <= position.y)
            {
                float ground = get_ground_height(&position);

                if (!(position.y < ground))
                {
                    position.y = ground;
                    self->func_slot20(self->unk130, &position);
                    hit = true;
                }
            }
        }

        if (!hit)
        {
            self->func_slot14(self->unk130);
        }

        break;
    }
    case 2:
    {
        u8 side;

        if (target_flags & 1)
        {
            side = battle_get_side(self->unka4, self->unka8);
        }
        else
        {
            side = is_not(battle_get_side(self->unka4, self->unka8));
        }

        float* timer = self->unk78;
        s32 count = 0;

        for (s32 i = 0; i < 11; i++)
        {
            BattleActor* actor = actors->actors[i];

            if (actor == 0 || side != battle_get_side(actor, self->unka8) || !(*timer <= 0.0f) || actor->is_down() ||
                is_out_of_battle((const BattleObjectB84*)actor))
            {
                timer++;
                continue;
            }

            FieldVec4A hits[2];

            if (collision_hits_segment(((Battle3B46E0Actor*)actor)->unk294, &start, &end))
            {
                s32 index = find_nearest_point(&start, hits, shape_hit_contact_points((LibVector4*)hits), 0);
                self->func_slot18(self->unk130, &hits[index], actor);
                count++;
                *timer = self->unkc0;
            }

            timer++;
        }

        if (count == 0)
        {
            self->func_slot14(self->unk130);
        }

        break;
    }
    }

    g_ground_test_radius = 0.0f;
}
#pragma pop

/**
 * @brief Test the line of an effect with the stack on the scratchpad.
 * @param self Effect that stored the line.
 */
void trace_effect_line_on_scratchpad(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    trace_effect_line((Battle3B46E0Object*)self);
    ee_restore_stack(stack);
}

/**
 * @brief Test a line for hits and tell the effect what it touched.
 * @param self Effect to work on.
 * @param position Current position of the effect.
 * @param start Start of the line.
 * @param end End of the line.
 * @param target_flags What can be hit: actors, objects or the ground.
 * @param radius Radius around the line.
 */
void test_effect_line_hit(BattleEffectOwner* self, void* position, void* start, void* end, u8 target_flags, float radius)
{
    self->unk3c0 = (s32)position;
    self->unk3c4 = (s32)start;
    self->unk3c8 = (s32)end;
    self->unk3cc = radius;
    self->unk3d0 = target_flags;

    if (self->unk3ab != 0)
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            trace_effect_line_on_scratchpad(self);
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }
    }

    trace_effect_line((Battle3B46E0Object*)self);
}

struct Battle3B4CF0Object14
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle3B4CF0Object3
{
    FieldVec4A* unk00;
    FieldVec4A* unk04;
    Battle3B4CF0Object14** unk08;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e;
    u8 unk0f;
    u8 unk10;
    u8 unk11;
};

struct Battle3B4CF0Point : FieldVec4A
{
    Battle3B4CF0Point()
    {
    }
};

s32 find_attack_targets(void* object0, void* object1, s32 value2, void* object3, u8 value4, u8 value5, s8 value6, void* object7, void* object8, s32 value9,
                        u8 value10, u8 value11);

/**
 * @brief Find the first thing that the shape of an effect touches: an actor, the field shape, the ground, or the border of the field.
 * @param self Effect that stored the request. It receives the kind of the hit.
 */
void search_effect_hit(BattleEffectOwner* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->unk3bc = -1;
        return;
    }

    Battle3B4CF0Object3* request = (Battle3B4CF0Object3*)self->unk3b8;
    FieldVec4A position = *request->unk00;
    BattleApp* managers = g_battle->app;
    BattleStage* map = managers->stage_holder->stage;
    float field_left;
    float min_x;
    float field_right;
    float max_x;
    float field_back;
    float min_z;
    float field_front;
    float max_z;
    field_left = map->min_x;
    field_right = map->max_x;
    field_back = map->min_z;
    field_front = map->max_z;
    min_x = field_left - 1200.0f;
    max_x = 1200.0f + field_right;
    min_z = field_back - 1200.0f;
    max_z = 1200.0f + field_front;

    if (min_x < position.x && position.x < max_x && !(position.y < -2000.0f) && min_z < position.z && position.z < max_z)
    {
        void* actors = managers->characters;

        if (actors != 0)
        {
            if (request->unk0c != 0)
            {
                u8 side;

                if (request->unk0f != 0)
                {
                    side = battle_get_side((BattleActor*)self->target, self->attacker) + 1;
                }
                else
                {
                    side = battle_get_side((BattleActor*)self->target, self->attacker) == 0 ? 2 : 1;
                }

                Battle3B4CF0Object14* touched_actors[12];
                Battle3B4CF0Point points[22];
                s32 hit_kinds[12];

                if (find_attack_targets(actors, self->attacker, (s32)&self->shape, touched_actors, request->unk11, side, 1, points, hit_kinds, 0,
                                        request->unk10 != 0, 1) > 0)
                {
                    Battle3B4CF0Object14* hit = touched_actors[0];
                    *request->unk08 = hit;
                    FieldVec4A point;

                    if (hit_kinds[0] == 2)
                    {
                        s32 nearest = find_nearest_point(&position, points, 2, 0);
                        point = points[nearest];
                    }
                    else
                    {
                        point = points[0];
                    }

                    FieldVec4A destination;
                    FieldVec4A center = hit->unk60;

                    float ground_height;
                    float y = point.y;
                    float target_height = center.y;

                    if (!(y <= target_height))
                    {
                        destination.y = target_height;
                    }
                    else
                    {
                        ground_height = hit->unk698;
                        target_height -= ground_height;

                        if (y < target_height)
                        {
                            destination.y = target_height;
                        }
                        else
                        {
                            destination.y = y;
                        }
                    }

                    float distance;
                    float away_x;
                    float away_z;
                    float inverse;
                    float random;
                    float radius;
                    away_x = position.x - center.x;
                    away_z = position.z - center.z;
                    inverse = ee_rsqrt_separate(1.0f, away_x * away_x + away_z * away_z);
                    away_x *= inverse;
                    random = battle_random_unit();
                    radius = hit->unk520;
                    distance = radius * (1.2f + 0.2f * random);
                    away_z *= inverse;
                    destination.x = center.x + away_x * distance;
                    destination.z = center.z + away_z * distance;
                    destination.w = 1.0f;
                    *request->unk04 = destination;
                    self->unk3bc = 0;
                    return;
                }
            }

            if (request->unk0d != 0)
            {
                g_shape_test_mask = request->unk11;
                g_second_shape_test_mask = 1;

                if (collisions_touch(&self->shape, map->ground) != 0)
                {
                    FieldVec4A start;
                    FieldVec4A end;
                    FieldVec4A contacts[2];
                    const FieldVec4A* hit_center = &position;
                    vu0_load_direction_length_point(&self->direction, 50.0f, hit_center);
                    g_shape_test_mask = 1;
                    g_second_shape_test_mask = 1;
                    vu0_store_ends_around_vf1_vf2_vf3(&start, &end);
                    collision_hits_segment(map->ground, &start, &end);

                    if (shape_hit_contact_points((LibVector4*)contacts) > 1)
                    {
                        s32 nearest = find_nearest_point(&position, contacts, 2, 0);
                        *request->unk04 = contacts[nearest];
                    }
                    else
                    {
                        *request->unk04 = contacts[0];
                    }

                    self->unk3bc = 1;
                    return;
                }
            }

            if (request->unk0e != 0 && g_battle->ground_y <= position.y)
            {
                float ground_height = get_ground_height(&position);

                if (!(position.y < ground_height))
                {
                    position.y = ground_height;
                    *request->unk04 = position;
                    self->unk3bc = 2;
                    return;
                }
            }
        }
    }
    else
    {
        self->unk3bc = 3;
        return;
    }

    self->unk3bc = -1;
}

/**
 * @brief Look for a hit of an effect with the stack on the scratchpad.
 * @param self Effect that stored the request.
 */
void search_effect_hit_on_scratchpad(s32 self)
{
    u32 stack = ee_use_scratchpad_stack();
    search_effect_hit((BattleEffectOwner*)self);
    ee_restore_stack(stack);
}

/**
 * @brief Find the first thing that the effect's shape touches.
 * @param self Effect to work on.
 * @param query Position, targets and shapes to test. It receives what was hit.
 * @return Zero for an actor, one for an object, two for the ground, three outside the field, or minus one for nothing.
 */
s32 find_effect_hit(BattleEffectOwner* self, void* query)
{
    u8 flags;
    self->unk3b8 = (s32)query;

    if (self->unk3ab != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.is_scratchpad_in_use == 0))
    {
        g_battle->unk2c_bits.is_scratchpad_in_use = 1;
        search_effect_hit_on_scratchpad((s32)self);
        g_battle->unk2c_bits.is_scratchpad_in_use = 0;
    }
    else
    {
        search_effect_hit((BattleEffectOwner*)self);
    }

    return self->unk3bc;
}

class Battle3B52A0Object6
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14(void* value0);

    virtual void func_slot18(void* value0, void* value1, void* value2);

    virtual void func_slot1C(void* value0, void* value1);

    virtual void func_slot20(void* value0, void* value1);

    virtual void func_slot24(void* value0);

    u8 unk1c[0x24];
    FieldVec4A unk40;
    u8 unk50[40];
    float unk78[11];
    BattleActor* unka4;
    void* unka8;
    u8 unkac[0x14];
    float unkc0;
    float unkc4;
    u8 unkc8[0x42];
    u8 unk10a;
    u8 unk10b[0x1];
    u8 unk10c;
    u8 unk10d[0x13];
    Battle3B52A0Object* unk120;
    u8 unk124;
    u8 unk125;
};
struct Battle3B52A0Object
{
    FieldVec4A unk00;
};
struct Battle3B52A0Object8
{
    Battle3B52A0Object* unk00;
    FieldVec4A* unk04;
    BattleActor** unk08;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e;
    u8 unk0f;
    u8 unk10;
    u8 unk11;
    u8 unk12[0xE];
};

s32 get_attack_contacts(void* object0, void* value1, void* value2, void* value3, u8 value4, s32 value5, void* value6, s32 value7, u8 value8, u8 value9);

/**
 * @brief Check whether an object is within a distance on the ground, less its own radius.
 * @param center Point to measure from.
 * @param limit The distance.
 * @param object The object.
 * @return Whether it is.
 */
static inline s32 is_in_reach(const FieldVec4A* center, float limit, const BattleActor* object)
{
    FieldVec4A offset = object->position;
    offset.x = offset.x - center->x;
    offset.z = offset.z - center->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= object->radius;
    return distance <= limit ? (u8) true : (u8) false;
}

/**
 * @brief Test the shape of an effect and report what it touches. In mode 1 the first thing touched counts, in mode 2 every actor whose hit timer has run out.
 * @param effect Effect that stored the hit test.
 */
void apply_effect_hits(void* effect)
{
    Battle3B52A0Object6* self = (Battle3B52A0Object6*)effect;
    Battle3B52A0Object* origin = self->unk120;
    u8 target_flags = self->unk124;
    u8 shape_mask = self->unk125;

    if (g_battle->status->phase >= 6)
    {
        self->func_slot14(origin);
        return;
    }

    switch (self->unk10a)
    {
    case 1:
    {
        BattleActor* found;
        FieldVec4A point;
        Battle3B52A0Object8 request;
        request.unk04 = &point;
        request.unk08 = &found;
        request.unk0c = target_flags & 2;
        request.unk0d = target_flags & 4;
        request.unk0e = target_flags & 8;
        request.unk0f = target_flags & 1;
        request.unk10 = target_flags & 0x80;
        request.unk11 = shape_mask;
        request.unk00 = origin;

        switch (find_effect_hit((BattleEffectOwner*)self, &request))
        {
        case 0:
            self->func_slot18(origin, &point, found);
            break;
        case 1:
            self->func_slot1C(origin, &point);
            break;
        case 2:
            self->func_slot20(origin, &point);
            break;
        case 3:
            self->func_slot24(origin);
            break;
        default:
            self->func_slot14(origin);
            break;
        }

        break;
    }
    case 2:
    {
        BattleCharacterManager* actors = g_battle->app->characters;

        if (actors != 0)
        {
            u8 side;

            if (target_flags & 1)
            {
                side = battle_get_side(self->unka4, self->unka8);
            }
            else
            {
                side = is_not(battle_get_side(self->unka4, self->unka8));
            }

            FieldVec4A center = origin->unk00;
            float* timer = self->unk78;
            s32 count = 0;
            bool hits_near_only;
            bool tests_all_shapes;
            tests_all_shapes = (target_flags & 0x80) != 0;
            hits_near_only = self->unk10c != 0;

            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* actor = actors->actors[i];

                if (actor == 0 || side != battle_get_side(actor, self->unka8) || !(*timer <= 0.0f) || actor->is_down() ||
                    is_out_of_battle((const BattleObjectB84*)actor))
                {
                    timer++;
                    continue;
                }

                if (hits_near_only && !is_in_reach(&origin->unk00, self->unkc4, actor))
                {
                    timer++;
                    continue;
                }

                FieldVec4A points[2];
                s32 hit_count = get_attack_contacts(actors, self->unka8, &self->unk40, actor, shape_mask, 1, points, 0, tests_all_shapes, 1);

                if (hit_count > 0)
                {
                    s32 nearest_hit = find_nearest_point(origin, points, hit_count, 0);
                    FieldVec4A contact = points[nearest_hit];
                    FieldVec4A position;
                    FieldVec4A actor_position = actor->position;
                    float actor_height;
                    float height;
                    float offset_x;
                    float distance;
                    float factor;
                    float offset_z;
                    float length;
                    float actor_edge;
                    float radius;
                    float inverse;
                    height = contact.y;
                    actor_edge = actor_position.y;

                    if (!(height <= actor_edge))
                    {
                        position.y = actor_edge;
                    }
                    else
                    {
                        actor_height = actor->height;
                        actor_edge -= actor_height;

                        if (height < actor_edge)
                        {
                            position.y = actor_edge;
                        }
                        else
                        {
                            position.y = height;
                        }
                    }

                    offset_x = origin->unk00.x - actor_position.x;
                    offset_z = origin->unk00.z - actor_position.z;
                    length = offset_x * offset_x + offset_z * offset_z;
                    inverse = ee_rsqrt_in_place(1.0f, length);
                    offset_x *= inverse;
                    offset_z *= inverse;
                    factor = 1.2f + 0.2f * battle_random_unit();
                    radius = actor->radius;
                    distance = radius * factor;
                    position.x = actor_position.x + offset_x * distance;
                    position.z = actor_position.z + offset_z * distance;
                    self->func_slot18(origin, &position, actor);
                    count++;
                    *timer = self->unkc0;
                }

                timer++;
            }

            if (count == 0)
            {
                self->func_slot14(origin);
            }
        }

        break;
    }
    }
}

/**
 * @brief Test the shape of an effect with the stack on the scratchpad.
 * @param self Effect that stored the hit test.
 */
void apply_effect_hits_on_scratchpad(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    apply_effect_hits(self);
    ee_restore_stack(stack);
}

/**
 * @brief Test the effect's shape for hits and tell the effect what it touched.
 * @param self Effect to work on.
 * @param position Current position of the effect.
 * @param target_flags What can be hit: actors, objects or the ground.
 * @param shape_mask Shapes to test, one bit each.
 */
void test_effect_hit(BattleEffectOwner* self, void* position, u8 target_flags, u8 shape_mask)
{
    self->unk3b0 = (s32)position;
    self->unk3b4 = target_flags;
    self->unk3b5 = shape_mask;

    if (self->unk3ab != 0)
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            apply_effect_hits_on_scratchpad(self);
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }
    }

    apply_effect_hits(self);
}

/**
 * @brief Get the scale that makes an effect fit its target.
 * @param scale Receives the scale.
 * @param mode Zero to fit the larger of width and height, one to do the same with a smaller width, two to scale both on their own.
 */
void BattleEffectOwner::get_target_scale(FieldVec4A* scale, s32 mode)
{
    switch (mode)
    {
    case 0:
        float height1 = 0.0055555557f * ((BattleActor*)target)->get_height();
        float width1 = 0.028571429f * ((BattleActor*)target)->get_radius();
        float size = ee_max(width1, height1);
        scale->x = size;
        scale->y = size;
        scale->z = size;
        break;
    case 1:
        float height2 = 0.0055555557f * ((BattleActor*)target)->get_height();
        float width2 = 0.01904762f * ((BattleActor*)target)->get_radius();
        float size2 = ee_max(width2, height2);
        scale->x = size2;
        scale->y = size2;
        scale->z = size2;
        break;
    default:
        float height = 0.0055555557f * ((BattleActor*)target)->get_height();
        float width = 0.028571429f * ((BattleActor*)target)->get_radius();
        scale->x = width;
        scale->y = height;
        scale->z = width;
        break;
    }
}

struct Battle3B5A00Object2
{
    s32 unk00[1];
};

/**
 * @brief Find a sound entry of the effect that is empty or has stopped.
 * @return Index of the entry, or minus one if all are playing.
 */
s32 BattleEffectOwner::find_free_sound_slot()
{
    if ((Battle3B5A00Object2*)sounds != 0)
    {
        if (0 < sound_count)
        {
            s32 index = 0;

            do
            {
                s32 sound = ((Battle3B5A00Object2*)sounds)->unk00[index];

                if (sound < 0)
                {
                    return index;
                }

                if (resident_sound_is_active(g_sound, sound) == 0)
                {
                    ((Battle3B5A00Object2*)sounds)->unk00[index] = -1;
                    return index;
                }

                index++;
            } while (index < sound_count);
        }
    }

    return -1;
}

struct Battle3B5AC0Object
{
    s32 unk00[1];
};

/**
 * @brief Make room for the sounds of the effect.
 * @param count Number of sounds that can play at once.
 * @return Whether the memory could be reserved.
 */
s32 BattleEffectOwner::allocate_sound_slots(s32 count)
{
    sounds = new (0) s32[count];

    if ((Battle3B5AC0Object*)sounds != 0)
    {
        s32 index = 0;

        while (index < count)
        {
            ((Battle3B5AC0Object*)sounds)->unk00[index] = -1;
            index++;
        }

        sound_count = count;
        return 1;
    }

    return 0;
}

struct Battle3B5BE0Object
{
    LibParticleEmitter* unk00[1];
};

/**
 * @brief Get the position of one of the effect's emitters.
 * @param self Effect to work on.
 * @param position Receives the position.
 * @param index Emitter.
 * @return Whether the emitter exists.
 */
u8 get_emitter_position(BattleEffectOwner* self, FieldVec4A* position, u8 index)
{
    Battle3B5BE0Object* emitters = (Battle3B5BE0Object*)self->emitters;

    if (emitters == 0)
    {
        return 0;
    }

    LibTransform* emitter = (LibTransform*)emitters->unk00[index];

    if (emitter != 0)
    {
        if (!emitter->matrix_ready)
        {
            emitter->update_transform_matrix();
        }

        position->x = emitter->transform.m[0][3];
        position->y = emitter->transform.m[1][3];
        position->z = emitter->transform.m[2][3];
        position->w = 1.0f;
        return 1;
    }

    return 0;
}

/**
 * @brief Get one of the effect's emitters.
 * @param owner Effect that owns the emitters.
 * @param index Emitter.
 * @return The emitter, or zero.
 */
u32 get_effect_emitter(u8* owner, u8 index)
{
    u32* entries = *(u32**)(owner + 0x54);

    if (entries != 0)
    {
        return entries[index];
    }

    return 0;
}

struct Battle3B5CC0Object
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Report whether any emitter of the effect still shows particles.
 * @return One if a particle is alive, zero otherwise.
 */
u8 BattleEffectOwner::has_live_particles()
{
    s32 emitter_count;
    Battle3B5CC0Object* entry = (Battle3B5CC0Object*)emitters;

    if (entry == 0)
    {
        return 0;
    }

    emitter_count = this->emitter_count;

    for (s32 index = 0; index < emitter_count; index++)
    {
        LibParticleEmitter* emitter = entry->unk00;

        if (emitter != 0)
        {
            LibImageModel* particles = emitter->source;

            if (particles != 0)
            {
                s32 kind = ((LibGridEmitter*)particles->reference)->func_slot3c();

                if (kind == 1 || kind == 0x21)
                {
                    entry++;
                    continue;
                }

                LibGridEmitter* grid = (LibGridEmitter*)particles->reference;

                if (grid->emission_kind != 0)
                {
                    LibGridBitset* cells = grid->get_live_cells();

                    if (cells != 0)
                    {
                        s32 count = cells->words;
                        const u64* bits = cells->bits;

                        for (s32 i = 0; i < count; i++)
                        {
                            if (bits[i] != 0)
                            {
                                return 1;
                            }
                        }
                    }
                }
            }
        }

        entry++;
    }

    return 0;
}

/**
 * @brief Return minus one.
 * @param object Not used.
 * @return Always minus one.
 */
s32 func_003B5DF0(void* object)
{
    return -1;
}

struct Battle3B5E00Object3
{
    u8 unk00[0x54];
    Battle3B5E00Object* unk54;
    u8 unk58[0xB1];
    u8 unk109;
};

struct Battle3B5E00Object
{
    Battle3B5E00Object2* unk00[1];
};

struct Battle3B5E00Object2
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

/**
 * @brief Stop the effect's emitters. Particles that are alive stay.
 * @param owner Effect that owns the emitters.
 */
void stop_effect_emitters(void* owner)
{
    s32 emitter_count;
    Battle3B5E00Object3* self = (Battle3B5E00Object3*)owner;
    Battle3B5E00Object* emitters = self->unk54;

    if (emitters != 0)
    {
        emitter_count = self->unk109;

        for (s32 i = 0; i < emitter_count; i++)
        {
            Battle3B5E00Object2* emitter = emitters->unk00[i];

            if (emitter != 0)
            {
                emitter->unk3ec = 0;
            }
        }
    }
}

/**
 * @brief Set how long an effect cannot hit an actor again.
 * @param actor Actor to protect.
 * @param time Time in ticks.
 */
void BattleEffectOwner::set_effect_hit_timer(void* actor, float time)
{
    s32 slot = 0;
    BattleCharacterManager* actor_slot = g_battle->app->characters;

    if (actor_slot != 0)
    {
        do
        {
            if ((s32)actor == *(s32*)actor_slot->actors)
            {
                hit_timers[slot] = time;
                return;
            }

            slot++;
            actor_slot = (BattleCharacterManager*)((u8*)actor_slot + 4);
        } while (slot < 0xB);
    }
}

struct Battle3B5EA0Object2
{
    s32 unk00[1];
};

/**
 * @brief Stop the sequencer and all sounds of an effect.
 */
void BattleEffectOwner::stop_effect_sounds()
{
    release_sequencer(0);

    if ((Battle3B5EA0Object2*)sounds != 0)
    {
        for (s32 i = 0; i < sound_count; i++)
        {
            s32 sound = ((Battle3B5EA0Object2*)sounds)->unk00[i];

            if (sound >= 0)
            {
                resident_sound_stop(g_sound, sound, sound_fade_time);
                ((Battle3B5EA0Object2*)sounds)->unk00[i] = -1;
            }
        }

        operator delete[]((Battle3B5EA0Object2*)sounds);
        sounds = 0;
    }
}

struct Battle3B5F70Object
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x24];
    u8 unk40[4];
    void* unk44;
    u8 unk48;
    u8 unk49[0x3];
    s32 unk4c;
    void* unk50;
    void* unk54;
    u8 unk58[0x58];
    s32 unkb0;
    Battle3B5F70Object2* unkb4;
    s32 unkb8;
    s32 unkbc;
    u8 unkc0[0x54];
    u8 unk114;
};

struct Battle3B5F70Object2
{
    s32 unk00[1];
};

/**
 * @brief Free the emitters, sounds, sequencer and shape of the effect.
 * @param self Effect to work on.
 * @param flags Above zero to free the memory too.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B5F70(Battle3B5F70Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk18 = (s32)D_16F640;

        if (self->unk114 != 0)
        {
            operator delete[](self->unk50);
            self->unk50 = 0;
        }

        operator delete[](self->unk54);
        self->unk54 = 0;
        FlushCache(0);
        BattleSequencer* valueb0 = (BattleSequencer*)self->unkb0;

        if (valueb0 != 0)
        {
            g_battle->app->sequencers->schedule_release(valueb0, 0);
            self->unkb0 = 0;
        }

        if (self->unkb4 != 0)
        {
            for (s32 i = 0; i < self->unkb8; i++)
            {
                s32 state = self->unkb4->unk00[i];

                if (state >= 0)
                {
                    resident_sound_stop(g_sound, state, self->unkbc);
                    self->unkb4->unk00[i] = -1;
                }
            }

            operator delete[](self->unkb4);
            self->unkb4 = 0;
        }

        if (self->unk40 != 0)
        {
            self->unk4c = (s32)D_15EF10;

            if (self->unk48 == 0)
            {
                operator delete(self->unk44);
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3B60D0Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    float unk10;
    s8 unk14;
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
    u8 unk1c[0x24];
    s32 unk40;
    s32 unk44;
    s8 unk48;
    u8 unk49[0x3];
    s32 unk4c;
    u8 unk50[0x4];
    s32 unk54;
    u8 unk58[0x10];
    s32 unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    float unk78[11];
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    s32 unkbc;
    float unkc0;
    u8 unkc4[0x4];
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    float unkd4;
    float unkd8;
    s8 unkdc;
    s8 unkdd;
    s8 unkde;
    s8 unkdf;
    s32 unke0;
    u8 unke4[0x1C];
    s32 unk100;
    float unk104;
    s8 unk108;
    s8 unk109;
    s8 unk10a;
    s8 unk10b;
    s8 unk10c;
    s8 unk10d;
    s8 unk10e;
    s8 unk10f;
    s8 unk110;
    s8 unk111;
    s8 unk112;
    s8 unk113;
    s8 unk114;
    s8 unk115;
    s8 unk116;
    u8 unk117[0x1];
    s8 unk118;
    s8 unk119;
    s8 unk11a;
    s8 unk11b;
    s8 unk11c;
};

/** @brief Set the defaults shared by all effects. */
BattleEffectOwner::BattleEffectOwner()
{
    attacker = 0;
    target = 0;
    emitters = 0;
    sequencer = 0;
    state = 0;
    second_step = 0;
    unk36e = 0;
    third_step = 0;

    for (s32 i = 0; i < 11; i++)
    {
        hit_timers[i] = 0.0f;
    }

    lights = 0;
    unk2fc[0] = 0;
    unk2fc[1] = 0;
    unk2fc[2] = 0;
    sounds = 0;
    sound_count = 0;
    sound_fade_time = 0;
    fade_timer = 0.0f;
    timer = 0.0f;
    hit_interval = 1.0f;
    attack_kind = -1;
    attack_index = -1;
    power = 0x100;
    power_rate = 1.0f;
    fade_rate = 0.035714287f;
    hit_emitter_index = -1;
    hit_override_flags = 0;
    hit_mode = 0;
    emitter_count = 5;
    hit_flash_kind = 0;
    unk39c = 0;
    unk3a3 = 0;
    is_finished = 0;
    has_started_fading = 0;
    takes_rotation_direction = 1;
    waits_for_particles = 0;
    unk3a4 = 0;
    ends_itself = 0;
    has_filters = 0;
    follows_owner_position = 0;
    follows_owner_rotation = 0;
    stops_emitters_at_end = 0;
    is_fading = 0;
    shape_follows_node = 0;
    unk3ab = 1;
    unk3ac = 0;
}

/**
 * @brief Hand the effect back to the effect manager, or delete it if it was never added. Only the first call does something.
 * @param self Effect to work on.
 */
void release_effect(BattleModelSettingsData* self)
{
    if (self->is_released == 0)
    {
        s32 slot = self->slot;

        if (slot >= 0)
        {
            g_battle->app->effects->remove(self->pool, slot);
        }
        else
        {
            operator delete(self);
            FlushCache(0);
        }

        self->is_released = 1;
    }
}
