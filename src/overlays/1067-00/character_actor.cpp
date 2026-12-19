#include "include_asm.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/script_object.h"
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
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/animated_actor.h"

extern const char g_character_transform_name[];

extern const char g_character_motion_root_name[];

extern const char g_dangling_joint_prefix[];

extern const char g_dangling_child_prefix[];

/**
 * @brief Measure the largest free heap block.
 * @return Free bytes.
 */
s32 func_004339F0();

s32 func_00202620(void* object);

struct FieldCharacterEventView
{
    void end_event();

    u8 unk00[0x1B0];
    FieldVector2624 event_rotation;
    u8 unk1c0[0x44];
    u32 actor_flags;
    u8 unk208[0x26C];
    float event_face_timer;
    u8 unk478[0x14C];
    u8 move_mode;
    u8 unk5c5;
    u8 event_move_mode;
};

struct FieldCharacterMotionView
{
    void start_track_mode(u8 flags, float value);

    void set_character_move_state(s32 state);

    u8 unk00[0x388];
    void* key_table;
    u8 unk38c[0x28];
    u32 move_state;
    u8 unk3b8[3];
    u8 unk3bb_0_1 : 2;
    u8 uses_alternate_idle : 1;
    u8 unk3bb_3_7 : 5;
    u8 unk3bc[0xC4];
    float lean_scale;
    u8 unk484[0x100];
    FieldFaceBlendState* eye_blend;
    u8 unk588[0x3C];
    u8 move_mode;
    u8 paused_move_mode;
    u8 unk5c6[6];
    u8 update_mode;
    u8 follows_track : 1;
    u8 other : 7;
};

extern u8 g_reaction_key_table[];

/** An actor's motion track as far as its speed. */
typedef struct FieldTrackSpeed
{
    u8 unk00[0x94];
    float move_speed;
} FieldTrackSpeed;

struct FieldCharacterSpeedView
{
    u8 unk00[0x144];
    FieldTrackSpeed* motion_track;
    u8 unk148[0xBC];
    u32 flags;
    u8 unk208[0x338];
    float move_speed;
};

/** An actor's look-at helper as far as its head. */
typedef struct FieldLookAtTarget
{
    u8 unk00[0x48];
    FieldObject32710Result* head;
} FieldLookAtTarget;

struct FieldCharacterLookAtView
{
    u8 unk00[0x588];
    FieldLookAtTarget* look_at;
};

struct FieldCharacterReflectionView
{
    u8 unk00[0x548];
    void* reflection;
};

struct FieldCharacterSlotsView
{
    u8 unk00[0x4A4];
    s8 slot_count;
    u8 rebuild_slots : 1;
    u8 other : 7;
};

struct FieldActorLaunchView
{
    u8 unk00[0x204];
    u32 actor_flags;
    u8 unk208[4];
    float fall_speed;
    float forward_speed;
    float move_heading;
};

/** List node holding one of an actor's alternative models, with vtable D_152EE0 in main data. */
class FieldAlternateModelNode : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no model and both flags clear. */
    FieldAlternateModelNode()
    {
        model = 0;
        is_own_model = 0;
        current = 0;
    }

    /** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
    virtual ~FieldAlternateModelNode();

    /**
     * @brief Build a model node's scene from its 'CHAR' resource and move the scene's objects into the main renderer.
     *
     * The scene is built against a temporary renderer. The light list's colour at 0x310 is saved before the build and
     * written back afterwards with negative components clamped to zero.
     * @param resource Model resource.
     * @param key Resource key stored in the node.
     */
    void build_model(void* resource, u32 key);

    u8 unk14[4];
    LibScene* model;
    s32 key;
    u8 is_own_model : 1;
    u8 current : 1;
    u8 unk20_2_7 : 6;
};

/** Object a renderable entry's link points at, with its pending-update flag. */
struct FieldLinkTarget231B90
{
    u8 unk00[0x8D];
    u8 unk8d_0 : 1;
    u8 unk8d_1 : 1;
    u8 unk8d_2_7 : 6;
};

/** Partial link in a renderable entry's list at offset 0x5A4, with a colour. */
class FieldLink231B90 : public LibListSentinel
{
public:
    u8 unk0c[3];
    u8 kind;
    FieldLinkTarget231B90* target;
    u8 unk14[4];
    u8 unk18;
    u8 unk19[0x27];
    FieldVec4B color;
    s32 unk50;
};

/** Partial renderable entry holding its link list at offset 0x5A4. */
struct FieldRenderable231B90
{
    u8 unk00[0x5A4];
    LibListSentinel links;
};

/** Bits of FieldCharacterActor::update_mode, how MOVE_MODE_TRACK moves the actor. */
enum
{
    TRACK_UPDATE_WALK = 0x1,
    TRACK_UPDATE_FACE_MOVE = 0x2,
    TRACK_UPDATE_KEEP_KEY_TABLE = 0x4
};

static const s32 STREAM_RELOAD_FREE_MEMORY = 0x100000;
static const float STREAM_FADE_TICKS = 15.0f;
static const float STEER_TURN_STEP = 10.0f * DEGREES_TO_RADIANS;

/** Stages of a FieldCharacterUnloadRequest. */
enum FieldStreamStage
{
    STREAM_STAGE_RELOAD = 0,
    STREAM_STAGE_UNLOAD = 1,
    STREAM_STAGE_RELEASE = 2
};

/**
 * Update-list task that streams a character in or out, with vtable D_152EB0 in main data: it reloads the actor once
 * enough memory is free, or unloads it after a short delay and then releases its resources.
 */
class FieldCharacterUnloadRequest : public FieldListObject
{
public:
    /** @brief Start with no delays. */
    FieldCharacterUnloadRequest()
    {
        release_delay = 0;
        unload_delay = 0;
    }

    /** @brief Destroy the object. */
    virtual ~FieldCharacterUnloadRequest();

    /**
     * @brief Step the request through its memory check, delay and release stages; free it when done or when the actor is gone.
     */
    void run_stage();

    /**
     * @brief Bind the request to an actor and remember the actor's id.
     * @param actor Actor to bind.
     * @param kind First stage (FieldStreamStage).
     */
    void bind(FieldCharacterActor* actor, u8 kind)
    {
        owner = actor;
        stage = kind;
        release_delay = 0;
        actor_id = owner->object_id;
    }

    FieldCharacterActor* owner;
    s32 actor_id;
    s32 release_delay;
    s32 unload_delay;
    u8 stage;
    u8 unk25[3];
};

FieldCharacterUnloadRequest::~FieldCharacterUnloadRequest()
{
}

/**
 * @brief Report the list kind a stream request goes in.
 * @param object Request.
 * @return Always 9.
 */
s32 stream_request_list_kind(FieldStreamRequestView* object)
{
    return 9;
}

/**
 * @brief Detach a stream request and add it to the resident release queue.
 * @param object Request to release.
 */
void release_to_resident_queue(FieldStreamRequestView* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Swing a dangling slot's entry transform under gravity towards the ground, keeping it at its rest length
 * from the transform, then turn the entry to point along the result.
 */
void FieldDanglingSlot::swing_under_gravity()
{
    if (!is_initialized)
    {
        is_initialized = 1;

        if (!static_cast<LibTransform*>(this->entry)->matrix_ready)
        {
            static_cast<LibTransform*>(this->entry)->update_transform_matrix();
        }

        FieldVec4A anchor;
        LibTransform* entry = static_cast<LibTransform*>(this->entry);
        anchor.x = entry->base_transform.m[0][3];
        anchor.y = entry->base_transform.m[1][3];
        anchor.z = entry->base_transform.m[2][3];
        anchor.w = 1.0f;

        if (!static_cast<LibTransform*>(this->child)->matrix_ready)
        {
            static_cast<LibTransform*>(this->child)->update_transform_matrix();
        }

        FieldVec4A tip;
        LibTransform* child = static_cast<LibTransform*>(this->child);
        tip.x = child->transform.m[0][3];
        tip.y = child->transform.m[1][3];
        tip.z = child->transform.m[2][3];
        tip.w = 1.0f;

        FieldDelta delta = field_delta(anchor, tip);
        rest_length = field_length(delta);
        rest_height = delta.y;
        LibTransform* transform = static_cast<LibTransform*>(this->transform);
        delta.x = matrix_row_vector(transform->base_transform, 0).w;
        delta.y = matrix_row_vector(transform->base_transform, 1).w;
        delta.z = matrix_row_vector(transform->base_transform, 2).w;
        delta.w = 1.0f;
        ground_clearance = delta.y - tip.y;
        this->tip = tip;
    }

    if (!static_cast<LibTransform*>(this->entry)->matrix_ready)
    {
        static_cast<LibTransform*>(this->entry)->update_transform_matrix();
    }

    FieldVec4A base;
    LibTransform* entry = static_cast<LibTransform*>(this->entry);
    ResidentContextRef* context = g_field_context_ref;
    base.x = entry->transform.m[0][3];
    base.y = entry->transform.m[1][3];
    base.z = entry->transform.m[2][3];
    base.w = 1.0f;
    float ground = reinterpret_cast<FieldLoader*>(context->context->loader)
                       ->ground_height_at(reinterpret_cast<const FieldVec4B*>(&this->tip), 0);

    if (!field_motion_flag(owner, ACTOR_FLAG_FLYING))
    {
        fall_speed += 980.665f;
        float y = this->tip.y;
        this->tip.y = y + 0.1f * (fall_speed * g_frame_seconds);

        if (y != ground)
        {
            float limit = ground - ground_clearance;

            if (limit < this->tip.y)
            {
                this->tip.y = limit;
                fall_speed = 0.0f;
            }
        }
    }

    FieldVec4A offset;
    offset.x = this->tip.x - base.x;
    offset.y = this->tip.y - base.y;
    offset.z = this->tip.z - base.z;
    offset.w = this->tip.w;
    offset.w = 1.0f;
    float scale = rest_length / field_vector_length(offset);
    offset.x *= scale;
    offset.y *= scale;
    offset.z *= scale;

    if (field_motion_flag(owner, ACTOR_FLAG_FLYING))
    {
        fall_speed = 10.0f * ((base.y + offset.y - this->tip.y) / g_frame_seconds);
    }

    this->tip.x = base.x + offset.x;
    this->tip.y = base.y + offset.y;
    this->tip.z = base.z + offset.z;
    this->tip.w = base.w;

    if (!static_cast<LibTransform*>(this->transform)->matrix_ready)
    {
        static_cast<LibTransform*>(this->transform)->update_transform_matrix();
    }

    LibMatrix44Value matrix = *static_cast<LibTransform*>(this->transform)->get_transform_matrix();
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset.w = 1.0f;
    func_00433730(&matrix, &offset, &offset);
    offset.y += rest_height;
    FieldVec4B rotation;
    const FieldVec4A& zero = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    base = zero;
    offset.x *= -1.0f;
    offset.y *= -1.0f;
    offset.z *= -1.0f;
    offset.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&base), reinterpret_cast<LibVector4*>(&offset), 0.0f);
    lib_quaternion_from_euler(&rotation, &base.x);
    static_cast<LibTransform*>(this->entry)->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
    LibTransform* rotated = static_cast<LibTransform*>(this->entry);
    rotated->transform_dirty = 1;
    rotated->matrix_ready = 0;
    rotated->unk51 = 0;
    static_cast<LibTransform*>(this->entry)->update_transform_matrix();
}

