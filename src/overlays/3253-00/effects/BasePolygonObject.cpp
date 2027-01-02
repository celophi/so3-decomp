#include "overlays/3454-00/effects/BasePolygonObject.h"
#include "align.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/shape_lines.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/vector.h"

#define CHILD_APPEARS 0.9f
#define CHILD_IS_DONE 1.9f
#define FIRST_HIT_SHAPE 4
#define HIT_ANYTHING 0xF
#define LONGEST_PARTICLE_WAIT 180.0f
#define PART_NAME_SIZE 16
#define TICKS_PER_SECOND 60.0f

extern char g_bill_ctrl_format[];
extern char g_emitter_format[];
extern char g_filter_format[];
extern char g_light_format_2[];

void test_effect_hit(Battle3B5870Object* self, void* position, u8 target_flags, u8 shape_mask);

/**
 * @brief Find the emitters of an effect in its model.
 * @param model Model to search.
 * @param emitters Receives the emitters.
 * @param count Number of emitters.
 */
static inline void find_emitters(LibScene* const& model, LibParticleEmitter** const& emitters, u8 count)
{
    char name[PART_NAME_SIZE];

    for (s32 i = 0; i < count; i++)
    {
        sprintf(name, g_emitter_format, i);
        emitters[i] = model->find_emitter(name);
    }
}

/**
 * @brief Find the filters of an effect in its model.
 * @param model Model to search.
 * @param filters Receives the filters.
 */
static inline void find_filters(LibScene* const& model, LibClass174AC0** filters)
{
    char name[PART_NAME_SIZE];

    for (s32 i = 0; i < EFFECT_FILTER_COUNT; i++)
    {
        sprintf(name, g_filter_format, i);
        filters[i] = (LibClass174AC0*)lib_find_named_entry(model, name);
    }
}

/**
 * @brief Find the lights of an effect in its model.
 * @param model Model to search.
 * @param lights Receives the lights.
 */
static inline void find_lights(LibScene* const& model, LibLight** lights)
{
    char name[PART_NAME_SIZE];

    for (s32 i = 0; i < EFFECT_LIGHT_COUNT; i++)
    {
        sprintf(name, g_light_format_2, i);
        lights[i] = (LibLight*)model->lib_find_light_entry(name);
    }
}

/**
 * @brief Make every mesh of a model more transparent.
 * @param model Model to change.
 * @param visibility Factor for the alpha.
 */
static inline void fade_meshes(LibScene* model, float visibility)
{
    LibColorModel* mesh = (LibColorModel*)lib_find_renderable_entry(model, 0);

    while (mesh != 0)
    {
        FieldVec4A* modulation = (FieldVec4A*)&mesh->color_modulation;
        FieldVec4A color = *modulation;
        color.w *= visibility;
        *modulation = color;
        const LibVector4* base = &mesh->base_color_factor;
        vu0_multiply_xyzw(&mesh->combined_color_factor, base, modulation);
        mesh = (LibColorModel*)lib_find_next_renderable_entry(model, mesh);
    }
}

/**
 * @brief Dim the lights of an effect.
 * @param light First of the lights.
 * @param visibility Factor for the brightness.
 */
static inline void fade_lights(LibLight** light, float visibility)
{
    for (s32 i = 0; i < EFFECT_LIGHT_COUNT; i++)
    {
        if (*light != 0)
        {
            (*light)->color.w = ee_max(visibility * (*light)->color.w, 0.0f);
        }

        light++;
    }
}

/**
 * @brief Replace the alpha of a packed color.
 * @param color Color to change.
 * @param alpha New alpha, already in the top byte.
 */
static inline void set_packed_alpha(u32& color, u32 alpha)
{
    color = (color & 0xFFFFFF) | alpha;
}

/**
 * @brief Count down the times in which an effect cannot hit an actor again.
 * @param timers Timers of the actors.
 * @param can_hit Whether the effect hits at all.
 */
