#ifndef SO3_OVERLAYS_1067_00_SCRIPT_FIELD_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_FIELD_COMMANDS_H

#include "types.h"
#include "overlays/lib/fade_label.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/text_transform.h"

class FieldOccluder;
class FieldMapChange;
class FieldAnimatedActor;
class FieldObject;
class FieldShapeEntry;
class FieldMapShapeChannel;
class FieldShapedObject;
class FieldDisplayScript;
class FieldScript;
class FieldCamera;
class LibCallbackTransform;
class FieldChangeRequest;
class FieldContextResourceLoader;
class FieldLoader;
class FieldReturnTransition;
class FieldMapObject;
class FieldDoor;
struct FieldShapeDescriptor;
struct FieldVec4A;
struct FieldVec4B;
class LibAnimation;
class LibOccluder;
struct ResidentContext;
class FieldSoundList;

/** Partial 0x70-byte look-at helper an actor keeps at offset 0x588. */
typedef struct FieldLookAtState
{
    /**
     * @brief Turn the actor's head (and spine) toward the look-at target, adding any nod or shake gesture.
     */
    void turn_head();

    /**
     * @brief Set what the actor looks at and how: the target, the look kind and gesture, and the speeds.
     * @param index Object ID to look at, or the camera position to use with the camera flag; -1 keeps the current one.
     * @param mode Look kind in the low nibble and gesture in the high nibble; a kind of 0xF only starts the gesture.
     * @param flags Look-at flags; switching the spine on or off resets the look angles.
     * @param reach Farthest distance the actor turns to its target from.
     * @param turn_rate Speed the head turns at.
     * @param gesture_rate Speed of the nod or shake gesture.
     */
    void apply_look_at_settings(s32 index, u8 mode, u8 flags, float reach, float turn_rate, float gesture_rate);

    /**
     * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
     * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
     */
    void bind_to_actor(FieldAnimatedActor* actor);

    /**
     * @brief Reset the look-at helper to its defaults, with no target and no head or spine entry.
     */
    void reset_look_at();

    u8 unk00[0x10];
    FieldVec4B head_angles;
    FieldVec4B look_angles;
    FieldVec4B look_direction;
    FieldObject* target_object;
    FieldAnimatedActor* actor;
    class FieldExtraMatrixTransform* head;
    class FieldExtraMatrixTransform* spine;
    float max_distance;
    s32 index;
    float gesture_time;
    float gesture_angle;
    float turn_speed;
    float gesture_speed;
    float target_height;
    u8 mode;
    u8 flags;
    u8 tracking : 1;
    u8 nod_rising : 1;
    u8 nod_falling : 1;
    u8 unk6e_3_7 : 5;
    u8 unk6f;
} FieldLookAtState;

/** Delayed fade of a scalar: after delay_remaining ticks it steps the value by value_step for update_remaining ticks. */
typedef struct FieldTimedValueState
{
    /**
     * @brief Update a scalar after a delay and report when its update timer expires.
     * @param value Scalar receiving the saved increment on each active call.
     * @return True when the active-update timer has expired.
     */
    bool update(float* value);

    float delay_remaining;
    float update_remaining;
    float value_step;
    u8 updating : 1;
    u8 unk0C_1_7 : 7;
} FieldTimedValueState;

/**
 * @brief Create the action prompt and add it to the update list, unless one already exists.
 *
 * With the flag set, the prompt is only created while the field context's action_prompt_active is set.
 * @param flag Nonzero to require action_prompt_active; stored as the new prompt's sound_played.
 * @return 1 when a prompt was created, otherwise 0.
 */
s32 create_action_prompt(s32 flag);

/**
 * @brief Report the list kind of a capsule shape.
 * @return Four.
 */
s32 capsule_shape_list_kind(void);

/**
 * @brief Report the list kind of a box or plane shape.
 * @return Four.
 */
s32 box_shape_list_kind(void);

/**
 * @brief Draw the transform in its default bucket.
 * @param transform Transform to update.
 */
void callback_transform_set_default_draw_bucket(LibCallbackTransform* transform);

/**
 * @brief Append attachments for descriptors with animation channels.
 * @param object Attachment list owner.
 * @param manager Animation manager.
 * @param shape First descriptor in the terminated array.
 * @return Last attachment created, or null.
 */