/**
 * @brief Build a model node's scene from its 'CHAR' resource and move the scene's objects into the main renderer.
 *
 * The scene is built against a temporary renderer. The light list's colour at 0x310 is saved before the build and
 * written back afterwards with negative components clamped to zero.
 * @param resource Model resource.
 * @param key Resource key stored in the node.
 */
void FieldAlternateModelNode::build_model(void* resource, u32 key)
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
    float red = g_light_list->unk310.x;
    float green = g_light_list->unk310.y;
    float blue = g_light_list->unk310.z;
    lib_scene_use_data(model, (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    u8 saved = D_001B655C;

    if (!lib_scene_build_objects(model, g_display, g_update_list, g_light_list, g_display_manager, renderer, 1))
    {
        return;
    }

    func_004724A0(model);

    LibListSentinel* object;
    LibListSentinel* next = renderer->sentinel.previous;

    for (;;)
    {
        if (&renderer->sentinel == next)
        {
            break;
        }

        object = next;
        next = next->previous;
        lib_object_detach_owner(object);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, object, -1);
    }

    model->renderer = static_cast<LibRenderer*>(g_renderer);
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = saved;

    LibLightList* lights = g_light_list;

    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->unk310.x = red;
    lights->unk310.y = green;
    lights->unk310.z = blue;
    delete renderer;
    func_00472A00(model, true);
}

/**
 * @brief Step the request through its memory check, delay and release stages; free it when done or when the actor is gone.
 */
void FieldCharacterUnloadRequest::run_stage()
{
    FieldCharacterActor* actor = reinterpret_cast<FieldCharacterActor*>(
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(actor_id, 8));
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
            if (!(actor->load_requested ? actor->load_finished : 0))
            {
                break;
            }

            if (func_004339F0() < STREAM_RELOAD_FREE_MEMORY)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list), 0);

                if (func_004339F0() < STREAM_RELOAD_FREE_MEMORY)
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
            release_delay = 2;
            return;
        case STREAM_STAGE_RELEASE:
            if (rings_have_entries(static_cast<FieldReleaseRings*>(g_field_context_ref->context->release_rings)))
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
                owner->fade_in_timer = 0;
            }

            break;
    }

    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Run the base handler, then copy the position to the attached object and pass the argument on to it.
 * @param arg Argument passed through.
 */
void FieldCharacterActor::apply_blend_mode(void* arg)
{
    FieldAnimatedActor::apply_blend_mode(arg);

    if (reflection)
    {
        FieldObject* attached = static_cast<FieldObject*>(reflection);
        reinterpret_cast<FieldVec4B&>(attached->color) = reinterpret_cast<const FieldVec4B&>(color);
        static_cast<FieldObject*>(reflection)->apply_blend_mode(arg);
    }
}

/**
 * @brief Set the colour of each renderable entry's first kind 6 link to white or black, following the lit flag.
 *
 * Runs only while the refresh flag is set and clears it once the colour is white.
 */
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

    for (FieldRenderable231B90* entry = static_cast<FieldRenderable231B90*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         entry != 0;
         entry = static_cast<FieldRenderable231B90*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        LibListSentinel* links = &entry->links;

        if (links == 0)
        {
            continue;
        }

        for (FieldLink231B90* link = static_cast<FieldLink231B90*>(links->next); !at_list_end(links, link);
             link = static_cast<FieldLink231B90*>(link->next))
        {
            if (link->kind == 6)
            {
                link->color = color;

                if (!(link->color.x == 1.0f && link->color.y == 1.0f && link->color.z == 1.0f && link->color.w == 1.0f))
                {
                    if (link->unk18 != 1 && link->target)
                    {
                        link->target->unk8d_1 = true;
                    }

                    link->unk18 = 1;
                    link->unk50 = 0;
                }
                else
                {
                    link->unk50 = 2;
                }

                break;
            }
        }
    }

    if (lit)
    {
        light_refresh = false;
    }
}

/** @brief Refresh the attachments, then the child objects while the object may act. */
void FieldCharacterActor::apply_motion()
{
    if (is_streamed && !(load_requested && load_finished))
    {
        return;
    }

    FieldActor::apply_motion();

    if (is_active() && slot_count)
    {
        for (s32 i = 0; i < slot_count; i++)
        {
            if (dangling_slots[i] != 0)
            {
                dangling_slots[i]->swing_under_gravity();
            }
        }
    }
}

/**
 * @brief Set the actor's move speed, and its motion track's copy.
 * @param object Character actor.
 * @param value Move speed.
 */
void set_move_speed(FieldCharacterSpeedView* object, float value)
{
    object->move_speed = value;

    if (object->motion_track != 0)
    {
        object->motion_track->move_speed = value;
    }
}

/**
 * @brief Point a slot at its owner, transform, entry and child.
 * @param slot Slot to fill.
 * @param owner Owning actor.
 * @param transform Owner's transform.
 * @param entry Scene entry.
 * @param child Entry child.
 */
static inline void bind_slot(FieldDanglingSlot* slot, FieldCharacterActor* owner, void* transform, void* entry, void* child)
{
    slot->owner = owner;
    slot->transform = transform;
    slot->entry = entry;
    slot->child = child;
}

/**
 * @brief Fill the actor's dangling slots from the scene entries whose name starts with "JOINT", each with its first
 * child whose name starts with "GRAVITY".
 * @param create Nonzero to allocate each slot; zero to refill the existing ones, stopping at the first empty one.
 */
void FieldCharacterActor::fill_slots_from_scene(s32 create)
{
    if (slot_count == 0)
    {
        return;
    }

    s32 found = 0;
    s32 count = static_cast<LibScene*>(scene)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        void* entry = static_cast<LibScene*>(scene)->entries[i].handle;

        if (entry == 0)
        {
            continue;
        }

        s32 children = lib_get_entry_child_count(static_cast<LibScene*>(scene), i);

        if (children == 0)
        {
            continue;
        }

        char name[32];
        lib_copy_entry_name(static_cast<LibScene*>(scene), i, name);

        if (strncmp(name, g_dangling_joint_prefix, 5) != 0)
        {
            continue;
        }

        void* child = 0;

        for (s32 j = 0; j < children; j++)
        {
            lib_copy_entry_name(static_cast<LibScene*>(scene), lib_get_entry_child_index(static_cast<LibScene*>(scene), i, j), name);

            if (strncmp(name, g_dangling_child_prefix, 7) == 0)
            {
                child = lib_get_entry_child(static_cast<LibScene*>(scene), i, j);
                break;
            }
        }

        if (child == 0)
        {
            continue;
        }

        FieldDanglingSlot* slot;

        if (create)
        {
            slot = new FieldDanglingSlot;
        }
        else
        {
            slot = dangling_slots[found];

            if (slot == 0)
            {
                return;
            }
        }

        bind_slot(slot, this, transform, entry, child);

        if (create)
        {
            slot->is_initialized = 0;
        }

        dangling_slots[found] = slot;
        found++;

        if (found >= slot_count)
        {
            return;
        }
    }
}

