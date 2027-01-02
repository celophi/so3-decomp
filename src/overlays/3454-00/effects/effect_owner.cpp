#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_spark_settings.h"

#define FIRST_HIT_SPARK_IMAGE 0x3C
#define WHITE_SPARK_IMAGE 0x31
#define FIELD_MARGIN 1200.0f
#define FIELD_TOP -2000.0f
#define MAX_CONTACTS 2
#define CONTACT_PROBE_LENGTH 50.0f
#define STANDARD_HEIGHT 180.0f
#define STANDARD_RADIUS 35.0f

/**
 * @brief Show a burst of sparks where the effect hit something.
 * @param position Position of the hit.
 */
void BattleEffectOwner::show_hit_flash(const FieldVec4A* position)
{
    if (hit_flash_kind == HIT_FLASH_NONE)
    {
        return;
    }

    BattleTimedSparkEmitter* emitter = new (0) BattleTimedSparkEmitter;

    if (emitter == 0)
    {
        return;
    }

    BattleSparkSettings settings;
    emitter->set_default_settings(&settings);
    u8 size = hit_flash_kind & HIT_FLASH_SIZE_MASK;
    u8 color = hit_flash_kind & HIT_FLASH_COLOR_MASK;
    s32 image;

    if (color != HIT_FLASH_OWN_COLOR)
    {
        image = color + FIRST_HIT_SPARK_IMAGE;
    }
    else
    {
        image = WHITE_SPARK_IMAGE;
        settings.color = hit_flash_color;
    }

    switch (size)
    {
    case HIT_FLASH_SMALL:
        settings.emission_rate = 6.0f;
        settings.offscreen_emission_rate = 3.0f;
        settings.velocity.x = 400.0f;
        settings.velocity.y = 400.0f;
        settings.velocity.z = 400.0f;
        settings.acceleration.x = -300.0f;
        settings.acceleration.y = -300.0f;
        settings.acceleration.z = -300.0f;
        settings.width = 0.75f;
        settings.height = 0.75f;
        settings.size_spread = 0.45f;
        settings.spark_count = 30;
        settings.alpha_speed = -85.0f;
        settings.alpha_acceleration = -1100.0f;
        break;
    case HIT_FLASH_MEDIUM:
        settings.emission_rate = 10.0f;
        settings.offscreen_emission_rate = 5.0f;
        settings.velocity.x = 450.0f;
        settings.velocity.y = 450.0f;
        settings.velocity.z = 450.0f;
        settings.acceleration.x = -300.0f;
        settings.acceleration.y = -300.0f;
        settings.acceleration.z = -300.0f;
        settings.width = 1.0f;
        settings.height = 1.0f;
        settings.size_spread = 0.5f;
        settings.spark_count = 50;
        settings.alpha_speed = -50.0f;
        settings.alpha_acceleration = -750.0f;
        break;
    default:
        settings.emission_rate = 16.0f;
        settings.offscreen_emission_rate = 8.0f;
        settings.velocity.x = 580.0f;
        settings.velocity.y = 580.0f;
        settings.velocity.z = 580.0f;
        settings.acceleration.x = -200.0f;
        settings.acceleration.y = -200.0f;
        settings.acceleration.z = -200.0f;
        settings.width = 1.3f;
        settings.height = 1.3f;
        settings.size_spread = 0.7f;
        settings.spark_count = 80;
        settings.alpha_speed = -40.0f;
        settings.alpha_acceleration = -600.0f;
        break;
    }

    settings.position = *position;
    settings.emission_flags = SPARK_RATE_PER_FRAME | SPARK_RATE_OFF_SCREEN;
    settings.primitive = LIB_PRIMITIVE_SPRITES;
    settings.start_radius = 10.0f;
    settings.image_file = get_effect_texture();
    settings.image_index = image;
    settings.velocity_spread = 0.2f;
    settings.trail_kind = SPARK_TRAIL_FRAMES;
    settings.trail_step = 1.0f;
    settings.trail_length = 1;
    emitter->lifetime = 5.0f;
    bool failed = true;

    if (emitter->create_model(&settings) != 0)
    {
        s32 slot = g_battle->app->effects->add(emitter, BattleEffectManager::LIST_UPDATE, BattleEffectManager::EFFECT_POOL);

        if (slot >= 0)
        {
            failed = false;
            emitter->pool = BattleEffectManager::EFFECT_POOL;
            emitter->slot = slot;
        }
    }

    if (failed)
    {
        emitter->destroy();
        FlushCache(0);
    }
}