static inline void count_hit_timers(float* timers, bool can_hit)
{
    if (can_hit)
    {
        for (s32 i = 0; i < EFFECT_HIT_TIMER_COUNT; i++)
        {
            float time_left = *timers;

            if (time_left > 0.0f)
            {
                *timers = time_left - g_frame_ticks;
            }

            timers++;
        }
    }
}

/**
 * @brief Move the bounding sphere of an effect's first hit shape to a node. Its radius stays as it is.
 * @param shape Hit shapes of the effect.
 * @param node Node to follow, or null.
 */
static inline void move_shape_to_node(FieldShapeResource& shape, LibTransform* node)
{
    if (node != 0)
    {
        FieldShapeDescriptor* first_shape = reinterpret_cast<FieldShapeDescriptor*>(shape.data + 1);
        float radius = first_shape->bounding_sphere.w;
        first_shape->bounding_sphere = *(FieldVec4A*)&node->translation;
        first_shape->bounding_sphere.w = radius;
    }
}

/**
 * @brief Move an effect to the actor it belongs to and turn it the same way, as far as its settings ask for it.
 * @param self Effect to move.
 */
template <class Effect> static inline void follow_owner(Effect* self)
{
    if (self->follows_owner_position)
    {
        FieldVec4A owner_position = ((BattleActorBody*)self->attacker)->position;
        self->position = owner_position;
    }

    if (self->follows_owner_rotation)
    {
        self->rotation = ((BattleActorBody*)self->attacker)->rotation;
    }
}

/**
 * @brief Hit what the first hit shape of an effect touches.
 * @param self Effect to test.
 */
template <class Effect> static inline void hit_at_position(Effect* self)
{
    FieldVec4A hit_position = self->position;
    test_effect_hit((Battle3B5870Object*)&self->pool, &hit_position, HIT_ANYTHING, FIRST_HIT_SHAPE);
}

/**
 * @brief Report whether the color of an effect has faded.
 * @param color Color of the effect.
 * @param limit Alpha at which it counts as transparent.
 * @return True if it has.
 */
static inline bool is_transparent(const FieldVec4A& color, const float& limit)
{
    FieldVec4A current_color = color;
    return current_color.w <= limit;
}

/**
 * @brief Read where a node is in the world.
 * @param position Receives the position.
 * @param node Node to read.
 */
static inline void get_node_position(FieldVec4A& position, LibTransform* node)
{
    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    position.x = node->transform.m[0][3];
    position.y = node->transform.m[1][3];
    position.z = node->transform.m[2][3];
    position.w = 1.0f;
}

// TODO: only matches with this inlining; my guess is that the constructor was written in the class.
#pragma push
#pragma auto_inline on

/** @brief Create an effect with the default settings and no model. */
BattleEffect::BattleEffect()
{
    loops_motion = 1;
    animates_shape = 1;
    has_child_effects = 0;

    for (s32 i = 0; i < EFFECT_CHILD_COUNT; i++)
    {
        children[i].effect = 0;
        children[i].node = 0;
    }
}

#pragma pop

/**
 * @brief Create the effect's model and find its emitters, filters and lights by name.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 BattleModelEffect::load(void* model_data, s32 shape_data, s32 owns_shape_data)
{
    this->shape_data = shape_data;
    this->owns_shape_data = owns_shape_data;
    load_model_data(this, model_data, 1);

    if (create_battle_model(this, g_battle->app->display, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    if (shape_data != 0)
    {
        bind_shape_resource(&shape, (void*)align_128(shape_data));
        bind_shape_transforms(&shape, model);
        shape_lines = new (1273, g_base_polygon_object_cpp_name) BattleShapeLines(&shape);
        battle_show_shape_lines(shape_lines);
    }

    set_model_fog(has_fog);
    u8 count = emitter_count;
    emitters = new (1285, g_base_polygon_object_cpp_name) LibParticleEmitter*[count];

    if (emitters == 0)
    {
        return 0;
    }

    find_emitters(model, emitters, count);

    if (has_filters)
    {
        find_filters(model, filters);
    }

    find_lights(model, lights);

    if (takes_rotation_direction)
    {
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
    }

    return 1;
}

/**
 * @brief Create a sequencer that plays sounds at the emitter of an effect.
 * @param body Effect the sequence belongs to.
 * @param data Sequence data. Null creates nothing.
 * @return The sequencer, or null when there is no data or no free slot.
 */
