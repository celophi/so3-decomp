#include "include_asm.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/CharacterFace.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/shape_channel.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/1067-00/character_stream_request.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/actor_look_at.h"
#include "overlays/1067-00/DummyCharacter.h"

extern const char g_character_transform_name[];

extern const char g_character_motion_root_name[];

extern const char g_wagon_hitch_prefix[];

extern const char g_wagon_body_prefix[];

/** Starting to talk. */
extern const FieldMotionStep g_talk_step[];

/** One of the models an actor can switch between: its own, or an alternative one. */
class FieldAlternativeModelNode : public FieldListObject
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object);

    /** @brief Start with no model and both flags clear. */
    FieldAlternativeModelNode()
    {
        model = 0;
        is_own_model = 0;
        current = 0;
    }

    /** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
    virtual ~FieldAlternativeModelNode();

    /**
     * @brief Build the model from its resource and leave it hidden.
     * @param resource 'CHAR' resource.
     * @param key Resource key.
     */
    void build_model(void* resource, u32 key);

    u8 unk14[4];
    LibScene* model;
    s32 key;
    u8 is_own_model : 1;
    u8 current : 1;
};

static const s32 STREAM_RELOAD_FREE_MEMORY = 0x100000;
static const s32 STREAM_RELEASE_DELAY = 2;
static const float STREAM_FADE_TICKS = 15.0f;
static const float FALL_SPEED_SCALE = 10.0f;
static const float PUSH_SPEED = 1.5f;
static const float PUSH_DISTANCE = 100.0f;
static const float PUSH_GOAL_SCALE = 100.0f;
static const s32 WANDER_WAIT_TICKS = 360;
static const s32 ENEMY_WANDER_WAIT_TICKS = 180;
static const float WANDER_STUCK_TICKS = 60.0f;
static const float WANDER_TEST_RADII = 3.0f;
static const float FOLLOW_STOP_DISTANCE = 80.0f;
static const float DODGE_ANGLE_STEP = 7.5f * DEGREES_TO_RADIANS;
static const float MAX_DODGE_ANGLE = 50.0f * DEGREES_TO_RADIANS;
static const u8 STEER_HOLD_UPDATES = 3;
/** 5 km/h in cm/s. */
static const float TRACK_WALK_SPEED = 138.8889f;
static const float TRACK_END_DISTANCE = 2.0f;
static const float TRACK_END_MIN_SPEED = 0.1f;

static const s32 MIN_STEP_VOLUME = 0x68;
static const s32 MAX_STEP_VOLUME = 0x80;
static const s32 STEP_PITCH_SPREAD = 0xC4;
/** Step sounds go by ground, then by kind, each with a walking and a running one; those on edges come after them. */
static const s32 STEP_GROUND_KINDS = 11;
#define STEP_SOUNDS_PER_GROUND 22
static const s32 STEP_SOUND_KINDS = 12;
static const s32 DEFAULT_STEP_SOUND_KIND = 9;
static const s32 EDGE_STEP_SOUND_BANKS = 2;
#define EDGE_STEP_SOUNDS_PER_BANK 9
static const s32 FIRST_STEP_SOUND = 0x32;
static const s32 FIRST_EDGE_STEP_SOUND = FIRST_STEP_SOUND + STEP_GROUND_KINDS * STEP_SOUNDS_PER_GROUND;
static const float STEER_TURN_STEP = 10.0f * DEGREES_TO_RADIANS;
/** The way ahead is tested along both sides of the body, low and high. */
static const float STEER_SIDE_RADII = 0.75f;
static const float STEER_LOW_TEST_HEIGHT = 15.0f;
static const float STEER_HIGH_TEST_SHARE = 0.75f;
static const float STEER_LOOK_AHEAD_PER_HOLD = 100.0f;
/** Past this distance the actor speeds up to catch up with its target. */
static const float CATCH_UP_DISTANCE = 300.0f;
static const float CATCH_UP_RANGE = 200.0f;
static const float MAX_CATCH_UP_SCALE = 1.75f;

FieldCharacterStreamRequest::~FieldCharacterStreamRequest()
{
}

/**
 * @brief Report the list kind a stream request goes in.
 * @return Always 9.
 */
s32 FieldCharacterStreamRequest::get_default_list_kind()
{
    return 9;
}

/** @brief Detach the request and add it to the resident release queue. */
void FieldCharacterStreamRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Rebuild a transform's matrix if it is out of date.
 * @param transform Transform to update.
 */
static inline void ensure_matrix(LibTransform* transform)
{
    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }
}

/**
 * @brief Read a transform's position from its matrix.
 * @param transform Transform to read.
 * @param position Receives the position.
 */
static inline void read_position(const LibTransform* transform, FieldVec4A& position)
{
    position.x = transform->transform.m[0][3];
    position.y = transform->transform.m[1][3];
    position.z = transform->transform.m[2][3];
    position.w = 1.0f;
}

/**
 * @brief Read a transform's position from its matrix without the offset part.
 * @param transform Transform to read.
 * @param position Receives the position.
 */
static inline void read_base_position(const LibTransform* transform, FieldVec4B& position)
{
    position.x = matrix_row_vector(transform->base_transform, 0).w;
    position.y = matrix_row_vector(transform->base_transform, 1).w;
    position.z = matrix_row_vector(transform->base_transform, 2).w;
    position.w = 1.0f;
}

/**
 * @brief Scale a vector's x, y and z.
 * @param vector Vector to scale.
 * @param scale Factor.
 */
static inline void scale_xyz(FieldVec4A& vector, float scale)
{
    vector.x *= scale;
    vector.y *= scale;
    vector.z *= scale;
}

/**
 * @brief Add two vectors' x, y and z.
 * @param sum Receives the sum, with the first vector's w.
 * @param first First vector.
 * @param second Second vector.
 */
static inline void add_xyz(FieldVec4A& sum, const FieldVec4A& first, const FieldVec4A& second)
{
    sum.x = first.x + second.x;
    sum.y = first.y + second.y;
    sum.z = first.z + second.z;
    sum.w = first.w;
}

/**
 * @brief Subtract two vectors' x, y and z.
 * @param difference Receives the difference, with the first vector's w.
 * @param first Vector to subtract from.
 * @param second Vector to subtract.
 */
static inline void subtract_xyz(FieldVec4A& difference, const FieldVec4A& first, const FieldVec4A& second)
{
    difference.x = first.x - second.x;
    difference.y = first.y - second.y;
    difference.z = first.z - second.z;
    difference.w = first.w;
}

/**
 * @brief Drop a wagon towards the ground until it stands on its wheels.
 * @param wagon Wagon to move.
 * @param ground Height of the ground under it. The y axis points down.
 */
static inline void drop_to_ground(FieldTowedWagon* wagon, float ground)
{
    // The full gravity is added on every update, however long the frame was.
    wagon->fall_speed += GRAVITY_CM_PER_S2;
    float y = wagon->position.y;
    wagon->position.y = y + 1.0f / FALL_SPEED_SCALE * (wagon->fall_speed * g_frame_seconds);

    if (y != ground)
    {
        float lowest = ground - wagon->ground_clearance;

        if (lowest < wagon->position.y)
        {
            wagon->position.y = lowest;
            wagon->fall_speed = 0.0f;
        }
    }
}

/** @brief Pull the wagon along behind its owner, on the ground unless the owner flies, and point its hitch at it. */
void FieldTowedWagon::follow_owner()
{
    if (!is_initialized)
    {
        is_initialized = 1;
        ensure_matrix(hitch);
        FieldVec4B hitch_position;
        read_base_position(hitch, hitch_position);
        ensure_matrix(body);
        FieldVec4A body_position;
        read_position(body, body_position);

        FieldVec4B delta = hitch_position - body_position;
        length = field_vector_length(delta);
        hitch_offset_y = delta.y;
        read_base_position(owner_transform, delta);
        ground_clearance = delta.y - body_position.y;
        position = body_position;
    }

    ensure_matrix(hitch);
    FieldVec4A hitch_position;
    LibTransform* tow_point = hitch;
    read_position(tow_point, hitch_position);
    ResidentContextRef* context = g_field_context_ref;
    float ground = context->context->loader->ground_height_at(reinterpret_cast<const FieldVec4B*>(&position), 0);

    if (!field_motion_flag(owner, ACTOR_FLAG_FLYING))
    {
        drop_to_ground(this, ground);
    }

    FieldVec4A offset;
    subtract_xyz(offset, position, hitch_position);
    offset.w = 1.0f;
    scale_xyz(offset, length / field_vector_length(offset));

    if (field_motion_flag(owner, ACTOR_FLAG_FLYING))
    {
        fall_speed = FALL_SPEED_SCALE * ((hitch_position.y + offset.y - position.y) / g_frame_seconds);
    }

    add_xyz(position, hitch_position, offset);

    ensure_matrix(owner_transform);
    LibMatrix44Value world_to_owner = *owner_transform->get_transform_matrix();
    world_to_owner.m[0][3] = 0.0f;
    world_to_owner.m[1][3] = 0.0f;
    world_to_owner.m[2][3] = 0.0f;
    vu0_start_microprogram_2d0_vf1_vf4(&world_to_owner);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&world_to_owner);
    offset.w = 1.0f;
    lib_transform_vector(&world_to_owner, &offset, &offset);

    // The hitch sits higher than the body, so without this the wagon would tilt on level ground.
    offset.y += hitch_offset_y;
    FieldVec4B rotation;
    const FieldVec4A& zero = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    hitch_position = zero;
    scale_xyz(offset, -1.0f);
    offset.w = 1.0f;

    // This puts the angles in place of the start point.
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&hitch_position), reinterpret_cast<LibVector4*>(&offset), 0.0f);
    lib_quaternion_from_euler(&rotation, &hitch_position.x);
    hitch->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
    field_mark_moved(hitch);
    hitch->update_transform_matrix();
}

/**
 * @brief Build the model from its resource and leave it hidden.
 *
 * A model's data can set the ambient light and the frame capture mode, so both are put back afterwards.
 * @param resource 'CHAR' resource.
 * @param key Resource key.
 */
void FieldAlternativeModelNode::build_model(void* resource, u32 key)
{
    if (model)
    {
        model->destroy();
        model = 0;
    }

    model = new (0) FieldScene;

    if (model == 0)
    {
        return;
    }

    LibRenderer* renderer = new (0) LibRenderer(g_display);

    if (renderer == 0)
    {
        return;
    }

    this->key = key;
    float red = g_light_list->ambient.x;
    float green = g_light_list->ambient.y;
    float blue = g_light_list->ambient.z;
    lib_scene_use_data(model, (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    u8 capture_mode = g_frame_capture_mode;

    if (!lib_scene_build_objects(model, g_display, g_update_list, g_light_list, g_display_manager, renderer, 1))
    {
        return;
    }

    lib_scene_set_part_markers(model);

    LibListSentinel* object;
    LibListSentinel* next = renderer->sentinel.previous;

    for (;;)
    {
        if (at_list_end(&renderer->sentinel, next))
        {
            break;
        }

        object = next;
        next = next->previous;
        lib_object_detach_owner(object);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, object, LibUpdateList::DEFAULT_NODE_KIND);
    }

    model->renderer = static_cast<LibRenderer*>(g_renderer);
    static_cast<LibRenderer*>(g_renderer)->frame_capture->capture_mode = capture_mode;

    lib_light_list_set_ambient(g_light_list, red, green, blue);
    delete renderer;
    lib_scene_set_hidden(model, true);
}

/** @brief Load the character once there is enough memory, or unload it and then free its resources. */
void FieldCharacterStreamRequest::update()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(
        g_field_context_ref->context->object_manager->find_object_by_id(actor_id, FIELD_TYPE_CHARACTER));
    ResidentContext* context = g_field_context_ref->context;

    if (context->is_suspended || !actor)
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    switch (stage)
    {
        case STREAM_STAGE_RELOAD:
            if (!actor->has_loaded())
            {
                break;
            }

            if (lib_largest_free_block() < STREAM_RELOAD_FREE_MEMORY)
            {
                field_reclaim_loader_buffers(g_field_context_ref->context->loader_list, 0);

                if (lib_largest_free_block() < STREAM_RELOAD_FREE_MEMORY)
                {
                    return;
                }
            }

            if (this->owner->reload_after_hold())
            {
                break;
            }

            return;
        case STREAM_STAGE_UNLOAD:
            if (unload_delay > 0)
            {
                unload_delay--;
                return;
            }

            this->owner->unload(1);
            stage = STREAM_STAGE_RELEASE;
            release_delay = STREAM_RELEASE_DELAY;
            return;
        case STREAM_STAGE_RELEASE:
            if (rings_have_entries(g_field_context_ref->context->release_rings))
            {
                return;
            }

            if (release_delay > 0)
            {
                release_delay--;
                return;
            }

            {
                FieldCharacterActor* owner = this->owner;
                context->archives->release_character_resources(owner->resource_key, owner->motion_set);
                owner->load_finished = 0;
                owner->unload_timer = 0;
            }

            break;
    }

    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Set the blend mode, and give the reflection the same mode and colour.
 * @param mode Blend mode.
 */
void FieldCharacterActor::apply_blend_mode(s32 mode)
{
    FieldAnimatedActor::apply_blend_mode(mode);

    if (reflection)
    {
        reflection->set_color(reinterpret_cast<const FieldVec4B&>(color));
        reflection->apply_blend_mode(mode);
    }
}

/** @brief Tint every model part black while the actor is unlit, and white once when it is lit again. */
void FieldCharacterActor::apply_lit_colour()
{
    if (!light_refresh)
    {
        return;
    }

    u8 lit = is_lit;
    FieldVec4A color;

    if (lit)
    {
        color = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    }
    else
    {
        color = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(scene, 0));
         model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(scene, model)))
    {
        LibListSentinel* entries = &model->children.sentinel;

        if (entries == 0)
        {
            continue;
        }

        for (LibColorEntry* entry = static_cast<LibColorEntry*>(entries->next); !at_list_end(entries, entry);
             entry = static_cast<LibColorEntry*>(entry->next))
        {
            if (entry->kind == LIB_MODEL_ENTRY_COLOR)
            {
                entry->set_color(color);
                break;
            }
        }
    }

    if (lit)
    {
        light_refresh = false;
    }
}