/**
 * @brief Choose the sparks that the effect shows on a hit.
 * @param kind A BattleHitFlashColor and a BattleHitFlashSize together, or HIT_FLASH_NONE.
 * @param color Color for HIT_FLASH_OWN_COLOR, or null to keep it.
 */
void BattleEffectOwner::set_hit_flash(u8 kind, const FieldVec4A* color)
{
    hit_flash_kind = kind;

    if (color != 0)
    {
        hit_flash_color = *color;
    }
}

/** @brief Let the particles of every emitter fade out, unless they already do. */
void BattleEffectOwner::fade_out()
{
    start_emitter_fade(emitters, emitter_count, fade_timer);
}

/**
 * @brief Hit an actor with the effect. The overrides only last for this hit.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param actor Actor that was hit.
 */
void BattleEffectOwner::on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor)
{
    show_hit_flash(point);
    s32 overrides = hit_override_flags;
    BattleActor* source = attacker;

    if (overrides & HIT_IS_RANGED)
    {
        source->overrides_ranged_hit = 1;
        source->ranged_hit = 1;
    }

    if (overrides & HIT_OVERRIDES_KNOCKBACK)
    {
        source->overrides_knockback = 1;
        float up = hit_override.knockback_up;
        source->knockback_forward = hit_override.knockback_forward;
        source->knockback_up = up;
    }

    if (overrides & HIT_OVERRIDES_SOUND)
    {
        source->overrides_hit_sound = 1;
        source->hit_sound = hit_override.sound;
    }

    if (overrides & HIT_OVERRIDES_KNOCKBACK_POWER)
    {
        source->overrides_knockback_power = 1;
        source->knockback_power = hit_override.knockback_power;
    }

    if (overrides & HIT_OVERRIDES_KNOCKBACK_RESISTANCE)
    {
        source->overrides_knockback_resistance = 1;
        source->knockback_resistance = hit_override.knockback_resistance;
    }

    if (overrides & HIT_OVERRIDES_DOWN_CHANCE)
    {
        source->overrides_down_chance = 1;
        source->down_chance = hit_override.down_chance;
    }

    battle_apply_attack_hit(source, actor, (void*)point, attack_kind, attack_index, hit_has_no_origin ? 0 : (void*)origin, (s32)(power_rate * power), 0, 0);
    is_finished = 1;
    source->overrides_ranged_hit = 0;
    source->overrides_knockback = 0;
    source->overrides_hit_sound = 0;
    source->overrides_knockback_power = 0;
    source->overrides_knockback_resistance = 0;
    source->overrides_down_chance = 0;
}

/**
 * @brief Get an emitter of a list.
 * @param list The list, or null.
 * @param index Number of the emitter.
 * @return The emitter, or null without a list.
 */
static inline LibParticleEmitter* get_part(LibParticleEmitter** list, u8 index)
{
    return list == 0 ? 0 : list[index];
}