struct FieldTransformAttachment* add_animated_attachments(struct FieldMapShapeChannel* object, struct LibAnimation* manager, struct FieldShapeDescriptor* shape);

/**
 * @brief Set the flag of a shape record of a shaped object's channel, when the object has shape data.
 * @param object Shaped object.
 * @param id Record identifier.
 * @param enabled New flag value.
 */
void set_shape_record_flag(FieldShapedObject* object, s32 id, u32 enabled);

/**
 * @brief Test whether a shape channel has an added shape entry whose record has the given identifier.
 * @param channel Shape channel.
 * @param id Record identifier.
 * @return 1 when such an entry exists, otherwise 0.
 */
s32 has_shape_entry_with_id(FieldMapShapeChannel* channel, u16 id);

#ifdef SO3_FIELD_1070
/**
 * @brief Append the shape entry, bind its optional animation attachment and add the shape's lines when there are lines.
 * @param object Shape resource receiving the entry.
 * @param entry Entry supplying the descriptor and attachment back-pointer.
 */
void add_shape_entry(struct FieldMapShapeChannel* object, struct FieldShapeEntry* entry);
#else
/**
 * @brief Append the shape entry and bind an optional animation attachment.
 * @param object Shape list owner.
 * @param entry Entry to append.
 * @return Created attachment, or null.
 */
struct FieldTransformAttachment* add_shape_entry(struct FieldMapShapeChannel* object, struct FieldShapeEntry* entry);
#endif

/**
 * @brief Start the script's pad vibration, attaching a vibration object first if it has none.
 * @param state Field script context.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the vibration ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void start_vibration(FieldDisplayScript* state, u8 small_motor, u8 large_motor, float duration,
                   float ramp_duration);

/**
 * @brief Destroy the script's label, if it has one.
 * @param owner Field script.
 */
void release_script_label(FieldDisplayScript* owner);

    /**
     * @brief Start a screen transition: mode 3 replaces the full-screen transition, other modes start (creating if
     *        needed) the transition in one of the eight effect slots.
     * @param script Field script.
     * @param index Effect slot.
     * @param start_color Start colour.
     * @param end_color End colour.
     * @param mode Transition mode.
     * @param flag Flag passed to the transition.
     * @param options Bit 0 selects draw bucket 9, bit 1 draw bucket 10.
     * @param duration Transition time.
     * @param angle Transition angle.
     * @param third Third transition value.
     * @return The transition, or null when the full-screen transition failed to start.
     */
    FieldColorTransition* start_screen_transition(FieldDisplayScript* script, u32 index, u32 start_color, u32 end_color, s8 mode,
                                    u32 flag, u32 options, float duration, float angle, float third);

/**
 * @brief Find the script's attached object with a key.
 * @param script Script context whose object list is searched.
 * @param key Key stored in the object.
 * @return The object, or null when none has the key.
 */
FieldScriptAttachment* find_attached_object(FieldScript* script, s32 key);

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display unless they are locked; a zero depth
 * resets the range instead.
 * @param owner Camera controller.
 * @param name Name of the scene camera to set, or null for the controller's own camera.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
void set_depth_range(FieldCamera* owner, const char* name, float near_depth, float far_depth);

/**
 * @brief Reset the camera's depth range to 40 to 1000000 and clear the name, filling the screen bounds for the
 * display unless they are locked.
 * @param owner Camera controller.
 */
void reset_depth_range(FieldCamera* owner);

/**
 * @brief Restore the shape masks the actor saved from its root shape, when it has one.
 * @param owner Actor; unused.
 * @param target Root shape.
 * @param first First mask.
 * @param second Second mask.
 */
void restore_shape_masks(void* owner, struct FieldShapeDescriptor* target, s8 first, s8 second);

    void open_field_menu(void* object, s32 requested_menu, s32 argument, float fade_duration);

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param manager Field manager whose transition flag and timer are set.
 * @param resource_index Field resource index.
 * @param notify_loader Nonzero makes the field loader the new loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* start_field_transition(FieldLoader* loader, u32 resource_index, u32 notify_loader, u8 policy);

/**
 * @brief Set the map's light scale, or start moving it to a target over a duration.
 * @param loader Field loader holding the light scale.
 * @param duration Time to reach the target; zero sets it at once.
 * @param target Light scale to reach.
 */
void move_light_scale(FieldLoader* loader, float duration, const FieldVec4B* target);