/** @brief Apply the actor's motion to its model, then have its wagons follow it. */
void FieldCharacterActor::apply_motion()
{
    if (is_streamed && !(load_requested && load_finished))
    {
        return;
    }

    FieldActor::apply_motion();

    if (is_active() && wagon_count)
    {
        for (s32 i = 0; i < wagon_count; i++)
        {
            if (wagons[i] != 0)
            {
                wagons[i]->follow_owner();
            }
        }
    }
}

/**
 * @brief Set the actor's move speed, and its motion track's copy.
 * @param object Character actor.
 * @param value Move speed.
 */
void set_move_speed(FieldCharacterActor* object, float value)
{
    object->move_speed = value;

    if (object->motion_track != 0)
    {
        static_cast<FieldActorMotionTrack*>(object->motion_track)->move_speed = value;
    }
}

/**
 * @brief Attach a wagon to its owner and to the parts that move it.
 * @param wagon Wagon to attach.
 * @param owner Actor that pulls it.
 * @param owner_transform Actor's transform.
 * @param hitch Part the wagon turns around.
 * @param body Wagon itself.
 */
static inline void bind_wagon(FieldTowedWagon* wagon, FieldCharacterActor* owner, LibTransform* owner_transform,
                              LibTransform* hitch, LibTransform* body)
{
    wagon->owner = owner;
    wagon->owner_transform = owner_transform;
    wagon->hitch = hitch;
    wagon->body = body;
}

/**
 * @brief Find the wagons in the actor's model: each hitch is named "JOINT" and has the wagon, "GRAVITY", as a child.
 * @param create Nonzero to create the wagons; zero to attach the existing ones to a new copy of the model.
 */
void FieldCharacterActor::bind_wagons(s32 create)
{
    if (wagon_count == 0)
    {
        return;
    }

    s32 found = 0;
    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        LibTransform* hitch = static_cast<LibTransform*>(scene->entries[i].handle);

        if (hitch == 0)
        {
            continue;
        }

        s32 children = lib_get_entry_child_count(scene, i);

        if (children == 0)
        {
            continue;
        }

        char name[32];
        lib_copy_entry_name(scene, i, name);

        if (strncmp(name, g_wagon_hitch_prefix, sizeof("JOINT") - 1) != 0)
        {
            continue;
        }

        LibTransform* body = 0;

        for (s32 j = 0; j < children; j++)
        {
            lib_copy_entry_name(scene, lib_get_entry_child_index(scene, i, j), name);

            if (strncmp(name, g_wagon_body_prefix, sizeof("GRAVITY") - 1) == 0)
            {
                body = static_cast<LibTransform*>(lib_get_entry_child(scene, i, j));
                break;
            }
        }

        if (body == 0)
        {
            continue;
        }

        FieldTowedWagon* wagon;

        if (create)
        {
            wagon = new FieldTowedWagon;
        }
        else
        {
            wagon = wagons[found];

            if (wagon == 0)
            {
                return;
            }
        }

        bind_wagon(wagon, this, transform, hitch, body);

        if (create)
        {
            wagon->is_initialized = 0;
        }

        wagons[found] = wagon;
        found++;

        if (found >= wagon_count)
        {
            return;
        }
    }
}

/**
 * @brief Set how many wagons the actor pulls, and have its next update find them.
 * @param object Character actor.
 * @param value Number of wagons; more than FIELD_MAX_WAGONS counts as that.
 */
void set_wagon_count(FieldCharacterActor* object, s8 value)
{
    if (value > FIELD_MAX_WAGONS)
    {
        value = FIELD_MAX_WAGONS;
    }

    object->wagon_count = value;
    object->rebuild_wagons = 1;
}

/**
 * @brief Show or hide the actor's reflection, if it has one.
 * @param actor Character actor.
 * @param value Whether to show it.
 */
void set_character_reflection_visible(FieldCharacterActor* object, bool value)
{
    if (object->reflection != 0)
    {
        set_reflection_visible(object->reflection, value);
    }
}

/**
 * @brief Show or hide the actor, then its reflection.
 * @param enable Nonzero to show the actor.
 * @param update Nonzero to store the setting on the actor.
 */
void FieldCharacterActor::set_visible(u8 enable, s32 update)
{
    FieldObject::set_visible(enable, update);

    if (reflection != 0)
    {
        set_reflection_visible(reflection, enable);
    }
}

/**
 * @brief Switch the actor to another model and go on with the same motion.
 * @param model Model to switch to.
 * @param is_own_model Whether it's the actor's own; an alternative model skips the motions loaded for the own one.
 */
void FieldCharacterActor::set_current_model(LibScene* model, s32 is_own_model)
{
    if (scene == model)
    {
        return;
    }

    scene = model;
    transform = static_cast<LibTransform*>(lib_find_transform_entry(scene, g_character_transform_name));

    if (transform)
    {
        transform->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
        transform->set_scale_vector(reinterpret_cast<const LibVector4*>(&scale));
        transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
    }

    FieldMotionList* motion = motion_list;

    if (motion == 0)
    {
        return;
    }

    FieldMotionNode* node = motion->current;

    if (node)
    {
        float start = node->start_frame;
        motion->set_parameters(node->key, motion->flags, start, node->frame,
                              node->frame < 0.0f ? -1.0f * node->frame : 0.0f, node->speed, node->end_frame);
    }

    motion_list->clear_cache();

    if (is_own_model)
    {
        motion_list->flags &= ~MOTION_SKIP_LISTED;
    }
    else
    {
        motion_list->flags |= MOTION_SKIP_LISTED;
    }

    root_motion_bone = lib_find_named_entry(scene, g_character_motion_root_name);
    bind_motion_target(motion_list, root_motion_bone, (motion_list->flags & MOTION_ROOT_MOTION) != 0);
}

/**
 * @brief Show one of the actor's loaded models in place of the current one.
 * @param actor Actor to update.
 * @param key Key of the alternative model, or OWN_MODEL_KEY.
 */
void select_model(FieldCharacterActor* actor, u32 key)
{
    LibListSentinel* link = &actor->alternative_models.sentinel;
    FieldAlternativeModelNode* found = 0;

    for (;;)
    {
        link = link->next;

        if (at_list_end(&actor->alternative_models.sentinel, link))
        {
            break;
        }

        FieldAlternativeModelNode* node = reinterpret_cast<FieldAlternativeModelNode*>(link);
        node->current = 0;

        if (key == OWN_MODEL_KEY)
        {
            if (node->is_own_model)
            {
                found = node;
            }
        }
        else if (key == node->key)
        {
            found = node;
        }
    }

    if (found != 0)
    {
        lib_scene_set_hidden(actor->scene, true);
        actor->set_current_model(found->model, found->is_own_model);
        lib_scene_set_hidden(actor->scene, false);
        setup_actor_helpers(actor);
        found->current = 1;
    }
}

/**
 * @brief Switch the actor back to its own model and release the others.
 * @param actor Actor to update.
 */
void release_alternative_models(FieldCharacterActor* actor)
{
    FieldAlternativeModelNode* node;
    LibListSentinel* next = actor->alternative_models.sentinel.next;

    for (;;)
    {
        if (at_list_end(&actor->alternative_models.sentinel, next))
        {
            break;
        }

        node = reinterpret_cast<FieldAlternativeModelNode*>(next);
        next = next->next;

        // The node deletes its model unless it's the current one.
        if (node->is_own_model && node->model)
        {
            actor->set_current_model(node->model, 1);
            node->current = 1;
        }
        else
        {
            node->current = 0;
        }

        lib_object_detach_owner(node);
        node->release();
    }
}

/**
 * @brief Load an alternative model for the actor; select_model shows it.
 * @param actor Actor to update.
 * @param key Resource key.
 */
void load_alternative_model(FieldCharacterActor* actor, u32 key)
{
    FieldAlternativeModelNode* node = new FieldAlternativeModelNode;

    if (node != 0)
    {
        void* resource = g_field_context_ref->context->archives->find_entry_data('CHAR', key, 0);

        if (resource != 0)
        {
            g_building_object = actor;
            node->build_model(resource, key);
            g_building_object = 0;
            actor->alternative_models.append_node(node, LibUpdateList::DEFAULT_NODE_KIND);
        }
    }
}

/**
 * @brief Unless TRACK_UPDATE_KEEP_MOTION_STEP is set, go back to standing still.
 * @param object Actor to reset.
 * @param flags TRACK_UPDATE_ bits.
 */
void reset_to_idle_step(FieldCharacterActor* object, u8 flags)
{
    if ((flags & TRACK_UPDATE_KEEP_MOTION_STEP) == 0)
    {
        object->motion_step = object->idle_step();
        object->move_state = MOVE_STATE_WALK;
    }
}

/**
 * @brief Switch the actor to MOVE_MODE_TRACK, remembering the mode it leaves, and stand still unless
 *        TRACK_UPDATE_KEEP_MOTION_STEP is set.
 * @param flags TRACK_UPDATE_ bits, kept while the track runs.
 * @param lean_scale How far the character leans into turns.
 */
void FieldCharacterActor::start_track_mode(u8 flags, float lean_scale)
{
    if (move_mode != MOVE_MODE_TRACK)
    {
        paused_move_mode = move_mode;
    }

    move_mode = MOVE_MODE_TRACK;
    track_finished = 0;
    this->track_update_flags = flags;
    this->lean_scale = lean_scale;

    if ((flags & TRACK_UPDATE_KEEP_MOTION_STEP) == 0)
    {
        motion_step = idle_step();
        move_state = MOVE_STATE_WALK;
    }
}

/**
 * @brief Get the head of the actor's look-at helper.
 * @param object Actor.
 * @return The head, or null when the actor has no look-at helper.
 */
FieldExtraMatrixTransform* get_look_at_head(FieldCharacterActor* object)
{
    if (object->look_at == 0)
    {
        return 0;
    }

    return object->look_at->head;
}

/**
 * @brief Play the end of the talking motion and go back to standing still.
 * @param actor Actor to update.
 */
void stop_talking(FieldAnimatedActor* actor)
{
    FieldStartAnimationCommand* command = new FieldStartAnimationCommand(actor->motion_set | (MOTION_TALK_END << 16), 1, 1.0f, 0.0f, -1.0f, 15.0f,
                                                                          STEP_REQUEST_STOP);
    actor->idle_commands->append_node(command, -1);

    start_queued_commands(actor->idle_commands, IDLE_START_ROOT_MOTION);
    actor->idle_start_flags = IDLE_START_ROOT_MOTION;
    actor->motion_step = actor->idle_step();

    if (actor->motion_list->current)
    {
        actor->motion_list->current->loop_count = 1;
    }

    actor->move_state = MOVE_STATE_WALK;
    actor->motion_list->flags |= MOTION_ROOT_MOTION;
}