/** @brief Hit the actors of the target's side that touch a live particle of the emitter hit_emitter_index. */
void BattleEffectOwner::test_particle_hits()
{
    if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN)
    {
        return;
    }

    LibParticleEmitter* emitter = get_part(emitters, hit_emitter_index);

    if (emitter == 0)
    {
        return;
    }

    LibImageModel* image_model = emitter->source;

    if (image_model == 0)
    {
        return;
    }

    LibGrid* grid = image_model->reference;

    if (grid == 0)
    {
        return;
    }

    if (!grid->has_cells())
    {
        return;
    }

    LibGridBitset* live_cells = grid->get_live_cells();

    if (live_cells == 0)
    {
        return;
    }

    s32 particle_count = live_cells->count;
    BattleCharacterManager* actors = g_battle->app->characters;
    float* hit_timer = hit_timers;
    u8 side = battle_get_side(target, attacker);

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        BattleActor* actor = actors->actors[i];

        if (actor == 0 || side != battle_get_side(actor, attacker) || *hit_timer > 0.0f || actor->is_down() ||
            is_out_of_battle((const BattleObjectB84*)actor))
        {
            hit_timer++;
        }
        else
        {
            for (s32 j = 0; j < particle_count; j++)
            {
                u32 word = (u32)j >> 6;
                u32 bit = j & 63;

                if ((live_cells->bits[word] >> bit) & 1)
                {
                    FieldVec4A position;
                    vu0_apply_matrix(static_cast<LibGridEmitter<LibMovingCell>*>(grid)->transform_rows, &grid->get_cell(j)->position, &position);

                    if (battle_point_near_actor(&position, actor, particle_hit_distance))
                    {
                        on_hit_actor(0, &position, actor);
                        *hit_timer = hit_interval;
                        break;
                    }
                }
            }

            hit_timer++;
        }
    }
}

/**
 * @brief Get the side whose actors a hit test can hit.
 * @param effect Effect that is tested.
 * @param target_flags BattleHitTarget bits.
 * @param side Receives the side.
 */
static inline void get_hit_side(const BattleEffectOwner* effect, u8 target_flags, u8& side)
{
    if (target_flags & HITS_TARGET_SIDE)
    {
        side = battle_get_side(effect->target, effect->attacker);
    }
    else
    {
        side = battle_get_side(effect->target, effect->attacker) == 0 ? 1 : 0;
    }
}

/**
 * @brief Check whether an actor is within a distance on the ground, less its own radius.
 * @param center Point to measure from.
 * @param limit The distance.
 * @param actor The actor.
 * @return Whether it is.
 */
static inline bool is_in_reach(const FieldVec4A* center, float limit, const BattleActor* actor)
{
    FieldVec4A offset = actor->position;
    offset.x = offset.x - center->x;
    offset.z = offset.z - center->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= actor->radius;
    return distance <= limit ? true : false;
}

/**
 * @brief Find the contact of the last segment test that is nearest to the start of the segment.
 * @param start Start of the segment.
 * @param contacts Receives all contacts.
 * @return The nearest of them.
 */
static inline const FieldVec4A* find_nearest_contact(const FieldVec4A* start, FieldVec4A* contacts)
{
    return &contacts[find_nearest_point(start, contacts, shape_hit_contact_points((LibVector4*)contacts), 0)];
}

/** @brief Test the line that test_effect_line_hit stored: HIT_FIRST stops at the first thing touched, HIT_EVERY_ACTOR hits every actor on it. */
void BattleEffectOwner::trace_effect_line()
{
    if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN)
    {
        on_no_hit(line_position);
        return;
    }

    FieldVec4A start = *line_start;
    FieldVec4A end = *line_end;
    g_ground_test_radius = line_radius;
    g_shape_test_mask = 1;
    g_second_shape_test_mask = 1;
    BattleCharacterManager* actors = g_battle->app->characters;
    u8 target_flags = line_targets;

    switch (hit_mode)
    {
    case HIT_FIRST:
    {
        bool hit = false;

        if (target_flags & HITS_ACTORS)
        {
            u8 side;
            get_hit_side(this, target_flags, side);

            bool is_limited = hits_near_only != 0;

            for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
            {
                BattleActor* actor = actors->actors[i];

                if (actor != 0 && side == battle_get_side(actor, attacker) && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    if (!is_limited || is_in_reach(line_position, hit_reach, actor))
                    {
                        FieldVec4A contacts[MAX_CONTACTS];

                        if (collision_hits_segment(&actor->ground_shape, &start, &end))
                        {
                            const FieldVec4A* nearest = find_nearest_contact(&start, contacts);
                            on_hit_actor(line_position, nearest, actor);
                            hit = true;
                            break;
                        }
                    }
                }
            }
        }

        if (!hit && target_flags & HITS_OBJECTS)
        {
            FieldVec4A contacts[MAX_CONTACTS];

            if (collision_hits_segment(g_battle->app->stage_holder->stage->ground, &start, &end))
            {
                const FieldVec4A* nearest = find_nearest_contact(&start, contacts);
                on_hit_object(line_position, nearest);
                hit = true;
            }
        }

        if (!hit && target_flags & HITS_GROUND)
        {
            FieldVec4A position = *line_position;
            BattleState* data = g_battle;

            if (data->ground_y <= position.y)
            {
                float ground = get_ground_height(&position);

                if (position.y >= ground)
                {
                    position.y = ground;
                    on_hit_ground(line_position, &position);
                    hit = true;
                }
            }
        }

        if (!hit)
        {
            on_no_hit(line_position);
        }

        break;
    }
    case HIT_EVERY_ACTOR:
    {
        u8 side;
        get_hit_side(this, target_flags, side);

        float* timer = hit_timers;
        s32 count = 0;

        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            BattleActor* actor = actors->actors[i];

            if (actor == 0 || side != battle_get_side(actor, attacker) || *timer > 0.0f || actor->is_down() ||
                is_out_of_battle((const BattleObjectB84*)actor))
            {
                timer++;
                continue;
            }

            FieldVec4A contacts[MAX_CONTACTS];

            if (collision_hits_segment(&actor->ground_shape, &start, &end))
            {
                const FieldVec4A* nearest = find_nearest_contact(&start, contacts);
                on_hit_actor(line_position, nearest, actor);
                count++;
                *timer = hit_interval;
            }

            timer++;
        }

        if (count == 0)
        {
            on_no_hit(line_position);
        }

        break;
    }
    }

    g_ground_test_radius = 0.0f;
}

