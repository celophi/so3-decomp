#ifndef SO3_OVERLAYS_1067_00_NAMED_ACTOR_H
#define SO3_OVERLAYS_1067_00_NAMED_ACTOR_H

#include "types.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/map_shapes.h"

class FieldLightingTask;
class FieldNamedActor;
struct FieldSceneHolder;
struct FieldSceneNodeHeader;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
struct ResidentContextLoader;
struct ResidentContextScript;

/** Setting bits a script gives a named actor when it binds it to a scene entry. */
enum
{
    NAMED_ACTOR_NO_NEIGHBOUR_WAKE = 0x1,
    NAMED_ACTOR_START_AWAKE = 0x2,
    NAMED_ACTOR_SETTING_4 = 0x4,
    NAMED_ACTOR_UNPICKABLE = 0x8,
    NAMED_ACTOR_START_HELD = 0x10,
    NAMED_ACTOR_TAKES_BOMB = 0x20,
    NAMED_ACTOR_ALT_HIT_SOUNDS = 0x40,
    NAMED_ACTOR_HAS_BREAK_FLAG = 0x80,
    NAMED_ACTOR_IGNORE_MAP_SHAPES = 0x100,
    NAMED_ACTOR_DROPS_ITEM = 0x200,
    NAMED_ACTOR_FADE_ON_BREAK = 0x400,
    NAMED_ACTOR_TAKES_HAMMER = 0x800
};

enum
{
    NAMED_ACTOR_LINK_COUNT = 24
};

/** Stages of a named actor breaking apart. */
enum
{
    NAMED_ACTOR_INTACT = 0,
    NAMED_ACTOR_BREAKING = 4,
    NAMED_ACTOR_BREAK_RECORDED = 5,
    NAMED_ACTOR_BROKEN = 6,
    NAMED_ACTOR_EXPIRING = 7
};

/** Partial object receiving a byte flag at offset 0x3C and a signed count at offset 0xFC. */
typedef struct FieldCountTarget
{
    u8 unk00[0x3C];
    u8 needs_redraw;
    u8 unk3d[0xBF];
    s32 value;
} FieldCountTarget;

/** Partial receiver holding an optional FieldCountTarget at offset 0x34. */
typedef struct FieldCountOwner34
{
    /**
     * @brief Show a count in the counter widget, when there is one.
     * @param count Count to show.
     */
    void show_counter(s32 count);

    u8 unk00[0x34];
    FieldCountTarget* counter;
} FieldCountOwner34;

/** FieldNamedActor as its model colour helpers see it: the transform, the blend mode and the state bits. */
typedef struct FieldNamedActorModels
{
    /**
     * @brief FieldNamedActor's blend mode handler: store a new blend mode and apply it down the model tree.
     * @param blend_mode New blend mode, or -1 to keep the current one.
     */
    void apply_blend_mode(s32 blend_mode);

    /**
     * @brief Set the base colour factor of every model in a scene entry tree.
     * @param target Scene entry handle to start from.
     * @param color_factor Colour factor to set.
     */
    void set_base_color_factor(void* target, const void* color_factor);

    /**
     * @brief Set the base colour factor of the actor's models while the current field object is loaded.
     * @param color_factor Colour factor to set.
     */
    void set_models_color_factor(const void* color_factor);

    /**
     * @brief Give every model in a scene entry tree the actor's blend mode and colour; the SBLOCK, SHADOW and PBDEL
     *        models get the inverse colour.
     * @param target Scene entry handle to start from.
     */
    void apply_model_colors(void* target);

    u8 unk00[0x80];
    void* transform;
    u32 unk84;
    s32 blend_mode;
    u8 unk8c[0x504];
    u8 breaking : 1;
    u8 broken : 1;
    u8 fading : 1;
    u8 blinking : 1;
    u8 unk590_4_7 : 4;
} FieldNamedActorModels;

/** FieldNamedActorBase as its settings setter sees it: the rigid body's state bits and the settings. */
typedef struct FieldNamedActorSettingsView
{
    /**
     * @brief Store the named actor settings and set the body state bits they ask for.
     * @param mask Settings, NAMED_ACTOR_ bits.
     */
    void apply_settings(u32 mask);

    u8 unk00[0x4B5];
    u8 asleep : 1;
    u8 neighbours_woken : 1;
    u8 wakes_neighbours : 1;
    u8 collided : 1;
    u8 in_water : 1;
    u8 unk4b5_5 : 1;
    u8 held : 1;
    u8 moving_contacts : 1;
    u8 ignore_player : 1;
    u8 unk4b6_1 : 1;
    u8 ignore_map_shapes : 1;
    u8 unk4b6_3_7 : 5;
    u8 unk4b7[9];
    u32 settings;
} FieldNamedActorSettingsView;