/**
 * @brief Drop the actor's idle commands and start talking.
 * @param actor Actor to update.
 * @return One when it plays, zero while the actor has no motion or idle command list yet.
 */
s32 start_talking(FieldAnimatedActor* actor)
{
    if (!actor->motion_list || !actor->idle_commands)
    {
        return 0;
    }

    actor->idle_commands->release_nodes();
    actor->move_state = MOVE_STATE_TALKING;
    actor->motion_list->set_parameters(actor->motion_set | (MOTION_TALK_START << 16), MOTION_KEEP_ROOT_OFFSET | MOTION_REPEAT, 0.0f, 0.0f, 10.0f, 1.0f, -1.0f);
    actor->motion_list->flags &= ~MOTION_ROOT_MOTION;
    actor->motion_step = g_talk_step;
    return 1;
}

/**
 * @brief Start the actor and attach its wagons; a streamed one is only marked as not unloaded, since its update
 * loads it.
 * @return False when the base reload fails.
 */
bool FieldCharacterActor::reload()
{
    if (!is_streamed)
    {
        if (!FieldAnimatedActor::reload())
        {
            return false;
        }

        bind_wagons(0);
    }
    else
    {
        is_unloaded = 0;
        unload_pending = 0;
    }

    return true;
}

/**
 * @brief Run FieldAnimatedActor's copy and, when it succeeds, set up the actor's helpers.
 * @param other Actor to copy.
 * @return 1 when set up; otherwise 0.
 */
s32 FieldCharacterActor::copy_from(void* other)
{
    if (FieldAnimatedActor::copy_from(other) == 0)
    {
        return 0;
    }

    setup_actor_helpers(this);
    return 1;
}

/**
 * @brief Switch the actor to MOVE_MODE_PUSHED, unless it is in an event, and set its scaled push vector.
 * @param direction Push direction.
 */
void FieldCharacterActor::start_push(const FieldVec4B* direction)
{
    if (actor_flags & ACTOR_FLAG_IN_EVENT)
    {
        return;
    }

    if (move_mode != MOVE_MODE_PUSHED)
    {
        pushed_move_mode = move_mode;
        move_mode = MOVE_MODE_PUSHED;
    }

    pushed_distance = 0.0f;
    push_velocity.set(*direction);
    push_velocity *= PUSH_SPEED;
}

/**
 * @brief Test whether an actor can be pushed aside by other characters (ACTOR_FLAG_PUSHABLE).
 * @param actor Actor to test.
 * @return One when it can, otherwise zero.
 */
static inline s32 is_pushable(const FieldActor* actor)
{
    if (actor->actor_flags & ACTOR_FLAG_PUSHABLE)
    {
        return 1;
    }

    return 0;
}

// TODO: This fills FieldCharacterActor's vtable slot 0x60 (query_move, which returns s32), and
// FieldPlayerActor::query_move passes its result on unmasked, but only a u8 return matches here, so I think the
// original prototypes disagreed.
/**
 * @brief Move an actor towards a free spot: first try pushing the touched actor aside, then try the requested move
 *        and moves turned up to 50 degrees either way.
 * @param actor Actor receiver.
 * @param channel Actor's channel.
 * @param other Shape the actor is tested against.
 * @param position Actor position.
 * @param offset Requested move; only x and z are used.
 * @param out Receives the free move that was found.
 * @param target In: actor touched. Out: actor touched, or null.
 * @return Zero when blocked or when the touched actor was pushed, one when the move is free.
 */
u8 character_query_move(FieldCharacterActor* actor, FieldShapeChannel* channel, FieldShapeResource* other,
                            const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                            FieldActor** target)
{
    u8 blocked;
    LibVector4 saved[12];
    const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
    FieldActorContact hit = last;
    FieldVec4A point;
    u32 flags;
    FieldActor* pushed = *target;
    FieldObjectManager* list = static_cast<FieldObjectManager*>(actor->owner);

    if (pushed)
    {
        flags = pushed->type_flags;

        if ((flags & FIELD_TYPE_CHARACTER) && !(flags & FIELD_TYPE_PLAYER) && actor->move_mode != MOVE_MODE_WANDER)
        {
            u8 pushable = is_pushable(pushed);

            if (pushable && static_cast<FieldCharacterActor*>(*target)->move_mode != MOVE_MODE_PUSHED)
            {
                vu0_save_vf1_vf9(saved);
                FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(actor->velocity);
                float heading = atan2f(direction.z, direction.x);
                direction.w = 1.0f;
                lib_normalize4(&direction.x);
                direction *= 100.0f;
                float length = direction.x * direction.x + direction.z * direction.z;
                length = ee_sqrt_in_place(length);
                float turn;
                blocked = 1;

                for (s32 i = 0; i < 4; i++)
                {
                    switch (i)
                    {
                    case 0:
                        turn = QUARTER_PI;
                        break;
                    case 1:
                        turn = -QUARTER_PI;
                        break;
                    case 2:
                        turn = HALF_PI;
                        break;
                    case 3:
                        turn = -HALF_PI;
                        break;
                    }

                    float angle = heading + turn;

                    if (!(angle < TWO_PI))
                    {
                        angle -= TWO_PI;
                    }

                    if (angle < 0.0f)
                    {
                        angle += TWO_PI;
                    }

                    direction.x = length * lib_cosine(angle);
                    direction.z = length * lib_sine(angle);
                    point = *position;
                    point.x = position->x + direction.x;
                    point.y = position->y + direction.y;
                    point.z = position->z + direction.z;
                    point.w = position->w;
                    actor->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                    actor->transform->update_transform_matrix();
                    mark_transpose_current(actor->transform);
                    blocked = channel->test_resource(other);

                    if (!blocked)
                    {
                        FieldActor* found = actor;
                        blocked = list->find_overlapping_object(&found);

                        if (!blocked)
                        {
                            break;
                        }
                    }
                }

                vu0_restore_vf1_vf9(saved);

                if (!blocked)
                {
                    float angle = heading - turn;

                    if (!(angle < TWO_PI))
                    {
                        angle -= TWO_PI;
                    }

                    if (angle < 0.0f)
                    {
                        angle += TWO_PI;
                    }

                    direction.x = length * lib_cosine(angle);
                    direction.y = 0.0f;
                    direction.z = length * lib_sine_degree9(angle);
                    direction.w = 1.0f;
                    lib_normalize4(&direction.x);
                    FieldCharacterActor* other_actor = static_cast<FieldCharacterActor*>(*target);

                    if (!(other_actor->actor_flags & ACTOR_FLAG_IN_EVENT))
                    {
                        if (other_actor->move_mode != MOVE_MODE_PUSHED)
                        {
                            other_actor->pushed_move_mode = other_actor->move_mode;
                            other_actor->move_mode = MOVE_MODE_PUSHED;
                        }

                        other_actor->pushed_distance = 0.0f;
                        other_actor->push_velocity.set(direction);
                        other_actor->push_velocity *= PUSH_SPEED;
                    }

                    return 0;
                }
            }
        }
    }

    float heading;
    float length = offset->z * offset->z + offset->x * offset->x;

    if (length == 0.0f)
    {
        return 0;
    }

    length = ee_sqrt_in_place(length);

    if (!(length <= 30.0f))
    {
        return 0;
    }

    heading = atan2f(offset->z, offset->x);
    FieldVec4A move(0.0f, 0.0f, 0.0f, 1.0f);
    float step = 0.0f;

    while (step < MAX_DODGE_ANGLE)
    {
        step += DODGE_ANGLE_STEP;

        for (s32 side = 0; side < 2; side++)
        {
            float angle;

            if (side == 0)
            {
                angle = heading + step;

                if (!(angle <= TWO_PI))
                {
                    angle -= TWO_PI;
                }
            }
            else
            {
                angle = heading - step;

                if (angle < 0.0f)
                {
                    angle += TWO_PI;
                }
            }

            move.x = length * lib_cosine(angle);
            move.z = length * lib_sine(angle);
            float reach = move.x * move.x + move.z * move.z;

            if (ee_sqrt_in_place(reach) <= 30.0f)
            {
                vu0_save_vf1_vf9(saved);
                point.x = position->x + move.x;
                point.y = position->y + move.y;
                point.z = position->z + move.z;
                point.w = position->w;
                actor->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                actor->transform->update_transform_matrix();
                mark_transpose_current(actor->transform);
                g_shape_test_records = g_hit_shape_records;
                g_second_shape_test_records = other->data->prefix.records;
                blocked = shapes_touch(hit.owner, reinterpret_cast<FieldShapeDescriptor*>(other->data + 1));

                if (!blocked)
                {
                    blocked = channel->test_resource(other);

                    if (!blocked)
                    {
                        *out = move;
                        break;
                    }
                }

                vu0_restore_vf1_vf9(saved);
            }
        }

        if (!blocked)
        {
            break;
        }
    }

    if (blocked)
    {
        return 0;
    }

    *target = 0;
    blocked = 1;
    vu0_save_vf1_vf9(saved);

    if (channel->test_resource(other))
    {
        blocked = 0;
    }
    else
    {
        FieldActor* found = actor;

        if (list->find_overlapping_object(&found))
        {
            blocked = 0;
            *target = found;
        }
    }

    vu0_restore_vf1_vf9(saved);
    return blocked;
}

/**
 * @brief Launch an actor into the air unless it is already airborne.
 * @param object Actor to launch.
 * @param angle Angle from the way the actor faces, in radians; zero launches it straight ahead.
 * @param fall_speed Starting vertical speed.
 * @param forward_speed Speed along that angle. The player ignores both outside events, where the pad moves it.
 */
void launch_actor(FieldActor* object, float angle, float fall_speed, float forward_speed)
{
    s32 airborne = (object->actor_flags & ACTOR_FLAG_AIRBORNE) ? 1 : 0;

    if (!airborne)
    {
        object->fall_speed = fall_speed;
        object->forward_speed = forward_speed;
        object->launch_angle = angle;
        object->actor_flags |= ACTOR_FLAG_AIRBORNE;
    }
}

/**
 * @brief End the actor's event: clear ACTOR_FLAG_IN_EVENT, go back to the movement mode it had before the event, turn
 *        back to its pre-event rotation unless ACTOR_FLAG_NO_EVENT_TURN or ACTOR_FLAG_NO_TURN_BACK forbid it, and give it 15 ticks to turn.
 */
void FieldCharacterActor::end_event()
{
    actor_flags &= ~ACTOR_FLAG_IN_EVENT;
    move_mode = move_mode_before_event;

    if ((actor_flags & ACTOR_FLAG_NO_EVENT_TURN) == 0 && (actor_flags & ACTOR_FLAG_NO_TURN_BACK) == 0)
    {
        set_rotation_and_facing(&rotation_before_event, 0.25f);
    }

    turn_back_timer = 15.0f;
}

/**
 * @brief Start the talk event, remember the rotation and movement mode to go back to, and turn to the player
 * unless ACTOR_FLAG_NO_EVENT_TURN is set.
 */
void FieldCharacterActor::run_event_script()
{
    FieldActor::run_event_script();

    if (turn_back_timer == 0.0f)
    {
        rotation_before_event = rotation;
    }

    if (move_mode == MOVE_MODE_PUSHED)
    {
        move_mode_before_event = pushed_move_mode;
    }
    else
    {
        move_mode_before_event = move_mode;
    }

    move_mode = MOVE_MODE_NONE;

    if (!has_actor_flags(ACTOR_FLAG_NO_EVENT_TURN))
    {
        FieldVec4B direction = g_field_context_ref->context->player->position;
        direction -= reinterpret_cast<const FieldVec4B&>(position);
        direction.y = 0.0f;
        direction.w = 0.0f;
        face_direction(&direction, 0.25f);
        velocity = *reinterpret_cast<FieldVec4A*>(&direction);
    }
}

/**
 * @brief Release the character's reflection, if it has one.
 * @param actor Character actor.
 */
void field_character_release_reflection(FieldCharacterActor* actor)
{
    FieldReflectionObject* attached = actor->reflection;

    if (attached != 0)
    {
        attached->release();
        actor->reflection = 0;
    }
}