/** @brief Run trace_effect_line with the stack on the scratchpad. */
void BattleEffectOwner::trace_effect_line_on_scratchpad()
{
    u32 stack = ee_use_scratchpad_stack();
    trace_effect_line();
    ee_restore_stack(stack);
}

/**
 * @brief Test a line for hits and tell the effect what it touched.
 * @param position Current position of the effect.
 * @param start Start of the line.
 * @param end End of the line.
 * @param target_flags BattleHitTarget bits.
 * @param radius Radius around the line.
 */
void BattleEffectOwner::test_effect_line_hit(const FieldVec4A* position, const FieldVec4A* start, const FieldVec4A* end, u8 target_flags, float radius)
{
    line_position = position;
    line_start = start;
    line_end = end;
    line_radius = radius;
    line_targets = target_flags;

    if (runs_on_scratchpad != 0 && g_battle->flags.is_scratchpad_in_use == 0)
    {
        g_battle->flags.is_scratchpad_in_use = 1;
        trace_effect_line_on_scratchpad();
        g_battle->flags.is_scratchpad_in_use = 0;
    }
    else
    {
        trace_effect_line();
    }
}

/**
 * @brief Place a hit just outside an actor's body, 1.2 to 1.4 times its radius towards where the hit came from.
 * @param actor Actor that was hit.
 * @param center Position of the actor.
 * @param origin Position the hit comes from.
 * @param contact Position of the contact. Its height is kept within the body.
 * @param place Receives the place.
 */
static inline void place_hit(const BattleActor* actor, const FieldVec4A& center, const FieldVec4A& origin, const FieldVec4A& contact, FieldVec4A& place)
{
    float actor_height;
    float y = contact.y;
    float limit = center.y;

    if (y > limit)
    {
        place.y = limit;
    }
    else
    {
        actor_height = actor->height;
        limit -= actor_height;

        if (y < limit)
        {
            place.y = limit;
        }
        else
        {
            place.y = y;
        }
    }

    float away_x = origin.x - center.x;
    float away_z = origin.z - center.z;
    float length = away_x * away_x + away_z * away_z;
    float inverse = ee_rsqrt_separate(1.0f, length);
    away_x *= inverse;
    away_z *= inverse;
    float random = battle_random_unit();
    float radius = actor->radius;
    float distance = radius * (1.2f + 0.2f * random);
    place.x = center.x + away_x * distance;
    place.z = center.z + away_z * distance;
}