/**
 * @brief Set how many dangling slots the actor has (at most 4) and have the next update rebuild them.
 * @param object Character actor.
 * @param value Slot count.
 */
void set_dangling_slot_count(FieldCharacterSlotsView* object, s8 value)
{
    if (value > 4)
    {
        value = 4;
    }

    object->slot_count = value;
    object->rebuild_slots = 1;
}

/**
 * @brief Pass a value on to the marked entries of the actor's shadow, if it has one.
 * @param object Character actor.
 * @param value Selects whether to clear or set the entries' target flag.
 */
void set_shadow_target_flags(FieldCharacterReflectionView* object, bool value)
{
    if (object->reflection != 0)
    {
        set_reflection_visible(static_cast<FieldReflectionView*>(object->reflection), value);
    }
}

/**
 * @brief Show or hide the actor, then its shadow's marked entries.
 * @param object Character actor.
 * @param enable Whether the actor is visible.
 * @param update Nonzero to store the setting on the actor.
 */
void set_character_visible(FieldCharacterReflectionView* object, bool enable, s32 update)
{
    reinterpret_cast<FieldObject*>(object)->FieldObject::set_visible(enable, update);

    if (object->reflection != 0)
    {
        set_reflection_visible(static_cast<FieldReflectionView*>(object->reflection), enable);
    }
}

/**
 * @brief Drop the motion list's current node and release its two blend nodes.
 * @param motion Motion list to clear.
 */
static inline void clear_nodes(FieldMotionList* motion)
{
    motion->current = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (motion->cache[i])
        {
            motion->cache[i]->release();
            motion->cache[i] = 0;
        }
    }
}

/**
 * @brief Set the motion list's animation target and loop flag, and rebind the current node's channel to it.
 * @param motion Motion list to update.
 * @param target Animation target.
 * @param loop Whether to set MOTION_FLAG_100.
 */
static inline void bind_target(FieldMotionList* motion, u32 target, bool loop)
{
    motion->channel_key = target;

    if (loop)
    {
        motion->flags |= MOTION_FLAG_100;
    }
    else
    {
        motion->flags &= ~0x100;
    }

    FieldMotionNode* node = motion->current;

    if (node && motion->channel_key)
    {
        if (node->animation && motion->channel_key)
        {
            node->channel = lib_animation_find_channel(node->animation, reinterpret_cast<const void*>(motion->channel_key), 10, 0);
        }
        else
        {
            node->channel = 0;
        }
    }
}

/**
 * @brief Make a model the actor's current scene and bind its transform entries.
 *
 * The motion list replays its current node on the new model, drops its nodes and rebinds its target.
 * @param model Model to switch to.
 * @param flag Nonzero when the model's node is being released.
 */
void FieldCharacterActor::set_current_model(LibScene* model, s32 flag)
{
    if (scene == model)
    {
        return;
    }

    scene = model;
    transform = lib_find_transform_entry(static_cast<LibEntryManager*>(scene), g_character_transform_name);

    if (transform)
    {
        static_cast<LibTransformOwner*>(transform)->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
        static_cast<LibTransformOwner*>(transform)->set_scale_vector(reinterpret_cast<const LibVector4*>(&scale));
        static_cast<LibTransformOwner*>(transform)->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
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

    clear_nodes(motion_list);

    if (flag)
    {
        motion_list->flags &= ~MOTION_SKIP_LISTED;
    }
    else
    {
        motion_list->flags |= MOTION_SKIP_LISTED;
    }

    root_entry = reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibEntryManager*>(scene), g_character_motion_root_name));
    bind_target(motion_list, root_entry, (motion_list->flags & MOTION_FLAG_100) != 0);
}

/**
 * @brief Make one of the actor's model nodes current: the one with the key, or with key -1 the last flagged one.
 * @param actor Actor to update.
 * @param key Node key, or -1.
 */
void select_model_node(FieldCharacterActor* actor, u32 key)
{
    LibListSentinel* node = &actor->alternate_models.sentinel;
    FieldAlternateModelNode* found = 0;

    for (;;)
    {
        node = node->next;

        if (&actor->alternate_models.sentinel == node)
        {
            break;
        }

        FieldAlternateModelNode* shape = reinterpret_cast<FieldAlternateModelNode*>(node);
        shape->current = 0;

        if (key == -1)
        {
            if (shape->is_own_model)
            {
                found = shape;
            }
        }
        else if (key == shape->key)
        {
            found = shape;
        }
    }

    if (found != 0)
    {
        func_00472A00(static_cast<LibScene*>(actor->scene), true);
        actor->set_current_model(found->model, found->is_own_model);
        func_00472A00(static_cast<LibScene*>(actor->scene), false);
        setup_actor_helpers(actor);
        found->current = 1;
    }
}

/**
 * @brief Detach and release every shape in the actor's list, noting on each whether its record was handed back.
 * @param actor Actor to update.
 */
void release_attached_resources(FieldCharacterActor* actor)
{
    FieldAlternateModelNode* shape;
    LibListSentinel* node = actor->alternate_models.sentinel.next;

    for (;;)
    {
        if (&actor->alternate_models.sentinel == node)
        {
            break;
        }

        shape = reinterpret_cast<FieldAlternateModelNode*>(node);
        node = node->next;

        if (shape->is_own_model && shape->model)
        {
            actor->set_current_model(shape->model, 1);
            shape->current = 1;
        }
        else
        {
            shape->current = 0;
        }

        lib_object_detach_owner(shape);
        shape->release();
    }
}

/**
 * @brief Load one of the actor's alternative models from its 'CHAR' resource and add its node to the actor's list.
 * @param actor Actor to update.
 * @param key Resource key.
 */
void load_alternative_model(FieldCharacterActor* actor, u32 key)
{
    FieldAlternateModelNode* node = new FieldAlternateModelNode;

    if (node != 0)
    {
        void* resource = g_field_context_ref->context->archives->find_entry_data('CHAR', key, 0);

        if (resource != 0)
        {
            D_001B6434 = actor;
            node->build_model(resource, key);
            D_001B6434 = 0;
            actor->alternate_models.append_node(node, -1);
        }
    }
}

/**
 * @brief Unless TRACK_UPDATE_KEEP_KEY_TABLE is set, go back to the default (or alternate idle) key table and movement
 *        state 0.
 * @param object Actor to reset.
 * @param flags TRACK_UPDATE_ bits.
 */
void reset_key_table(FieldCharacterMotionView* object, u8 flags)
{
    if ((flags & TRACK_UPDATE_KEEP_KEY_TABLE) == 0)
    {
        object->key_table = object->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
        object->move_state = 0;
    }
}

/**
 * @brief Switch the actor to MOVE_MODE_TRACK, remembering the mode it leaves, and reset its key table unless
 *        TRACK_UPDATE_KEEP_KEY_TABLE is set.
 * @param flags TRACK_UPDATE_ bits, stored as update_mode.
 * @param value Lean scale.
 */
void FieldCharacterMotionView::start_track_mode(u8 flags, float value)
{
    if (move_mode != MOVE_MODE_TRACK)
    {
        paused_move_mode = move_mode;
    }

    move_mode = MOVE_MODE_TRACK;
    follows_track = 0;
    this->update_mode = flags;
    this->lean_scale = value;

    if ((flags & TRACK_UPDATE_KEEP_KEY_TABLE) == 0)
    {
        key_table = uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
        move_state = 0;
    }
}

/**
 * @brief Get the head of the actor's look-at helper.
 * @param object Actor.
 * @return The head, or null when the actor has no look-at helper.
 */
FieldObject32710Result* get_look_at_head(FieldCharacterLookAtView* object)
{
    if (object->look_at == 0)
    {
        return 0;
    }

    return object->look_at->head;
}

/**
 * @brief Queue the actor's 0x2E animation on its command list, then switch the list to mode 2, pick the actor's idle
 * table and mark its player.
 * @param actor Actor to update.
 */
void queue_idle_animation(FieldAnimatedActor* actor)
{
    FieldStartAnimationCommand* command = new FieldStartAnimationCommand(actor->motion_set | 0x2E0000, 1, 1.0f, 0.0f, -1.0f, 15.0f, 1);
    actor->idle_commands->append_node(command, -1);

    start_queued_commands(static_cast<FieldIdleCommandList*>(actor->idle_commands), 2);
    actor->motion_options = MOTION_OPTION_ROOT_MOTION;
    actor->key_table = actor->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;

    if (actor->motion_list->current)
    {
        actor->motion_list->current->loop_count = 1;
    }

    actor->move_state = 0;
    actor->motion_list->flags |= MOTION_FLAG_100;
}

/**
 * @brief Start the actor's selected reaction when it has one.
 * @param actor Actor to update.
 * @return One when the reaction started, otherwise zero.
 */
s32 start_selected_reaction(FieldAnimatedActor* actor)
{
    if (!actor->motion_list || !actor->idle_commands)
    {
        return 0;
    }

    actor->idle_commands->release_nodes();
    actor->move_state = MOVE_STATE_REACTION;
    actor->motion_list->set_parameters(actor->motion_set | 0x2A0000, 12, 0.0f, 0.0f, 10.0f, 1.0f, -1.0f);
    actor->motion_list->flags &= ~0x100;
    actor->key_table = g_reaction_key_table;
    return 1;
}