/** @brief Stand still, from the first motion step on. */
void FieldCharacterActor::play_idle_motion()
{
    FieldAnimatedActor::play_idle_motion();
    motion_step = idle_step();
    move_state = MOVE_STATE_WALK;
}

/**
 * @brief Set the movement state; MOVE_STATE_SCRIPTED also opens the eyes.
 * @param state Movement state.
 */
void FieldCharacterActor::set_character_move_state(s32 state)
{
    this->move_state = state;

    if (state == MOVE_STATE_SCRIPTED)
    {
        FieldActorEyes* eyes = this->eyes;

        if (eyes != 0)
        {
            if (eyes->morph != 0)
            {
                lib_morph_target_set_weight(eyes->morph, 0.0f);
            }

            if (eyes->cells != 0)
            {
                eyes->cells->frame = 0;
            }
        }
    }
}

/**
 * @brief Pass a mouth shape to the actor's mouth cells, or to its four mouth morphs when it has none.
 *
 * When the mouth opens or closes, or the hold timer has run out, the mouth takes the shape and the timer
 * restarts at a random 5 to 14. Without mouth cells, shape zero fades every mouth morph with a goal back to
 * zero; otherwise the morph numbered by the shape fades to the weight and the others fade out, over 5 frames.
 * @param mouth_shape Mouth shape, or zero for closed; nonzero also marks the actor as talking for 5 ticks.
 * @param weight Weight from 0 to 1 for the morph numbered by the shape.
 */
void FieldCharacterActor::set_mouth_shape(u8 mouth_shape, float weight)
{
    if (mouth_shape)
    {
        talk_timer = 5.0f;
    }

    if (mouth_cells)
    {
        if ((mouth_shape == 0 && mouth_cells->shape) || (mouth_shape != 0 && !mouth_cells->shape))
        {
            mouth_hold_timer = 0.0f;
        }

        if (mouth_hold_timer <= 0.0f)
        {
            mouth_cells->shape = mouth_shape;
            mouth_hold_timer = field_random_spread(10) + 5;
        }
    }
    else if (mouth_shape == 0)
    {
        for (s32 i = 0; i < FIELD_MOUTH_MORPH_COUNT; i++)
        {
            FieldMorphFade* slot = mouth_morphs[i];

            if (slot && slot->goal != 0.0f)
            {
                slot->start(0.0f, 5.0f);
            }
        }
    }
    else
    {
        float scaled = 100.0f * weight;

        for (s32 i = 0; i < FIELD_MOUTH_MORPH_COUNT; i++)
        {
            FieldMorphFade* slot = mouth_morphs[i];

            if (slot)
            {
                if (i + 1 != mouth_shape)
                {
                    if (slot->goal != 0.0f)
                    {
                        slot->start(0.0f, 5.0f);
                    }
                }
                else
                {
                    slot->start(scaled, 5.0f);
                }
            }
        }
    }
}

extern const char g_left_foot_name[];

extern const char g_right_foot_name[];

/**
 * @brief Make a foot wait for its next step, so it doesn't count as having just landed.
 * @param foot Foot to lift.
 */
static inline void lift_foot(FieldFootPlacement* foot)
{
    foot->just_lifted = foot->just_landed = 0;
    foot->lifted = foot->landed = 1;
    foot->ground_height = 0.0f;
}

/**
 * @brief Get the place of a kind's sounds among the step sounds of one ground.
 * @param kind Step sound kind, from 1.
 * @return Place, from 1.
 */
static inline u8 step_sound_column(u8 kind)
{
    if (kind > STEP_SOUND_KINDS)
    {
        kind = DEFAULT_STEP_SOUND_KIND;
    }

    switch (kind)
    {
    case 9:
        kind = 11;
        break;
    case 10:
        kind = 2;
        break;
    case 11:
        kind = 9;
        break;
    case 12:
        kind = 10;
        break;
    }

    return kind;
}

/**
 * @brief Update both feet, then play a step sound for each foot that has just touched down.
 * @return Whether a step sound was queued.
 */
bool FieldCharacterActor::update_footsteps()
{
    if (!left_foot || !right_foot)
    {
        return false;
    }

    s32 planted = move_state != MOVE_STATE_TALKING;
    left_foot->update(planted);
    right_foot->update(planted);

    if (!(footstep_delay <= 0.0f))
    {
        footstep_delay -= g_frame_ticks;
        lift_foot(left_foot);
        lift_foot(right_foot);
        return false;
    }

    s32 id;

    if (step_sound == -1)
    {
        u8 kind = step_sound_kind;

        if (kind == 0)
        {
            return false;
        }

        kind = step_sound_column(kind);

        if (has_actor_flags(ACTOR_FLAG_ON_EDGE) && !has_actor_flags(ACTOR_FLAG_EDGE_CLIMBING))
        {
            u8 step = step_sound_bank >= EDGE_STEP_SOUND_BANKS ? 0 : step_sound_bank;

            id = (u8)(kind - 1) + step * EDGE_STEP_SOUNDS_PER_BANK + FIRST_EDGE_STEP_SOUND;
        }
        else
        {
            u8 step = step_ground_kind >= STEP_GROUND_KINDS ? 0 : step_ground_kind;

            id = step * STEP_SOUNDS_PER_GROUND + (u8)(kind - 1) * 2 + FIRST_STEP_SOUND;
        }

        if (move_state != MOVE_STATE_WALK && move_state != MOVE_STATE_WALK_UPHILL)
        {
            id++;
        }
    }
    else
    {
        id = step_sound;
    }

    s32 volume = resident_random_range(MIN_STEP_VOLUME, MAX_STEP_VOLUME);
    s32 pitch = resident_random_range(-STEP_PITCH_SPREAD, STEP_PITCH_SPREAD);
    bool played = false;

    if (left_foot->just_landed)
    {
        FieldSoundObject* sound = new (0) FieldSoundObject;

        if (sound)
        {
            setup_object_sound(sound, -1, this,
                          g_left_foot_name, id, volume, pitch, 0);
            g_field_context_ref->context->sounds->append_node(sound, -1);
            played = true;
        }
    }

    if (right_foot->just_landed)
    {
        FieldSoundObject* sound = new (0) FieldSoundObject;

        if (sound)
        {
            setup_object_sound(sound, -1, this,
                          g_right_foot_name, id, volume, pitch, 0);
            g_field_context_ref->context->sounds->append_node(sound, -1);
            played = true;
        }
    }

    step_ground_kind = g_field_context_ref->context->loader->step_ground_kind;
    return played;
}

/**
 * @brief Give the actor a reflection when it has a scene, the map is outside 699 to 801 and has mirrors.
 * @param actor Character actor.
 */
void field_character_create_reflection(FieldCharacterActor* actor)
{
    FieldLoader* field = g_field_context_ref->context->loader;
    s32 map = field->map_index;

    if ((map < 699 || map > 801) && actor->reflection == 0 && actor->scene != 0)
    {
        FieldShapedObject* current = static_cast<FieldShapedObject*>(field->current_object);

        if (current != 0 && current->shape_channel != 0 && static_cast<FieldMapShapeChannel*>(current->shape_channel)->mirror_nodes.node_count != 0)
        {
            if (actor->reflection == 0)
            {
                actor->reflection = new (0) FieldReflectionObject;
            }

            actor->reflection->build_items(actor);
        }
    }
}

extern const char g_left_toe_name[];
extern const char g_left_step_name[];
extern const char g_right_toe_name[];
extern const char g_right_step_name[];
extern const char g_door_entry_name[];
extern const char g_scroll_model_name_i[];
extern const char g_scroll_model_name_k[];
extern const char g_scroll_model_name_o[];
extern const char g_scroll_pair_model_name_1[];
extern const char g_scroll_pair_model_name_2[];
extern const char g_color_pulse_model_name[];

/** Look-at helper an actor allocates for its look_at. */
class FieldLookAt : public FieldLookAtState
{
    public:
        static void* operator new(u32 size);

        /**
         * @brief Reset the helper and bind it to an actor.
         * @param actor Actor to bind.
         */
        FieldLookAt(FieldCharacterActor* actor)
        {
            reset_look_at();
            bind_to_actor(actor);
        }
};

/** Mouth cells an actor allocates for itself. */
class FieldMouthState : public FieldMouthCells
{
    public:
        /** @brief Start with no channel, a zero timer and every counter clear. */
        FieldMouthState()
        {
            channel = 0;
            shape = 0;
            row = 0;
            shown_shape = 0;
            stage = 0;
            timer = 0.0f;
            holding = 0;
        }
};

/**
 * @brief Find a model's render channel by its key and type.
 * @param model Model to search.
 * @param key Key the model's data gives the channel.
 * @param type LibRenderChannelTypes value.
 * @return Channel, or null.
 */
static inline LibRenderChannel* find_model_channel(LibModel* model, u32 key, u8 type)
{
    LibListReceiver* channels = model->get_render_channels();
    LibListSentinel* node = &channels->sentinel;

    for (;;)
    {
        node = node->next;

        if (&channels->sentinel == node)
        {
            break;
        }

        LibRenderChannel* channel = static_cast<LibRenderChannel*>(node);

        if (channel->channel_key == key && channel->channel_type == type)
        {
            return channel;
        }
    }

    return 0;
}

/**
 * @brief Find the first render channel with a key and type on any of an actor's models.
 * @param actor Actor whose models to search.
 * @param key Key the model's data gives the channel.
 * @param type LibRenderChannelTypes value.
 * @return Channel, or null.
 */
static inline LibRenderChannel* find_actor_channel(FieldCharacterActor* actor, u32 key, u8 type)
{
    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(actor->scene, 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(actor->scene, model)))
    {
        LibRenderChannel* channel = find_model_channel(model, key, type);

        if (channel)
        {
            return channel;
        }
    }

    return 0;
}

// TODO: Only matches at optimization level 4 with two levels of inlining; I don't know what the rest of the file does
// differently.
#pragma push
#pragma inline_depth(2)
#pragma optimization_level 4
/**
 * @brief Set up an actor's feet, look-at helper, eyes, morph fades, mouth cells and model effect from its
 * models.
 * @param actor Actor to set up.
 */
