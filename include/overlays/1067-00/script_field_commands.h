#ifndef SO3_OVERLAYS_1067_00_SCRIPT_FIELD_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_FIELD_COMMANDS_H

#include "types.h"
#include "overlays/lib/fade_label.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/text_transform.h"

class FieldPlayerActor;

struct FieldCallbackObject;
struct FieldCallbackState;
struct FieldCbOwner;
class FieldOccluder;
class FieldMapChange;
class FieldAnimatedActor;
class FieldObject;
class FieldShapeEntry;
class FieldMapShapeChannel;
class FieldDisplayScript;
class FieldScript;
class FieldCamera;
class FieldActor;
class FieldChangeRequest;
class FieldLoader;
class FieldReturnTransition;
struct FieldAnimationListView;
struct FieldFlagScriptCursor;
struct FieldItemOwner;
struct FieldLateCommandStream;
struct FieldLateDeleting;
struct FieldLateFloatArgs;
struct FieldLateLarge;
struct FieldLatePointer40;
struct FieldLateRecords;
struct FieldMotionAngle;
struct FieldMotionRange;
struct FieldObject224E50;
struct FieldObject228E0;
struct FieldMapWindowTexts;
struct FieldArchiveListView;
struct FieldMapObjectShapeView;
struct FieldScriptCursorF14;
struct FieldScriptCursorU16;
struct FieldScriptCursorU32;
struct FieldShapeOwner18;
struct FieldMapObjectDataView;
struct FieldVec4A;
struct FieldVec4B;
class LibAnimation;
class LibClass173180;
class LibClass1734D0;
class LibLightList;
class LibListObject;
class LibScene;
struct ResidentContext;
struct ResidentContextLoader;
struct ResidentContextScript;
struct ResidentContextSounds;

/** Partial target containing two signed bytes at offsets 8 and 9. */
typedef struct FieldPairAt08
{
    u8 unk00[8];
    s8 shape_mask_0;
    s8 shape_mask_1;
} FieldPairAt08;

/** Partial context containing its animation manager. */
typedef struct FieldAnimationListView
{
    u8 unk00[0x8C];
    struct LibAnimation* animation;
} FieldAnimationListView;

/**
 * Partial door of a map object: its scene node, a knob and a stand point on each side, the open and close sounds,
 * and the state step_door_state drives while an actor opens it or a script swings it.
 */
typedef struct FieldDoorState
{
    u8 unk00[0x20];
    FieldVec4B center;
    FieldVec4B front_stand_point;
    FieldVec4B back_stand_point;
    FieldVec4B front_face_point;
    FieldVec4B back_face_point;
    LibMatrix44Value door_matrix;
    FieldActor* actor;
    LibAnimation* animation;
    LibEntryManager* entries;
    u32 door_node;
    void* front_knob;
    void* back_knob;
    void* knob;
    u32 hand;
    LibClass173180* channel;
    s32 open_sound;
    s32 close_sound;
    float swing_speed;
    float open_timer;
    u16 key;
    s8 kind;
    u8 geometry_ready : 1;
    u8 on_back_side : 1;
    u8 unke7_2_7 : 6;
    float frame;
    char name[0x11];
    s8 state;
} FieldDoorState;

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
    FieldVec4B unk30;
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