/**
 * @brief Start the actor: unless it is held, run the base start, mark it started and set up its motion; a held
 * actor only clears its first two state bits.
 * @return Zero when the base start fails, otherwise one.
 */
s32 FieldCharacterActor::reload()
{
    if (!is_streamed)
    {
        if (!start())
        {
            return 0;
        }

        fill_slots_from_scene(0);
    }
    else
    {
        is_unloaded = 0;
        unload_pending = 0;
    }

    return 1;
}

/**
 * @brief FieldCharacterActor's copy_from: run FieldAnimatedActor's and, when it succeeds, set up the actor's helpers.
 * @param object Actor to set up.
 * @return 1 when set up; otherwise 0.
 */
s32 character_actor_copy_from(void* object)
{
    if (func_00202620(object) == 0)
    {
        return 0;
    }

    setup_actor_helpers(object);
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
    push_velocity *= 1.5f;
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

// TODO: This fills FieldCharacterActor's vtable slot 0x60 (query_move, which returns s32), and func_00221450 passes
// its result on unmasked, but only a u8 return matches here, so I think the original prototypes disagreed.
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
u8 func_00232AE0(FieldCharacterActor* actor, FieldShapeChannel* channel, FieldShapeResource* other,
                            const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                            FieldActor** target)
{
    u8 blocked;
    LibVector4 saved[12];
    const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(D_0050CB30);
    FieldActorContact hit = last;
    FieldVec4A point;
    u32 flags;
    FieldActor* pushed = *target;
    FieldObjectManagerView* list = reinterpret_cast<FieldObjectManagerView*>(actor->owner);

    if (pushed)
    {
        flags = pushed->type_flags;

        if ((flags & 8) && !(flags & 0x10) && actor->move_mode != MOVE_MODE_WANDER)
        {
            u8 pushable = is_pushable(pushed);

            if (pushable && static_cast<FieldCharacterActor*>(*target)->move_mode != MOVE_MODE_PUSHED)
            {
                vu0_save_vf1_vf9(saved);
                FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(actor->velocity);
                float heading = func_00142148(direction.z, direction.x);
                direction.w = 1.0f;
                func_004CF640(&direction.x);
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
                        turn = 0.7853982f;
                        break;
                    case 1:
                        turn = -0.7853982f;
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
                    static_cast<LibTransform*>(actor->transform)->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                    static_cast<LibTransform*>(actor->transform)->update_transform_matrix();
                    mark_transpose_current(static_cast<LibTransform*>(actor->transform));
                    blocked = channel->test_resource(other);

                    if (!blocked)
                    {
                        FieldActor* found = actor;
                        blocked = list->field_find_overlapping_object(&found);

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
                    func_004CF640(&direction.x);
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
                        other_actor->push_velocity *= 1.5f;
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

    heading = func_00142148(offset->z, offset->x);
    FieldVec4A move(0.0f, 0.0f, 0.0f, 1.0f);
    float step = 0.0f;

    while (step < 0.87266463f)
    {
        step += 0.1308997f;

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
                static_cast<LibTransform*>(actor->transform)->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                static_cast<LibTransform*>(actor->transform)->update_transform_matrix();
                mark_transpose_current(static_cast<LibTransform*>(actor->transform));
                D_001B656C = D_001B6438;
                D_001B6570 = other->data->prefix.records;
                blocked = func_0045EBD0(hit.owner, reinterpret_cast<FieldShapeOwner18*>(other->data + 1));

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

        if (list->field_find_overlapping_object(&found))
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
 * @param heading Heading it moves along.
 * @param fall_speed Starting vertical speed.
 * @param forward_speed Speed along the heading.
 */
void launch_actor(FieldActorLaunchView* object, float heading, float fall_speed, float forward_speed)
{
    s32 airborne = (object->actor_flags & ACTOR_FLAG_AIRBORNE) ? 1 : 0;

    if (!airborne)
    {
        object->fall_speed = fall_speed;
        object->forward_speed = forward_speed;
        object->move_heading = heading;
        object->actor_flags |= ACTOR_FLAG_AIRBORNE;
    }
}

/**
 * @brief End the actor's event: clear ACTOR_FLAG_IN_EVENT, go back to the movement mode it had before the event, turn
 *        back to its pre-event rotation unless ACTOR_FLAG_NO_EVENT_TURN or ACTOR_FLAG_NO_TURN_BACK forbid it, and hold the face for 15 ticks.
 */
void FieldCharacterEventView::end_event()
{
    actor_flags &= ~ACTOR_FLAG_IN_EVENT;
    move_mode = event_move_mode;

    if ((actor_flags & ACTOR_FLAG_NO_EVENT_TURN) == 0 && (actor_flags & ACTOR_FLAG_NO_TURN_BACK) == 0)
    {
        set_rotation_and_facing(this, &event_rotation, 0.25f);
    }

    event_face_timer = 15.0f;
}

/**
 * @brief Run FieldActor's handler, then take the actor's ground position and pending pose, and unless flag
 * 0x20 is set, turn towards the focus actor over a quarter second.
 */
void FieldCharacterActor::run_event_script()
{
    FieldActor::run_event_script();

    if (event_face_timer == 0.0f)
    {
        event_rotation = rotation;
    }

    if (move_mode == MOVE_MODE_PUSHED)
    {
        event_move_mode = pushed_move_mode;
    }
    else
    {
        event_move_mode = move_mode;
    }

    move_mode = MOVE_MODE_NONE;

    if (!has_actor_flags(ACTOR_FLAG_NO_EVENT_TURN))
    {
        FieldVec4B direction = static_cast<FieldActor*>(g_field_context_ref->context->player)->position;
        direction -= reinterpret_cast<const FieldVec4B&>(position);
        direction.y = 0.0f;
        direction.w = 0.0f;
        face_direction(&direction, 0.25f);
        velocity = *reinterpret_cast<FieldVec4A*>(&direction);
    }
}

/**
 * @brief Release the character's shadow, if it has one.
 * @param object Character actor.
 */
void field_character_release_shadow(void* object)
{
    FieldCharacterReflectionView* owner = static_cast<FieldCharacterReflectionView*>(object);
    FieldListObject* attached = static_cast<FieldListObject*>(owner->reflection);

    if (attached != 0)
    {
        attached->release();
        owner->reflection = 0;
    }
}

/**
 * @brief Play the actor's idle motion, then go back to its default (or alternate idle) key table and movement state 0.
 * @param object Actor to reset.
 */
void reset_to_idle(FieldCharacterMotionView* object)
{
    reinterpret_cast<FieldAnimatedActor*>(object)->FieldAnimatedActor::play_idle_motion();
    object->key_table = object->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
    object->move_state = 0;
}

/**
 * @brief Set the movement state; MOVE_STATE_SCRIPTED also clears the eye blend's morph weight and value.
 * @param state Movement state.
 */
void FieldCharacterMotionView::set_character_move_state(s32 state)
{
    this->move_state = state;

    if (state == MOVE_STATE_SCRIPTED)
    {
        FieldFaceBlendState* blend = this->eye_blend;

        if (blend != 0)
        {
            if (blend->morph != 0)
            {
                lib_morph_target_set_weight(blend->morph, 0.0f);
            }

            if (blend->cells != 0)
            {
                blend->cells->cell = 0;
            }
        }
    }
}

/**
 * @brief Pass a mouth shape to the actor's face cells, or to its four mouth morphs when it has none.
 *
 * When the mouth opens or closes, or the face's hold timer has run out, the face takes the shape and the timer
 * restarts at a random 5 to 14. Without face cells, shape zero fades every mouth morph with a goal back to
 * zero; otherwise the morph numbered by the shape fades to the weight and the others fade out, over 5 frames.
 * @param mouth_shape Mouth shape, or zero for closed; nonzero also sets blink_timer to 5.
 * @param weight Weight from 0 to 1 for the morph numbered by the shape.
 */
void FieldCharacterActor::send_face_event(u8 mouth_shape, float weight)
{
    if (mouth_shape)
    {
        blink_timer = 5.0f;
    }

    if (face)
    {
        if ((mouth_shape == 0 && face->expression) || (mouth_shape != 0 && !face->expression))
        {
            face_hold_timer = 0.0f;
        }

        if (face_hold_timer <= 0.0f)
        {
            face->expression = mouth_shape;
            face_hold_timer = field_random_spread(10) + 5;
        }
    }
    else if (mouth_shape == 0)
    {
        for (s32 i = 0; i < 4; i++)
        {
            FieldMorphFade* slot = static_cast<FieldMorphFade*>(mouth_morphs[i]);

            if (slot && slot->goal != 0.0f)
            {
                slot->start(0.0f, 5.0f);
            }
        }
    }
    else
    {
        float scaled = 100.0f * weight;

        for (s32 i = 0; i < 4; i++)
        {
            FieldMorphFade* slot = static_cast<FieldMorphFade*>(mouth_morphs[i]);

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
 * @brief Lift a foot off the ground: clear both planted flags, set both raised flags and zero the ground height.
 * @param foot Foot to lift.
 */
static inline void lift_foot(FieldFootPlacement* foot)
{
    foot->just_lifted = foot->just_landed = 0;
    foot->lifted = foot->landed = 1;
    foot->ground_height = 0.0f;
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

    s32 planted = move_state != MOVE_STATE_REACTION;
    static_cast<FieldFootPlacement*>(left_foot)->update(planted);
    static_cast<FieldFootPlacement*>(right_foot)->update(planted);

    if (!(landing_timer <= 0.0f))
    {
        landing_timer -= g_frame_ticks;
        lift_foot(static_cast<FieldFootPlacement*>(left_foot));
        lift_foot(static_cast<FieldFootPlacement*>(right_foot));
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

        if (kind > 12)
        {
            kind = 9;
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

        if (has_actor_flags(ACTOR_FLAG_ON_EDGE) && !has_actor_flags(ACTOR_FLAG_EDGE_CLIMBING))
        {
            u8 step = step_sound_bank >= 2 ? 0 : step_sound_bank;

            id = (u8)(kind - 1) + step * 9 + 0x124;
        }
        else
        {
            u8 step = step_ground_kind >= 11 ? 0 : step_ground_kind;

            id = step * 22 + (u8)(kind - 1) * 2 + 0x32;
        }

        if (move_state != 0 && move_state != 2)
        {
            id++;
        }
    }
    else
    {
        id = step_sound;
    }

    s32 volume = resident_random_range(0x68, 0x80);
    s32 pan = resident_random_range(-0xC4, 0xC4);
    bool played = false;

    if (static_cast<FieldFootPlacement*>(left_foot)->just_landed)
    {
        FieldSoundObject* sound = new (0) FieldSoundObject;

        if (sound)
        {
            setup_object_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, reinterpret_cast<const FieldSoundSourceView*>(this),
                          g_left_foot_name, id, volume, pan, 0);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
            played = true;
        }
    }

    if (static_cast<FieldFootPlacement*>(right_foot)->just_landed)
    {
        FieldSoundObject* sound = new (0) FieldSoundObject;

        if (sound)
        {
            setup_object_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, reinterpret_cast<const FieldSoundSourceView*>(this),
                          g_right_foot_name, id, volume, pan, 0);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
            played = true;
        }
    }

    step_ground_kind = g_field_context_ref->context->loader->step_ground_kind;
    return played;
}

/**
 * @brief Give the actor a shadow when it has a scene, the map is outside 699 to 801 and its shape channel has shadow
 * shapes.
 * @param object Character actor.
 */
void field_character_create_shadow(void* object)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(object);
    ResidentContextLoader* field = g_field_context_ref->context->loader;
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

            static_cast<FieldReflectionObject*>(actor->reflection)->build_items(actor);
        }
    }
}

extern const char g_left_toe_name[];
extern const char g_left_step_name[];
extern const char g_right_toe_name[];
extern const char g_right_step_name[];
extern const char g_head_entry_name[];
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
        /**
         * @brief Allocate through the Lib heap.
         * @param size Allocation size.
         * @return Storage or null.
         */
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

/** Face state an actor allocates for its face. */
class FieldFaceState : public FieldFaceCells
{
    public:
        /** @brief Start with no target, a zero timer and every counter clear. */
        FieldFaceState()
        {
            target = 0;
            expression = 0;
            row = 0;
            shown_expression = 0;
            stage = 0;
            timer = 0.0f;
            holding = 0;
        }
};

/**
 * @brief Find a model's render channel of a kind and flag.
 * @param model Model to search.
 * @param kind Channel kind.
 * @param flag Channel flag byte.
 * @return Channel, or null.
 */
static inline LibRenderChannel* find_model_channel(LibModel* model, u32 kind, u8 flag)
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

        if (channel->unk3c == kind && channel->unk40 == flag)
        {
            return channel;
        }
    }

    return 0;
}

/**
 * @brief Find the first render channel of a kind and flag on any of an actor's models.
 * @param actor Actor whose models to search.
 * @param kind Channel kind.
 * @param flag Channel flag byte.
 * @return Channel, or null.
 */
static inline LibRenderChannel* find_actor_channel(FieldCharacterActor* actor, u32 kind, u8 flag)
{
    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->scene), 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->scene), model)))
    {
        LibRenderChannel* channel = find_model_channel(model, kind, flag);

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
 * @brief Set up an actor's feet, look-at helper, blend state, morph fades, face state and map effect from its
 * models.
 * @param object Actor to set up.
 */
void setup_actor_helpers(void* object)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(object);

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

        static_cast<FieldLookAtState*>(actor->look_at)->apply_look_at_settings(0, 0, 0, 0.0f, 1.0f, 1.0f);
    }
    else
    {
        static_cast<FieldLookAtState*>(actor->look_at)->bind_to_actor(actor);
    }

    FieldFaceBlendState* blend = static_cast<FieldFaceBlendState*>(operator new(0x80, 0));

    if (blend)
    {
        blend = blend->init_for_actor(actor);
    }

    actor->eye_blend = blend;

    if (!actor->eye_blend)
    {
        return;
    }

    LibModel* face_model = 0;

    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->scene), 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->scene), model)))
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
            case 2:
            {
                LibMorphTarget* morph = static_cast<LibMorphTarget*>(static_cast<LibListObject*>(node));
                s32 index = morph->shape->id;

                switch (index)
                {
                case 0:
                    actor->eye_blend->morph = morph;
                    break;
                case 1 ... 4:
                {
                    FieldMorphFade** fade = reinterpret_cast<FieldMorphFade**>(&actor->mouth_morphs[index - 1]);
                    delete *fade;
                    *fade = 0;
                    *fade = new (0) FieldLatchedMorphFade;
                    (*fade)->target = morph;
                    break;
                }
                case 5 ... 10:
                {
                    FieldMorphFade** fade = reinterpret_cast<FieldMorphFade**>(&actor->expression_morphs[index - 5]);
                    delete *fade;
                    *fade = 0;
                    *fade = new (0) FieldMorphFade;
                    (*fade)->target = morph;
                    break;
                }
                }

                break;
            }
            case 5:
                actor->eye_blend->unk10 = reinterpret_cast<FieldBlendTarget28F710*>(node);
                break;
            }
        }
    }

    if (!actor->eye_blend->morph)
    {
        LibRenderChannel* cells = find_actor_channel(actor, 4, 1);

        if (cells)
        {
            FieldFaceBlendState* state = actor->eye_blend;
            state->cells = reinterpret_cast<FieldCellTarget*>(cells);
            state->blink_timer = 10.0f;
            state->unk35[1] = 4;
            state->eye_row = 0;
        }
        else
        {
            cells = find_actor_channel(actor, 2, 1);

            if (cells)
            {
                FieldFaceBlendState* state = actor->eye_blend;
                state->cells = reinterpret_cast<FieldCellTarget*>(cells);
                state->blink_timer = 10.0f;
                state->unk35[1] = 2;
                state->eye_row = 0;
            }
        }
    }

    LibRenderChannel* child = find_actor_channel(actor, 1, 1);
    FieldFaceBlendState* state = actor->eye_blend;
    state->child = reinterpret_cast<FieldCellTarget*>(child);
    state->value = 0;

    if (!actor->eye_blend->unk10)
    {
        LibRenderChannel* second = find_actor_channel(actor, 1, 0);
        LibRenderChannel* first = find_actor_channel(actor, 2, 0);
        state = actor->eye_blend;
        state->unk14 = reinterpret_cast<LibBlendSubTarget*>(first);
        state->unk18 = reinterpret_cast<LibBlendSubTarget*>(second);
    }

    actor->eye_blend->model = face_model;

    if (!actor->mouth_morphs[0] && !actor->mouth_morphs[1] && !actor->mouth_morphs[2] && !actor->mouth_morphs[3])
    {
        actor->face = new (0) FieldFaceState;

        if (!actor->face)
        {
            return;
        }

        LibRenderChannel* cells;

        if ((cells = find_actor_channel(actor, 5, 1)))
        {
            FieldFaceCells* face = actor->face;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 5;
        }
        else if ((cells = find_actor_channel(actor, 3, 1)))
        {
            FieldFaceCells* face = actor->face;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 3;
        }
        else if ((cells = find_actor_channel(actor, 7, 1)))
        {
            FieldFaceCells* face = actor->face;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 7;
        }
        else if ((cells = find_actor_channel(actor, 6, 1)))
        {
            FieldFaceCells* face = actor->face;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 6;
        }
    }

    field_character_create_shadow(actor);
    actor->head_entry = actor->scene ? reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_head_entry_name)) : 0;

    if (!actor->map_effect)
    {
        LibRenderChannel* target = 0;
        float cycle;
        LibModel* model;

        if ((model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_scroll_model_name_i))))
        {
            target = find_model_channel(model, 0x100, 0);
            cycle = 250.0f;
        }
        else if ((model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_scroll_model_name_k))))
        {
            target = find_model_channel(model, 0x101, 0);
            cycle = 150.0f;
        }
        else
        {
            model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_scroll_model_name_o));

            if (model)
            {
                target = find_model_channel(model, 0x102, 0);
                cycle = 250.0f;
            }
        }

        if (target)
        {
            actor->map_effect = new (0) FieldScrollEffect;
            FieldScrollEffect* effect = static_cast<FieldScrollEffect*>(actor->map_effect);
            effect->target = reinterpret_cast<LibBlendSubTarget*>(target);
            effect->cycle = cycle;
            effect->speed = 128.0f / cycle;
        }
    }

    if (!actor->map_effect)
    {
        LibRenderChannel* targets[4];

        for (s32 i = 0; i < 4; i++)
        {
            targets[i] = 0;
        }

        LibModel* model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_scroll_pair_model_name_1));

        if (model)
        {
            targets[0] = find_model_channel(model, 0x100, 0);
            targets[1] = find_model_channel(model, 0x101, 0);
        }

        model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_scroll_pair_model_name_2));

        if (model)
        {
            targets[2] = find_model_channel(model, 0x100, 0);
            targets[3] = find_model_channel(model, 0x101, 0);
        }

        if (targets[0] || targets[1] || targets[2] || targets[3])
        {
            actor->map_effect = new (0) FieldScrollPairEffect;
            FieldScrollPairEffect* effect = static_cast<FieldScrollPairEffect*>(actor->map_effect);

            for (s32 i = 0; i < 4; i++)
            {
                effect->targets[i] = reinterpret_cast<LibBlendSubTarget*>(targets[i]);
            }
        }
    }

    if (!actor->map_effect)
    {
        LibModel* model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_color_pulse_model_name));

        if (model)
        {
            LibRenderChannel* glow = find_model_channel(model, 0, 2);
            actor->map_effect = new (0) FieldColorPulseEffect;
            FieldColorPulseEffect* effect = static_cast<FieldColorPulseEffect*>(actor->map_effect);
            effect->model = model;
            effect->glow = reinterpret_cast<LibBlendSubTarget*>(glow);
        }
    }
}
#pragma pop