/**
 * @brief Test one of the script's packed runtime flags.
 * @param object Field script.
 * @param key Flag number; only its low halfword is used.
 * @return Nonzero when the flag is set.
 */
s32 test_script_flag(ResidentContextScript* object, s32 key);

/**
 * @brief FieldNamedActor's water entry handler: start grey particle cells at the point, when the particle effect exists.
 * @param object Actor; unused.
 * @param position Point the actor entered the water.
 * @param strength Strength of the cells.
 */
void named_actor_on_water_entry(void* object, void* position, float strength);

/**
 * @brief Get the field context's loader.
 * @param ref Holder of the current field context.
 * @return The loader.
 */
ResidentContextLoader* field_context_loader(ResidentContextRef* ref);

/**
 * @brief Get a field object's scene.
 * @param object Field object.
 * @return Its scene.
 */
void* field_object_scene(const FieldSceneHolder* object);

/**
 * @brief Get the loader's current field object.
 * @param context Loader.
 * @return The current field object.
 */
void* loader_current_object(const ResidentContextLoader* context);

/**
 * @brief Get a scene node's type.
 * @param object Scene node.
 * @return Its type; models are 0x100.
 */
s32 scene_node_type(const FieldSceneNodeHeader* object);

/**
 * @brief Find the first scene model node at or below a node, depth first.
 * @param object Unused; passed down the search.
 * @param node Node to start from.
 * @return The node found, or null.
 */
void* find_first_model_node(void* object, void* node);


/** Record group the current field object keeps at offset 0xA8; its records start at offset 0x30. */
struct FieldNameGroup24BE00
{
    u8 unk00[2];
    s16 count;
    u8 unk04[4];
    const u8* names;
};

/** Rigid body bound by name to a scene entry, with vtable 0x15AC40. */
class FieldNamedActorBase : public FieldRigidBody
{
public:
    /** @brief Mark the type as a named actor and clear the name. */
    FieldNamedActorBase()
    {
        hit_sound_count = 0;
        type_flags |= FIELD_TYPE_NAMED_ACTOR_BASE;
        memset_guess(name, 0, sizeof(name));
    }

    virtual ~FieldNamedActorBase();

    /**
     * @brief Find the record whose name matches the actor's name.
     * @param group_ptr Pointer to the record group.
     * @return Matching record, or null when none matches.
     */
    FieldShapeTreeRecord* find_name_record(FieldNameGroup24BE00** group_ptr)
    {
        FieldShapeTreeRecord* entry;
        FieldNameGroup24BE00* group = *group_ptr;
        entry = (FieldShapeTreeRecord*)((u8*)group + 0x30);
        char buffer[17];

        for (s32 index = 0; index < group->count; index++, entry++)
        {
            const char* source = (const char*)(group->names + entry->name_index * 0x14 + 4);
            strncpy_guess(buffer, source, 16);
            buffer[16] = 0;

            if (strcmp(buffer, name) == 0)
            {
                return entry;
            }
        }

        return 0;
    }

    /**
     * @brief Play the hit sound for an impact.
     * @param position Impact point.
     * @param impulse Impact impulse.
     */
    virtual void on_impact(const FieldVec4A* position, const FieldVec4A* impulse);

    /**
     * @brief Queue a placed hit sound for an impact of at least 50000, while fewer than four are playing; the sound
     *        and volume rise with the strength, and NAMED_ACTOR_TAKES_BOMB adds a second sound.
     * @param position Impact point.
     * @param strength Impact strength.
     */
    void play_hit_sound(const FieldVec4A* position, float strength);

    u32 settings;
    char name[17];
    s8 hit_sound_count;
};

/**
 * @brief Named rigid body that the Disintegration Hammer or Bomb can break, with vtable 0x153400.
 *
 * Breaking flashes the actor, records its break flag, runs its break script, then lifts it out of sight; it can
 * also expire a while after it first moves. It can be held up by other named actors until they all break.
 */