/** Partial state for a delayed, time-limited scalar update. */
typedef struct FieldTimedValueState
{
    /**
     * @brief Update a scalar after a delay and report when its update timer expires.
     * @param value Scalar receiving the saved increment on each active call.
     * @return True when the active-update timer has expired.
     */
    bool field_update_timed_value(float* value);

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
 * @brief Script command: have the link system split each step into one substep per frame tick, or not.
 * @param cursor Script cursor; bit 0 of the operand turns the substeps on.
 * @return Always 1.
 */
s32 set_physics_substeps(FieldScriptCursorU32* cursor);

/**
 * @brief Script command: remove every delayed field shape with the given owner id.
 * @param stream Script cursor; reads the owner id, with bit 31 set for box and plane shapes.
 * @return Always 1.
 */
s32 remove_shapes_by_owner(FieldLateCommandStream* stream);

/**
 * @brief Script command: remove every occluder with the given id.
 * @param cursor Script cursor; reads the id.
 * @return Always one.
 */
s32 remove_occluders(FieldScriptCursorU32* cursor);

/**
 * @brief Release the map change.
 * @param object Map change to release.
 */
void release_map_change(void* object);

/**
 * @brief Release the player's attached models, then unload it as a character.
 * @param player Player to unload.
 * @param mode Unload mode.
 */
void unload_player_actor(FieldPlayerActor* player, s32 mode);

/**
 * @brief Take the loader the change request finished with and hand it the change mode.
 * @param object Map change.
 * @param target Loader of the finished change request.
 */
void on_map_change_loaded(FieldLatePointer40* object, FieldLatePointer40* target);

/**
 * @brief Script command: set the map's step ground kind and step sound bank, leaving either alone when negative.
 * @param cursor Script cursor; reads the ground kind, then the sound bank.
 * @return Always 1.
 */
s32 set_step_sounds(FieldScriptCursorS32* cursor);

/**
 * @brief Script command: during an event, start loading a map's resources.
 * @param cursor Script cursor; reads the map's resource index.
 * @return Always 1.
 */
s32 queue_event_map_load(FieldFlagScriptCursor* cursor);

/**
 * @brief Load script data as FieldScript::load_script does, then clear the saved player state and the script label.
 * @param object Field script.
 */
void load_display_script(FieldLateLarge* object);

/**
 * @brief Reset request slots, counts, and auxiliary-file settings.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param object Context loader view containing the allocated request slots.
 */
void field_reset_context_resource_requests(FieldLateRecords* object);

/**
 * @brief Script command: wait while one of the current map's animations plays.
 * @param cursor Script cursor; reads the animation key.
 * @return Zero while the animation plays, otherwise one.
 */
s32 wait_for_map_animation(FieldScriptCursorF14* cursor);

/**
 * @brief Script command: show a script text as the map window's caption.
 * @param cursor Script cursor; reads the text key, or -1 for none.
 * @return Always 1.
 */
s32 set_map_caption(FieldScriptCursorU32* cursor);

/**
 * @brief Script command: start one of the current map's animations.
 * @param cursor Script cursor; reads the animation key, then the value passed to start_map_animation.
 * @return Always 1.
 */
s32 play_map_animation(FieldScriptCursorU32* cursor);

/**
 * @brief Script command: remove a shape from the current map.
 * @param cursor Script cursor; reads the shape's key.
 * @return Always 1.
 */
s32 remove_map_shape(FieldScriptCursorU16* cursor);

/**
 * @brief Stop the script's camera shake, if it has one.
 * @param object Field script.
 * @return One.
 */
s32 stop_camera_shake(void* object);

/**
 * @brief Start a camera shake from the script's arguments: strength and duration, then optionally the ramp duration
 *        and a raw float speed (zero and one when left out).
 * @param object Field script.
 * @param count Number of arguments.
 * @return One.
 */
s32 shake_camera(FieldLateFloatArgs* object, u32 count);

/**
 * @brief Release the occluder: drop its renderer occluder, detach it and delete it.
 * @param object Occluder to release.
 */
void release_occluder(FieldLateDeleting* object);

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
 * @brief Script command: wait while a screen transition runs.
 * @param object Field script.
 * @param has_index Nonzero when the command has an operand: the effect slot, or -1 for the texture transition.
 * @return Zero while the transition runs, otherwise one.
 */
s32 wait_for_transition(u8* object, s32 has_index);

/**
 * @brief Set the field time scale from the current script float and reapply the time step.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 set_time_scale(FieldScriptCursorF32* object);

/**
 * @brief Set the display blend alpha from the current script float.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 set_blend_alpha(FieldScriptCursorF32* object);

/**
 * @brief Clear bit 0x40 in the word at offset 0x204.
 * @param object Receiver to update.
 */
void func_001FECE0(u8* object);

/**
 * @brief Copy the byte at offset 0xA8 to offset 0x60.
 * @param object Receiver to update.
 */
void func_001FF110(u8* object);

    /**
     * @brief Set or clear bit 12 of the flags of every unused mode-one item.
     * @param object Owner of the item table.
     * @param enabled True to set the bit, false to clear it.
     */
    void func_00203E20(FieldItemOwner* object, bool enabled);

/**
 * @brief Append attachments for descriptors with animation channels.
 * @param object Attachment list owner.
 * @param manager Animation manager.
 * @param shape First descriptor in the terminated array.
 * @return Last attachment created, or null.
 */
struct FieldTransformAttachment* add_animated_attachments(struct FieldMapShapeChannel* object, struct LibAnimation* manager, struct FieldShapeOwner18* shape);

/**
 * @brief Forward the callback when the receiver is active.
 * @param object Callback receiver.
 * @param context Context passed to the callback.
 * @param enabled Value converted to a boolean for the callback.
 */
void set_shape_record_flag(FieldCallbackState* object, void* context, u32 enabled);

/**
 * @brief Find a list entry with the requested kind.
 * @param object List owner.
 * @param kind Kind to search for.
 * @return One if found, otherwise zero.
 */
s32 has_shape_entry_with_id(FieldCbOwner* object, u16 kind);

/**
 * @brief Append the shape entry and bind an optional animation attachment.
 * @param object Shape list owner.
 * @param entry Entry to append.
 * @return Created attachment, or null.
 */
struct FieldTransformAttachment* add_shape_entry(struct FieldMapShapeChannel* object, struct FieldShapeEntry* entry);

/**
 * @brief Start the script's pad vibration, attaching a vibration object first if it has none.
 * @param state Field script context.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the vibration ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void start_vibration(struct ResidentContextScript* state, u8 small_motor, u8 large_motor, float duration,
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
 * @brief Pick the actor's step sound kind from the current map: 1 when the map has no auxiliary file, otherwise 9.
 * @param object Actor whose step sound kind is set.
 */
void select_step_sound_kind(FieldObject228E0* object);

/**
 * @brief Copy two signed bytes to a target when it exists.
 * @param owner Calling object; unused here.
 * @param target Target containing the byte pair.
 * @param first First byte.
 * @param second Second byte.
 */
void restore_shape_bytes(void* owner, FieldPairAt08* target, s8 first, s8 second);

/**
 * @brief Drop the map's caption and pick the script text shown in its place.
 * @param map Map window.
 * @param key Text key in the field script's text slot, or -1 for none.
 */
void field_map_set_caption(FieldMapWindowTexts* map, u32 key);

/**
 * @brief Drop the map's caption and progress texts and release their container and the system text slot; they are
 *        built again a few frames after the map is shown again.
 * @param map Map window.
 */
void field_map_release_texts(FieldMapWindowTexts* map);

    void open_field_menu(void* object, s32 requested_menu, s32 argument, float fade_duration);

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param manager Field manager whose transition flag and timer are set.
 * @param resource_index Field resource index.
 * @param notify_loader Nonzero makes the field loader the new loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* start_field_transition(struct ResidentContextLoader* loader, u32 resource_index, u32 notify_loader, u8 policy);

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
void set_map_flags(FieldMapObjectDataView* object, u32 flags);

/**
 * @brief Test flag bit 0 of the first context entry with the supplied key.
 * @param context Context containing entries.
 * @param key Entry key.
 * @return Flag bit 0, or zero when no entry has the key.
 */
s32 is_map_animation_playing(void* context, u32 key);

/**
 * @brief Reset the first entry with the supplied key and apply an integer value.
 * @param context Context containing entries.
 * @param key Entry key.
 * @param value Signed integer converted to float by the entry update.
 */
void start_map_animation(void* context, u32 key, s32 value);

/**
 * @brief Find a context entry by halfword key and process it.
 * @param context Context containing entries.
 * @param key Halfword entry key.
 */
void remove_shape_by_key(void* context, u16 key);

/**
 * @brief Find the keyed state list element with the given 16-character name.
 * @param object List owner.
 * @param name Name to look for.
 * @return The element, or null.
 */
void* find_door_by_name(struct FieldMapObjectDoorsView* object, const char* name);

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void move_level(ResidentContextSounds* object, float target, float duration);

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
void close_door(FieldDoorState* object, s32 sound, float speed);

/**
 * @brief Let go of the door's actor and swing the door open, or open it at once when the speed is zero.
 * @param object Door to open.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero opens the door at once.
 */
void open_door(FieldDoorState* object, s32 sound, float speed);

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

/**
 * @brief Detach and dispose of the attached object, then clear the pointer.
 * @param object Receiver with the attached object at offset 0x40.
 */
void field_release_attached_object(void* object);

extern u8 D_001B6518;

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
    }

    /** @brief Advance the map change by one step. */
    virtual void update_map_change();

    /** @brief Release the map change. */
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
    FieldResourceLoadTask* loader;
    u32 mode;
    FieldChangeRequest* change_request;
    s32 stall_frames;
    u8 step;
    u8 request_done : 1;
    u8 unload_player : 1;
    u8 keep_resources : 1;
    u8 unk49_3_7 : 5;
    u8 unk4a[6];
};
typedef struct FieldCallbackState { u8 pad[0xA8]; FieldCallbackObject* target; u8 padAC[4]; u32 active; } FieldCallbackState;