/**
 * @brief Reset the look-at helper to its defaults, with no target and no head or spine entry.
 */
void FieldLookAtState::reset_look_at()
{
    head = 0;
    spine = 0;
    index = 0;
    mode = 1;
    flags = 0;
    gesture_angle = 0.0f;
    gesture_time = 0.0f;
    turn_speed = 1.0f;
    gesture_speed = 1.0f;
    tracking = 0;
    nod_rising = 0;
    nod_falling = 0;
    max_distance = 500.0f;
    head_angles.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look_angles.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    unk30.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    target_object = 0;
}

/**
 * @brief Load the 'CHAR' model of every alternative model node, then make sure the actor's own model has a flagged
 * node, refresh the actor and parent its transform to the field root's.
 * @param object Actor to update.
 * @param key Load key passed through to the base load.
 * @return 1 on success, 0 when the actor is not ready or the node can't be allocated.
 */
s32 load_alternative_models(void* object, s32 key)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(object);

    if (!actor->FieldAnimatedActor::load_resource(key))
    {
        return 0;
    }

    FieldAlternateModelNode* found = 0;
    LibListSentinel* node = &actor->alternate_models.sentinel;

    for (;;)
    {
        node = node->next;

        if (&actor->alternate_models.sentinel == node)
        {
            break;
        }

        FieldAlternateModelNode* shape = reinterpret_cast<FieldAlternateModelNode*>(node);

        if (shape->is_own_model)
        {
            found = shape;
        }
        else
        {
            void* resource = g_field_context_ref->context->archives->find_entry_data('CHAR', shape->key, 0);

            if (resource != 0)
            {
                D_001B6434 = actor;
                shape->build_model(resource, shape->key);
                D_001B6434 = 0;
            }
        }
    }

    if (found == 0)
    {
        found = new FieldAlternateModelNode;

        if (found == 0)
        {
            return 0;
        }

        actor->alternate_models.append_node(found, -1);
    }

    LibScene* model = static_cast<LibScene*>(actor->scene);
    found->is_own_model = 1;
    found->model = model;
    found->current = 1;
    setup_actor_helpers(actor);

    if (actor->transform)
    {
        FieldObjectManager* root = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager);

        if (root != 0)
        {
            static_cast<LibTransform*>(actor->transform)->parent_transform = &root->root_transform;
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
        LibMatrix44Value rotation_matrix = func_004CE980(reinterpret_cast<const FieldVec4B&>(rotation));
        func_00433730(&rotation_matrix, &ahead, &ahead);
        ahead.x += position.x;
        ahead.z += position.z;
        ahead.y = ground_height;
        FieldLoader* scene = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);
        D_001B6288 = actor_kind == 0 ? 2 : 1;
        D_001B628C = 0xFF;
        ground_ahead = scene->ground_height_at(&ahead, 0);
        previous_slope = slope;
        slope = func_00142148(ground_height - ground_ahead, 5.0f);
    }

    return ground_height;
}