/** @brief Find the first thing that the shape touches for the query that find_effect_hit stored, and store what it was. */
void BattleEffectOwner::search_effect_hit()
{
    if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN)
    {
        hit_result = HIT_RESULT_NOTHING;
        return;
    }

    const BattleHitQuery* query = hit_query;
    FieldVec4A position = *query->position;
    BattleApp* app = g_battle->app;
    BattleStage* stage = app->stage_holder->stage;
    float field_left = stage->min_x;
    float min_x;
    float field_right = stage->max_x;
    float max_x;
    float field_back = stage->min_z;
    float min_z;
    float field_front = stage->max_z;
    float max_z;
    min_x = field_left - FIELD_MARGIN;
    max_x = FIELD_MARGIN + field_right;
    min_z = field_back - FIELD_MARGIN;
    max_z = FIELD_MARGIN + field_front;

    if (min_x < position.x && position.x < max_x && position.y >= FIELD_TOP && min_z < position.z && position.z < max_z)
    {
        BattleCharacterManager* actors = app->characters;

        if (actors != 0)
        {
            if (query->hits_actors != 0)
            {
                u8 side;

                if (query->hits_target_side != 0)
                {
                    side = battle_get_side(target, attacker) + 1;
                }
                else
                {
                    side = battle_get_side(target, attacker) == 0 ? 2 : 1;
                }

                BattleActor* touched_actors[BattleCharacterManager::ACTOR_COUNT];
                FieldVec4A contacts[BattleCharacterManager::ACTOR_COUNT * MAX_CONTACTS];
                s32 contact_counts[BattleCharacterManager::ACTOR_COUNT];

                if (find_attack_targets(actors, attacker, &shape, touched_actors, query->shape_mask, side, 1, contacts,
                                        contact_counts, 0, query->uses_ground_shape != 0, 1) > 0)
                {
                    BattleActor* actor = touched_actors[0];
                    *query->actor = actor;
                    FieldVec4A contact;

                    if (contact_counts[0] == MAX_CONTACTS)
                    {
                        s32 nearest = find_nearest_point(&position, contacts, MAX_CONTACTS, 0);
                        contact = contacts[nearest];
                    }
                    else
                    {
                        contact = contacts[0];
                    }

                    FieldVec4A hit_place;
                    FieldVec4A center = actor->position;

                    place_hit(actor, center, position, contact, hit_place);
                    hit_place.w = 1.0f;
                    *query->contact = hit_place;
                    hit_result = HIT_RESULT_ACTOR;
                    return;
                }
            }

            if (query->hits_objects != 0)
            {
                g_shape_test_mask = query->shape_mask;
                g_second_shape_test_mask = 1;

                if (collisions_touch(&shape, stage->ground) != 0)
                {
                    FieldVec4A start;
                    FieldVec4A end;
                    FieldVec4A contacts[MAX_CONTACTS];
                    const FieldVec4A* center = &position;
                    vu0_load_direction_length_point(&direction, CONTACT_PROBE_LENGTH, center);
                    g_shape_test_mask = 1;
                    g_second_shape_test_mask = 1;
                    vu0_store_ends_around_vf1_vf2_vf3(&start, &end);
                    collision_hits_segment(stage->ground, &start, &end);

                    if (shape_hit_contact_points((LibVector4*)contacts) > 1)
                    {
                        s32 nearest = find_nearest_point(&position, contacts, MAX_CONTACTS, 0);
                        *query->contact = contacts[nearest];
                    }
                    else
                    {
                        *query->contact = contacts[0];
                    }

                    hit_result = HIT_RESULT_OBJECT;
                    return;
                }
            }

            if (query->hits_ground != 0 && g_battle->ground_y <= position.y)
            {
                float ground_height = get_ground_height(&position);

                if (position.y >= ground_height)
                {
                    position.y = ground_height;
                    *query->contact = position;
                    hit_result = HIT_RESULT_GROUND;
                    return;
                }
            }
        }
    }
    else
    {
        hit_result = HIT_RESULT_LEFT_FIELD;
        return;
    }

    hit_result = HIT_RESULT_NOTHING;
}

/** @brief Run search_effect_hit with the stack on the scratchpad. */
void BattleEffectOwner::search_effect_hit_on_scratchpad()
{
    u32 stack = ee_use_scratchpad_stack();
    search_effect_hit();
    ee_restore_stack(stack);
}

