#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/might_discharge_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_breath_grid.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/vector.h"

/**
 * @brief Create a breath that leaves a node of the caster and add it to the effect manager.
 * @param owner Not used.
 * @param settings Settings of the breath. Position, direction and hit center are filled in here.
 * @param node Node the breath comes from.
 * @param start_mode 0 to put the hit center on the node, 1 to move it along the facing of the attacker, 2 along the breath.
 * @param uses_vertical_axis Nonzero when the node points along its vertical axis.
 * @param distance How far the hit center is moved.
 * @return The breath, or null when it could not be made.
 */
BattleBreathObject* battle_create_breath(void* owner, void* settings, s32 node, u8 start_mode, u16 uses_vertical_axis, float distance)
{
    FieldVec4A direction;
    FieldVec4A node_axis;
    FieldVec4A facing;
    BattleBreathObject* made;
    BattleBreathObject* breath;
    bool has_failed;
    s32 slot;
    BattleBreathSettings* breath_settings = (BattleBreathSettings*)settings;
    LibTransform* joint = (LibTransform*)node;

    if (!joint->matrix_ready)
    {
        joint->update_transform_matrix();
    }

    breath_settings->position.x = joint->transform.m[0][3];
    breath_settings->position.y = joint->transform.m[1][3];
    breath_settings->position.z = joint->transform.m[2][3];
    breath_settings->position.w = 1.0f;
    clear_vector((LibVector4*)&node_axis);

    if (!(uses_vertical_axis & 0xFF))
    {
        node_axis.x = 1.0f;
    }
    else
    {
        node_axis.y = -1.0f;
    }

    vu0_dot_matrix_rows((void*)joint->get_transform_matrix(), &node_axis, &direction);
    breath_settings->direction = direction;

    switch (start_mode)
    {
    case 0:
        breath_settings->hit_center = breath_settings->position;
        break;
    case 1:
        ((FieldVec4B*)((void*)((s32)breath_settings->attacker + 0x90)))->lib_quaternion_inverse_z_direction(&facing);
        vu0_move_along_xyz(&breath_settings->hit_center, breath_settings, &facing, distance);
        break;
    default:
        vu0_move_along_xyz(&breath_settings->hit_center, breath_settings, &breath_settings->direction, distance);
        break;
    }

    made = new (1648, g_breath_object_cpp_name) BattleBreathObject;

    breath = made;

    if (breath != 0)
    {
        has_failed = 1;

        if (breath->create_model(breath_settings) != 0)
        {
            slot = g_battle->app->effects->add(breath, 1, 2);

            if (slot >= 0)
            {
                breath->node = joint;
                breath->uses_vertical_axis = uses_vertical_axis;
                has_failed = 0;
                breath->pool = 2;
                breath->slot = slot;
            }
        }

        if (has_failed)
        {
            breath->destroy();
            breath = 0;
            FlushCache(0);
        }
    }

    return breath;
}

/** @brief Stop a breath. Its last particles still fly on. */
void BattleBreathObject::stop()
{
    is_ending = 1;
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        sequencer->signals[7] = 1;
        release_sequencer(20);
    }
}

/**
 * @brief Start a sequence at the node the breath comes from.
 * @param data Sequence data.
 */
void BattleBreathObject::start_breath_sequencer(void* data)
{
    sequencer = start_transform_sequencer(node, data, 0);

    if (sequencer == 0)
    {
        battle_show_debug_text(new (1528, g_breath_object_cpp_name) BattleDebugText, g_breath_sequencer_text);
    }
}

/**
 * @brief Fill in the default settings of a breath.
 * @param settings BattleBreathSettings to fill.
 */
void BattleBreathObject::set_default_settings(void* settings)
{
    BattleBreathSettings* breath = (BattleBreathSettings*)settings;
    clear_vector((LibVector4*)&breath->position);
    clear_vector((LibVector4*)&breath->direction);
    clear_vector((LibVector4*)&breath->motion);
    clear_vector((LibVector4*)&breath->second_motion);
    clear_vector((LibVector4*)&breath->third_motion);
    clear_vector((LibVector4*)&breath->first_color);
    clear_vector((LibVector4*)&breath->second_color);
    clear_vector((LibVector4*)&breath->third_color);
    breath->start_size = 1.0f;
    breath->start_size_rate = 0.0f;
    breath->middle_size = breath->start_size;
    breath->middle_size_time = breath->start_size_rate;
    breath->end_size = breath->start_size;
    breath->end_size_time = breath->start_size_rate;
    breath->images.second_time = 0;
    breath->images.third_time = 0;
    breath->images.first.first = 0;
    breath->images.first.count = 1;
    breath->images.second.first = 0;
    breath->images.second.count = 1;
    breath->images.third.first = 0;
    breath->images.third.count = 1;
    breath->image_file = 0;
    breath->image_index = 0;
    breath->emission_flags = 0;
    breath->emission_rate = 1.0f;
    breath->offscreen_emission_rate = 0;
    breath->blend_mode = 2;
    breath->start_radius = 0;
    breath->end_mode = 0;
    breath->end_limit = 0;
    breath->length = 200.0f;
    breath->spread = 0;
    breath->speed_spread = 0;
    breath->ground_distance = 0;
    breath->spin_speed = 0;
    breath->spin_spread = 0;
    breath->opacity = 128.0f;
    breath->fade_in_time = 0;
    breath->fade_out_time = 0;
    breath->fade_start = 0;
    breath->hit_reach = 0;
    breath->hit_interval = 0;
    breath->particles_per_hit = 0;
    breath->hit_radius = 0;
    breath->particle_count = 100;
    breath->bounce_mode = 0;
    breath->unk132 = 0;
    breath->has_light = 0;
}