/**
 * @brief Read the actor's float at offset 0xA4.
 * @param actor Actor to read.
 * @return The value at offset 0xA4.
 */
static inline float actor_unka4(const FieldCharacterActor* actor)
{
    return actor->height;
}

/**
 * @brief Steer the actor towards a target, turning away from walls in front of it.
 * @param target Target position.
 * @param reset Nonzero clears the steering state and the output.
 * @param out Receives the velocity.
 * @param direction Direction to use instead of the one towards the target, or null.
 * @return Zero when there is no current object to test against, otherwise one.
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
            func_004CF640(&offset.x);
            result.set(offset);
        }
        else
        {
            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            actor_flags |= ACTOR_FLAG_STEERING;

            if (!steer_blocked)
            {
                steer_heading = func_00142148(offset.z, offset.x);
                steer_offset = 0.0f;
                steer_hold = 3;
            }

            D_001B6288 = 1;
            D_001B628C = 0xFF;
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

            float reach = 0.75f * static_cast<FieldBoundShapeChannel*>(shape_channel)->volume.spheres[0].w;
            side.x = reach * lib_cosine_degree9(HALF_PI + angle);
            side.z = reach * lib_sine_degree9(HALF_PI + angle);
            float step = 100.0f * steer_hold;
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

            FieldListLinks* list = static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
            FieldVec4B from;
            FieldVec4B to;
            from = reinterpret_cast<const FieldVec4B&>(position) + side;
            from.y -= 15.0f;
            to = from + ahead;
            s32 hit = func_0045BD20(shape, &from, &to) & 0xFF;
            hit = (hit | list->field_test_listed_shapes(this, &from, &to)) & 0xFF;
            from.y -= 0.75f * actor_unka4(this);
            to.y -= 0.75f * actor_unka4(this);
            hit = (hit | func_0045BD20(shape, &from, &to)) & 0xFF;
            hit = (hit | list->field_test_listed_shapes(this, &from, &to)) & 0xFF;
            from = reinterpret_cast<const FieldVec4B&>(position) - side;
            from.y -= 15.0f;
            to = from + ahead;
            hit = (hit | func_0045BD20(shape, &from, &to)) & 0xFF;
            hit = (hit | list->field_test_listed_shapes(this, &from, &to)) & 0xFF;
            from.y -= 0.75f * actor_unka4(this);
            to.y -= 0.75f * actor_unka4(this);
            hit = (hit | func_0045BD20(shape, &from, &to)) & 0xFF;
            hit = (hit | list->field_test_listed_shapes(this, &from, &to)) & 0xFF;

            if (hit)
            {
                steer_blocked = 1;
                steer_hold--;

                if (steer_hold <= 0)
                {
                    steer_hold = 3;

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
                func_004CF640(&result.x);
                result *= move_speed;
            }
            else
            {
                float heading = func_00142148(offset.z, offset.x);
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
                steer_hold = 3;
                float scale = 1.0f;

                if (distance > 300.0f)
                {
                    scale += (distance - 300.0f) / 200.0f;

                    if (scale > 1.75f)
                    {
                        scale = 1.75f;
                    }
                }

                float speed = move_speed * scale;
                result.x = lib_cosine_degree9(angle);
                result.y = 0.0f;
                result.z = lib_sine_degree9(angle);
                result.w = 1.0f;
                func_004CF640(&result.x);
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
    return func_004CF7C0(left, right);
}

/**
 * @brief Work out the actor's move for this frame from its movement mode, then update its face and attached objects.
 */