/**
 * @brief Find the first thing that the effect's shape touches.
 * @param query What to test, and where to store what was hit.
 * @return A BattleHitResult.
 */
s32 BattleEffectOwner::find_effect_hit(const BattleHitQuery* query)
{
    hit_query = query;

    if (runs_on_scratchpad != 0 && g_battle->flags.is_scratchpad_in_use == 0)
    {
        g_battle->flags.is_scratchpad_in_use = 1;
        search_effect_hit_on_scratchpad();
        g_battle->flags.is_scratchpad_in_use = 0;
    }
    else
    {
        search_effect_hit();
    }

    return hit_result;
}

/** @brief Run the test that test_effect_hit stored: HIT_FIRST stops at the first thing touched, HIT_EVERY_ACTOR hits every actor whose timer ran out. */
void BattleEffectOwner::apply_effect_hits()
{
    const FieldVec4A* origin = tested_position;
    u8 target_flags = tested_targets;
    u8 shape_mask = tested_shapes;

    if (g_battle->status->phase >= BATTLE_PHASE_END_SCREEN)
    {
        on_no_hit(origin);
        return;
    }

    switch (hit_mode)
    {
    case HIT_FIRST:
    {
        BattleActor* found;
        FieldVec4A point;
        BattleHitQuery query;
        query.contact = &point;
        query.actor = &found;
        query.hits_actors = target_flags & HITS_ACTORS;
        query.hits_objects = target_flags & HITS_OBJECTS;
        query.hits_ground = target_flags & HITS_GROUND;
        query.hits_target_side = target_flags & HITS_TARGET_SIDE;
        query.uses_ground_shape = target_flags & HITS_GROUND_SHAPE;
        query.shape_mask = shape_mask;
        query.position = origin;

        switch (find_effect_hit(&query))
        {
        case HIT_RESULT_ACTOR:
            on_hit_actor(origin, &point, found);
            break;
        case HIT_RESULT_OBJECT:
            on_hit_object(origin, &point);
            break;
        case HIT_RESULT_GROUND:
            on_hit_ground(origin, &point);
            break;
        case HIT_RESULT_LEFT_FIELD:
            on_leave_field(origin);
            break;
        default:
            on_no_hit(origin);
            break;
        }

        break;
    }
    case HIT_EVERY_ACTOR:
    {
        BattleCharacterManager* actors = g_battle->app->characters;

        if (actors != 0)
        {
            u8 side;
            get_hit_side(this, target_flags, side);

            FieldVec4A center = *origin;
            float* timer = hit_timers;
            s32 count = 0;
            bool is_limited;
            bool uses_ground_shape;
            uses_ground_shape = (target_flags & HITS_GROUND_SHAPE) != 0;
            is_limited = hits_near_only != 0;

            for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
            {
                BattleActor* actor = actors->actors[i];

                if (actor == 0 || side != battle_get_side(actor, attacker) || *timer > 0.0f || actor->is_down() ||
                    is_out_of_battle((const BattleObjectB84*)actor))
                {
                    timer++;
                    continue;
                }

                if (is_limited && is_in_reach(origin, hit_reach, actor) == false)
                {
                    timer++;
                    continue;
                }

                FieldVec4A contacts[MAX_CONTACTS];
                s32 contact_count = get_attack_contacts(actors, attacker, &shape, actor, shape_mask, 1, contacts, 0, uses_ground_shape, 1);

                if (contact_count > 0)
                {
                    s32 nearest = find_nearest_point(origin, contacts, contact_count, 0);
                    FieldVec4A contact = contacts[nearest];
                    FieldVec4A hit_place;
                    FieldVec4A actor_position = actor->position;
                    place_hit(actor, actor_position, *origin, contact, hit_place);
                    on_hit_actor(origin, &hit_place, actor);
                    count++;
                    *timer = hit_interval;
                }

                timer++;
            }

            if (count == 0)
            {
                on_no_hit(origin);
            }
        }

        break;
    }
    }
}

/** @brief Run apply_effect_hits with the stack on the scratchpad. */
void BattleEffectOwner::apply_effect_hits_on_scratchpad()
{
    u32 stack = ee_use_scratchpad_stack();
    apply_effect_hits();
    ee_restore_stack(stack);
}