/** @brief Update a breath: fade its light in and out, follow the node, emit at its interval, and release it once it has ended and no particle is left. */
void BattleBreathObject::update()
{
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A node_axis;
    FieldVec4A offset;
    float level;

    if (!has_missing_bits(g_battle->status->pause_flags, pause_mask))
    {
        if (g_battle->status->phase >= 5)
        {
            BattleSequencer* active_sequencer = sequencer;

            if (active_sequencer != 0)
            {
                active_sequencer->signals[7] = 1;
                release_sequencer(20);
            }

            if (light_phase <= 1)
            {
                light_phase = 100;
                light_time = 0.0f;
            }
        }

        if (light != 0)
        {
            switch (light_phase)
            {
            case 0:
                light_time += g_frame_ticks;
                level = light_fade_in_rate * light_time;

                if (!(level < light_intensity))
                {
                    level = light_intensity;
                    light_phase++;
                }

                light->color.w = level;

                if (is_ending != 0)
                {
                    light_phase = 2;
                    light_time = 0.0f;
                    light_intensity = level;
                }

                break;
            case 1:
                if (is_ending != 0)
                {
                    light_phase = 2;
                    light_time = 0.0f;
                }

                break;
            default:
                light_time += g_frame_ticks;
                float brightness = light_intensity * (1.0f - light_fade_out_rate * light_time);
                brightness = ee_max(brightness, 0.0f);
                light->color.w = brightness;

                if (brightness <= 0.0f)
                {
                    LibLight* old_light = light;

                    if (old_light != 0)
                    {
                        old_light->destroy();
                        light = 0;
                    }
                }

                break;
            }
        }

        LibTransform* joint = node;

        if (joint != 0)
        {
            if (!joint->matrix_ready)
            {
                joint->update_transform_matrix();
            }

            node_position.x = joint->transform.m[0][3];
            node_position.y = joint->transform.m[1][3];
            node_position.z = joint->transform.m[2][3];
            node_position.w = 1.0f;
            clear_vector((LibVector4*)&node_axis);

            if (uses_vertical_axis == 0)
            {
                node_axis.x = 1.0f;
            }
            else
            {
                node_axis.y = -1.0f;
            }

            vu0_dot_matrix_rows((void*)joint->get_transform_matrix(), &node_axis, &direction);
            lib_normalize_vector3((float*)&direction);
            BattleBreathModel* breath_model = (BattleBreathModel*)model;
            vu0_difference_xyz_vf1(&offset, &breath_model->translation, &node_position);
            breath_model->node_offset = offset;
            BattleBreathModel* breath_model2 = (BattleBreathModel*)model;
            breath_model2->direction = direction;
        }

        if (!has_missing_bits(g_battle->status->pause_flags, pause_mask))
        {
            if (is_ending == 0)
            {
                if (g_battle->status->phase < 5)
                {
                    level = interval_timer - g_frame_ticks;
                    interval_timer = level;

                    if (level <= 0.0f)
                    {
                        interval_timer = level + interval;
                        emit();
                    }

                    if (!(lifetime < 0.0f))
                    {
                        float new_age = age + g_frame_ticks;
                        age = new_age;

                        if (!(new_age < lifetime))
                        {
                            is_ending = 1;
                        }
                    }
                }
                else
                {
                    is_ending = 1;
                }
            }
            else if (has_finished())
            {
                release();
            }
        }
    }
}

/** @brief Start without spread, spin and hits. */
inline BattleBreathModel::BattleBreathModel()
{
    set_identity_quaternion((BattleQuaternionView*)&node_offset);
    size_spread = 0;
    angle_range = 0;
    hit_counter = 0;
    color_phase = 0;
    has_spread = 0;
    has_speed_spread = 0;
    has_spin_spread = 0;
    has_size_spread = 0;
    has_random_angle = 0;
    can_hit = 0;
}

/**
 * @brief Create the breath model, its particle grid and its light from the settings and add them to their lists.
 * @param settings BattleBreathSettings of the breath.
 * @return One, or zero when something could not be made.
 */