static inline BattleSequencer* create_body_sequencer(BattleModelObject* body, void* data)
{
    if (data == 0)
    {
        return 0;
    }

    BattleSequencer* sequencer = new (941, g_effect_global_cpp_name) BattleSequencer;

    if (sequencer != 0)
    {
        sequencer->set_sequence((BattleSequence*)data);

        if (body != 0)
        {
            sequencer->transform = body->sound_emitter;
            sequencer->owns_transform = 0;
        }
        else
        {
            sequencer->transform = 0;
            sequencer->owns_transform = 0;
        }

        if (g_battle->app->sequencers->add(sequencer) == 0)
        {
            delete sequencer;
            sequencer = 0;
            FlushCache(0);
        }
    }

    return sequencer;
}

/**
 * @brief Start a sequence that belongs to the effect.
 * @param data Sequence data.
 * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
 */
void BattleModelEffect::start_sequencer(void* data, s32 stays_in_place)
{
    if (stays_in_place == 0)
    {
        sequencer = create_body_sequencer(this, data);
    }
    else
    {
        LibTransform* place = new (1340, g_base_polygon_object_cpp_name) LibTransform;

        if (place != 0)
        {
            place->set_translation_vector((const LibVector4*)&position);
            sequencer = start_transform_sequencer(place, data, 1);
        }
    }

    if (sequencer == 0)
    {
        battle_show_debug_text(new (1346, g_base_polygon_object_cpp_name) BattleDebugText, g_base_polygon_sequencer_text);
    }
}

/** @brief Advance the effect, test hits, and release the effect when its end is reached. */
void BattleModelEffect::update()
{
    u8 phase;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) &&
        (BattleModelObject::update(), phase = g_battle->status->phase, phase <= BATTLE_PHASE_FADE_OUT))
    {
        if (is_fading || phase >= BATTLE_PHASE_END_SCREEN)
        {
            is_fading = 1;
            fade_out();
        }

        bool can_hit = hit_mode != 0;
        count_hit_timers(hit_timers, can_hit);

        follow_owner(this);

        if (shape_follows_node)
        {
            move_shape_to_node(shape, (LibTransform*)shape_node);
        }

        if (ends_itself)
        {
            battle_update_shape_lines(shape_lines);

            if (can_hit)
            {
                hit_at_position(this);
            }

            if (pool >= 0 && slot >= 0)
            {
                if (!is_finished)
                {
                    switch (end_mode)
                    {
                    case EFFECT_ENDS_AFTER_SECONDS:
                        if (timer >= TICKS_PER_SECOND * end_limit)
                        {
                            is_finished = 1;

                            if (waits_for_particles)
                            {
                                stop_emitters(emitters, emitter_count);
                            }
                        }

                        break;
                    case EFFECT_ENDS_WHEN_TRANSPARENT:
                        if (is_transparent(color, end_limit))
                        {
                            is_finished = 1;

                            if (waits_for_particles)
                            {
                                stop_emitters(emitters, emitter_count);
                            }
                        }

                        break;
                    default:
                        is_finished = 1;
                        break;
                    }
                }

                if (is_finished)
                {
                    if (stops_emitters_at_end)
                    {
                        stop_emitters(emitters, emitter_count);
                    }

                    if (!waits_for_particles || has_live_particles() == 0)
                    {
                        static_cast<BattleModelSettings&>(*this).release();
                    }
                }

                timer += g_frame_ticks;
            }
        }
    }
}