/**
 * @brief Release the loader's current field object and its attached objects.
 * @param loader Loader to release.
 * @param reset_only Nonzero only resets and releases the current map object.
 * @param take_scripts Nonzero takes over the current map object's script buffers after freeing the loader's own.
 */
void release_resource_buffers(FieldLoader* loader, s32 reset_only, s32 take_scripts);

/**
 * @brief Store the flags and update flag bit 1.
 * @param object Receiver to update.
 * @param flags Value to store and test.
 */
void set_map_flags(FieldMapObject* object, u32 flags);

/**
 * @brief Remove the first added shape entry whose record has the identifier from the map's shape channel.
 * @param map Map object.
 * @param id Record identifier.
 */
void remove_shape_by_key(FieldMapObject* map, u16 id);

/**
 * @brief Find the keyed state list element with the given 16-character name.
 * @param object List owner.
 * @param name Name to look for.
 * @return The element, or null.
 */
FieldDoor* find_door_by_name(FieldMapObject* object, const char* name);

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void move_level(FieldSoundList* object, float target, float duration);

/**
 * @brief Start sending the player back to the field's return point after a delay, optionally with a glow burst and a
 * rumble; the player stops colliding and the camera holds still meanwhile.
 * @param object Transition object to start.
 * @param effect Nonzero to add the glow burst and rumble the pad.
 * @param position Glow burst position.
 * @param direction Glow burst angles.
 * @param delay Ticks until the player is moved; the fade out starts 50 ticks before.
 * @return Zero when a transition is already running, otherwise 1.
 */
s32 start_timed_transition(FieldReturnTransition* object, s32 effect, const FieldVec4A* position, const FieldVec4A* direction,
                             float delay);

/**
 * @brief Let go of the door's actor and swing the door shut, or shut it at once when the speed is zero. A door opened
 * moments ago stays open.
 * @param object Door to close.
 * @param sound Close sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero closes the door at once.
 */
void close_door(FieldDoor* object, s32 sound, float speed);

/**
 * @brief Let go of the door's actor and swing the door open, or open it at once when the speed is zero.
 * @param object Door to open.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero opens the door at once.
 */
void open_door(FieldDoor* object, s32 sound, float speed);

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(struct ResidentContext* context, struct FieldMapChange* callback);

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(struct ResidentContext* context, float step);

    /**
     * @brief Set display alpha blending, creating or removing its update node as needed.
     *
     * Zero detaches the node and queues its removal. The display blend flag and
     * alpha reset when the queued node is destroyed.
     * @param context Field context retaining the blend node.
     * @param alpha Nonzero alpha enables blending; zero requests removal.
     */
    void field_set_display_blend(ResidentContext* context, float alpha);

extern u8 g_physics_substeps;

/** Scene-resource loader with allocation and release through the Lib heap. */
class FieldHeapSceneResourceLoader : public FieldSceneResourceLoader
{
public:
    FieldHeapSceneResourceLoader();

    virtual ~FieldHeapSceneResourceLoader();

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
};

/**
 * Map tint, a 0x70-byte FieldScriptAttachment object with key 0x39 and vtable D_150BF0 in main data: blends the ambient
 * light and the map's colour modulation from their colours at the start toward a target colour.
 */
class FieldMapTint : public FieldScriptAttachment
{
public:
    /** @brief Use key 0x39 and start from the current ambient colour and the map's colour modulation. */
    inline FieldMapTint();

    virtual ~FieldMapTint();

    /** @brief Detach the object and queue it for release. */
    virtual void release();

    /** @brief Blend the ambient colour and the map's colour modulation toward the tint, then release once there. */
    virtual void update();

    /**
     * @brief Start tinting the map toward a colour over a duration, from the colours it has now.
     * @param colour Packed red, green and blue, 128 for full; bit 24 instead goes back to the map's own lighting.
     * @param duration Time the tint takes.
     */
    void start_tint(u32 colour, float duration);

    u8 unk1c[4];
    FieldVec4B start_ambient;
    FieldVec4B start_colour;
    FieldVec4B target_ambient;
    FieldVec4B target_colour;
    float duration;
    float elapsed;
    u8 unk68[8];
};

/**
 * Map change in progress, vtable 0x150C10 in main data: kept as the field context's update callback, it waits for the
 * change request, the sounds and the sound system, then starts the new map's scene and places the camera and player.
 */