/** Linked entry and list owner used for kind lookup. */
typedef struct FieldCbLink { u8 pad[8]; struct FieldCbLink* next; } FieldCbLink;
typedef struct FieldCbOwner { u8 pad[0x10]; FieldCbLink sentinel; } FieldCbOwner;

/** Fading script label whose destructor clears the script's pointer to it; vtable D_150C40 in main data. */
class FieldScriptLabel : public LibClass1746D0
{
public:
    FieldScriptLabel()
    {
    }

    virtual ~FieldScriptLabel();
};

/** Partial range motion state with an aligned position and target fields. */
struct FieldMotionRange
{
    /**
     * @brief Set a range target and its change rate.
     *
     * A zero target is replaced by the xyz distance from the receiver's position
     * to the vector at offset 0x260 of the field context's object at offset 0x14.
     * A zero duration copies the target to the start; otherwise the step is the
     * start-to-target change per unit of duration and flag 0x100 is set.
     * @param target New target value, or zero to measure it.
     * @param duration Duration used for the rate, or zero for an immediate change.
     */
    void set_range_target(float target, float duration);

    u8 pad00[0x10];
    FieldVec4A position;
    u8 pad20[0x50];
    u32 flags;
    u8 pad74[0x114];
    float start;
    float target;
    float duration;
    float step;
};