/** @brief Fade out the model, the filters and the lights and stop the emitters. The effect is finished once nothing is visible. */
void BattleModelEffect::fade_out()
{
    stop_each_emitter(emitters, emitter_count);
    has_started_fading = 0;

    if (fade_timer == 0.0f)
    {
        start_emitter_fade(emitters, emitter_count, fade_timer);
        set_model_render_mode(LIB_BLEND_ALPHA);
        has_started_fading = 1;
    }

    fade_timer += g_frame_ticks;
    float visibility = 1.0f - fade_rate * fade_timer;

    if (visibility <= 0.0f)
    {
        visibility = 0.0f;
        is_finished = 1;
    }

    fade_meshes(model, visibility);

    if (has_filters)
    {
        LibClass174AC0** filter = filters;
        s32 i;
        u32 alpha = (s32)(128.0f * visibility) << 24;

        for (i = 0; i < EFFECT_FILTER_COUNT; i++)
        {
            if (*filter != 0)
            {
                set_packed_alpha((*filter)->first_color, alpha);
            }

            filter++;
        }
    }

    fade_lights(lights, visibility);
}

/**
 * @brief Create the effect's model and find its emitters, filters and lights by name.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 BattleEffect::load(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    this->shape_data = shape_data;
    this->owns_shape_data = owns_shape_data;
    load_model_data(this, model_data, 1);

    if (create_battle_model(this, g_battle->app->display, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    if (shape_data != 0)
    {
        bind_shape_resource(&shape, (void*)align_128(shape_data));
        bind_shape_transforms(&shape, model);

        if (animates_shape)
        {
            set_motion_shape(&shape);
        }

        shape_lines = new (1578, g_base_polygon_object_cpp_name) BattleShapeLines(&shape);
        battle_show_shape_lines(shape_lines);
    }

    if (animation_data != 0)
    {
        if (allocate_motions(1) == 0)
        {
            return 0;
        }

        if (load_motion(animation_data, 0, 0, 1) == 0)
        {
            return 0;
        }

        advances_motion = 1;
        set_motion(0, 0.0f, loops_motion, 0);
    }

    set_model_fog(has_fog);
    u8 count = emitter_count;
    emitters = new (1602, g_base_polygon_object_cpp_name) LibParticleEmitter*[count];

    if (emitters == 0)
    {
        return 0;
    }

    find_emitters(model, emitters, count);

    if (has_filters)
    {
        find_filters(model, filters);
    }

    find_lights(model, lights);

    if (takes_rotation_direction)
    {
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
    }

    return 1;
}

/**
 * @brief Start a sequence that belongs to the effect.
 * @param data Sequence data.
 * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
 */
void BattleEffect::start_sequencer(void* data, s32 stays_in_place)
{
    if (stays_in_place == 0)
    {
        sequencer = create_body_sequencer(this, data);
    }
    else
    {
        LibTransform* place = new (1657, g_base_polygon_object_cpp_name) LibTransform;

        if (place != 0)
        {
            place->set_translation_vector((const LibVector4*)&position);
            sequencer = start_transform_sequencer(place, data, 1);
        }
    }

    if (sequencer == 0)
    {
        battle_show_debug_text(new (1663, g_base_polygon_object_cpp_name) BattleDebugText, g_animation_chr_sequencer_text);
    }
}

/**
 * @brief Set up a child effect that is shown at one of the effect's control nodes.
 * @param index Number of the child, which is also the number of its node.
 * @param model_data Model file of the child.
 * @param animation_data Animation file of the child.
 */
void BattleEffect::attach_child(s32 index, s32 model_data, s32 animation_data)
{
    char name[PART_NAME_SIZE];
    sprintf(name, g_bill_ctrl_format, index);
    LibTransform* node = (LibTransform*)lib_find_named_entry(model, name);

    if (node != 0)
    {
        children[index].node = node;
        children[index].marker_track = lib_animation_find_channel(motion_player.get_animation(), node, LIB_ANIMATION_KIND_SWITCH, 0);
    }

    children[index].model_data = model_data;
    children[index].animation_data = animation_data;
    has_child_effects = 1;
}