s32 BattleBreathObject::create_model(const void* settings)
{
    const BattleBreathSettings* breath = (const BattleBreathSettings*)settings;
    FieldVec4A position;
    FieldVec4A direction;
    BattleBreathModel* new_model = new (1141, g_breath_object_cpp_name) BattleBreathModel;

    if (new_model != 0)
    {
        has_animated_grid = 1;
        BattleBreathGrid* new_grid = new (1144, g_breath_object_cpp_name) BattleBreathGrid;

        if (new_grid != 0)
        {
            grid = new_grid;
        }
        else
        {
            delete new_model;
            FlushCache(0);
            return 0;
        }
    }
    else
    {
        return 0;
    }

    interval = breath->interval;
    BattleBreathGrid* particles = (BattleBreathGrid*)grid;

    if (breath->hit_reach != 0.0f)
    {
        particles->collect_targets(breath->target_side);
        particles->set_hit_area(breath->hit_center, breath->hit_reach, breath->hit_interval);
        particles->set_attack(breath->attacker, breath->attack_kind, breath->attack_index);
    }

    particles->set_range(breath->end_mode, breath->end_limit);
    particles->second_motion = breath->second_motion;
    particles->third_motion = breath->third_motion;
    particles->start_size = breath->start_size;
    particles->start_size_rate = breath->start_size_rate;
    particles->middle_size = breath->middle_size;
    particles->middle_size_time = breath->middle_size_time;
    particles->end_size = breath->end_size;
    particles->end_size_rate = breath->end_size_time;
    particles->start_size_rate = 1.0f / breath->middle_size_time;
    particles->end_size_rate = 1.0f / (breath->end_size_time - breath->middle_size_time);
    particles->images.second_time = breath->images.second_time;
    particles->images.third_time = breath->images.third_time;
    particles->images.first.first = breath->images.first.first;
    particles->images.first.count = breath->images.first.count;
    particles->images.second.first = breath->images.second.first;
    particles->images.second.count = breath->images.second.count;
    particles->images.third.first = breath->images.third.first;
    particles->images.third.count = breath->images.third.count;
    particles->images.unk0e = breath->images.unk0e;
    particles->first_color = breath->first_color;
    particles->second_color = breath->second_color;
    particles->third_color = breath->third_color;
    particles->first_color.w = 1.0f / breath->second_color.w;
    particles->third_color.w = 1.0f / (breath->third_color.w - breath->second_color.w);
    particles->bounce_mode = breath->bounce_mode;
    particles->ground_distance = breath->ground_distance;
    particles->set_opacity(breath->opacity, breath->fade_in_time, breath->fade_out_time);
    particles->resize(breath->particle_count, 1);
    float fade_start = breath->fade_start;

    if (fade_start <= 0.0f)
    {
        particles->calculate_fade_start(&breath->motion, &breath->direction, breath->length);
    }
    else
    {
        particles->fade_start = fade_start;
    }

    s32 slot = -1;

    if (particles->has_cells())
    {
        new_model->set_translation_vector((const LibVector4*)&breath->position);
        new_model->emission_flags = breath->emission_flags;
        new_model->set_emission_rate(breath->emission_rate, breath->offscreen_emission_rate);
        new_model->primitive = 3;
        new_model->blend_mode = breath->blend_mode;
        new_model->start_radius = breath->start_radius;
        new_model->set_image_source(breath->image_file, breath->image_index);
        new_model->set_direction(breath->direction, breath->spread);
        new_model->set_motion(breath->motion, breath->speed_spread);
        new_model->set_spin(breath->spin_speed, breath->spin_spread);
        new_model->set_variation(breath->size_spread, breath->angle_range);
        new_model->set_hits(breath->particles_per_hit, breath->hit_radius);

        if (breath->unk132 != 0)
        {
            new_model->draw_flags |= 0x1000;
        }

        slot = g_battle->app->effects->add(new_model, 0, 3);
    }

    if (slot >= 0)
    {
        lib_image_model_hold(new_model, (LibGrid*)particles);
        new_model->pool = 3;
        new_model->slot = slot;
        new_model->set_up_drawing();
        model = new_model;
    }
    else
    {
        delete new_model;
        delete particles;
        grid = 0;
        FlushCache(0);
        return 0;
    }

    if (breath->has_light != 0)
    {
        LibLight* new_light = new (1224, g_breath_object_cpp_name) LibLight;

        if (new_light != 0)
        {
            light = new_light;
            light_intensity = breath->light_intensity;
            light_fade_in_rate = breath->light_intensity / breath->light_fade_in_time;
            light_fade_out_rate = 1.0f / breath->light_fade_out_time;
            light_time = 0;
            light_phase = 0;

            switch (breath->light_place)
            {
            case 0:
                position = breath->position;
                break;
            case 1:
                ((FieldVec4B*)((void*)((s32)breath->attacker + 0x90)))->lib_quaternion_inverse_z_direction(&direction);
                vu0_move_along_xyz(&position, breath, &direction, breath->light_distance);
                break;
            default:
                vu0_move_along_xyz(&position, breath, &breath->direction, breath->light_distance);
                break;
            }

            new_light->set_translation_vector((const LibVector4*)&position);
            float range = breath->light_range;
            new_light->kind = 5;
            new_light->set_falloff(2);
            set_light_color(new_light, breath->light_color);
            new_light->color.w = 0.0f;
            new_light->set_range(range);
            new_light->mask = 3;
            new_light->unk289 = 1;
            new_light->unk288 = 1;
            new_light->unk28e = 1;
            new_light->has_cutoff = 1;
            new_light->set_cutoff_distance(2.5f * range);
            g_light_list->append_node(new_light, -1);
        }

        if (new_light == 0)
        {
            battle_show_debug_text(new (1295, g_breath_object_cpp_name) BattleDebugText, g_breath_light_text);
        }
    }

    return 1;
}