void setup_actor_helpers(FieldCharacterActor* actor)
{
    release_actor_helpers(actor, 0);
    float base = actor->query_ground_height();
    actor->unk550 = base;
    actor->unk54c = base;
    actor->previous_ground_ahead = base;
    actor->ground_ahead = base;
    actor->ground_height = base;
    actor->slope = 0.0f;
    actor->previous_slope = 0.0f;

    if (!actor->left_foot)
    {
        actor->left_foot = new (0) FieldFootPlacement(actor, g_left_foot_name, g_left_toe_name, g_left_step_name);
    }

    if (!actor->right_foot)
    {
        actor->right_foot = new (0) FieldFootPlacement(actor, g_right_foot_name, g_right_toe_name, g_right_step_name);
    }

    if (!actor->look_at)
    {
        actor->look_at = new FieldLookAt(actor);

        if (!actor->look_at)
        {
            return;
        }

        actor->look_at->apply_look_at_settings(0, 0, 0, 0.0f, 1.0f, 1.0f);
    }
    else
    {
        actor->look_at->bind_to_actor(actor);
    }

    FieldActorEyes* eyes = static_cast<FieldActorEyes*>(operator new(sizeof(FieldActorEyes), 0));

    if (eyes)
    {
        eyes = eyes->init_for_actor(actor);
    }

    actor->eyes = eyes;

    if (!actor->eyes)
    {
        return;
    }

    LibModel* face_model = 0;

    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(actor->scene, 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(actor->scene, model)))
    {
        if (!face_model)
        {
            LibResourceBuffer* resource = model->resource;
            LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));

            if (mesh->unk54 & 4)
            {
                face_model = model;
            }
        }

        LibListSentinel* end = &model->children.sentinel;

        for (LibListSentinel* node = model->children.sentinel.next; !at_list_end(end, node); node = node->next)
        {
            switch (static_cast<LibListObject*>(node)->object_kind)
            {
            case LIB_MODEL_ENTRY_MORPH:
            {
                LibMorphTarget* morph = static_cast<LibMorphTarget*>(static_cast<LibListObject*>(node));
                s32 index = morph->shape->id;

                switch (index)
                {
                case FACE_MORPH_EYELIDS:
                    actor->eyes->morph = morph;
                    break;
                case FACE_MORPH_FIRST_MOUTH ... FACE_MORPH_LAST_MOUTH:
                {
                    FieldMorphFade** fade = &actor->mouth_morphs[index - FACE_MORPH_FIRST_MOUTH];
                    delete *fade;
                    *fade = 0;
                    *fade = new (0) FieldMouthMorphFade;
                    (*fade)->target = morph;
                    break;
                }
                case FACE_MORPH_FIRST_EXPRESSION ... FACE_MORPH_LAST_EXPRESSION:
                {
                    FieldMorphFade** fade = &actor->expression_morphs[index - FACE_MORPH_FIRST_EXPRESSION];
                    delete *fade;
                    *fade = 0;
                    *fade = new (0) FieldMorphFade;
                    (*fade)->target = morph;
                    break;
                }
                }

                break;
            }
            case LIB_MODEL_ENTRY_UV_OFFSET:
                actor->eyes->uv_offset = static_cast<LibUvOffsetEntry*>(node);
                break;
            }
        }
    }

    if (!actor->eyes->morph)
    {
        LibRenderChannel* cells = find_actor_channel(actor, FACE_CHANNEL_EYELIDS, LIB_CHANNEL_IMAGE_SEQUENCE);

        if (cells)
        {
            FieldActorEyes* state = actor->eyes;
            state->cells = static_cast<LibImageSequenceChannel*>(cells);
            state->blink_timer = 10.0f;
            state->eye_channel_kind = FACE_CHANNEL_EYELIDS;
            state->eye_row = 0;
        }
        else
        {
            cells = find_actor_channel(actor, FACE_CHANNEL_EYE_2, LIB_CHANNEL_IMAGE_SEQUENCE);

            if (cells)
            {
                FieldActorEyes* state = actor->eyes;
                state->cells = static_cast<LibImageSequenceChannel*>(cells);
                state->blink_timer = 10.0f;
                state->eye_channel_kind = FACE_CHANNEL_EYE_2;
                state->eye_row = 0;
            }
        }
    }

    LibRenderChannel* gaze_cells = find_actor_channel(actor, FACE_CHANNEL_EYE_1, LIB_CHANNEL_IMAGE_SEQUENCE);
    FieldActorEyes* state = actor->eyes;
    state->gaze_cells = static_cast<LibImageSequenceChannel*>(gaze_cells);
    state->gaze_cell = 0;

    if (!actor->eyes->uv_offset)
    {
        LibRenderChannel* eye1 = find_actor_channel(actor, FACE_CHANNEL_EYE_1, LIB_CHANNEL_TEXTURE_SCROLL);
        LibRenderChannel* eye2 = find_actor_channel(actor, FACE_CHANNEL_EYE_2, LIB_CHANNEL_TEXTURE_SCROLL);
        state = actor->eyes;
        state->eye2_scroll = static_cast<LibTextureScrollChannel*>(eye2);
        state->eye1_scroll = static_cast<LibTextureScrollChannel*>(eye1);
    }

    actor->eyes->model = face_model;

    if (!actor->mouth_morphs[0] && !actor->mouth_morphs[1] && !actor->mouth_morphs[2] && !actor->mouth_morphs[3])
    {
        actor->mouth_cells = new (0) FieldMouthState;

        if (!actor->mouth_cells)
        {
            return;
        }

        LibRenderChannel* cells;

        if ((cells = find_actor_channel(actor, FACE_CHANNEL_MOUTH_FLAP, LIB_CHANNEL_IMAGE_SEQUENCE)))
        {
            FieldMouthCells* mouth = actor->mouth_cells;
            mouth->channel = static_cast<LibImageSequenceChannel*>(cells);
            mouth->mode = FACE_CHANNEL_MOUTH_FLAP;
        }
        else if ((cells = find_actor_channel(actor, FACE_CHANNEL_MOUTH_4_SHAPES, LIB_CHANNEL_IMAGE_SEQUENCE)))
        {
            FieldMouthCells* mouth = actor->mouth_cells;
            mouth->channel = static_cast<LibImageSequenceChannel*>(cells);
            mouth->mode = FACE_CHANNEL_MOUTH_4_SHAPES;
        }
        else if ((cells = find_actor_channel(actor, FACE_CHANNEL_MOUTH_5_SHAPES, LIB_CHANNEL_IMAGE_SEQUENCE)))
        {
            FieldMouthCells* mouth = actor->mouth_cells;
            mouth->channel = static_cast<LibImageSequenceChannel*>(cells);
            mouth->mode = FACE_CHANNEL_MOUTH_5_SHAPES;
        }
        else if ((cells = find_actor_channel(actor, FACE_CHANNEL_MOUTH_STEPPED, LIB_CHANNEL_IMAGE_SEQUENCE)))
        {
            FieldMouthCells* mouth = actor->mouth_cells;
            mouth->channel = static_cast<LibImageSequenceChannel*>(cells);
            mouth->mode = FACE_CHANNEL_MOUTH_STEPPED;
        }
    }

    field_character_create_reflection(actor);
    actor->door_entry = actor->scene ? lib_find_named_entry(actor->scene, g_door_entry_name) : 0;

    if (!actor->model_effect)
    {
        LibRenderChannel* target = 0;
        float cycle;
        LibModel* model;

        if ((model = static_cast<LibModel*>(lib_find_named_entry(actor->scene, g_scroll_model_name_i))))
        {
            target = find_model_channel(model, 0x100, LIB_CHANNEL_TEXTURE_SCROLL);
            cycle = 250.0f;
        }
        else if ((model = static_cast<LibModel*>(lib_find_named_entry(actor->scene, g_scroll_model_name_k))))
        {
            target = find_model_channel(model, 0x101, LIB_CHANNEL_TEXTURE_SCROLL);
            cycle = 150.0f;
        }
        else
        {
            model = static_cast<LibModel*>(lib_find_named_entry(actor->scene, g_scroll_model_name_o));

            if (model)
            {
                target = find_model_channel(model, 0x102, LIB_CHANNEL_TEXTURE_SCROLL);
                cycle = 250.0f;
            }
        }

        if (target)
        {
            actor->model_effect = new (0) FieldScrollEffect;
            FieldScrollEffect* effect = static_cast<FieldScrollEffect*>(actor->model_effect);
            effect->target = static_cast<LibTextureScrollChannel*>(target);
            effect->cycle = cycle;
            effect->speed = 128.0f / cycle;
        }
    }

    if (!actor->model_effect)
    {
        LibRenderChannel* targets[4];

        for (s32 i = 0; i < 4; i++)
        {
            targets[i] = 0;
        }

        LibModel* model = static_cast<LibModel*>(lib_find_named_entry(actor->scene, g_scroll_pair_model_name_1));

        if (model)
        {
            targets[0] = find_model_channel(model, 0x100, LIB_CHANNEL_TEXTURE_SCROLL);
            targets[1] = find_model_channel(model, 0x101, LIB_CHANNEL_TEXTURE_SCROLL);
        }

        model = static_cast<LibModel*>(lib_find_named_entry(actor->scene, g_scroll_pair_model_name_2));

        if (model)
        {
            targets[2] = find_model_channel(model, 0x100, LIB_CHANNEL_TEXTURE_SCROLL);
            targets[3] = find_model_channel(model, 0x101, LIB_CHANNEL_TEXTURE_SCROLL);
        }

        if (targets[0] || targets[1] || targets[2] || targets[3])
        {
            actor->model_effect = new (0) FieldScrollPairEffect;
            FieldScrollPairEffect* effect = static_cast<FieldScrollPairEffect*>(actor->model_effect);

            for (s32 i = 0; i < 4; i++)
            {
                effect->targets[i] = static_cast<LibTextureScrollChannel*>(targets[i]);
            }
        }
    }

    if (!actor->model_effect)
    {
        LibModel* model = static_cast<LibModel*>(lib_find_named_entry(actor->scene, g_color_pulse_model_name));

        if (model)
        {
            LibRenderChannel* glow = find_model_channel(model, 0, LIB_CHANNEL_PALETTE_BLEND);
            actor->model_effect = new (0) FieldColorPulseEffect;
            FieldColorPulseEffect* effect = static_cast<FieldColorPulseEffect*>(actor->model_effect);
            effect->model = model;
            effect->glow = static_cast<LibPaletteBlendChannel*>(glow);
        }
    }
}
#pragma pop

/**
 * @brief Reset the look-at helper to its defaults.
 */
void FieldLookAtState::reset_look_at()
{
    head = 0;
    spine = 0;
    target_id = 0;
    mode = 1;
    flags = 0;
    gesture_offset = 0.0f;
    gesture_time = 0.0f;
    turn_speed = 1.0f;
    gesture_speed = 1.0f;
    tracking = 0;
    shake_rising = 0;
    shake_falling = 0;
    max_distance = 500.0f;
    head_angles.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    spine_angles.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look_direction.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    target_object = 0;
}

/**
 * @brief Load the actor's own model and its alternative ones, set up its helpers and attach it to the field root.
 * @param key Resource key of its own model.
 * @return 1 on success, 0 when the base load fails or there is no memory for its own model's node.
 */
s32 FieldCharacterActor::load_resource(s32 key)
{
    if (!FieldAnimatedActor::load_resource(key))
    {
        return 0;
    }

    FieldAlternativeModelNode* found = 0;
    LibListSentinel* node = &alternative_models.sentinel;

    for (;;)
    {
        node = node->next;

        if (&alternative_models.sentinel == node)
        {
            break;
        }

        FieldAlternativeModelNode* shape = reinterpret_cast<FieldAlternativeModelNode*>(node);

        if (shape->is_own_model)
        {
            found = shape;
        }
        else
        {
            void* resource = g_field_context_ref->context->archives->find_entry_data('CHAR', shape->key, 0);

            if (resource != 0)
            {
                g_building_object = this;
                shape->build_model(resource, shape->key);
                g_building_object = 0;
            }
        }
    }

    if (found == 0)
    {
        found = new FieldAlternativeModelNode;

        if (found == 0)
        {
            return 0;
        }

        alternative_models.append_node(found, -1);
    }

    LibScene* model = scene;
    found->is_own_model = 1;
    found->model = model;
    found->current = 1;
    setup_actor_helpers(this);

    if (transform)
    {
        FieldObjectManager* root = g_field_context_ref->context->object_manager;

        if (root != 0)
        {
            transform->parent_transform = &root->root_transform;
        }
    }

    return 1;
}

/**
 * @brief Take the base ground height, then track the ground ahead of the actor and the slope towards it.
 * @return Ground height.
 */
float FieldCharacterActor::query_ground_height()
{
    ground_height = FieldActor::query_ground_height();

    if (has_actor_flags(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_FLYING))
    {
        if (position.y < ground_height)
        {
            ground_height = position.y;
        }

        ground_ahead = ground_height;
        previous_ground_ahead = ground_height;
    }
    else
    {
        previous_ground_ahead = ground_ahead;
        FieldVec4B ahead(0.0f, 0.0f, 5.0f, 1.0f);
        LibMatrix44Value rotation_matrix = lib_quaternion_to_scaled_matrix(reinterpret_cast<const FieldVec4B&>(rotation));
        lib_transform_vector(&rotation_matrix, &ahead, &ahead);
        ahead.x += position.x;
        ahead.z += position.z;
        ahead.y = ground_height;
        FieldLoader* scene = g_field_context_ref->context->loader;
        g_shape_test_mask = actor_kind == ACTOR_KIND_PLAYER ? SHAPE_MASK_PLAYER : SHAPE_MASK_NON_PLAYER;
        g_second_shape_test_mask = SHAPE_MASK_ALL;
        ground_ahead = scene->ground_height_at(&ahead, 0);
        previous_slope = slope;
        slope = atan2f(ground_height - ground_ahead, 5.0f);
    }

    return ground_height;
}

/**
 * @brief Get the actor's height.
 * @param actor Actor to read.
 * @return Height.
 */
static inline float actor_height(const FieldCharacterActor* actor)
{
    return actor->height;
}

/**
 * @brief Steer the actor towards a target, turning away from walls in front of it.
 * @param target Target position.
 * @param reset Nonzero clears the steering state and the output.
 * @param out Receives the velocity.
 * @param direction Direction to use instead of the one towards the target, or null.
 * @return Zero when the actor or the map has no shapes to test, otherwise one.
 */