class FieldNamedActor : public FieldNamedActorBase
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

    /** @brief Initialize the actor and its named resource state. */
    FieldNamedActor();

    /** @brief Release the named resource state and inherited actor. */
    virtual ~FieldNamedActor();

    /** @brief Run the base update, then the actor's blink, countdown, motion and attachment state. */
    virtual void update();

    /** @brief When active, run the base motion update, or while breaking, cancel the displacement. */
    virtual void step_motion();

    /** @brief Run the base handler unless the actor is breaking or broken. */
    virtual void resolve_collisions();

    /** @brief Run the base handler unless the actor is breaking or broken. */
    virtual void step_physics();

    /** @brief Run the base handler, then clear the break, blink and fade state. */
    virtual void stop_motion();

    /**
     * @brief Take the transform owner's position and rotation until the initial pose is saved; run the base handler,
     * add the shapes to the current object's shape channel, then save the initial pose once.
     * @param transform_owner Transform owner.
     * @param root Root shape owner.
     * @param shape_data Shape data.
     * @param body_friction Friction other bodies meet against this one.
     */
    virtual void bind_source(void* transform_owner, void* root, void* shape_data, float body_friction);

    /**
     * @brief Out of the water, shake the camera for a hard enough impact, then run the base handler.
     * @param position Impact point, passed to the base handler.
     * @param impulse Impact impulse.
     */
    virtual void on_impact(const FieldVec4A* position, const FieldVec4A* impulse);

    /**
     * @brief Burst sparks, then play a sound placed at the point unless one with that ID is already playing.
     * @param position Impact point.
     * @param impulse Impact impulse; its length picks the pitch and volume.
     * @param sound_id Sound ID.
     */
    virtual void on_splash(const FieldVec4A* position, const FieldVec4A* impulse, u32 sound_id);

    /**
     * @brief While the current field object is fading in, bind the named scene entry, reset the motion and run the
     * base handler.
     * @return Zero when there is no current object or it is not fading in, otherwise one.
     */
    virtual s32 reload();

    /**
     * @brief Run the base unload, then clear the breaking bit and unk58c and detach the lighting task.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /** @brief When it wakes neighbours, wake the linked actors instead, or run the base handler when it has none. */
    virtual void wake_nearby_bodies();

    /**
     * @brief Put the actor back as it started: pose, settings, colour, shape bytes, lighting and model flags. An actor
     *        with a break flag is only lifted away again when that flag is set.
     * @param clear_commands Nonzero first clears the command list.
     */
    virtual void reset_to_initial_pose(s32 clear_commands);

    /**
     * @brief Set or clear draw flag 0 on the PBDEL models of an entry tree, following the awake draw flag.
     * @param target Scene entry handle to start from.
     */
    void set_model_draw_flag(void* target);

    /**
     * @brief Fade the actor's colour from its current one.
     * @param duration Fade time.
     * @param target_color Colour the fade ends at.
     * @param end_blend_mode Blend mode set when the fade ends, or -1 to keep the current one.
     */
    void start_color_fade(float duration, const FieldVec4A& target_color, s32 end_blend_mode)
    {
        fading = 1;
        fade_time = 0.0f;
        fade_duration = duration;
        fade_start_color = color;
        fade_target_color = target_color;
        fade_end_blend_mode = end_blend_mode;
    }

    /**
     * @brief Return the position vector at offset 0x460; unk464 is its y component.
     * @return The position.
     */
    FieldVec4A* get_position()
    {
        return reinterpret_cast<FieldVec4A*>(unk44c + 0x14);
    }

    /**
     * @brief Finish breaking: unless it fades, start the break effect at the actor; a NAMED_ACTOR_DROPS_ITEM actor
     *        also drops an item while the item counter is on and has items left.
     */
    void finish_breaking();

    /**
     * @brief Fade the actor's colour from its current one.
     * @param duration Fade time.
     * @param target_color Colour the fade ends at.
     * @param end_blend_mode Blend mode set when the fade ends, or -1 to keep the current one.
     */
    void start_color_fade_copy(float duration, const FieldVec4A& target_color, s32 end_blend_mode);

    /**
     * @brief Hide or restore draw flag 1 on a model entry and its children.
     * @param target Scene entry handle to start from.
     * @param restore Nonzero restores the flag saved in state bit 5; zero saves the first model's flag and clears it.
     * @param saved Whether the flag was saved already.
     */
    void set_model_hidden(void* target, s32 restore, bool saved);

    /**
     * @brief Bind the actor to the current object's scene entry with the given name, taking its pose, and store
     *        its settings.
     * @param name Scene entry name.
     * @param body_friction Friction other bodies meet against this one.
     * @param settings NAMED_ACTOR_ bits; NAMED_ACTOR_DROPS_ITEM is added when the current object asks for it.
     * @param lifetime Time the actor lasts once it first moves, or negative for no limit.
     * @return One when found, zero otherwise.
     */
    s32 bind_scene_entry(const char* name, float body_friction, u32 settings, float lifetime);

    /** @brief Start a fresh lighting task that turns the lighting off. */
    void turn_lighting_off();

    /** @brief Unless the actor fades when it breaks, start a fresh lighting task that turns the lighting on. */
    void turn_lighting_on();

    /**
     * @brief Start the break fade: a bright flash with the break sound, or for NAMED_ACTOR_FADE_ON_BREAK a fade out.
     * @param duration Fade time.
     */
    void start_break_fade(float duration);

    /**
     * @brief Start breaking the actor: flash it, record the break after 20 frames and lift it away after 40.
     */
    void start_breaking();

    /**
     * @brief Run reset_to_initial_pose, keeping the actor broken only when asked and its break flag is set.
     * @param keep_broken Bit 0 keeps a recorded break.
     */
    void reset_keeping_break(u8 keep_broken);

    /**
     * @brief Get the actor's bounding sphere in world space.
     * @return Sphere centre, with the radius in w.
     */
    FieldVec4B world_bounding_sphere();

    FieldVec4B fade_start_color;
    FieldVec4A fade_target_color;
    void* linked_actors[NAMED_ACTOR_LINK_COUNT];
    float fade_time;
    float fade_duration;
    s32 fade_end_blend_mode;
    float blink_time;
    float break_timer;
    float lifetime;
    float initial_lifetime;
    u32 break_script;
    u32 wake_script;
    s32 break_flag;
    FieldLightingTask* lighting_task;
    u8 unk58c;
    u8 break_stage;
    s8 saved_shape_mask_0;
    s8 saved_shape_mask_1;
    u8 breaking : 1;
    u8 broken : 1;
    u8 fading : 1;
    u8 blinking : 1;
    u8 lighting_on : 1;
    u8 saved_model_flag : 1;
    u8 model_flag_cleared : 1;
    u8 held_by_linked_actors : 1;
    u8 awake_draw_flag : 1;
    u8 lifetime_running : 1;
    u8 initial_pose_saved : 1;
    u8 unk591_3_7 : 5;
    u8 saved_mesh_flag;
};