/** @brief Destroy the breath with its light, model and grid. */
BattleBreathObject::~BattleBreathObject()
{
    LibLight* old_light = light;

    if (old_light != 0)
    {
        old_light->destroy();
        light = 0;
    }

    BattleBreathModel* breath_model = (BattleBreathModel*)model;

    if (breath_model != 0)
    {
        lib_image_model_release(breath_model);
        ((BattleBreathModel*)model)->release();
    }

    delete grid;
    grid = 0;
    FlushCache(0);
}

/**
 * @brief Mark the targets that the breath may hit in this frame.
 * @return One when there is such a target.
 */
u8 BattleBreathGrid::choose_victims()
{
    FieldVec4A center;
    FieldVec4A offset;

    if (g_battle->status->phase >= 6)
    {
        return 0;
    }

    float reach = hit_reach;
    BattleBreathTarget* victim = targets;
    u8 victim_count;
    bool has_victim = 0;
    center = hit_center;
    victim_count = target_count;
    u32 has_reach = has_hit_reach;
    s32 i = 0;

    while (i < (victim_count & 0xFF))
    {
        float time_left = victim->time_left;
        bool can_be_hit = 0;

        if (time_left <= 0.0f)
        {
            if (!victim->actor->is_down() && !is_out_of_battle((const BattleObjectB84*)victim->actor))
            {
                if (has_reach != 0)
                {
                    offset = victim->actor->position;
                    offset.x -= center.x;
                    offset.z -= center.z;
                    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
                    distance -= victim->actor->radius;

                    if (distance <= reach)
                    {
                        can_be_hit = 1;
                        has_victim = 1;
                    }
                }
                else
                {
                    can_be_hit = 1;
                    has_victim = 1;
                }
            }
        }
        else
        {
            victim->time_left = time_left - g_frame_ticks;
        }

        victim->can_be_hit = can_be_hit;
        victim++;
        i++;
    }

    return has_victim;
}

/**
 * @brief Collect the actors of a side as targets of the breath.
 * @param side Side to hit, seen from the attacker.
 */
void BattleBreathGrid::collect_targets(u8 side)
{
    BattleBreathTarget* victim = targets;
    s32 victim_count = 0;
    s32 i;
    BattleCharacterManager* actors = (BattleCharacterManager*)g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        void* actor = (void*)(int)actors->actors[i];

        if (actor != 0 && side == (get_actor_side((BattleActor*)actor) & 0xFF))
        {
            victim->actor = (BattleActor*)actor;
            victim->time_left = 0;
            victim_count = (victim_count + 1) & 0xFF;
            victim++;
        }
    }

    target_count = victim_count;
}

/**
 * @brief Fill in angle, size and image of every live breath particle of a batch.
 * @param capacity Largest number of particles to fill.
 * @param output LibParticleVertex records to fill.
 * @param keep_trail_shape Not used.
 */
void BattleBreathGrid::advance_sprites(s32 capacity, void* output, bool keep_trail_shape)
{
    LibParticleVertex* vertex = (LibParticleVertex*)output;
    s32 index = cursor;
    s32 end_index = cell_count;
    s32 vertex_count = 0;
    BattleBreathCell* cell = cells + index;

    while (vertex_count < capacity && index < end_index)
    {
        if (cell->is_drawn != 0)
        {
            vertex_count++;
            vertex->shape.packed = cell->drawn_shape.packed;
            vertex++;
        }

        index++;
        cell++;
    }
}

/**
 * @brief Write position and color of every live breath particle.
 * @param capacity Largest number of vertices to write.
 * @param output Receives LibParticleVertex records.
 * @return Number of vertices written.
 */
s32 BattleBreathGrid::fill_batch(s32 capacity, void* output)
{
    LibParticleVertex* vertex = (LibParticleVertex*)output;
    s32 index = cursor;
    s32 end_index = cell_count;
    get_live_cells();
    s32 vertex_count = 0;
    BattleBreathCell* cell = &cells[index];

    while (vertex_count < capacity && index < end_index)
    {
        if (cell->is_drawn != 0)
        {
            const FieldVec4B* position = &cell->position;
            vu0_load_vf1(position);
            vertex_count++;
            vertex->position.set(*position);
            const FieldVec4A* color = &cell->color;
            vertex->color = *color;
            vertex++;
            vu0_extend_bounds_vf1();
        }

        index++;
        cell++;
    }

    cursor = index;
    return vertex_count;
}