/**
 * @brief Test the effect's shape for hits and tell the effect what it touched.
 * @param position Current position of the effect.
 * @param target_flags BattleHitTarget bits.
 * @param shape_mask Shapes to test, one bit each.
 */
void BattleEffectOwner::test_effect_hit(const FieldVec4A* position, u8 target_flags, u8 shape_mask)
{
    tested_position = position;
    tested_targets = target_flags;
    tested_shapes = shape_mask;

    if (runs_on_scratchpad != 0 && g_battle->flags.is_scratchpad_in_use == 0)
    {
        g_battle->flags.is_scratchpad_in_use = 1;
        apply_effect_hits_on_scratchpad();
        g_battle->flags.is_scratchpad_in_use = 0;
    }
    else
    {
        apply_effect_hits();
    }
}

/**
 * @brief Get the scale that makes an effect fit its target.
 * @param scale Receives the scale.
 * @param mode How to fit it.
 */
void BattleEffectOwner::get_target_scale(FieldVec4A* scale, s32 mode)
{
    switch (mode)
    {
    case SCALE_TO_LARGER_SIDE:
    {
        float height = target->get_height() * (1.0f / STANDARD_HEIGHT);
        float width = target->get_radius() * (1.0f / STANDARD_RADIUS);
        float size = ee_max(width, height);
        scale->x = size;
        scale->y = size;
        scale->z = size;
        break;
    }
    case SCALE_TO_LARGER_SIDE_NARROW:
    {
        float height = target->get_height() * (1.0f / STANDARD_HEIGHT);
        float width = target->get_radius() * (1.0f / (1.5f * STANDARD_RADIUS));
        float size = ee_max(width, height);
        scale->x = size;
        scale->y = size;
        scale->z = size;
        break;
    }
    default:
    {
        float height = target->get_height() * (1.0f / STANDARD_HEIGHT);
        float width = target->get_radius() * (1.0f / STANDARD_RADIUS);
        scale->x = width;
        scale->y = height;
        scale->z = width;
        break;
    }
    }
}

/**
 * @brief Find a sound entry of the effect that is empty or has stopped.
 * @return Index of the entry, or minus one if all are playing.
 */