/** Partial receiver containing the first angular transition. */
struct FieldMotionAngle
{
    /**
     * @brief Set an angular target and its change rate.
     * @param target Target angle.
     * @param duration Transition duration.
     */
    void set_angle_target(float target, float duration);

    u8 unk00[0x70];
    u32 flags;
    u8 unk74[0x20];
    float current;
    float previous;
    u8 unk9c[4];
    float duration;
    u8 unka4[4];
    float change;
    float target;
};

/** Scale and name of a FieldShapeEntry shape entry. */
struct FieldShapeLabel
{
    float unk00;
    char name[0x11];
};

/** Partial field receiver containing the active shape resource and context. */
struct FieldMapObjectShapeView
{
    /**
     * @brief The map object's bind_shape_channel: bind the shape channel to the shape data and scene, then create its
     *        shape nodes with the map's animation when it has one.
     */
    void bind_map_shape_channel();

    /**
     * @brief Create the root's shape resource unless it has one.
     * @return Always 1.
     */
    s32 create_shape_resource();

    /**
     * @brief Set the colour modulation of every renderable entry, then remember it.
     * @param color Colour modulation.
     */
    void set_colour_modulation(const LibVector4* color);

    u8 unk00[0x7C];
    void* scene;
    u8 unk80[0x28];
    struct FieldMapShapeChannel* shape_channel;
    u8 unkAC[4];
    void* shape_data;
    u8 unkB4[0xC];
    LibVector4 color_modulation;
    u8 unkD0[8];
    FieldAnimationListView* animations;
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

    /**
     * @brief Create the node's occluder and remember its placement.
     * @param id Value stored at offset 0x44.
     * @param translation Occluder position.
     * @param orientation Occluder rotation quaternion.
     * @param half_width Half the occluder's width.
     * @param half_depth Half the occluder's depth.
     * @param flag Value for the occluder's flag byte.
     */
    void build_occluder(s32 id, const LibVector4* translation, const LibVector4* orientation, float half_width, float half_depth, u8 flag);

    /**
     * @brief Rebuild every node's occluder from its remembered placement.
     */
    void rebuild_occluders();

    /**
     * @brief Clear attached objects in a circular list.
     */
    void release_occluders();

    /**
     * @brief Detach and release every node with the given id.
     * @param id Id to remove.
     */
    void release_by_id(s32 id);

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
    LibClass1734D0* occluder;
    s32 id;
    float half_width;
    float half_depth;
    u8 occluder_flag : 1;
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
void start_camera_shake(ResidentContextScript* state, float strength, float duration, float ramp_duration, float speed);

#endif