/** Size of a phase of the breath, with the rate or the age that goes with it. */
struct BattleBreathSizeStep
{
    float size;
    float rate;
};

/**
 * @brief Picks a random frame of a range.
 * @param base The first frame.
 * @param range The number of frames.
 * @return The frame.
 */
static inline s32 pick_frame(const BattleBreathImageRange* range)
{
    s32 frame = range->first;
    frame += (s32)((float)(u32)range->count * battle_random_fraction());
    s32 end = range->first + range->count;
    return ee_movn(frame, end - 1, frame >= end);
}

/**
 * @brief Loads the three colors of the emitter into vf20 to vf22 and its origin into vf25.
 * @param self The emitter.
 * @param axis The third color.
 * @param view The view with the origin.
 */
static inline void load_axes(const BattleBreathGrid* self, const FieldVec4A* axis, const LibTransform* view)
{
    const void* first = &self->first_color;
    const void* second = &self->second_color;
    const void* third = axis;
    const void* origin = &view->translation;
    vu0_light_load_axis(first, second, third);
    vu0_load_vf25(origin);
}

/**
 * @brief Get a target's height.
 * @param target The target.
 * @return Its height.
 */
static inline float get_height(const BattleActor* target)
{
    return target->height;
}

/**
 * @brief Get a target's radius.
 * @param target The target.
 * @return Its radius.
 */
static inline float body_radius(const BattleActor* target)
{
    return target->radius;
}

/**
 * @brief Get the reciprocal of a number.
 * @param value The number.
 * @return 1 divided by it.
 */
static inline float reciprocal(s32 value)
{
    return 1.0f / value;
}

/**
 * @brief Advance all breath particles. Speed, color, size and picture change in up to three phases. Particles slide on the ground or end there, and those that
 * can hit are tested against the marked targets.
 * @param model Breath model that owns the grid.
 */