class FieldMapChange : public FieldCallback
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Start with no loader, at the first step, with every flag clear. */
    FieldMapChange()
    {
        mode = 0;
        step = 0;
        request_done = 0;
        unload_player = 0;
        keep_resources = 0;
#ifdef SO3_FIELD_1070
        wait_time = 0.0f;
#endif
    }

    /**
     * @brief Take the loader the change request finished with and hand it the change mode.
     * @param arg Loader of the finished change request.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Advance the map change: wait for the loader (replacing it after 120 stalled frames), let the sound list
     *        and sound system settle, start the scene load, then restore the camera heading, save the player's
     *        position for the script and release the map change.
     */
    virtual void update_map_change();

    /** @brief Free the map change through the Lib heap. */
    virtual void release_map_change();

    /**
     * @brief Start changing the map: queue the change request, release the field's objects, sounds and requests
     * unless the mode keeps them, and suspend the field until the new map starts.
     * @param map_index Resource index of the map to load.
     * @param position Player start position.
     * @param heading Camera heading in degrees once the map starts, or negative to keep it.
     * @param start_heading Player heading passed to FieldLoader::start_scene.
     * @param mode Mode bits; 0x8000 keeps the field's objects and loader storage.
     * @param camera_name Name of the map's camera, 16 characters, or null for "Camera01".
     * @param after_movie Nonzero when a movie just finished.
     */
    void start_map_change(s32 map_index, const FieldVec4B* position, float heading, float start_heading, u32 mode,
                               const void* camera_name, u32 after_movie);

    u8 unk04[4];
    char camera_name[0x14];
    u32 map_index;
    FieldVec4A position;
    float heading;
    float start_heading;
    FieldContextResourceLoader* loader;
    u32 mode;
#ifndef SO3_FIELD_1070
    FieldChangeRequest* change_request;
    s32 stall_frames;
#endif
    u8 step;
    u8 request_done : 1;
    u8 unload_player : 1;
    u8 keep_resources : 1;
    u8 unk49_3_7 : 5;
#ifdef SO3_FIELD_1070
    float wait_time;
#else
    u8 unk4a[6];
#endif
};

/** Fading script label whose destructor clears the script's pointer to it; vtable D_150C40 in main data. */
class FieldScriptLabel : public LibFadeLabel
{
public:
    FieldScriptLabel()
    {
    }

    virtual ~FieldScriptLabel();
};

/** Scale and name of a FieldShapeEntry shape entry. */
struct FieldShapeLabel
{
    float unk00;
    char name[0x11];
};

/**
 * List object with vtable D_150A20 in main data that owns one renderer occluder and keeps its placement so the
 * occluder can be rebuilt.
 */
class FieldOccluder : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no occluder and no id. */
    FieldOccluder()
    {
        occluder = 0;
        id = -1;
    }

    virtual ~FieldOccluder();

    /** @brief Release the occluder: drop its renderer occluder, detach it and delete it. */
    virtual void release();

    /** @brief Detach and destroy the renderer occluder, if there is one. */
    void release_renderer_occluder();

    /**
     * @brief Create the node's occluder and remember its placement.
     * @param id Id that release_by_id removes the node by.
     * @param translation Occluder position.
     * @param orientation Occluder rotation quaternion.
     * @param half_width Half the occluder's width.
     * @param half_depth Half the occluder's depth.
     * @param one_sided Whether the occluder hides only what is behind its front face.
     */
    void build_occluder(s32 id, const LibVector4* translation, const LibVector4* orientation, float half_width, float half_depth, u8 one_sided);

    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldOccluder* get_next()
    {
        return static_cast<FieldOccluder*>(next);
    }

    u8 unk14[0xC];
    LibVector4 translation;
    LibVector4 orientation;
    LibOccluder* occluder;
    s32 id;
    float half_width;
    float half_depth;
    u8 one_sided : 1;
    u8 unk51[0xF];
};

/**
 * @brief Start the script's camera shake, attaching a shake object first if it has none.
 * @param state Field script context.
 * @param strength Strength to shake at.
 * @param duration Time before the shake fades out, or zero to shake until stopped.
 * @param ramp_duration Time to reach the new strength, or zero to switch at once.
 * @param speed How fast the offset moves and picks new targets.
 */
void start_camera_shake(FieldDisplayScript* state, float strength, float duration, float ramp_duration, float speed);

#endif