s32 FieldCharacterActor::steer_towards(const FieldVec4A* target, bool reset, FieldVec4B* out, const FieldVec4A* direction)
{
    FieldVec4B result(0.0f, 0.0f, 0.0f, 0.0f);

    if (reset)
    {
        actor_flags &= ~ACTOR_FLAG_STEERING;
        steer_blocked = 0;
        const FieldVec4A* zero = &FieldVec4A(0.0f);
        out->set(*zero);
    }
    else
    {
        FieldVec4B offset;

        if (direction)
        {
            offset.set(*direction);
        }
        else
        {
            offset = reinterpret_cast<const FieldVec4B&>(*target) - reinterpret_cast<const FieldVec4B&>(position);
        }

        if (field_motion_flag(this, ACTOR_FLAG_NO_COLLISION))
        {
            offset.w = 1.0f;
            lib_normalize4(&offset.x);
            result.set(offset);
        }
        else
        {
            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            actor_flags |= ACTOR_FLAG_STEERING;

            if (!steer_blocked)
            {
                steer_heading = atan2f(offset.z, offset.x);
                steer_offset = 0.0f;
                steer_hold = STEER_HOLD_UPDATES;
            }

            g_shape_test_mask = SHAPE_MASK_NON_PLAYER;
            g_second_shape_test_mask = SHAPE_MASK_ALL;
            FieldVec4B side(0.0f, 0.0f, 0.0f, 0.0f);
            FieldVec4B ahead(0.0f, 0.0f, 0.0f, 0.0f);
            float angle = steer_heading + steer_offset;

            if (angle < -PI)
            {
                angle += TWO_PI;
            }

            if (angle >= PI)
            {
                angle -= TWO_PI;
            }

            if (!shape_channel)
            {
                return 0;
            }

            float reach = STEER_SIDE_RADII * static_cast<FieldBoundShapeChannel*>(shape_channel)->volume.spheres[0].w;
            side.x = reach * lib_cosine_degree9(HALF_PI + angle);
            side.z = reach * lib_sine_degree9(HALF_PI + angle);
            float step = STEER_LOOK_AHEAD_PER_HOLD * steer_hold;
            ahead.x = step * lib_cosine_degree9(angle);
            ahead.z = step * lib_sine_degree9(angle);
            FieldActor* current = static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object);

            if (!current)
            {
                return 0;
            }

            FieldShapeResource* shape = current->shape_channel->get_shape();

            if (!shape)
            {
                return 0;
            }

            FieldListLinks* list = g_field_context_ref->context->object_manager->list_head();
            FieldVec4B from;
            FieldVec4B to;
            from = reinterpret_cast<const FieldVec4B&>(position) + side;
            from.y -= STEER_LOW_TEST_HEIGHT;
            to = from + ahead;
            u8 hit = collision_hits_segment(shape, &from, &to);
            hit |= list->test_listed_shapes(this, &from, &to);
            from.y -= STEER_HIGH_TEST_SHARE * actor_height(this);
            to.y -= STEER_HIGH_TEST_SHARE * actor_height(this);
            hit |= collision_hits_segment(shape, &from, &to);
            hit |= list->test_listed_shapes(this, &from, &to);
            from = reinterpret_cast<const FieldVec4B&>(position) - side;
            from.y -= STEER_LOW_TEST_HEIGHT;
            to = from + ahead;
            hit |= collision_hits_segment(shape, &from, &to);
            hit |= list->test_listed_shapes(this, &from, &to);
            from.y -= STEER_HIGH_TEST_SHARE * actor_height(this);
            to.y -= STEER_HIGH_TEST_SHARE * actor_height(this);
            hit |= collision_hits_segment(shape, &from, &to);
            hit |= list->test_listed_shapes(this, &from, &to);

            if (hit)
            {
                steer_blocked = 1;
                steer_hold--;

                if (steer_hold <= 0)
                {
                    steer_hold = STEER_HOLD_UPDATES;

                    if (steer_offset == 0.0f)
                    {
                        steer_offset += STEER_TURN_STEP;
                    }
                    else if (steer_offset > 0.0f)
                    {
                        steer_offset = -steer_offset;
                    }
                    else if ((steer_offset = STEER_TURN_STEP + -1.0f * steer_offset) > PI)
                    {
                        actor_flags &= ~ACTOR_FLAG_STEERING;
                        steer_blocked = 0;
                    }
                }

                result.set(velocity);
                result.w = 1.0f;
                lib_normalize4(&result.x);
                result *= move_speed;
            }
            else
            {
                float heading = atan2f(offset.z, offset.x);
                float difference = heading - angle;

                if (difference > PI)
                {
                    angle += TWO_PI;
                    difference = heading - angle;
                }

                if (difference < -PI)
                {
                    angle -= TWO_PI;
                    difference = heading - angle;
                }

                if (difference < STEER_TURN_STEP && difference > -STEER_TURN_STEP)
                {
                    steer_heading = heading;
                    steer_blocked = 0;
                }
                else if (difference >= 0.0f)
                {
                    steer_heading = STEER_TURN_STEP + angle;
                }
                else
                {
                    steer_heading = angle - STEER_TURN_STEP;
                }

                steer_offset = 0;
                steer_hold = STEER_HOLD_UPDATES;
                float scale = 1.0f;

                if (distance > CATCH_UP_DISTANCE)
                {
                    scale += (distance - CATCH_UP_DISTANCE) / CATCH_UP_RANGE;

                    if (scale > MAX_CATCH_UP_SCALE)
                    {
                        scale = MAX_CATCH_UP_SCALE;
                    }
                }

                float speed = move_speed * scale;
                result.x = lib_cosine_degree9(angle);
                result.y = 0.0f;
                result.z = lib_sine_degree9(angle);
                result.w = 1.0f;
                lib_normalize4(&result.x);
                result *= speed;
            }
        }
    }

    out->set(result);
    return 1;
}

/**
 * @brief Start a movement step from the actor's position with no motion.
 * @param actor Actor to update.
 */
static inline void start_motion_step(FieldCharacterActor* actor)
{
    actor->previous_position = actor->position;
    const FieldVec4A* unit = &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    actor->correction = *unit;
}

/**
 * @brief Get the actor's collision radius.
 * @param actor Actor to read.
 * @return Radius.
 */
static inline float actor_radius(const FieldActor* actor)
{
    return actor->radius;
}

/**
 * @brief Multiply two matrices.
 * @param left Left matrix.
 * @param right Right matrix.
 * @return left times right.
 */
static inline LibMatrix44Value operator*(const LibMatrix44Value& left, const LibMatrix44Value& right)
{
    return lib_multiply_matrices(left, right);
}

/**
 * @brief Count a timer down to zero.
 * @param timer Timer to change.
 */
static inline void count_down(float& timer)
{
    timer -= field_frame_ticks();

    if (timer <= 0.0f)
    {
        timer = 0.0f;
    }
}

/**
 * @brief Take the height out of a move, unless the actor flies.
 * @param actor Actor that moves.
 * @param move Move to change.
 */
static inline void keep_level(const FieldCharacterActor* actor, FieldVec4B& move)
{
    if (!field_motion_flag(actor, ACTOR_FLAG_FLYING))
    {
        move.y = 0.0f;
    }
}

/**
 * @brief Start waiting once the actor reaches its wander target, or after a second of getting nowhere.
 * @param distance Distance left to the target.
 * @param speed Distance the actor moved this frame.
 */
inline void FieldCharacterActor::update_wander_wait(float distance, float speed)
{
    if (distance <= speed && !(actor_flags & (ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP)))
    {
        wander_target.w = resident_random_range(0, WANDER_WAIT_TICKS);
    }
    else if (speed == 0.0f || (actor_flags & ACTOR_FLAG_HIT_MAP))
    {
        wander_target.w -= field_frame_ticks();

        if (wander_target.w < -WANDER_STUCK_TICKS)
        {
            if (type_flags & FIELD_TYPE_ENEMY)
            {
                wander_target.w = resident_random_range(0, ENEMY_WANDER_WAIT_TICKS);
            }
            else
            {
                wander_target.w = resident_random_range(0, WANDER_WAIT_TICKS);
            }
        }
    }
}

/**
 * @brief Pick a random distance to either side of the wander centre.
 * @return Distance from minus the wander radius up to the radius.
 */
inline float FieldCharacterActor::random_wander_offset()
{
    return 2.0f * wander_center.w * (field_random() & 0xFFFF) / 65536.0f - wander_center.w;
}

/** @brief Pick a random place in the wander area to go to. */
inline void FieldCharacterActor::pick_wander_target()
{
    wander_target.x = wander_center.x + random_wander_offset();

    if (wander_height)
    {
        wander_target.y = wander_center.y - wander_height * (field_random() & 0xFFFF) / 65536.0f;
    }
    else
    {
        wander_target.y = wander_center.y + random_wander_offset();
    }

    wander_target.z = wander_center.z + random_wander_offset();

    if (field_motion_flag(this, ACTOR_FLAG_FLYING))
    {
        float ground =
            wander_ground_offset + g_field_context_ref->context->loader->ground_height_at(&wander_target, 0);

        if (ground < wander_target.y)
        {
            wander_target.y = ground;
        }
    }
}

/** @brief Move the transform back to the actor after testing another place with it. */
inline void FieldCharacterActor::restore_transform()
{
    transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
    transform->update_transform_matrix();
}

/**
 * @brief Make a move the actor's facing and velocity.
 * @param move Move to face along.
 */
inline void FieldCharacterActor::face_along(const FieldVec4B& move)
{
    reinterpret_cast<FieldVec4B&>(facing).set(move);
    reinterpret_cast<FieldVec4B&>(velocity).set(move);
}

/** @brief Go back to the movement mode the actor had before it was pushed. */
inline void FieldCharacterActor::end_push()
{
    if (move_mode == MOVE_MODE_PUSHED)
    {
        move_mode = pushed_move_mode;
    }

    pushed_distance = 0.0f;
}

/** @brief Advance the eyes, the expression and the mouth by a frame. */
inline void FieldCharacterActor::update_face()
{
    if (eyes)
    {
        eyes->advance_frame();
    }

    for (s32 i = 0; i < FIELD_EXPRESSION_MORPH_COUNT; i++)
    {
        if (expression_morphs[i])
        {
            expression_morphs[i]->update();
        }
    }

    for (s32 i = 0; i < FIELD_MOUTH_MORPH_COUNT; i++)
    {
        if (mouth_morphs[i])
        {
            mouth_morphs[i]->update();
        }
    }

    if (mouth_cells)
    {
        mouth_cells->apply_mouth_cell();
    }
}

/**
 * @brief Work out the actor's move for this frame from its movement mode, then update its face and attached objects.
 */