void BattleBreathGrid::begin_pass(LibTransform* model)
{
    cursor = 0;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        return;
    }

    s32 index = 0;
    s32 count = cell_count;
    FieldVec4A second_phase = second_motion;
    FieldVec4A third_phase = third_motion;
    FieldVec4A last_color = third_color;
    load_axes(this, &last_color, (LibTransform*)model);
    float first_color_rate = first_color.w;
    float second_color_start = second_color.w;
    BattleBreathSizeStep start;
    BattleBreathSizeStep middle;
    BattleBreathSizeStep end;
    start.size = start_size;
    start.rate = start_size_rate;
    middle.size = middle_size;
    middle.rate = middle_size_time;
    end.size = end_size;
    end.rate = end_size_rate;
    BattleBreathImages particle_images = images;
    float full_alpha = opacity;
    float fade_in = fade_in_rate;
    float fade_out = fade_out_rate;
    float fade_time = fade_start;

    LibHeightGridTransform* ground_object = g_battle->app->stage_holder->stage->height_grid;
    LibMatrix44Value world_to_local;
    FieldVec4A translation;
    FieldVec4A scales;

    if (!ground_object->matrix_ready)
    {
        ground_object->update_transform_matrix();
    }

    func_004CEFD0((void*)ground_object->get_transform_matrix(), &world_to_local);
    const LibMatrix44Value* matrix = &ground_object->transform;
    const float* first_row = ground_object->transform.m[0];
    const float* second_row = ground_object->transform.m[1];
    const float* third_row = ground_object->transform.m[2];
    translation.x = first_row[3];
    translation.y = second_row[3];
    translation.z = third_row[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(matrix);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    s16* heights = ground_object->grid->heights;
    LibHeightGrid* grid = ground_object->grid;
    float min_x = grid->min_x;
    float min_z = grid->min_z;
    float max_x = grid->max_x;
    float max_z = grid->max_z;
    float columns_per_unit = reciprocal(grid->cell_width);
    float rows_per_unit = reciprocal(grid->cell_depth);
    s32 stride = grid->stride;
    BattleState* battle = g_battle;
    float max_height = battle->ground_max_y;
    float ground = battle->ground_y;
    float clearance = ground_distance;
    bool ends_on_ground = 0;

    if (clearance < 0.0f)
    {
        clearance = -clearance;
        ends_on_ground = 1;
    }

    s32 step_count = g_frame_ticks;
    float last_step = g_frame_ticks - step_count;
    bool has_part_step = 0;

    if (last_step != 0.0f)
    {
        step_count++;
        has_part_step = 1;
    }

    s32 victim_count;
    u8 can_hit = hits_targets;

    if (can_hit)
    {
        can_hit = choose_victims();
        victim_count = target_count;
    }

    u8 bounce = bounce_mode;
    float elapsed = g_frame_ticks;
    BattleBreathCell* particle = cells;

    while (index < count)
    {
        if (live_cells->test(index))
        {
            float age = particle->age;
            float alpha;

            switch (particle->fade_phase)
            {
            case 0:
                alpha = fade_in * age;

                if (!(alpha < full_alpha))
                {
                    alpha = full_alpha;
                    particle->fade_phase = 2;
                }

                break;
            case 1:
                alpha = full_alpha - fade_out * (age - fade_time);

                if (alpha <= 0.0f)
                {
                    particle->is_drawn = 0;
                    live_cells->clear_bit(index);
                    index++;
                    particle++;
                    continue;
                }

                break;
            default:
                alpha = full_alpha;

                if (!(age < fade_time))
                {
                    particle->fade_phase = 1;
                }

                break;
            }

            FieldVec4A color;

            switch (particle->color_phase)
            {
            case 0:
                float blend = first_color_rate * age;

                if (!(blend < 1.0f))
                {
                    particle->color_phase = 1;
                    blend = 1.0f;
                }

                vu0_set_vf1(blend);
                vu0_subx_w_vf2_vf0_vf1x();
                vu0_store_blend_vf20_vf21(&color);
                break;
            case 1:
                float blend2 = last_color.w * (age - second_color_start);

                if (!(blend2 < 1.0f))
                {
                    particle->color_phase = 2;
                    blend2 = 1.0f;
                }

                vu0_set_vf1(blend2);
                vu0_subx_w_vf2_vf0_vf1x();
                vu0_store_blend_vf21_vf22(&color);
                break;
            case 2:
                color = last_color;
                break;
            case 3:
                color = first_color;
                particle->color_phase = 4;
                break;
            default:
                color = particle->color;
                color.x *= 0.98f;
                color.y *= 0.98f;
                color.z *= 0.98f;
                break;
            }

            color.w = alpha;
            const void* from = &particle->position;
            const void* speed = &particle->direction;
            FieldVec4A* particle_color = &particle->color;
            *particle_color = color;
            vu0_load_bounds_vf1_vf2(from, speed);
            u8 kind = particle->motion_phase;
            u8 motion_phase = kind;

            for (s32 i = 0; i < step_count; i++)
            {
                FieldVec4A motion = particle->motion;

                switch (motion_phase)
                {
                case 0:
                    if (!(age < second_phase.w))
                    {
                        particle->motion_phase = 1;
                        motion_phase = 1;
                        *(s64*)&motion.z = *(s64*)&second_phase;
                    }

                    break;
                case 1:
                    if (!(age < third_phase.w))
                    {
                        particle->motion_phase = 2;
                        motion_phase = 2;
                        *(s64*)&motion.z = *(s64*)&third_phase;
                    }

                    break;
                }

                if (!has_part_step || i < step_count - 1)
                {
                    motion.x += motion.z;
                    motion.y += motion.w;
                    particle->motion = motion;
                }
                else
                {
                    motion.x += motion.z * last_step;
                    motion.y += motion.w * last_step;
                    particle->motion = motion;
                    motion.x *= last_step;
                    motion.y *= last_step;
                }

                if (motion.y < 0.0f)
                {
                    if (bounce == 1)
                    {
                        FieldVec4A direction;
                        vu0_store_decoded_quaternion_second(&direction);

                        if (direction.y < 0.0f)
                        {
                            direction.y = -direction.y;
                            vu0_load_vf2(&direction);
                        }
                    }
                    else if (bounce == 2)
                    {
                        FieldVec4A direction;
                        vu0_store_decoded_quaternion_second(&direction);

                        if (!(direction.y <= 0.0f))
                        {
                            direction.y = -direction.y;
                            vu0_load_vf2(&direction);
                        }
                    }
                }

                motion.z = motion.x;
                vu0_load_vf3(&motion);
                vu0_mulaw_xyz_acc_vf1_one_madd_xyz_vf1_vf2_vf3();
            }

            FieldVec4A position;
            FieldVec4A world;
            vu0_store_point_and_world(&position, &world);

            if (ground < world.y)
            {
                FieldVec4A local;
                float height;
                vu0_dot_matrix_rows(&world_to_local, &world, &local);

                if (!(local.x < min_x) && local.x < max_x && !(local.z < min_z) && local.z < max_z)
                {
                    s32 column = columns_per_unit * (local.x - min_x);
                    s32 row = rows_per_unit * (local.z - min_z);
                    s16 sample = heights[column + row * stride];

                    if (sample != LIB_HEIGHT_GRID_HOLE)
                    {
                        height = translation.y + scales.y * sample;
                    }
                    else
                    {
                        height = translation.y;
                    }
                }
                else
                {
                    height = 0.0f;
                }

                height -= clearance;

                if (!(world.y <= height))
                {
                    position.y -= world.y - height;

                    if (ends_on_ground)
                    {
                        particle->is_drawn = 0;
                        live_cells->clear_bit(index);
                        index++;
                        particle++;
                        continue;
                    }
                }
            }

            particle->position.set(position);

            switch (particle->size_phase)
            {
            case 0:
                float ratio = start.rate * age;

                if (!(ratio < 1.0f))
                {
                    particle->size_phase = 1;
                    ratio = 1.0f;
                }

                float scale = start.size * (1.0f - ratio) + middle.size * ratio;
                scale *= particle->size_scale;
                particle->drawn_shape.sprite.width = particle->drawn_shape.sprite.height = scale;
                break;
            case 1:
                float ratio2 = end.rate * (age - middle.rate);

                if (!(ratio2 < 1.0f))
                {
                    ratio2 = 1.0f;
                    particle->size_phase = 2;
                }

                float scale2 = middle.size * (1.0f - ratio2) + end.size * ratio2;
                scale2 *= particle->size_scale;
                particle->drawn_shape.sprite.width = particle->drawn_shape.sprite.height = scale2;
                break;
            }

            particle->drawn_shape.sprite.rotation += particle->spin_speed * g_frame_ticks;

            switch (particle->image_phase)
            {
            case 0:
                particle->image_phase = 1;
                particle->drawn_shape.sprite.frame_index = pick_frame(&particle_images.first);
                break;
            case 1:
                if (!(age < particle_images.second_time))
                {
                    particle->image_phase = 2;
                    particle->drawn_shape.sprite.frame_index = pick_frame(&particle_images.second);
                }

                break;
            case 2:
                if (!(age < particle_images.third_time))
                {
                    particle->image_phase = 3;
                    particle->drawn_shape.sprite.frame_index = pick_frame(&particle_images.third);
                }

                break;
            }

            if (can_hit && particle->can_hit)
            {
                FieldVec4A center;
                FieldVec4A offset;
                FieldVec4A origin;
                vu0_load_vf1(&particle->position);
                float radius = particle->hit_radius;
                vu0_store_world_point(&center);
                BattleBreathTarget* victim = targets;

                for (s32 i = 0; i < victim_count; i++)
                {
                    if (victim->can_be_hit)
                    {
                        offset = victim->actor->position;
                        offset.x -= center.x;
                        offset.z -= center.z;

                        float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
                        distance -= body_radius(victim->actor);

                        if (distance <= radius)
                        {
                            float height = victim->actor->height;

                            if ((!(offset.y < center.y) && offset.y - height <= center.y + radius) ||
                                (!(center.y <= offset.y) && center.y - radius <= offset.y))
                            {
                                victim->time_left = hit_interval;
                                victim->can_be_hit = 0;
                                BattleActor* user = attacker;
                                user->overrides_silent_hit = 1;
                                user->silent_hit = 1;

                                if (attack_kind >= 0)
                                {
                                    battle_apply_attack_hit(user, victim->actor, &center, attack_kind, attack_index, 0, 0x100, 0, 0);
                                }
                                else
                                {
                                    origin = user->position;
                                    user->hit_with_aura(victim->actor, AURA_STAR_GUARD, hp_damage, mp_damage, &origin, &center);
                                }

                                user->overrides_silent_hit = false;
                                load_axes(this, &last_color, (LibTransform*)model);
                            }
                        }
                    }

                    victim++;
                }
            }

            particle->age = age + elapsed;
        }

        index++;
        particle++;
    }
}