/**
 * @brief Let the effect of a child fade out if it still exists, then forget it.
 * @param child Child to end.
 */
static inline void end_child(BattleEffectChild* child)
{
    bool is_loaded = g_battle->app->effects->is_loaded(child->pool, child->slot, child->serial);

    if (is_loaded)
    {
        BattlePolygonFilter* effect = child->effect;
        effect->is_fading = 1;
        effect->fade_rate = 1.0f / 28.0f;
    }

    child->effect = 0;
    child->pool = -1;
    child->slot = -1;
    child->serial = -1;
}

/**
 * @brief Put the new effect of a child at its node and set it up to play once, without a hit shape.
 * @param effect New effect.
 * @param node Node to follow.
 */
static inline void prepare_child(BattlePolygonFilter* effect, LibTransform* node)
{
    FieldVec4A node_position;
    get_node_position(node_position, node);
    effect->position = node_position;
    effect->node = node;
    effect->loops_motion = 0;
    effect->ends_itself = 1;
    effect->waits_for_particles = 1;
    effect->has_filters = 1;
}

/** @brief Destroy the object. */
BattlePolygonFilter::~BattlePolygonFilter()
{
}

/**
 * @brief Stop the emitters and the motion of an effect that waits for its last particles.
 * @param self Effect that is over.
 */
static inline void let_particles_finish(BattleEffect* self)
{
    if (self->waits_for_particles)
    {
        stop_emitters(self->emitters, self->emitter_count);
        self->advances_motion = 0;
    }
}

/**
 * @brief Finish an effect once the end that its settings ask for is reached.
 * @param self Effect to check.
 */
static inline void check_end(BattleEffect* self)
{
    switch (self->end_mode)
    {
    case EFFECT_ENDS_AFTER_SECONDS:
        if (self->timer >= TICKS_PER_SECOND * self->end_limit)
        {
            self->is_finished = 1;
            let_particles_finish(self);
        }

        break;
    case EFFECT_ENDS_WHEN_TRANSPARENT:
        if (is_transparent(self->color, self->end_limit))
        {
            self->is_finished = 1;
            let_particles_finish(self);
        }

        break;
    case EFFECT_ENDS_WITH_MOTION:
        if (self->motion_player.is_finished())
        {
            let_particles_finish(self);

            float seconds = self->end_limit;

            if (seconds <= 0.0f)
            {
                self->is_finished = 1;
            }
            else if (self->timer >= TICKS_PER_SECOND * seconds)
            {
                self->is_fading = 1;
                self->fade_rate = 1.0f / 42.0f;
            }
        }

        break;
    case EFFECT_ENDS_AT_MARKER:
        float marker;
        self->motion_player.get_marker(&marker);

        if (marker >= self->end_limit)
        {
            self->is_finished = 1;
        }

        break;
    default:
        self->is_finished = 1;
        break;
    }
}