/**
 * @brief One-frame task that turns the lighting of a FieldNamedActor's models on or off, with vtable 0x1533E0.
 *
 * Turning it on marks each model's light mask and clears its mesh flag bit 0, saving it in the owner; turning it off
 * restores both.
 */
class FieldLightingTask : public FieldListObject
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

    /** @brief Start with nothing saved and not cancelled. */
    FieldLightingTask()
    {
        flag_saved = 0;
        cancelled = 0;
    }

    /**
     * @brief Bind the task to its owner.
     * @param owner Owning actor.
     * @param enable Nonzero turns the lighting on.
     * @param root Scene entry handle of the model tree.
     * @param saved_flag Owner byte that keeps the first model's mesh flag.
     */
    void attach(FieldNamedActor* owner, u8 enable, void* root, u8* saved_flag)
    {
        actor = owner;
        this->enable = enable;
        this->root = root;
        this->saved_flag = saved_flag;
    }

    virtual ~FieldLightingTask();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Two.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and queue the object for release. */
    virtual void release();

    /** @brief Unless cancelled or the field is suspended, apply the lighting once, then unlink from the owner and release. */
    virtual void update();

    /**
     * @brief Turn the lighting on or off for the models of an entry tree, skipping SBLOCK, SHADOW and PBDEL models.
     * @param target Scene entry handle to start from.
     */
    void apply_lighting(void* target);

    u32 unk14;
    void* root;
    FieldNamedActor* actor;
    u8* saved_flag;
    u8 enable : 1;
    u8 flag_saved : 1;
    u8 cancelled : 1;
    u8 unk24_3_7 : 5;
};

#endif