void FieldCharacterActor::step_motion()
{
    if (is_streamed && (!load_requested || !load_finished))
    {
        return;
    }

    start_motion_step(this);
    FieldVec4B velocity(0.0f, 0.0f, 0.0f, 1.0f);

    if (!is_active() || g_field_context_ref->context->state_flags.menu_open || field_event_skip_prompt_open(g_field_context_ref) || field_frame_ticks() == 0.0f)
    {
        move_by_velocity(velocity, 0);
        reinterpret_cast<FieldVec4B&>(displacement).set(velocity);
        reinterpret_cast<FieldVec4B&>(correction).set(velocity);
        return;
    }

    if (field_motion_flag(this, ACTOR_FLAG_AIRBORNE))
    {
        FieldVec4B forward(0.0f, 0.0f, 0.0f, 0.0f);
        forward.z = forward_speed;
        float cosine = lib_cosine(launch_angle);
        float sine = lib_sine(launch_angle);
        FieldVec4B launch_direction(-sine, 0.0f, cosine, 1.0f);
        FieldVec4B angles(0.0f, 0.0f, 0.0f, 0.0f);
        lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&launch_direction), 0.0f);
        FieldVec4B quaternion;
        lib_quaternion_from_euler(&quaternion, &angles.x);
        LibMatrix44Value matrix = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(rotation)) * lib_quaternion_to_matrix(quaternion);
        lib_transform_vector(&matrix, &forward, &forward);
        reinterpret_cast<FieldVec4B&>(correction).set(forward);
        reinterpret_cast<FieldVec4B&>(correction) -= reinterpret_cast<const FieldVec4B&>(displacement);
        move_by_velocity(velocity, 0);
    }
    else
    {
        bool moving = true;

        switch (move_mode)
        {
        case MOVE_MODE_WANDER:
        {
            if (wander_target.w == 0.0f)
            {
                pick_wander_target();

                if (shape_channel)
                {
                    FieldVec4B ahead = wander_target - reinterpret_cast<const FieldVec4B&>(this->position);
                    ahead.w = 1.0f;
                    lib_normalize4(&ahead.x);
                    ahead = ahead * (WANDER_TEST_RADII * actor_radius(this)) + reinterpret_cast<const FieldVec4B&>(this->position);
                    transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&ahead));
                    transform->update_transform_matrix();
                    mark_transpose_current(transform);
                    FieldShapeChannel* channel = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object)->shape_channel;

                    if (channel && channel->test_resource(shape_channel->get_shape()))
                    {
                        restore_transform();
                        break;
                    }

                    FieldObjectManager* list = static_cast<FieldObjectManager*>(owner);
                    FieldActor* found = this;

                    if (list->find_overlapping_object(&found))
                    {
                        restore_transform();
                        break;
                    }

                    restore_transform();
                    wander_target.w = -1.0f;
                }
            }
            else if (wander_target.w > 0.0f)
            {
                count_down(wander_target.w);

                break;
            }

            velocity.x = wander_target.x - this->position.x;
            velocity.y = wander_target.y - this->position.y;
            velocity.z = wander_target.z - this->position.z;
            velocity.w = wander_target.w;

            keep_level(this, velocity);

            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity));
            float speed = field_vector_length(displacement);

            update_wander_wait(distance, speed);

            velocity.w = 1.0f;
            lib_normalize4(&velocity.x);
            velocity *= move_speed;
            velocity.w = 1.0f;
            break;
        }

        case MOVE_MODE_FOLLOW:
        {
            FieldObject* leader = reinterpret_cast<FieldObject*>(
                g_field_context_ref->context->object_manager->find_object_by_id(follow_target_id, FIELD_TYPE_CHARACTER));

            if (!leader)
            {
                break;
            }

            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(leader->position);
            offset -= home_position;

            keep_level(this, offset);

            float leader_from_home = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            const FieldVec4A* position = &leader->position;
            offset.set(*position);
            LibMatrix44Value matrix;
            quaternion_matrix(&matrix, &leader->rotation);
            FieldVec4B place;
            lib_transform_vector(&matrix, &formation_offset, &place);
            offset = offset + place - reinterpret_cast<const FieldVec4B&>(this->position);

            keep_level(this, offset);

            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            bool reset = (follow_home_range != 0.0f && leader_from_home > follow_home_range) || distance < follow_min_distance || distance < FOLLOW_STOP_DISTANCE;

            if (!steer_towards(&leader->position, reset, &velocity, reinterpret_cast<const FieldVec4A*>(&offset)))
            {
                moving = false;
            }

            break;
        }

        case MOVE_MODE_TRACK:
        {
            if (static_cast<FieldActorMotionTrack*>(motion_track)->keys_saved)
            {
                break;
            }

            if (track_finished || (actor_flags & ACTOR_FLAG_HIT_MAP) || ((actor_flags & ACTOR_FLAG_STOP_TRACK_ON_DEFLECT) && (actor_flags & ACTOR_FLAG_DEFLECTED)))
            {
                move_mode = paused_move_mode;
                break;
            }

            velocity.set(this->position);
            track_finished = motion_track->advance(&velocity, field_motion_flag(this, ACTOR_FLAG_FLYING));

            if (track_finished)
            {
                if (!skips_track_end)
                {
                    FieldVec4B still(0.0f, 0.0f, 0.0f, 0.0f);
                    move_by_velocity(still, 0);
                    track_end_point(motion_track, velocity);
                    velocity.w = 1.0f;
                    velocity -= reinterpret_cast<const FieldVec4B&>(this->position);

                    keep_level(this, velocity);

                    float speed = field_vector_length(displacement);
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity));

                    if (speed < distance && distance > TRACK_END_DISTANCE)
                    {
                        if (speed < TRACK_END_MIN_SPEED)
                        {
                            speed = TRACK_END_MIN_SPEED;
                        }

                        lib_normalize_vector3(&velocity.x);
                        velocity *= speed;
                        velocity.w = 1.0f;
                        track_finished = 0;
                    }
                    else
                    {
                        motion_track->clear();
                    }
                }
                else
                {
                    motion_track->clear();
                }

                if (dot_xyz(reinterpret_cast<const FieldVec4B&>(this->velocity), velocity) < 0.0f)
                {
                    const FieldVec4B* unit = &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
                    velocity.set(*unit);
                }

                if (!skips_track_end)
                {
                    if (((track_update_flags & TRACK_UPDATE_WALK) && (track_update_flags & TRACK_UPDATE_FACE_MOVE) && field_frame_ticks() != 0.0f) ||
                        !(track_update_flags & TRACK_UPDATE_WALK))
                    {
                        face_along(velocity);
                    }

                    moving = false;
                    reinterpret_cast<FieldVec4B&>(correction) = velocity - reinterpret_cast<const FieldVec4B&>(displacement);
                    break;
                }
            }
            else
            {
                reinterpret_cast<FieldVec4B&>(applied_velocity).set(velocity);
            }

            velocity.x *= move_speed;
            velocity.y *= move_speed;
            velocity.z *= move_speed;

            if (track_update_flags & TRACK_UPDATE_WALK)
            {
                move_by_velocity(velocity, 0);
                velocity *= TRACK_WALK_SPEED * field_frame_seconds();

                if ((track_update_flags & TRACK_UPDATE_FACE_MOVE) && field_frame_ticks() != 0.0f)
                {
                    face_along(velocity);
                }

                moving = false;
                reinterpret_cast<FieldVec4B&>(correction) = velocity - reinterpret_cast<const FieldVec4B&>(displacement);
            }

            break;
        }

        case MOVE_MODE_PUSHED:
        {
            if (field_vector_length(displacement) == 0.0f)
            {
                pushed_distance += field_frame_ticks();
            }
            else
            {
                pushed_distance += field_vector_length(displacement);
            }

            FieldVec4B goal;
            bool reset;

            if (pushed_distance >= PUSH_DISTANCE || (actor_flags & (ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP)))
            {
                end_push();
                reset = true;
            }
            else
            {
                goal = push_velocity * PUSH_GOAL_SCALE + reinterpret_cast<const FieldVec4B&>(this->position);
                reset = false;
            }

            if (!steer_towards(reinterpret_cast<const FieldVec4A*>(&goal), reset, &velocity, 0))
            {
                moving = false;
            }

            break;
        }
        }

        if (moving)
        {
            if (field_frame_ticks() != 0.0f)
            {
                reinterpret_cast<FieldVec4B&>(this->velocity).set(velocity);
            }

            velocity = move_by_velocity(velocity, 0);
            reinterpret_cast<FieldVec4B&>(correction) = velocity - reinterpret_cast<const FieldVec4B&>(displacement);
        }
    }

    update_face();
    apply_lit_colour();
}

/**
 * @brief Record a newly overlapping shape.
 * @param shape Shape to record.
 * @return One for a new entry, otherwise zero.
 */