/** @brief Advance the effect and its child effects, test hits, and release the effect when its end is reached. */
void BattleEffect::update()
{
    u8 phase;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) &&
        (BattleEffectBody::update(), phase = g_battle->status->phase, phase <= BATTLE_PHASE_FADE_OUT))
    {
        if (is_fading || phase >= BATTLE_PHASE_END_SCREEN)
        {
            is_fading = 1;
            fade_out();
        }

        BattleEffectChild* child = children;

        if (has_child_effects)
        {
            for (s32 i = 0; i < EFFECT_CHILD_COUNT; i++)
            {
                if (child->node != 0)
                {
                    if (is_fading && child->effect != 0)
                    {
                        child->node = 0;
                        end_child(child);
                        child++;
                        continue;
                    }

                    float marker;
                    child->marker_track->evaluate(motion_player.get_frame(), &marker);

                    if (child->effect == 0 && marker >= CHILD_APPEARS)
                    {
                        BattlePolygonFilter* effect = new (1750, g_base_polygon_object_cpp_name) BattlePolygonFilter;

                        if (effect != 0)
                        {
                            prepare_child(effect, child->node);
                            bool has_failed = true;

                            if (effect->load((void*)child->model_data, child->animation_data, 0, 0) != 0)
                            {
                                BattleEffectManager* effects = g_battle->app->effects;
                                s32 slot = effects->add(effect, BattleEffectManager::LIST_UPDATE, BattleEffectManager::EFFECT_POOL);

                                if (slot >= 0)
                                {
                                    effect->end_mode = EFFECT_ENDS_WITH_MOTION;
                                    effect->end_limit = 0.0f;
                                    has_failed = false;
                                    effect->pool = BattleEffectManager::EFFECT_POOL;
                                    effect->slot = slot;
                                    child->effect = effect;
                                    child->pool = BattleEffectManager::EFFECT_POOL;
                                    child->slot = slot;
                                    child->serial = effects->get_serial(BattleEffectManager::EFFECT_POOL, slot);
                                }
                            }

                            if (has_failed)
                            {
                                delete effect;
                                effect = 0;
                                FlushCache(0);
                            }
                        }

                        if (effect == 0)
                        {
                            battle_show_debug_text(new (1790, g_base_polygon_object_cpp_name) BattleDebugText, g_base_polygon_filter_text);
                        }
                    }
                    else if (marker >= CHILD_IS_DONE)
                    {
                        child->node = 0;
                        child->effect = 0;
                    }
                }

                child++;
            }
        }

        bool can_hit = hit_mode != 0;
        count_hit_timers(hit_timers, can_hit);

        follow_owner(this);

        if (shape_follows_node)
        {
            move_shape_to_node(shape, (LibTransform*)shape_node);
        }

        if (ends_itself)
        {
            battle_update_shape_lines(shape_lines);

            if (can_hit)
            {
                float time = timer;

                if (hit_start_time <= time && time <= hit_end_time)
                {
                    hit_at_position(this);
                }
            }

            if (pool >= 0 && slot >= 0)
            {
                if (!is_finished)
                {
                    check_end(this);
                }

                if (is_finished)
                {
                    if (stops_emitters_at_end)
                    {
                        stop_emitters(emitters, emitter_count);
                    }

                    if (!waits_for_particles || has_live_particles() == 0)
                    {
                        static_cast<BattleModelSettings&>(*this).release();
                    }
                }

                timer += g_frame_ticks;
            }
        }
    }
}

/** @brief Fade out the model, the filters and the lights and stop the emitters. The effect is finished once nothing is visible. */
void BattleEffect::fade_out()
{
    stop_each_emitter(emitters, emitter_count);
    has_started_fading = 0;

    if (fade_timer == 0.0f)
    {
        start_emitter_fade(emitters, emitter_count, fade_timer);
        set_model_render_mode(LIB_BLEND_ALPHA);
        has_started_fading = 1;
    }

    fade_timer += g_frame_ticks;
    float visibility = 1.0f - fade_rate * fade_timer;

    if (visibility <= 0.0f)
    {
        visibility = 0.0f;
        is_finished = 1;
    }

    fade_meshes(model, visibility);

    if (has_filters)
    {
        LibClass174AC0** filter = filters;
        s32 i;
        u32 alpha = (s32)(128.0f * visibility) << 24;

        for (i = 0; i < EFFECT_FILTER_COUNT; i++)
        {
            if (*filter != 0)
            {
                set_packed_alpha((*filter)->first_color, alpha);
                set_packed_alpha((*filter)->second_color, alpha);
            }

            filter++;
        }
    }

    fade_lights(lights, visibility);
}

/** @brief Update the effect and move it to its node. */
void BattlePolygonFilter::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();

        FieldVec4A node_position;
        get_node_position(node_position, node);
        position = node_position;
    }
}