/**
 * @brief Find the time a breath needs to reach its length. The particles start to fade then.
 * @param speed Horizontal and vertical speed, followed by their change per tick.
 * @param direction Direction of the breath.
 * @param reach Length of the breath.
 */
void BattleBreathGrid::calculate_fade_start(const FieldVec4A* speed, const FieldVec4A* direction, float reach)
{
    FieldVec4A first_motion = *speed;
    first_motion.z = speed->x;
    FieldVec4A motion_change;
    motion_change.x = speed->z;
    motion_change.y = speed->w;
    motion_change.z = speed->z;
    vu0_begin_scaled_walk(&first_motion, &motion_change, direction);

    float time = 0.0f;

    while (true)
    {
        FieldVec4A distance;
        vu0_battle_step110();
        vu0_store_length_vf24(&distance);

        if (!(distance.x < reach))
        {
            fade_start = time;
            break;
        }

        time += 1.0f;
    }
}

/**
 * @brief Make room for another number of particles. They have no trail points.
 * @param new_cell_count Particle count.
 * @param new_columns Points per particle.
 */
void BattleBreathGrid::resize(s32 new_cell_count, s32 new_columns)
{
    resize_without_trails(new_cell_count, new_columns, g_breath_object_cpp_name, 311, 319, 322);
}

BattleBreathCell::BattleBreathCell()
{
}

BattleBreathCell::~BattleBreathCell()
{
}

/** @brief Destroy the grid. A breath that hit nobody counts as a miss for the trophies. */
BattleBreathGrid::~BattleBreathGrid()
{
    if (counts_misses != 0 && has_hit == 0)
    {
        func_00234420(g_battle->status->trophies, (s32)attacker);
        counts_misses = 0;
    }
}