s32 BattleEffectOwner::find_free_sound_slot()
{
    if (sounds != 0)
    {
        for (s32 i = 0; i < sound_count; i++)
        {
            s32 sound = sounds[i];

            if (sound < 0)
            {
                return i;
            }

            if (resident_sound_is_active(g_sound, sound) == 0)
            {
                sounds[i] = -1;
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Make room for the sounds of the effect.
 * @param count Number of sounds that can play at once.
 * @return Whether the memory could be reserved.
 */
s32 BattleEffectOwner::allocate_sound_slots(s32 count)
{
    sounds = new (0) s32[count];

    if (sounds != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            sounds[i] = -1;
        }

        sound_count = count;
        return 1;
    }

    return 0;
}

/**
 * @brief Get the position of one of the effect's emitters.
 * @param position Receives the position.
 * @param index Emitter.
 * @return Whether the emitter exists.
 */
u8 BattleEffectOwner::get_emitter_position(FieldVec4A* position, u8 index)
{
    if (emitters == 0)
    {
        return 0;
    }

    LibTransform* emitter = emitters[index];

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
 * @param index Emitter.
 * @return The emitter, or null.
 */
LibParticleEmitter* BattleEffectOwner::get_effect_emitter(u8 index)
{
    if (emitters != 0)
    {
        return emitters[index];
    }

    return 0;
}

/**
 * @brief Report whether any emitter of the effect still shows particles. Emitters whose particles never move or never end don't count.
 * @return One if a particle is alive, zero otherwise.
 */
u8 BattleEffectOwner::has_live_particles()
{
    s32 count;
    LibParticleEmitter** entry = emitters;

    if (entry == 0)
    {
        return 0;
    }

    count = emitter_count;

    for (s32 index = 0; index < count; index++)
    {
        LibParticleEmitter* emitter = *entry;

        if (emitter != 0)
        {
            LibImageModel* particles = emitter->source;

            if (particles != 0)
            {
                s32 features = particles->reference->feature_mask();

                if (features == LIB_CELL_POSITION || features == (LIB_CELL_POSITION | LIB_CELL_SPRITE))
                {
                    entry++;
                    continue;
                }

                LibGrid* grid = particles->reference;

                if (static_cast<LibGridEmitter<LibMovingCell>*>(grid)->end_condition != LIB_PARTICLE_END_NEVER)
                {
                    LibGridBitset* cells = grid->get_live_cells();

                    if (cells != 0)
                    {
                        s32 word_count = cells->words;
                        const u64* bits = cells->bits;

                        for (s32 i = 0; i < word_count; i++)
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

/** @brief Stop the effect's emitters. Particles that are alive stay. */
void BattleEffectOwner::stop_effect_emitters()
{
    stop_emitters(emitters, emitter_count);
}

/**
 * @brief Set how long an effect cannot hit an actor again.
 * @param actor Actor to protect.
 * @param time Time in ticks.
 */
void BattleEffectOwner::set_effect_hit_timer(void* actor, float time)
{
    s32 i = 0;
    BattleCharacterManager* actors = g_battle->app->characters;

    if (actors != 0)
    {
        for (; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            if (actor == actors->actors[i])
            {
                hit_timers[i] = time;
                return;
            }
        }
    }
}

/**
 * @brief Stop the sounds of an effect and free their list.
 * @param effect The effect.
 */
static inline void stop_sound_slots(BattleEffectOwner* effect)
{
    if (effect->sounds != 0)
    {
        for (s32 i = 0; i < effect->sound_count; i++)
        {
            s32 sound = effect->sounds[i];

            if (sound >= 0)
            {
                resident_sound_stop(g_sound, sound, effect->sound_fade_time);
                effect->sounds[i] = -1;
            }
        }

        delete[] effect->sounds;
        effect->sounds = 0;
    }
}

/** @brief Stop the sequencer and all sounds of an effect. */
void BattleEffectOwner::stop_effect_sounds()
{
    release_sequencer(0);
    stop_sound_slots(this);
}

/** @brief Free the shape file and the emitter list, and stop the sequencer and the sounds. */
BattleEffectOwner::~BattleEffectOwner()
{
    if (owns_shape_data != 0)
    {
        operator delete[]((void*)shape_data);
        shape_data = 0;
    }

    delete[] emitters;
    emitters = 0;
    FlushCache(0);
    release_sequencer(0);
    stop_sound_slots(this);
}

/** @brief Set the defaults shared by all effects. */
BattleEffectOwner::BattleEffectOwner()
{
    attacker = 0;
    target = 0;
    emitters = 0;
    sequencer = 0;
    state = 0;
    second_step = 0;
    extra_step = 0;
    third_step = 0;

    for (s32 i = 0; i < EFFECT_HIT_TIMER_COUNT; i++)
    {
        hit_timers[i] = 0.0f;
    }

    for (s32 i = 0; i < EFFECT_LIGHT_COUNT; i++)
    {
        lights[i] = 0;
    }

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
    fade_rate = 1.0f / 28.0f;
    hit_emitter_index = -1;
    hit_override_flags = 0;
    hit_mode = HIT_NOTHING;
    emitter_count = 5;
    hit_flash_kind = HIT_FLASH_NONE;
    hits_near_only = 0;
    has_fog = 0;
    is_finished = 0;
    has_started_fading = 0;
    takes_rotation_direction = 1;
    waits_for_particles = 0;
    owns_shape_data = 0;
    ends_itself = 0;
    has_filters = 0;
    follows_owner_position = 0;
    follows_owner_rotation = 0;
    stops_emitters_at_end = 0;
    is_fading = 0;
    shape_follows_node = 0;
    runs_on_scratchpad = 1;
    hit_has_no_origin = 0;
}

/** @brief Hand the effect back to the effect manager, or delete it if it was never added. Only the first call does something. */
void BattleModelSettings::release()
{
    if (is_released == 0)
    {
        if (slot >= 0)
        {
            g_battle->app->effects->remove(pool, slot);
        }
        else
        {
            delete this;
            FlushCache(0);
        }

        is_released = 1;
    }
}