s32 FieldCharacterActor::record_overlapping_shape(FieldEventShape* shape)
{
    s32 i;

    for (i = 0; i < FIELD_MAX_SHAPE_CONTACTS; i++)
    {
        if (shape_contacts[i].shape && shape_contacts[i].shape->script_offset == shape->script_offset &&
            shape_contacts[i].shape->event_arg == shape->event_arg)
        {
            shape_contacts[i].active = 1;
            return 0;
        }
    }

    for (i = 0; i < FIELD_MAX_SHAPE_CONTACTS; i++)
    {
        if (!shape_contacts[i].shape)
        {
            shape_contacts[i].shape = shape;
            shape_contacts[i].active = 1;
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test whether a rectangular shape starts its event once per entry, not on every update inside it.
 * @param shape Shape to test.
 * @return True when it starts once per entry.
 */
static inline bool rectangle_fires_once(const FieldScriptRectShape* shape)
{
    if (shape->triggers & EVENT_TRIGGER_ONCE)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether a cylindrical shape starts its event once per entry, not on every update inside it.
 * @param shape Shape to test.
 * @return True when it starts once per entry.
 */
static inline bool cylinder_fires_once(const FieldScriptCylinderShape* shape)
{
    if (shape->triggers & EVENT_TRIGGER_ONCE)
    {
        return true;
    }

    return false;
}

/**
 * @brief Start the events of the shapes the actor stands in, and forget the shapes it has left.
 * @param kind FieldActorKinds value; the player also gets the events a button press starts.
 * @return Bit 0 when a shape started its event, bit 1 when a button press did.
 */
u8 FieldCharacterActor::update_overlapping_shapes(u8 kind)
{
    s32 i;

    for (i = 0; i < FIELD_MAX_SHAPE_CONTACTS; i++)
    {
        FieldEventShape* shape = shape_contacts[i].shape;

        if (shape)
        {
            if (!(shape->shape_kind & EVENT_SHAPE_CONDITIONAL))
            {
                if (shape->shape_kind & EVENT_SHAPE_RECT)
                {
                    if (!rectangle_fires_once(static_cast<FieldScriptRectShape*>(shape)))
                    {
                        shape_contacts[i].shape = 0;
                    }
                }
                else
                {
                    if (!cylinder_fires_once(static_cast<FieldScriptCylinderShape*>(shape)))
                    {
                        shape_contacts[i].shape = 0;
                    }
                }
            }
            else
            {
                shape_contacts[i].shape = 0;
            }

            if (shape->shape_kind & EVENT_SHAPE_RECT)
            {
                if ((static_cast<FieldScriptRectShape*>(shape)->triggers & EVENT_TRIGGER_ACTORS) != EVENT_TRIGGER_PLAYER || !g_field_context_ref->context->script->event_active)
                {
                    shape_contacts[i].active = 0;
                }
            }
            else if ((static_cast<FieldScriptCylinderShape*>(shape)->triggers & EVENT_TRIGGER_ACTORS) != EVENT_TRIGGER_PLAYER || !g_field_context_ref->context->script->event_active)
            {
                shape_contacts[i].active = 0;
            }
        }
        else
        {
            shape_contacts[i].active = 0;
        }
    }

    u8 result = 0;
    ResidentContext* context = g_field_context_ref->context;

    if (context->loader && context->loader->map_ready && (kind != 0 || !context->script->event_active) &&
        test_script_shapes(context->event_shapes, this, kind))
    {
        result |= 1;
    }

    if (kind == 0)
    {
        context = g_field_context_ref->context;

        if (!context->script->event_active && !context->action_prompt_active && run_button_event())
        {
            result |= 2;
        }
    }

    for (i = 0; i < FIELD_MAX_SHAPE_CONTACTS; i++)
    {
        if (!shape_contacts[i].active)
        {
            shape_contacts[i].shape = 0;
        }
    }

    return result;
}

/**
 * @brief Test whether the object may act now.
 * @return False while the field is suspended, its motions are loading or, when streamed, its model isn't loaded.
 */
bool FieldCharacterActor::is_active()
{
    if (!FieldObject::is_active())
    {
        return false;
    }

    if (g_field_context_ref->context->is_suspended)
    {
        return false;
    }

    if (motions_pending)
    {
        return false;
    }

    if (is_streamed && (!load_requested || !load_finished))
    {
        return false;
    }

    return true;
}

// TODO: FieldCharacterActor::update has this inlined while other callers call it; a scoped auto_inline on the
// definition is the only way I've found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Test whether the actor may run its own update; one that can't act yet gets only the base update.
 * @return True when it may; false while the field is paused or the actor can't act.
 */
bool FieldCharacterActor::update_unless_paused()
{
    if (g_field_context_ref->context->state_flags.menu_open || field_event_skip_prompt_open(g_field_context_ref))
    {
        return 0;
    }

    if (!is_active())
    {
        if (motions_pending && !FieldAnimatedActor::load_next_animations() && !field_motion_flag(this, ACTOR_FLAG_FLYING) && !placed_on_ground)
        {
            placed_on_ground = 1;
            position.y = query_ground_height();
        }

        this->FieldActor::update();
        return 0;
    }

    placed_on_ground = 0;
    return 1;
}
#pragma pop

/**
 * @brief Load a streamed actor's model once its resources are in memory, and start loading its motions.
 * @return Zero when the resource could not be loaded, otherwise one.
 */
s32 FieldCharacterActor::reload_after_hold()
{
    if (!load_resource(resource_key))
    {
        return 0;
    }

    u8 flag = models_hidden;

    if (flag)
    {
        set_models_visible(!flag);
    }

    play_idle_motion();
    motions_pending = 1;
    base_motions_loaded = 0;
    next_load_index = 0;
    return 1;
}

/**
 * @brief Queue a request to unload a streamed actor whose load was requested: a loaded actor is unloaded first, one
 * still loading only has its resources released.
 * @param actor Actor to unload.
 * @param flag Nonzero to delay the unload by a random 0 or 1 frames.
 */
void field_character_request_unload(FieldCharacterActor* actor, s32 flag)
{
    if (actor->is_streamed && actor->load_requested)
    {
        actor->unload_timer = 0;
        FieldCharacterStreamRequest* request = new (0) FieldCharacterStreamRequest;
        request->bind(actor, actor->load_finished ? STREAM_STAGE_UNLOAD : STREAM_STAGE_RELEASE);

        if (flag)
        {
            request->unload_delay = field_random() & 1;
        }

        g_update_list->append_node(request, -1);
        actor->load_requested = 0;
        actor->unload_pending = 1;
    }
}

/**
 * @brief Test whether a value is above zero.
 * @param value Value to test.
 * @return One when the value is above zero, otherwise zero.
 */
static inline u8 is_positive(float value)
{
    if (value > 0.0f)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Get how long characters still load at once instead of in the background, after a map has loaded.
 * @return Ticks left.
 */
static inline float sync_load_ticks_left()
{
    return g_field_context_ref->context->loader->ground.sync_load_ticks;
}

/**
 * @brief Stream a streamed actor: within range of the camera, load its resources and queue a reload request; once it
 * has been out of range for STREAM_FADE_TICKS, request an unload. Fades it in and out with alpha fade commands.
 */
void FieldCharacterActor::pre_update()
{
    if (is_streamed)
    {
        FieldCamera* camera = g_field_context_ref->context->camera;
        const FieldVec4A& center = camera->focus.current_position;
        FieldDelta flat = field_delta(position, center);
        flat.y = 0.0f;
        float distance = field_length(flat);
        FieldArchiveList* resources = g_field_context_ref->context->archives;
        float radius = g_field_context_ref->context->camera->focus_distance;
        float range = 1.1f * radius;

        if (range < 500.0f)
        {
            range = 500.0f;
        }

        range *= load_range_scale;

        if (!ignores_load_range && (distance < range || (load_requested && !load_finished)))
        {
            if (!load_finished && !is_hidden)
            {
                load_requested = 1;

                if (resources->load_character_resources((u32)resource_key, motion_set, is_positive(sync_load_ticks_left())) != 0)
                {
                    resources->increment_counters((u32)resource_key, motion_set);
                    FieldCharacterStreamRequest* request = new (0) FieldCharacterStreamRequest;
                    request->bind(this, STREAM_STAGE_RELOAD);
                    g_update_list->append_node(request, -1);
                    load_finished = 1;
                }
            }

            unload_timer = STREAM_FADE_TICKS;
        }
        else if (unload_timer > 0.0f)
        {
            unload_timer -= g_frame_ticks;
        }
        else
        {
            field_character_request_unload(this, 0);
        }

        if (!fades_in)
        {
            if (unload_timer > 0.0f && unload_timer < STREAM_FADE_TICKS)
            {
                reinterpret_cast<FieldListLinks*>(&commands)->remove_commands_with_code(FIELD_COMMAND_ALPHA_FADE);
                reinterpret_cast<FieldListLinks*>(&commands)->remove_commands_with_code(FIELD_COMMAND_WAIT_ALPHA_FADE);
                commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, STREAM_FADE_TICKS), -1);
                fades_in = 1;
            }
        }
        else if (unload_timer == STREAM_FADE_TICKS && load_finished && !is_hidden)
        {
            reinterpret_cast<FieldListLinks*>(&commands)->remove_commands_with_code(FIELD_COMMAND_ALPHA_FADE);
            color = FieldVec4A(1.0f, 1.0f, 1.0f, 0.0f);
            commands.delay = 5.0f;
            commands.append_node(new FieldAlphaFadeCommand(1.0f, 2, STREAM_FADE_TICKS), -1);
            commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            commands.append_node(new FieldAlphaFadeCommand(1.0f, 0, 0.0f), -1);
            fades_in = 0;
        }
    }
}

/** @brief Update the actor. */
void FieldCharacterActor::update()
{
    breath_timer += field_frame_ticks();

    if (talk_timer > 0.0f)
    {
        talk_timer -= field_frame_ticks();

        if (talk_timer <= 0.0f)
        {
            talk_timer = 0.0f;
        }
    }

    if (mouth_hold_timer > 0.0f)
    {
        mouth_hold_timer -= field_frame_ticks();
    }

    pre_update();

    if (!is_streamed && rebuild_wagons)
    {
        rebuild_wagons = 0;

        for (s32 i = 0; i < FIELD_MAX_WAGONS; i++)
        {
            if (wagons[i])
            {
                delete wagons[i];
                wagons[i] = 0;
            }
        }

        bind_wagons(1);
    }

    if (turn_back_timer > 0.0f)
    {
        turn_back_timer -= field_frame_ticks();

        if (turn_back_timer <= 0.0f)
        {
            turn_back_timer = 0.0f;
        }
    }

    update_footsteps();

    if (look_at)
    {
        look_at->turn_head();
    }

    if (reflection)
    {
        reflection->update();
    }

    if (model_effect)
    {
        model_effect->update();
    }

    if (update_unless_paused())
    {
        update_overlapping_shapes(actor_kind);
        FieldAnimatedActor::update();

        float x = ee_abs(velocity.x);
        float z = ee_abs(velocity.z);

        if (x > 0.001f || z > 0.001f)
        {
            FieldVec4B heading = reinterpret_cast<const FieldVec4B&>(velocity);
            float speed = field_vector_length(displacement);
            float previous = field_vector_length(previous_displacement);
            float target;

            if (lean_scale == 0.0f || speed < 1.0f || previous < 1.0f)
            {
                target = 0.0f;
            }
            else
            {
                target = lean_scale * acosf(dot3(&displacement, &previous_displacement) / (speed * previous)) * speed * speed * 0.5f;
            }

            lean += 0.1f * (target - lean);
            heading.w = lean;
            face_direction(&heading, 0.25f);
            smoothed_velocity = velocity;
        }
        else if (lean != 0.0f)
        {
            lean += 0.1f * -lean;
            FieldVec4B heading = reinterpret_cast<const FieldVec4B&>(smoothed_velocity);
            heading.w = lean;
            face_direction(&heading, 0.25f);
        }

        previous_displacement = displacement;
    }
}

/** @brief Advance the effect by a frame; the base effect does nothing. */
void FieldModelEffect::update()
{
}

/**
 * @brief Run the base unload, then let go of the actor's shape models, held request and motion state.
 * @param mode Release mode; zero also forgets that a streamed actor's resources finished loading.
 */
void FieldCharacterActor::unload(s32 mode)
{
    FieldAnimatedActor::unload(mode);
    LibListSentinel* node = &alternative_models.sentinel;

    for (;;)
    {
        node = node->next;

        if (&alternative_models.sentinel == node)
        {
            break;
        }

        FieldAlternativeModelNode* shape = reinterpret_cast<FieldAlternativeModelNode*>(node);

        if (!shape->current && shape->model != 0)
        {
            shape->model->destroy();
            shape->model = 0;
        }

        shape->model = 0;
        shape->current = false;
    }

    motions_pending = false;
    base_motions_loaded = false;

    if (is_streamed)
    {
        saved_motion.key = -1;

        if (load_requested && load_finished)
        {
            g_field_context_ref->context->archives->decrement_counters(resource_key, motion_set);
        }

        load_requested = false;
        is_unloaded = false;

        if (!mode)
        {
            load_finished = false;
        }
    }

    if (reflection)
    {
        reflection->release();
        reflection = 0;
    }

    release_actor_helpers(this, mode);

    if (transform)
    {
        transform->parent_transform = 0;
    }
}

/**
 * @brief Free the helpers setup_actor_helpers creates (feet, eyes, morphs, mouth cells, model effect) and make
 * the look-at helper forget its head and target.
 * @param actor Actor to update.
 * @param mode Unused.
 */
void release_actor_helpers(FieldCharacterActor* actor, s32 mode)
{
    FieldLookAtState* look_at = actor->look_at;

    if (look_at)
    {
        look_at->head = 0;
        look_at->target_object = 0;
    }

    operator delete(actor->left_foot);
    actor->left_foot = 0;
    operator delete(actor->right_foot);
    actor->right_foot = 0;
    operator delete(actor->eyes);
    actor->eyes = 0;

    for (s32 i = 0; i < FIELD_MOUTH_MORPH_COUNT; i++)
    {
        operator delete(actor->mouth_morphs[i]);
        actor->mouth_morphs[i] = 0;
    }

    for (s32 i = 0; i < FIELD_EXPRESSION_MORPH_COUNT; i++)
    {
        operator delete(actor->expression_morphs[i]);
        actor->expression_morphs[i] = 0;
    }

    operator delete(actor->mouth_cells);
    actor->mouth_cells = 0;
    operator delete(actor->model_effect);
    actor->model_effect = 0;
}

/** @brief Release the helpers, reflection, alternative models and wagons, then the base. */
void FieldCharacterActor::release()
{
    if (transform)
    {
        transform->parent_transform = 0;
    }

    release_actor_helpers(this, 0);

    if (reflection)
    {
        reflection->release();
        reflection = 0;
    }

    release_alternative_models(this);

    for (s32 i = 0; i < FIELD_MAX_WAGONS; i++)
    {
        if (wagons[i])
        {
            delete wagons[i];
            wagons[i] = 0;
        }
    }

    FieldActor::release();
}

FieldCharacterActor::~FieldCharacterActor()
{
    FieldArchiveList* resources = g_field_context_ref->context->archives;

    if (load_finished)
    {
        resources->release_character_resources(resource_key, motion_set);
    }

    operator delete(look_at);
    look_at = 0;
}

/** @brief Initialize the inherited actor and its resource state. */
FieldCharacterActor::FieldCharacterActor()
{
    for (s32 i = 0; i < FIELD_MAX_SHAPE_CONTACTS; i++)
    {
        shape_contacts[i].shape = 0;
        shape_contacts[i].active = 0;
    }

    move_mode = MOVE_MODE_NONE;
    paused_move_mode = MOVE_MODE_NONE;
    applied_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    smoothed_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    formation_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    wander_target.w = 0.0f;
    actor_kind = ACTOR_KIND_CHARACTER;
    ground_height = 0.0f;
    step_sound_kind = 0;
    step_ground_kind = 0;
    step_sound_bank = 0;
    step_sound = -1;
    move_speed = 1.0f;
    breath_timer = resident_random_range(0, 500);
    lean_scale = 0;
    lean = 0;
    wander_ground_offset = -30.0f;
    steer_heading = 0;
    steer_blocked = false;
    door_entry = 0;
    left_foot = 0;
    right_foot = 0;
    reflection = 0;
    eyes = 0;
    look_at = 0;
    model_effect = 0;

    for (s32 i = 0; i < FIELD_MOUTH_MORPH_COUNT; i++)
    {
        mouth_morphs[i] = 0;
    }

    mouth_cells = 0;

    for (s32 i = 0; i < FIELD_EXPRESSION_MORPH_COUNT; i++)
    {
        expression_morphs[i] = 0;
    }

    slope = 0.0f;
    previous_slope = 0.0f;
    is_streamed = false;
    load_requested = false;
    load_finished = false;
    ignores_load_range = false;
    pushed_distance = 0.0f;
    unload_timer = 0;
    turn_back_timer = 0.0f;

    for (s32 i = 0; i < FIELD_MAX_WAGONS; i++)
    {
        wagons[i] = 0;
    }

    wagon_count = 0;
    rebuild_wagons = false;
    talk_timer = 0.0f;
    footstep_delay = 20.0f;
    mouth_hold_timer = 0.0f;
    load_range_scale = 1.0f;
    wander_height = 0.0f;
    placed_on_ground = false;
    is_lit = false;
    light_refresh = false;
    fades_in = true;
    skips_track_end = false;
    type_flags |= FIELD_TYPE_CHARACTER;
}

/** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
FieldAlternativeModelNode::~FieldAlternativeModelNode()
{
    if (!current && model != 0)
    {
        model->destroy();
        model = 0;
    }

    model = 0;
    current = 0;
}