/**
 * @brief Emit the breath particles that are due in this frame. Only every few of them can hit, which keeps the hit test cheap.
 */
void BattleBreathModel::emit_particles()
{
    BattleBreathCell* particle = 0;
    LibSpriteMotion* sprite_motion = 0;
    float emitted = emission_rate;

    if (emission_flags & 2 && is_off_screen(g_battle, (const FieldVec4A*)&translation) == 1)
    {
        emitted = offscreen_emission_rate;
    }

    if (!(emission_flags & 1))
    {
        emitted *= g_frame_ticks;
    }

    float old_emission_count = emission_count;
    float next_emission_count = old_emission_count + emitted;
    emission_count = next_emission_count;
    s32 count = (s32)next_emission_count - (s32)old_emission_count;
    u8 use_spread = has_spread;
    u8 use_speed_spread = has_speed_spread;
    u8 use_spin_spread = has_spin_spread;
    u8 use_size_spread = has_size_spread;
    u8 use_random_angle = has_random_angle;
    u8 makes_hits = can_hit;
    float start_distance = start_radius;
    float spread_angle = spread;
    float speed_range = speed_spread;
    float spin_range = spin_spread;
    float size_range = size_spread;
    float largest_angle = angle_range;
    float radius;
    s32 hit_interval;
    s32 counter;

    if (makes_hits)
    {
        radius = hit_radius;
        hit_interval = particles_per_hit;
        counter = hit_counter;
    }

    FieldVec4A axis = direction;
    FieldVec4A start_motion = motion;
    vu0_load_grid_color_limit(&node_offset);

    for (s32 i = 0; i < count; i++)
    {
        FieldVec4A particle_direction = axis;

        if (use_spread)
        {
            FieldVec4A random;
            float* component = &random.x;

            for (s32 j = 0; j < 3; j++)
            {
                *component = battle_random_fraction();
                component++;
            }

            vu0_signed_fractions(&random, &random);

            if (spread_angle < 5.934119f)
            {
                FieldVec4A origin;
                clear_vector((LibVector4*)&origin);
                turn_direction_toward(&origin, &random, &particle_direction, spread_angle * battle_random_fraction(), 0);
            }
            else
            {
                particle_direction = random;
                lib_normalize_vector3((float*)&particle_direction);
            }
        }

        FieldVec4A position;
        float step = start_distance * battle_random_fraction();
        vu0_move_vf29_along_xyz(&position, &particle_direction, step);
        claim_cell((const LibVector4*)&position, (LibParticleCell**)&particle, &sprite_motion);

        if (particle != 0)
        {
            clear_vector((LibVector4*)&particle->playback);
            particle->direction = particle_direction;
            particle->reset();
            particle->set_color_phase(color_phase);
            FieldVec4A motion_now = start_motion;

            if (use_speed_spread)
            {
                float range = motion_now.x * speed_range;
                motion_now.x += 0.5f * range - range * battle_random_fraction();
                range = motion_now.y * speed_range;
                motion_now.y += 0.5f * range - range * battle_random_fraction();
            }

            particle->motion = motion_now;
            float spin = spin_speed;

            if (particle_direction.x < 0.0f)
            {
                spin = -spin;
            }

            if (use_spin_spread)
            {
                float range = spin * spin_range;
                spin += 0.5f * range - range * battle_random_fraction();
            }

            particle->spin_speed = spin;

            if (use_random_angle)
            {
                particle->set_angle(largest_angle * battle_random_fraction());
            }

            if (use_size_spread)
            {
                particle->size_scale = 1.0f + size_range * battle_random_fraction();
            }

            if (makes_hits)
            {
                counter++;

                if (counter >= hit_interval)
                {
                    counter = 0;
                    particle->set_hit(radius);
                }
            }
        }
        else
        {
            printf(g_breath_element_is_not_text);
        }
    }

    if (makes_hits)
    {
        hit_counter = counter;
    }
}

/** @brief Emit the particles with the stack on the scratchpad. */
void BattleBreathModel::emit_particles_on_scratchpad()
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_particles();
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 91, g_breath_object_cpp_name, 1100);
}

/** @brief Emit the particles if the grid is ready. The scratchpad holds the stack when it is free. */
void BattleBreathModel::update_emission()
{
    LibGrid* grid = reference;

    if (grid != 0 && grid->has_cells())
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            emit_particles_on_scratchpad();
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }

        emit_particles();
    }
}

/** @brief Set the primitive, blend mode and image of the model. */
void BattleBreathModel::set_up_drawing()
{
    type_id = 0x5105;
    set_primitive(primitive, 0, blend_mode, 0.5f);
    pauses_when_culled = 0;
    culled_grace_time = 0.0f;
    blend_bucket = 1;
    bounds_padding = 50.0f;
    set_image((LibResourceChunkHeader*)get_image_file(), image_index);
}