void FieldCharacterActor::update_movement()
{
    if (is_streamed && (!load_requested || !load_finished))
    {
        return;
    }

    start_motion_step(this);
    FieldVec4B velocity(0.0f, 0.0f, 0.0f, 1.0f);

    if (!is_active() || g_field_context_ref->context->state_flags.menu_open || field_list_window_open(g_field_context_ref) || field_frame_ticks() == 0.0f)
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
        float cosine = lib_cosine(move_heading);
        float sine = lib_sine(move_heading);
        FieldVec4B heading(-sine, 0.0f, cosine, 1.0f);
        FieldVec4B angles(0.0f, 0.0f, 0.0f, 0.0f);
        lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&heading), 0.0f);
        FieldVec4B quaternion;
        lib_quaternion_from_euler(&quaternion, &angles.x);
        LibMatrix44Value matrix = func_004CE930(reinterpret_cast<const FieldVec4B&>(rotation)) * func_004CE930(quaternion);
        func_00433730(&matrix, &forward, &forward);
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
                wander_target.x = wander_center.x + (2.0f * wander_center.w * (field_random() & 0xFFFF) / 65536.0f - wander_center.w);

                if (wander_drop)
                {
                    wander_target.y = wander_center.y - wander_drop * (field_random() & 0xFFFF) / 65536.0f;
                }
                else
                {
                    wander_target.y = wander_center.y + (2.0f * wander_center.w * (field_random() & 0xFFFF) / 65536.0f - wander_center.w);
                }

                wander_target.z = wander_center.z + (2.0f * wander_center.w * (field_random() & 0xFFFF) / 65536.0f - wander_center.w);

                if (field_motion_flag(this, ACTOR_FLAG_FLYING))
                {
                    float ground =
                        wander_ground_offset + reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground_height_at(&wander_target, 0);

                    if (ground < wander_target.y)
                    {
                        wander_target.y = ground;
                    }
                }

                if (shape_channel)
                {
                    FieldVec4B ahead = wander_target - reinterpret_cast<const FieldVec4B&>(this->position);
                    ahead.w = 1.0f;
                    func_004CF640(&ahead.x);
                    ahead = ahead * (3.0f * actor_radius(this)) + reinterpret_cast<const FieldVec4B&>(this->position);
                    static_cast<LibTransform*>(transform)->set_translation_vector(reinterpret_cast<const LibVector4*>(&ahead));
                    static_cast<LibTransform*>(transform)->update_transform_matrix();
                    mark_transpose_current(static_cast<LibTransform*>(transform));
                    FieldShapeChannel* channel = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object)->shape_channel;

                    if (channel && channel->test_resource(shape_channel->get_shape()))
                    {
                        static_cast<LibTransform*>(transform)->set_translation_vector(reinterpret_cast<const LibVector4*>(&this->position));
                        static_cast<LibTransform*>(transform)->update_transform_matrix();
                        break;
                    }

                    FieldObjectManagerView* list = reinterpret_cast<FieldObjectManagerView*>(owner);
                    FieldActor* found = this;

                    if (list->field_find_overlapping_object(&found))
                    {
                        static_cast<LibTransform*>(transform)->set_translation_vector(reinterpret_cast<const LibVector4*>(&this->position));
                        static_cast<LibTransform*>(transform)->update_transform_matrix();
                        break;
                    }

                    static_cast<LibTransform*>(transform)->set_translation_vector(reinterpret_cast<const LibVector4*>(&this->position));
                    static_cast<LibTransform*>(transform)->update_transform_matrix();
                    wander_target.w = -1.0f;
                }
            }
            else if (wander_target.w > 0.0f)
            {
                wander_target.w -= field_frame_ticks();

                if (wander_target.w <= 0.0f)
                {
                    wander_target.w = 0.0f;
                }

                break;
            }

            velocity.x = wander_target.x - this->position.x;
            velocity.y = wander_target.y - this->position.y;
            velocity.z = wander_target.z - this->position.z;
            velocity.w = wander_target.w;

            if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                velocity.y = 0.0f;
            }

            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity));
            float speed = field_vector_length(displacement);

            if (distance <= speed && !(actor_flags & (ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP)))
            {
                wander_target.w = resident_random_range(0, 360);
            }
            else if (speed == 0.0f || (actor_flags & ACTOR_FLAG_HIT_MAP))
            {
                wander_target.w -= field_frame_ticks();

                if (wander_target.w < -60.0f)
                {
                    if (type_flags & FIELD_TYPE_ENEMY)
                    {
                        wander_target.w = resident_random_range(0, 180);
                    }
                    else
                    {
                        wander_target.w = resident_random_range(0, 360);
                    }
                }
            }

            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= move_speed;
            velocity.w = 1.0f;
            break;
        }

        case MOVE_MODE_FOLLOW:
        {
            FieldObject* leader = reinterpret_cast<FieldObject*>(
                static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(follow_target_id, 8));

            if (!leader)
            {
                break;
            }

            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(leader->position);
            offset -= home_position;

            if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                offset.y = 0.0f;
            }

            float moved = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            const FieldVec4A* position = &leader->position;
            offset.set(*position);
            LibMatrix44Value matrix;
            quaternion_matrix(&matrix, &leader->rotation);
            FieldVec4B place;
            func_00433730(&matrix, &formation_rotation, &place);
            offset = offset + place - reinterpret_cast<const FieldVec4B&>(this->position);

            if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                offset.y = 0.0f;
            }

            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            bool reset = (follow_max_distance != 0.0f && moved > follow_max_distance) || distance < follow_min_distance || distance < 80.0f;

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

            if (follows_track || (actor_flags & ACTOR_FLAG_HIT_MAP) || ((actor_flags & ACTOR_FLAG_STOP_TRACK_ON_DEFLECT) && (actor_flags & ACTOR_FLAG_DEFLECTED)))
            {
                move_mode = paused_move_mode;
                break;
            }

            velocity.set(this->position);
            follows_track = motion_track->advance(&velocity, field_motion_flag(this, ACTOR_FLAG_FLYING));

            if (follows_track)
            {
                if (!stays_grounded)
                {
                    FieldVec4B still(0.0f, 0.0f, 0.0f, 0.0f);
                    move_by_velocity(still, 0);
                    track_end_point(motion_track, velocity);
                    velocity.w = 1.0f;
                    velocity -= reinterpret_cast<const FieldVec4B&>(this->position);

                    if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
                    {
                        velocity.y = 0.0f;
                    }

                    float speed = field_vector_length(displacement);
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity));

                    if (speed < distance && distance > 2.0f)
                    {
                        if (speed < 0.1f)
                        {
                            speed = 0.1f;
                        }

                        lib_normalize_vector3(&velocity.x);
                        velocity *= speed;
                        velocity.w = 1.0f;
                        follows_track = 0;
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

                if (!stays_grounded)
                {
                    if (((update_mode & TRACK_UPDATE_WALK) && (update_mode & TRACK_UPDATE_FACE_MOVE) && field_frame_ticks() != 0.0f) ||
                        !(update_mode & TRACK_UPDATE_WALK))
                    {
                        reinterpret_cast<FieldVec4B&>(facing).set(velocity);
                        reinterpret_cast<FieldVec4B&>(this->velocity).set(velocity);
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

            if (update_mode & TRACK_UPDATE_WALK)
            {
                move_by_velocity(velocity, 0);
                velocity *= 138.8889f * field_frame_seconds();

                if ((update_mode & TRACK_UPDATE_FACE_MOVE) && field_frame_ticks() != 0.0f)
                {
                    reinterpret_cast<FieldVec4B&>(facing).set(velocity);
                    reinterpret_cast<FieldVec4B&>(this->velocity).set(velocity);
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

            if (!(pushed_distance < 100.0f) || (actor_flags & (ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP)))
            {
                if (move_mode == MOVE_MODE_PUSHED)
                {
                    move_mode = pushed_move_mode;
                }

                pushed_distance = 0.0f;
                reset = true;
            }
            else
            {
                goal = push_velocity * 100.0f + reinterpret_cast<const FieldVec4B&>(this->position);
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

    if (eye_blend)
    {
        eye_blend->advance_frame();
    }

    for (s32 i = 0; i < 6; i++)
    {
        if (expression_morphs[i])
        {
            static_cast<FieldMorphFade*>(expression_morphs[i])->update();
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (mouth_morphs[i])
        {
            static_cast<FieldMorphFade*>(mouth_morphs[i])->update();
        }
    }

    if (face)
    {
        face->apply_face_cell();
    }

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

    for (i = 0; i < 8; i++)
    {
        if (shape_contacts[i].shape && shape_contacts[i].shape->script_offset == shape->script_offset &&
            shape_contacts[i].shape->event_arg == shape->event_arg)
        {
            shape_contacts[i].active = 1;
            return 0;
        }
    }

    for (i = 0; i < 8; i++)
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
 * @brief Test a rectangular shape's enable bit.
 * @param shape Shape to test.
 * @return True when it is enabled.
 */
static inline bool rectangle_enabled(const FieldScriptRectShape* shape)
{
    if (shape->triggers & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test a cylindrical shape's enable bit.
 * @param shape Shape to test.
 * @return True when it is enabled.
 */
static inline bool cylinder_enabled(const FieldScriptCylinderShape* shape)
{
    if (shape->triggers & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Drop recorded shapes that were removed or disabled, then run the context's shape list for the actor and its
 * slot-19 handler.
 * @param kind Shape evaluation kind; zero also allows the actor's own handler.
 * @return Bit 0 when a shape dispatched a command, bit 1 when the actor's handler fired.
 */
u8 FieldCharacterActor::update_overlapping_shapes(u8 kind)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        FieldEventShape* shape = shape_contacts[i].shape;

        if (shape)
        {
            if (!(shape->shape_kind & EVENT_SHAPE_CONDITIONAL))
            {
                if (shape->shape_kind & EVENT_SHAPE_RECT)
                {
                    if (!rectangle_enabled(static_cast<FieldScriptRectShape*>(shape)))
                    {
                        shape_contacts[i].shape = 0;
                    }
                }
                else
                {
                    if (!cylinder_enabled(static_cast<FieldScriptCylinderShape*>(shape)))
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
        test_script_shapes(static_cast<LibUpdateList*>(context->event_shapes), this, kind))
    {
        result |= 1;
    }

    if (kind == 0)
    {
        context = g_field_context_ref->context;

        if (!context->script->event_active && !context->action_prompt_active && run_contact_handler())
        {
            result |= 2;
        }
    }

    for (i = 0; i < 8; i++)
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
 * @return True when the base allows it, the context and the object are not held, and the active bits allow it.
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
 * @brief Run the actor's base update unless the field is paused or the actor is busy.
 * @return True while the actor reports itself busy, otherwise false.
 */
bool FieldCharacterActor::update_unless_paused()
{
    if (g_field_context_ref->context->state_flags.menu_open || field_list_window_open(g_field_context_ref))
    {
        return 0;
    }

    if (!is_active())
    {
        if (motions_pending && !FieldAnimatedActor::load_next_animations() && !field_motion_flag(this, ACTOR_FLAG_FLYING) && !in_base_update)
        {
            in_base_update = 1;
            position.y = query_ground_height();
        }

        this->FieldActor::update();
        return 0;
    }

    in_base_update = 0;
    return 1;
}
#pragma pop

/**
 * @brief Reload the actor's resource, then reset its state flags.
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
        actor->fade_in_timer = 0;
        FieldCharacterUnloadRequest* request = new (0) FieldCharacterUnloadRequest;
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

/** Partial view of the field context's object at offset 0x08. */
struct FieldContext08Scale
{
    u8 unk00[0x44];
    float unk44;
};

/**
 * @brief Read the float at offset 0x44 of the field context's object at offset 0x08.
 * @return The value.
 */
static inline float field_context_unk44()
{
    return reinterpret_cast<FieldContext08Scale*>(g_field_context_ref->context->loader)->unk44;
}

/**
 * @brief Stream a streamed actor: within range of the camera, load its resources and queue a reload request; once it
 * has been out of range for STREAM_FADE_TICKS, request an unload. Fades it in and out with alpha fade commands.
 */
void FieldCharacterActor::pre_update()
{
    if (is_streamed)
    {
        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
        const FieldVec4A& center = camera->focus.current_position;
        FieldDelta flat = field_delta(position, center);
        flat.y = 0.0f;
        float distance = field_length(flat);
        FieldArchiveListView* resources = g_field_context_ref->context->archives;
        float radius = static_cast<FieldCamera*>(g_field_context_ref->context->camera)->focus_distance;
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

                if (load_character_resources(resources, (u32)resource_key, motion_set, is_positive(field_context_unk44())) != 0)
                {
                    resources->increment_counters((u32)resource_key, motion_set);
                    FieldCharacterUnloadRequest* request = new (0) FieldCharacterUnloadRequest;
                    request->bind(this, STREAM_STAGE_RELOAD);
                    g_update_list->append_node(request, -1);
                    load_finished = 1;
                }
            }

            fade_in_timer = STREAM_FADE_TICKS;
        }
        else if (fade_in_timer > 0.0f)
        {
            fade_in_timer -= g_frame_ticks;
        }
        else
        {
            field_character_request_unload(this, 0);
        }

        if (!fades_in)
        {
            if (fade_in_timer > 0.0f && fade_in_timer < STREAM_FADE_TICKS)
            {
                reinterpret_cast<FieldListLinks*>(&commands)->remove_commands_with_code(0x10013);
                reinterpret_cast<FieldListLinks*>(&commands)->remove_commands_with_code(0x10014);
                commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, STREAM_FADE_TICKS), -1);
                fades_in = 1;
            }
        }
        else if (fade_in_timer == STREAM_FADE_TICKS && load_finished && !is_hidden)
        {
            reinterpret_cast<FieldListLinks*>(&commands)->remove_commands_with_code(0x10013);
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
    idle_time += field_frame_ticks();

    if (blink_timer > 0.0f)
    {
        blink_timer -= field_frame_ticks();

        if (blink_timer <= 0.0f)
        {
            blink_timer = 0.0f;
        }
    }

    if (face_hold_timer > 0.0f)
    {
        face_hold_timer -= field_frame_ticks();
    }

    pre_update();

    if (!is_streamed && rebuild_slots)
    {
        rebuild_slots = 0;

        for (s32 i = 0; i < 4; i++)
        {
            if (dangling_slots[i])
            {
                delete dangling_slots[i];
                dangling_slots[i] = 0;
            }
        }

        fill_slots_from_scene(1);
    }

    if (event_face_timer > 0.0f)
    {
        event_face_timer -= field_frame_ticks();

        if (event_face_timer <= 0.0f)
        {
            event_face_timer = 0.0f;
        }
    }

    update_footsteps();

    if (look_at)
    {
        ((FieldLookAtState*)look_at)->turn_head();
    }

    if (reflection)
    {
        reflection->update();
    }

    if (map_effect)
    {
        static_cast<FieldMapEffect*>(map_effect)->update();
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
                target = lean_scale * func_00141F48(dot3(&displacement, &previous_displacement) / (speed * previous)) * speed * speed * 0.5f;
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
void FieldMapEffect::update()
{
}

/**
 * @brief Run the base unload, then let go of the actor's shape models, held request and motion state.
 * @param mode Release mode; zero also forgets that a streamed actor's resources finished loading.
 */
void FieldCharacterActor::unload(s32 mode)
{
    FieldAnimatedActor::unload(mode);
    LibListSentinel* node = &alternate_models.sentinel;

    for (;;)
    {
        node = node->next;

        if (&alternate_models.sentinel == node)
        {
            break;
        }

        FieldAlternateModelNode* shape = reinterpret_cast<FieldAlternateModelNode*>(node);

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
        static_cast<LibTransform*>(transform)->parent_transform = 0;
    }
}

/**
 * @brief Free the helpers setup_actor_helpers creates (feet, eye blend, morphs, face state, map effect) and clear
 * the look-at helper's two counters.
 * @param actor Actor to update.
 * @param mode Release mode; the actor's own release passes zero.
 */
void release_actor_helpers(FieldCharacterActor* actor, s32 mode)
{
    FieldLookAtState* look_at = static_cast<FieldLookAtState*>(actor->look_at);

    if (look_at)
    {
        look_at->head = 0;
        look_at->target_object = 0;
    }

    operator delete(actor->left_foot);
    actor->left_foot = 0;
    operator delete(actor->right_foot);
    actor->right_foot = 0;
    operator delete(actor->eye_blend);
    actor->eye_blend = 0;

    for (s32 i = 0; i < 4; i++)
    {
        operator delete(actor->mouth_morphs[i]);
        actor->mouth_morphs[i] = 0;
    }

    for (s32 i = 0; i < 6; i++)
    {
        operator delete(actor->expression_morphs[i]);
        actor->expression_morphs[i] = 0;
    }

    operator delete(actor->face);
    actor->face = 0;
    operator delete(actor->map_effect);
    actor->map_effect = 0;
}

/** @brief Clear the parent link, release the motion state, child and resources, free the slots, then release the base. */
void FieldCharacterActor::release()
{
    if (transform)
    {
        static_cast<LibTransform*>(transform)->parent_transform = 0;
    }

    release_actor_helpers(this, 0);

    if (reflection)
    {
        reflection->release();
        reflection = 0;
    }

    release_attached_resources(this);

    for (s32 i = 0; i < 4; i++)
    {
        if (dangling_slots[i])
        {
            delete dangling_slots[i];
            dangling_slots[i] = 0;
        }
    }

    FieldActor::release();
}

FieldCharacterActor::~FieldCharacterActor()
{
    FieldArchiveListView* resources = g_field_context_ref->context->archives;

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
    for (s32 i = 0; i < 8; i++)
    {
        shape_contacts[i].shape = 0;
        shape_contacts[i].active = 0;
    }

    move_mode = MOVE_MODE_NONE;
    paused_move_mode = MOVE_MODE_NONE;
    applied_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    smoothed_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    formation_rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    wander_target.w = 0.0f;
    actor_kind = 1;
    ground_height = 0.0f;
    step_sound_kind = 0;
    step_ground_kind = 0;
    step_sound_bank = 0;
    step_sound = -1;
    move_speed = 1.0f;
    idle_time = resident_random_range(0, 500);
    lean_scale = 0;
    lean = 0;
    wander_ground_offset = -30.0f;
    steer_heading = 0;
    steer_blocked = false;
    head_entry = 0;
    left_foot = 0;
    right_foot = 0;
    reflection = 0;
    eye_blend = 0;
    look_at = 0;
    map_effect = 0;

    for (s32 i = 0; i < 4; i++)
    {
        mouth_morphs[i] = 0;
    }

    face = 0;

    for (s32 i = 0; i < 6; i++)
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
    fade_in_timer = 0;
    event_face_timer = 0.0f;

    for (s32 i = 0; i < 4; i++)
    {
        dangling_slots[i] = 0;
    }

    slot_count = 0;
    rebuild_slots = false;
    blink_timer = 0.0f;
    landing_timer = 20.0f;
    face_hold_timer = 0.0f;
    load_range_scale = 1.0f;
    wander_drop = 0.0f;
    in_base_update = false;
    is_lit = false;
    light_refresh = false;
    fades_in = true;
    stays_grounded = false;
    type_flags |= FIELD_TYPE_CHARACTER;
}

/** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
FieldAlternateModelNode::~FieldAlternateModelNode()
{
    if (!current && model != 0)
    {
        model->destroy();
        model = 0;
    }

    model = 0;
    current = 0;
}
