#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "include_asm.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

extern u64 D_4FC540[];
extern float D_001B66B4;
extern FieldContextRef* D_001B64B0;

void func_4EA1E0(void);

extern void* D_001B661C;

u32 func_120ED0(void* object);

void func_441010(void* object);

void func_441070(void* object);

void func_4DC5C0(void);

void func_002776B0(void* object);

void func_002881D0(void* object);

s32 func_002064D0(void* object);

void func_00248FD0(void* object, u32 value, u32 nextValue);

void func_002783E0(void* object, float first, float second, float third);

void func_002772B0(void* object, u32 value);

void func_0020CE90(void* object, u32 value);

void func_001FCB70(void* object, float value);

void func_001FCB00(void* object, u32 value);

void func_00273B00(void* object, u32 value);

void func_00276D80(void* object, float value);

void func_0020A000(FieldContext58* context, u32 first, u32 second);

void func_00223580(void* owner, void* object);

extern void* __vt__15LibListSentinel;

void func_4441E0(void* object);

extern u8 D_171680[];
extern u8 D_171690[];

void func_123230(void);

extern u8 D_16C380[];

void func_0025A0C0(void* target, u32 nested_value, u32 receiver_value);

void func_0025A230(void* target, u32 nested_value, u32 receiver_value);

s32 func_108030(void* object, u32 first, u32 second, u32 third, u32 fourth);

/** Partial receiver initialized by func_00288210. */
struct FieldClassStateAB80
{
    void* vtable;
    u32 unk04;
    u32 unk08;
};

/** Partial receiver with the conditional word at offset 0x40. */
struct FieldConditionalWord40
{
    u8 unk00[0x40];
    u32 unk40;
};

/** Partial receiver with a word cursor at offset 0x540. */
struct FieldWordCursor540
{
    u8 unk00[0x540];
    u32* cursor;
};

/** Partial receiver with the shared value pointer at offset 0x80D8. */
struct FieldSharedValue80D8
{
    u8 unk00[0x80D8];
    void* unk80d8;
};

/** Partial receiver initialized by func_0028B110. */
struct FieldInitializedStateB110
{
    u8 unk00[4];
    u32 unk04;
    u8 unk08[0x0D];
    u8 unk15;
    u8 unk16[2];
    void* unk18;
};

/** Child value forwarded by func_00291560. */
struct FieldNestedChild91560
{
    u8 unk00[0x70];
    u32 unk70;
};

/** Nested receiver value read by func_00291560. */
struct FieldNestedValue91560
{
    u8 unk00[0x7C];
    FieldNestedChild91560* unk7c;
};

/** Partial receiver with a nested pointer and word at offset 0x1C. */
struct FieldReceiver91560
{
    u8 unk00[0x10];
    FieldNestedValue91560* unk10;
    u8 unk14[8];
    u32 unk1c;
};

/** Partial receiver with a unit float and a flag at offset 0x591. */
struct FieldUnitFlag591
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x579];
    u8 unk591_0 : 1;
    u8 unk591_1_7 : 7;
};

/** Partial source with a linked target and three float values. */
struct FieldThreeFloatValueSource
{
    u8 unk00[0x10];
    FieldTargetLink* unk10;
    u8 unk14[8];
    float unk1c;
    float unk20;
    float unk24;
};

/**
 * @brief Wait while the selected actor has command-list activity.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_actor(u32 count)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(find_owner());

    if (!actor)
    {
        return 1;
    }

    if (actor->is_resident() && actor->commands.is_finished())
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00284CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00284D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00284E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00284F90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002850C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00285220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00285410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002855A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00285770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00285980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00285DA0);

void func_00286050(FieldWordFlags* object, u32 mask)
{
    object->unk78 |= mask;
}

FieldVector* func_00286060(FieldVector* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
    return vector;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00286080);

/**
 * Light with vtable D_150670 in main data, created by the script command at 0x1F33E0. Its transform slots point at
 * this overlay's copies.
 */
class FieldScriptLight : public LibLight
{
public:
    virtual ~FieldScriptLight();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the look-at target and inherited transform state.
     * @param source Transform to copy.
     */
    virtual void copy_look_at_state(const LibLookAtTransform* source);

    u8 unk2a0[0x10];
};


INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", __dt__16FieldScriptLightFv);

void func_00286210(void* destination, const void* source)
{
    *(u32*)((u8*)destination + 0x210) = *(const u32*)((const u8*)source + 0x210);
    func_4DC5C0();
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00286230(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

static const float DOOR_OPEN_FRAME = 30.0f;

/**
 * @brief Let go of the door's actor and swing the door shut, or shut it at once when the speed is zero. A door opened
 * moments ago stays open.
 * @param object Door to close.
 * @param sound Close sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero closes the door at once.
 */
void close_door(FieldDoor* object, s32 sound, float speed)
{
    object->actor = 0;
    object->key = -1;
    object->close_sound = sound;

    if (speed == 0.0f)
    {
        pose_scene_node(object, object->door_node, 0.0f, 1);
        object->state = DOOR_STATE_CLOSED;
    }
    else if (object->open_timer > 0.0f)
    {
        object->open_timer = 1.0f;
    }
    else
    {
        if (object->state == DOOR_STATE_SWING_SHUT || object->state == DOOR_STATE_CLOSED)
        {
            return;
        }

        object->state = DOOR_STATE_SWING_SHUT;
        object->swing_speed = speed;
        object->frame = DOOR_OPEN_FRAME;

        if (object->kind == DOOR_KIND_AUTO)
        {
            play_close_sound(object);
        }
    }
}

/**
 * @brief Let go of the door's actor and swing the door open, or open it at once when the speed is zero.
 * @param object Door to open.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero opens the door at once.
 */
void open_door(FieldDoor* object, s32 sound, float speed)
{
    object->actor = 0;
    object->key = -1;
    object->open_sound = sound;

    if (speed == 0.0f)
    {
        object->frame = DOOR_OPEN_FRAME;
        object->state = DOOR_STATE_OPEN;
        return;
    }

    object->open_timer = 2.0f;

    if (object->state == DOOR_STATE_SWING_OPEN || object->state == DOOR_STATE_OPEN)
    {
        return;
    }

    object->state = DOOR_STATE_SWING_OPEN;
    object->swing_speed = speed;
    object->frame = 0.0f;
    play_open_sound(object);
}

#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object Door holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void pose_scene_node(FieldDoor* object, u32 node, float time, s32 flag)
{
    lib_animation_apply_target(object->animation, reinterpret_cast<LibAnimationTarget*>(node), time, flag);
    s32 index = lib_find_entry_index(object->entries, (void*)node);
    s32 count = lib_get_entry_child_count(object->entries, index);

    for (s32 i = 0; i < count; i++)
    {
        pose_scene_node(object, (u32)lib_get_entry_child(object->entries, index, i), time, flag);
    }
}
#pragma pop

/**
 * @brief Have an actor open a door: unless the door is automatic, walk the actor to the stand point on its side of
 * the door (or the other side's, when only that side has a knob) and remember the side; an automatic door starts
 * opening at once.
 * @param object Door to open.
 * @param position Actor's position relative to the door.
 * @param actor Actor opening the door.
 * @param key ID of the actor, kept as the door's key.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 */
void open_door_for_actor(FieldDoor* object, const FieldVec4A* position, FieldActor* actor, s32 key, s32 sound)
{
    object->actor = actor;
    object->key = key;
    object->open_sound = sound;
    object->open_timer = 0.0f;
    object->frame = 4.0f;

    if (object->kind != DOOR_KIND_AUTO)
    {
        FieldVec4A point = lib_multiply_matrix_vector(object->door_matrix, *position);
        object->on_back_side = !(point.x < 0.0f);
        const FieldVec4B* target;

        if (!object->on_back_side)
        {
            if (object->front_knob)
            {
                target = &object->front_stand_point;
            }
            else
            {
                target = &object->back_stand_point;
            }
        }
        else
        {
            if (object->back_knob)
            {
                target = &object->back_stand_point;
            }
            else
            {
                target = &object->front_stand_point;
            }
        }

        point = reinterpret_cast<const FieldVec4A&>(*target);
        actor->actor_flags |= ACTOR_FLAG_NO_COLLISION;
        actor->actor_flags &= ~(ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_DEFLECTED);
        FieldMotionTrack* track = actor->motion_track;
        FieldVec4A one(1.0f);
        track->append(&point, &one, &one, 2.0f);
        track->rebuild(&actor->position.x, 0);
        actor->set_motion_state(0, 0.0f);
        object->state = DOOR_STATE_APPROACH;
    }
    else
    {
        object->state = DOOR_STATE_OPENING;
        play_open_sound(object);
    }

    actor->actor_flags |= 0x10000;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00286780);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00286A10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00286CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", setup_door_geometry__FP9FieldDoor);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00287DD0);

s32 func_00288030(void* object)
{
    return 4;
}

/** @brief Destroy the movie player. */
FieldMoviePlayer::~FieldMoviePlayer()
{
}

void func_002880B0(unsigned __int128* destination, const unsigned __int128* source)
{
    *destination = *source;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002880C0);

s32 func_00288180(const FieldReceiver78* object)
{
    return object->unk134;
}

/**
 * @brief Initialize the receiver, install its vtable, and return it.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
FieldClassStateAB80* func_00288190(FieldClassStateAB80* object)
{
    func_002881D0(object);
    object->vtable = D_171690;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002881D0);

/** Initialize the object through its base helper and set its derived state. */
void* func_00288210(void* object)
{
    FieldClassStateAB80* state = (FieldClassStateAB80*)object;
    func_00288250(object);
    state->vtable = &__vt__15LibListSentinel;
    state->unk04 = 0;
    state->unk08 = 0;
    return object;
}

extern void* __vt__7LibLink;

void* func_00288250(void* object)
{
    *(void**)object = &__vt__7LibLink;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00288270);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00288310);

FieldContext* func_00288640(const FieldContextRef* ref)
{
    return ref->context;
}

s32 func_00288650(const void* sentinel, const void* node)
{
    return sentinel == node;
}

FieldResourceListNode* func_00288660(const FieldResourceListNode* node)
{
    return node->next;
}

void* func_00288670(void* object)
{
    return object;
}

char* func_00288680(FieldContextE4* object)
{
    return object->unk140;
}

void* func_00288690(const FieldContextRef* ref)
{
    return ref->context->unke4;
}

u8 func_002886A0(const FieldReceiver78* object)
{
    return object->unk138;
}

void func_002886B0(const FieldContextRef* ref, void* object)
{
    ref->context->unke0 = object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002886C0);

void func_00288710(FieldContext* context, s32 value)
{
    context->unkde_3 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00288730);

void func_00288820(FieldReceiver78* object, s32 value)
{
    object->unk00 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00288830);

u64 func_002893B0(s32 index)
{
    return D_4FC540[index];
}

/**
 * @brief Copy four vectors to an intermediate destination, then to the receiver.
 * @param destination Final destination for the vectors.
 * @param intermediate Destination copied from source before the final copy.
 * @param source Source of the four vectors.
 * @return The final destination pointer.
 */
void* func_002893D0(void* destination, void* intermediate, const void* source)
{
    unsigned __int128* intermediateWords = (unsigned __int128*)intermediate;
    const unsigned __int128* sourceWords = (const unsigned __int128*)source;
    intermediateWords[0] = sourceWords[0];
    intermediateWords[1] = sourceWords[1];
    intermediateWords[2] = sourceWords[2];
    intermediateWords[3] = sourceWords[3];
    return func_00289410(destination, intermediate);
}

void* func_00289410(void* destination, const void* source)
{
    unsigned __int128* destinationWords = (unsigned __int128*)destination;
    const unsigned __int128* sourceWords = (const unsigned __int128*)source;
    destinationWords[0] = sourceWords[0];
    destinationWords[1] = sourceWords[1];
    destinationWords[2] = sourceWords[2];
    destinationWords[3] = sourceWords[3];
    return destination;
}

void func_00289440(void)
{
    func_4EA1E0();
}

void* func_00289460(void* object)
{
    return object;
}

s32 func_00289470(const FieldLargeTarget* object)
{
    return object->unk8098 == 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00289490);

void func_00289660(FieldLargeState* object, void* value)
{
    object->unk15e790 = value;
}

float func_00289670(void* object)
{
    return D_001B66B4;
}

FieldLargeTarget* func_00289680(const FieldLargeSubobject* object)
{
    return object->unk15e640;
}

FieldLargeSubobject* func_00289690(FieldLargeState* object)
{
    return &object->unkc0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002896A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00289790);

FieldVector* func_00289830(FieldVector* vectors, s32 index)
{
    return &vectors[index];
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00289840);

void func_002898B0(void* object)
{
    func_441010((u8*)object + 0xC0);
}

s16 func_002898D0(const FieldLargeState* object)
{
    return object->unk15e786;
}

s16 func_002898E0(const FieldLargeState* object)
{
    return object->unk15e784;
}

void func_002898F0(void* object)
{
    func_441070((u8*)object + 0xC0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00289910);

void func_002899A0(FieldObjectFlags* object, u16 mask)
{
    object->unk6c &= mask;
}

void func_002899B0(FieldObjectFlags* object, s32 value)
{
    object->unk6e = value;
}

void* func_002899C0(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002899D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00289A80);

u32 func_00289CC0(const FieldIndexedRef* object, s32 index)
{
    return object->source->unk10->words[index];
}

u8 func_00289CE0(const FieldLargeState* object)
{
    return object->unk15e78c;
}

u8 func_00289CF0(const FieldSecondaryState* object)
{
    return object->unkf17b;
}

void* func_00289D00(const FieldContextRef* ref)
{
    return ref->context->unk58;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00289D10(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_00289D40(FieldContext38* object)
{
    object->unk5c4 = 0;
}

void* func_00289D50(const FieldContextRef* ref)
{
    return ref->context->unk38;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00289D60);

void func_0028A0A0(FieldLargeState* object, s32 first, s32 second, s32 third)
{
    func_0028A100(func_00289680(&object->unkc0), first, second, third);
}

void func_0028A100(FieldLargeTarget* object, s32 first, s32 second, s32 third)
{
    object->unk80ac = first;
    object->unk80b0 = second;
    object->unk80b4 = third;
}

void func_0028A130(FieldLargeState* object, float first, float second)
{
    func_0028A180(func_00289680(&object->unkc0), first, second);
}

void func_0028A180(FieldLargeTarget* object, float first, float second)
{
    object->unk80c4 = first;
    object->unk80c8 = second;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028A1A0);

/** Initialize the receiver and install its shared value pointer. */
void* func_0028A210(void* object)
{
    FieldSharedValue80D8* state = (FieldSharedValue80D8*)object;
    func_4441E0(object);
    state->unk80d8 = D_171680;
    return object;
}

s32 func_0028A250(s32 first, s32 second)
{
    s32 product = first * second;
    s32 half = product * 9 / 2;
    s32 subtotal = half + 1283948;
    return subtotal + product * 8 + 677824;
}

void func_0028A290(FieldWordState* object, s32 value)
{
    object->unk2c = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028A2A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028A360);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028A440);

void func_0028A790(FieldLargeState* object, u8 value)
{
    func_0028A7D0(func_00289680(&object->unkc0), value);
}

void func_0028A7D0(FieldLargeTarget* object, u8 value)
{
    object->unk80d4 = value;
}

u8 func_0028A7E0(const FieldByteStateOwner* object)
{
    return func_0028A800(&object->unk120);
}

u8 func_0028A800(const FieldByteState* object)
{
    return object->unk04;
}

void* func_0028A810(const FieldContextRef* ref)
{
    return ref->context->unk30;
}

void* func_0028A820(const FieldContextRef* ref)
{
    return ref->context->unk40;
}

void* func_0028A830(const FieldContextRef* ref)
{
    return ref->context->unk2c;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028A840);

void* func_0028A8B0(const FieldContext18* object)
{
    return object->unk3a0;
}

void* func_0028A8C0(const FieldContextRef* ref)
{
    return ref->context->unk18;
}

void* func_0028A8D0(FieldContextE4* object)
{
    return object->unkb4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028A8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028AFB0);

s32 resident_sound_is_stream_state_set(void* object)
{
    void* target = *(void**)object;
    return func_108030(target, 0, 0, 0, 1) != 0;
}

void func_0028B070(FieldAllocatedState* object, s32 value)
{
    object->unk0c = value;
}

void func_0028B080(FieldAllocatedState* object, u8 value)
{
    object->unk18 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B090);

/** Initialize the receiver fields and run its no-argument helper. */
void* func_0028B110(void* object)
{
    FieldInitializedStateB110* state = (FieldInitializedStateB110*)object;
    state->unk18 = D_16C380;
    state->unk04 = 0;
    state->unk15 = 0;
    func_123230();
    return object;
}

s32 func_0028B150(const FieldContext58* object)
{
    return object->unk1b4 == -2;
}

s32 func_0028B170(const FieldSlotObject* object)
{
    return object->unka0;
}

FieldSlotObject* func_0028B180(const FieldContext38* object, u8 index)
{
    return object->unk598[index];
}

void* func_0028B1A0(const FieldContextRef* ref)
{
    return ref->context->unk3c;
}

void* func_0028B1B0(const FieldContextRef* ref)
{
    return ref->context->unk14;
}

void func_0028B1C0(FieldLinkedObject* object, void* receiver)
{
    object->unk18 = receiver;
}

void* func_0028B1D0(const FieldContextRef* ref)
{
    return ref->context->unk54;
}

void* func_0028B1E0(const FieldContextRef* ref)
{
    return ref->context->unk04;
}

void* func_0028B1F0(const FieldContextRef* ref)
{
    return ref->context->unk4c;
}

s32 func_0028B200(const FieldFlaggedObject* object)
{
    return object->unk49 & 1;
}

FieldFlaggedObject* func_0028B210(const FieldFlaggedObjectRef* object)
{
    return object->unk1c;
}

void func_0028B220(FieldContext* context, s32 value)
{
    context->unkdc_1 = value;
}

void func_0028B240(FieldContext38* object)
{
    object->unk5c0 = 0;
}

/**
 * @brief Set the object's key pair, unless the first key is already set, and mark it changed.
 * @param first New first key.
 * @param second New second key.
 */
void FieldChangeMovie::queue_movie(s32 first, u32 second)
{
    if (movie_index != first)
    {
        movie_index = first;
        field_index = second;
        play_pending = 1;
        change_requested = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B2A0);

extern void* __vt__16FieldClass16AB60;

void* func_0028B380(void* object)
{
    *(void**)object = &__vt__16FieldClass16AB60;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B3A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B400);

s32 func_0028B460(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B470);

s32 func_0028B4E0(void* object)
{
    return 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B4F0);

/**
 * @brief Find the character record with a character id.
 * @param selection Selection with the character records to search.
 * @param value Character id to find.
 * @return Record index, or -1 if no record matches.
 */
s32 find_record_by_byte(FieldRecordSelection* selection, s8 value)
{
    s32 index;
    s32 result = -1;

    for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
    {
        if (selection->records[(s16)index].character_id == value)
        {
            result = (s8)index;
            break;
        }
    }

    return result;
}

/**
 * @brief Move the current slot to the next filled one forward or backward, wrapping round, unless a move is already
 * active, then mark a move active.
 * @param selection Record selection.
 * @param forward Nonzero to move forward.
 */
void advance_selection(FieldRecordSelection* selection, s32 forward)
{
    s32 index;
    u8 found = 0;

    if (selection->active)
    {
        return;
    }

    if (forward)
    {
        for (index = selection->current + 1; index < LIB_CHARACTER_RECORD_COUNT; index++)
        {
            if (selection->slots[index] > 0)
            {
                selection->current = index;
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
            {
                if (selection->slots[index] > 0)
                {
                    selection->current = index;
                    break;
                }
            }
        }
    }
    else
    {
        for (index = selection->current - 1; index >= 0; index--)
        {
            if (selection->slots[index] > 0)
            {
                selection->current = index;
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            for (index = LIB_CHARACTER_RECORD_COUNT - 1; index >= 0; index--)
            {
                if (selection->slots[index] > 0)
                {
                    selection->current = index;
                    break;
                }
            }
        }
    }

    selection->active = 1;
}

extern FieldMenuRuntime* g_menu_runtime;

/**
 * @brief Take the menu's character and equipment records, fill a slot with each party character's id, and start on
 * the menu's selected slot.
 * @param selection Selection to fill.
 * @return Zero when either record table is missing; otherwise one.
 */
s32 select_nonzero_entries(FieldRecordSelection* selection)
{
    s32 index;
    selection->records = g_menu_runtime->characters;
    selection->equipment = g_menu_runtime->equipment;

    if (selection->records == 0 || selection->equipment == 0)
    {
        return 0;
    }

    for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
    {
        LibCharacterRecord* record = &selection->records[index];
        s32 character_id = record->character_id;
        s16 limit_type = record->stat_limit_type;

        if (limit_type == 0 && character_id != 0)
        {
            selection->count++;
            selection->slots[index] = character_id;
        }
    }

    selection->current = g_menu_runtime->manager->selected_character;
    return 1;
}

/** @brief Destroy the record selection through its native virtual destructor. */
FieldRecordSelection::~FieldRecordSelection()
{
}

/** @brief Clear record links and slot bytes, then select no current slot. */
FieldRecordSelection::FieldRecordSelection()
{
    records = 0;
    equipment = 0;
    memset(slots, 0, sizeof(slots));
    count = 0;
    current = -1;
    active = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028B810);

/** @brief Scroll both offsets a 64-unit cycle per second and apply them to the targets. */
void FieldScrollPairEffect::update()
{
    u += 1.0666667f * g_frame_ticks;

    if (u >= 64.0f)
    {
        u = 0.0f;
    }

    v -= 1.0666667f * g_frame_ticks;

    if (v <= -64.0f)
    {
        v = 0.0f;
    }

    targets[0]->x_offset = u;
    targets[1]->y_offset = v;
    targets[2]->x_offset = u;
    targets[3]->y_offset = v;
}

/** @brief Advance the offset, wrapping it at 128, and apply it to the target. */
void FieldScrollEffect::update()
{
    offset += speed * g_frame_ticks;

    if (offset >= 128.0f)
    {
        offset = 0.0f;
    }

    target->x_offset = offset;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028BB60);

/**
 * @brief Apply a packed mode, flags, and three floats to the look-at helper.
 * @param index Selected index, or -1.
 * @param mode Mode byte; a low nibble of 0xF only replaces the high nibble.
 * @param flags Flag byte; a change in bit 0 clears the vector at offset 0x20.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void FieldLookAtState::apply_look_at_settings(s32 index, u8 mode, u8 flags, float x, float y, float z)
{
    if ((this->flags & 1) != (flags & 1))
    {
        look_angles.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    if ((mode & 0xF) != 0xF)
    {
        this->mode = mode;

        if (index >= 0)
        {
            this->index = index;
        }
    }
    else
    {
        this->mode = (this->mode & 0xF) | (mode & 0xF0);
    }

    this->flags = flags;
    max_distance = x;
    gesture_time = 0;
    gesture_angle = 0;
    turn_speed = y;
    gesture_speed = z;
    tracking = 0;
    nod_rising = 0;
    nod_falling = 0;
}

extern const char g_look_neck_bone_name[];

extern const char g_look_spine_bone_name[];

extern const char g_look_head_bone_name[];

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
 */
void FieldLookAtState::bind_to_actor(FieldAnimatedActor* actor)
{
    target_object = 0;
    this->actor = actor;
    LibEntryManager* entries = static_cast<LibEntryManager*>(this->actor->scene);
    head = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_head_bone_name));
    spine = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_spine_bone_name));

    if (!spine)
    {
        spine = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_neck_bone_name));
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028C990);

/**
 * @brief Set the state's mode and rates.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void FieldFaceBlendState::set_mode_and_rates(float rate, float target, s32 mode)
{
    blink_rate = rate == 0.0f ? 1.0f : rate;
    eyelid_goal = target;

    if (this->mode == 9)
    {
        blink_timer = -eyelid_weight;
    }

    if (this->mode != 9 || mode != 8)
    {
        if (mode == 0 || mode >= 8)
        {
            blink_timer = 0.0f;
        }
    }

    this->mode = mode;
}

enum
{
    EYE_CELLS_PER_ROW = 3
};

/**
 * @brief Store a sub-target's whole-number offset.
 * @param target Sub-target to update.
 * @param x Horizontal offset.
 * @param y Vertical offset.
 */
static inline void field_set_offset(LibTextureScrollChannel* target, s32 x, s32 y)
{
    target->x_offset = x;
    target->y_offset = y;
}

/**
 * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
 * child, run the blink weight and pick the eye cell.
 */
void FieldFaceBlendState::advance_frame()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (coordinates[i].w > 0.0f)
        {
            coordinates[i].w -= g_frame_ticks;

            if (coordinates[i].w <= 0.0f)
            {
                coordinates[i].w = 0.0f;
                coordinates[i].x = coordinate_rates[i].z;
                coordinates[i].y = coordinate_rates[i].w;
            }
            else
            {
                coordinates[i].x += coordinate_rates[i].x * g_frame_ticks;
                coordinates[i].y += coordinate_rates[i].y * g_frame_ticks;
            }
        }

        if (coordinates[i].x == 0.0f && coordinates[i].y == 0.0f)
        {
            continue;
        }

        if (this->model)
        {
            float x = coordinates[i].x;
            LibModel* model = this->model;

            if (i)
            {
                model->uv_offsets[4] = x;
            }
            else
            {
                model->uv_offsets[2] = x;
            }

            float y = coordinates[i].y;
            model = this->model;

            if (i)
            {
                model->uv_offsets[5] = y;
            }
            else
            {
                model->uv_offsets[3] = y;
            }
        }
        else if (offset_node)
        {
            if (i == 0)
            {
                FieldFaceOffsetNode* target = offset_node;
                target->offset = coordinates[i];

                if (target->offset.x != 0.0f || target->offset.y != 0.0f)
                {
                    if (target->hide_state == 0)
                    {
                        if (target->shown != 1 && target->object)
                        {
                            target->object->keep_unloaded = 1;
                        }

                        target->shown = 1;
                        target->hide_state = 0;
                    }
                }
                else if (target->shown)
                {
                    target->hide_state = 2;
                }
            }
        }
        else
        {
            if (second_pair_target && i == 0)
            {
                field_set_offset(second_pair_target, coordinates[i].x, coordinates[i].y);
            }

            if (first_pair_target && i == 1)
            {
                field_set_offset(first_pair_target, coordinates[i].x, coordinates[i].y);
            }
        }
    }

    LibImageSequenceChannel* child = this->child;

    if (child && value && value < child->sequence->entry_count)
    {
        child->frame = value;
    }

    if (morph && mode != 10)
    {
        if (blink_timer < 0.0f)
        {
            float weight;
            blink_timer -= blink_rate * (20.0f * g_frame_ticks);

            if (blink_timer <= -200.0f)
            {
                lib_morph_target_set_weight(morph, 0.0f);
                blink_timer = resident_random_range((8 - mode) * 10 + 5, (mode - 8) * 200 + 60);
            }
            else
            {
                if (mode == EYE_MODE_MANUAL)
                {
                    blink_timer = -100.0f;
                    weight = eyelid_weight;

                    if (weight < eyelid_goal)
                    {
                        weight += blink_rate * (20.0f * g_frame_ticks);

                        if (weight > eyelid_goal)
                        {
                            weight = eyelid_goal;
                        }
                    }
                    else if (weight > eyelid_goal)
                    {
                        weight -= blink_rate * (20.0f * g_frame_ticks);

                        if (weight < eyelid_goal)
                        {
                            weight = eyelid_goal;
                        }
                    }
                }
                else if (blink_timer > -100.0f)
                {
                    if (mode == EYE_MODE_OPEN)
                    {
                        weight = 100.0f - -1.0f * blink_timer;
                    }
                    else
                    {
                        weight = -1.0f * blink_timer;
                    }
                }
                else
                {
                    if (mode == EYE_MODE_CLOSED || mode == EYE_MODE_OPEN)
                    {
                        blink_timer = -100.0f;
                    }

                    if (mode == EYE_MODE_OPEN)
                    {
                        weight = 0.0f;
                    }
                    else
                    {
                        weight = 200.0f + blink_timer;
                    }
                }

                lib_morph_target_set_weight(morph, weight);
                eyelid_weight = weight;
            }
        }
        else
        {
            blink_timer -= g_frame_ticks;
        }
    }

    if (cells)
    {
        const LibImageSequenceHeader* sequence = cells->sequence;
        u8 cell;

        switch (mode)
        {
        case EYE_MODE_OPEN:
            cell = eye_row * EYE_CELLS_PER_ROW;
            break;

        case EYE_MODE_CLOSED:
            cell = eye_row * EYE_CELLS_PER_ROW + 2;
            break;

        case EYE_MODE_MANUAL:
            cell = eyelid_goal;

            if (cell >= 3)
            {
                cell = 2;
            }

            break;

        default:
            if (blink_timer > 0.0f)
            {
                blink_timer -= g_frame_ticks;

                if (blink_timer <= 0.0f)
                {
                    blink_timer = 0.0f;
                }

                blink_frame = 0;
            }
            else if (blink_timer > -100.0f)
            {
                blink_frame++;

                if (blink_frame >= 3)
                {
                    blink_frame--;
                    blink_timer = -100.0f;
                }
            }
            else
            {
                blink_frame--;

                if (blink_frame == 0)
                {
                    blink_timer = resident_random_range((8 - mode) * 10 + 5, (8 - mode) * 200 + 60);
                }
            }

            cell = eye_row * EYE_CELLS_PER_ROW + blink_frame;

            if (cell >= sequence->entry_count)
            {
                cell = 0;
            }

            break;
        }

        cells->frame = cell;
    }
}

/**
 * @brief Construct the blend state for an actor.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldFaceBlendState* FieldFaceBlendState::init_for_actor(FieldAnimatedActor* actor)
{
    this->actor = actor;
    morph = 0;
    cells = 0;
    offset_node = 0;
    model = 0;
    second_pair_target = 0;
    first_pair_target = 0;
    child = 0;
    blink_rate = 1.0f;
    blink_timer = -200.0f;
    eyelid_goal = 0.0f;
    mode = 4;
    blink_frame = 0;
    eye_channel_kind = 0;
    eye_row = 0;

    for (s32 i = 0; i < 2; i++)
    {
        coordinates[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        coordinate_rates[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return this;
}

/**
 * @brief Pick the face's cell from its row and expression and store it into the target: mode 5 flaps between two
 * cells while the expression is set, mode 6 steps toward the expression a few frames at a time and back.
 */
void FieldFaceCells::apply_face_cell()
{
    if (target == 0)
    {
        return;
    }

    u8 cell;

    if (mode == 5)
    {
        if (expression > 0)
        {
            cell = (g_field_context_ref->context->update_count & 0x1F) / 16;
        }
        else
        {
            cell = 0;
        }
    }
    else
    {
        s8 columns;
        u8 column;

        switch (mode)
        {
        case 3:
            column = expression;

            if (column >= 4)
            {
                column = 3;
            }

            columns = 4;
            break;

        case 7:
            column = expression;
            columns = 5;
            break;

        case 6:
            if ((expression == 0 && stage == 0) || shown_expression != expression)
            {
                holding = 0;
                timer = 0.0f;
            }

            if (timer > 0.0f)
            {
                timer -= g_frame_ticks;
                column = stage;
            }
            else
            {
                timer = 0.0f;

                if (expression == 0)
                {
                    holding = 0;

                    if (stage > 0)
                    {
                        stage--;
                    }

                    timer = 4.0f;
                    shown_expression = 0;
                }
                else if (holding && shown_expression == expression)
                {
                    stage--;
                    s8 last = 1;

                    if (close_fully)
                    {
                        last = 0;
                    }

                    if (stage <= last)
                    {
                        holding = 0;
                        close_fully = (field_random() & 1) != 0;
                    }

                    timer = 4.0f;
                }
                else
                {
                    shown_expression = expression;
                    stage++;
                    s8 limit = 3;

                    if (expression == 1 || expression == 2)
                    {
                        limit = 2;
                    }

                    if (stage >= limit)
                    {
                        stage = limit;
                        timer = 6.0f;
                        holding = 1;
                    }
                }

                column = stage;
            }

            columns = 4;
            break;
        }

        cell = column + columns * row;
    }

    target->frame = cell;
}

/** @brief Step the fade, then release the latch once the target's weight is zero or less. */
void FieldLatchedMorphFade::update()
{
    step_fade();

    if (latched && target->weight <= 0.0f)
    {
        latched = 0;
    }
}

/**
 * @brief Start fading toward a weight unless a fade is latched and the target's weight is still positive.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldLatchedMorphFade::start(float goal_weight, float frames)
{
    if (latched || g_frame_ticks == 0.0f || target->weight <= 0.0f)
    {
        latched = 1;
        begin_fade(goal_weight, frames);
    }
}

/** @brief Step the fade by a frame and apply the weight while it is positive. */
void FieldMorphFade::update()
{
    step_fade();
}

/**
 * @brief Start fading toward a weight; does nothing while the game is paused.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldMorphFade::start(float goal_weight, float frames)
{
    begin_fade(goal_weight, frames);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028D990);

/**
 * @brief Measure the vector's xyz length.
 * @param v Displacement vector.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Find the actor's foot, toe and step-marker transforms and measure the foot's distance to the marker.
 * @param owner Actor whose transforms to find.
 * @param foot_name Foot transform's name.
 * @param toe_name Toe transform's name.
 * @param step_name Step marker's name.
 */
FieldFootPlacement::FieldFootPlacement(FieldCharacterActor* owner, const char* foot_name, const char* toe_name,
                                       const char* step_name)
{
    reset_targets();
    actor = owner;
    LibEntryManager* entries = actor->scene;
    foot = static_cast<LibTransform*>(lib_find_named_entry(entries, foot_name));
    toe = static_cast<LibTransform*>(lib_find_named_entry(entries, toe_name));
    step = static_cast<LibTransform*>(lib_find_named_entry(entries, step_name));

    if (!step || !foot || !toe)
    {
        step_distance = 0.0f;
    }
    else
    {
        lib_invalidate_transform_chain(foot);

        if (!foot->matrix_ready)
        {
            foot->update_transform_matrix();
        }

        FieldVec4B from;
        field_transform_position(foot, &from);
        lib_invalidate_transform_chain(step);

        if (!step->matrix_ready)
        {
            step->update_transform_matrix();
        }

        FieldVec4B offset;
        field_transform_position(step, &offset);
        offset -= from;
        step_distance = field_length(offset);
    }

    unk90 = ground_height = actor->ground_height;
    unka8 = 0;
    just_lifted = 0;
    lifted = 1;
    just_landed = 0;
    landed = 1;
    holding_step = 0;
    channel_key = -1;
    channel = 0;
    lift_hold = 0.0f;
    land_hold = 0.0f;
    height_offset = 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028E350);

/**
 * @brief Return how many bytes a resource stream may decode this frame.
 * @param object Unused.
 * @return 1 KiB for each of the 242 visible lines the frame drawer has not reached yet, at least 1 KiB.
 */
s32 stream_decode_budget(const ResidentContextRef* object)
{
    s32 result = (0xF2 - g_frame_drawer->frame_start_line % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

s32 func_0028E3C0(void* object)
{
    return D_001B64B0->context->unk38->unk5c8 != 0;
}

FieldTrackActor::~FieldTrackActor()
{
}

void func_0028E440(FieldFlag2F0* object)
{
    object->unk2f0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028E450);

u8 func_0028E520(const FieldFlag2F0* object)
{
    return object->unk2f0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028E530);

/**
 * @brief Sign a contract with the inventor in the next script word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::sign_inventor(u32 count)
{
    script_set_inventor_contract(*current, LIB_INVENTOR_SIGNED);
    return 1;
}

/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 script_settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record, (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.game_cleared ^ LIB_RECORD_XOR_BYTE) != 0;
}

/**
 * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the script
 * result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_sealed_flag(u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

    result = script_settings_sealed_flag(settings);
    result |= settings->widescreen ? 2 : 0;

    if (count)
    {
        result &= *current;
    }

    return 1;
}

/**
 * @brief Put a key at the front of the recent key list unless it's already listed, dropping the oldest.
 * @param section Resident entry 4.
 * @param key Key to add.
 */
static inline void script_add_recent_key(FieldRuntimeValues* section, s16 key)
{
    for (s32 i = 0; i < 20; i++)
    {
        if (section->new_terms[i] == key)
        {
            return;
        }
    }

    for (s32 i = 19; i > 0; i--)
    {
        section->new_terms[i] = section->new_terms[i - 1];
    }

    section->new_terms[0] = key;
}

/**
 * @brief Add each script key that isn't set yet to the recent key list.
 * @param count Number of command operand words, one key each.
 * @return Always 1.
 */
s32 FieldScript::add_recent_keys(u32 count)
{
    for (u32 i = 0; i < count; i++, current++)
    {
        if (!test_script_flag(this, *current))
        {
            FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
            script_add_recent_key(section, *current);
        }
    }

    return 1;
}

/**
 * @brief Store the helper result in the receiver's word at offset 0x424.
 * @param object Receiver containing the output word.
 * @return One after the helper call.
 */
s32 func_0028E900(void* object)
{
    FieldWordSource540* state = (FieldWordSource540*)object;
    state->unk424 = func_120ED0(D_001B661C);
    return 1;
}

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_random_value(u32 count)
{
    s32 low = *current++;
    result = resident_random_range(low, *current);
    return 1;
}

/**
 * @brief Combine a script variable's truth value into the script result.
 *
 * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
 * 0x30000 select store, and or or.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::combine_variable_truth(u32 count)
{
    u32 word = *current;
    u32 value = read_script_variable(this, (u16)word + 0x2000);

    if (word & 0x40000)
    {
        value = (u8)!value;
    }

    switch (word & 0x30000)
    {
        case 0:
            result = value;
            break;

        case 0x10000:
            result &= value;
            break;

        case 0x20000:
            result |= value;
            break;
    }

    return 1;
}

/**
 * @brief Advance the receiver cursor and pass its adjusted words to the helper.
 * @param object Receiver containing the word cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0028EA40(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_00248FD0(object, first + 0x2000, second);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", evaluate_operator__11FieldScriptFUi);

/**
 * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 FieldScript::push_tagged_pair(u32 count)
{
    stack_depth++;
    const u32* operand = current++;
    stack[256 - stack_depth].word = *operand;
    stack_depth++;
    stack[256 - stack_depth].word = *current | 0x40000000;
    return 1;
}

s32 func_0028F630(FieldWordSource540* object)
{
    object->count1c++;
    const u32* source = object->unk540;
    object->unk540 = source + 1;
    object->values20[0x100 - object->count1c] = *source;

    object->count1c++;
    object->values20[0x100 - object->count1c] = *object->unk540;
    return 1;
}

/**
 * @brief Push the instruction index, event word and number, then jump to a script offset with a new event packet.
 * @param offset Script byte offset.
 * @param packet Packed event value; a high half of 0xFFFF keeps the current event's high half.
 */
void FieldScript::select_packet(u32 offset, u32 packet)
{
    FieldScriptStackWord* top = &stack[256];

    stack_depth++;
    stack[256 - stack_depth].word = instruction_index;
    stack_depth++;
    stack[256 - stack_depth].word = active_packet;
    stack_depth++;
    (top - stack_depth)->number = delay;
    previous_instruction_index = instruction_index;
    instruction_index = (offset - 0x20) >> 2;

    if (((packet >> 16) & 0xFFFF) == 0xFFFF)
    {
        active_packet = (active_packet & 0xFFFF0000) | (packet & 0xFFFF);
    }
    else
    {
        active_packet = packet;
    }

    delay = 0.0f;
}

/**
 * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 FieldScript::jump_on_guard(u32 count)
{
    FieldScript* script = this;
    u32 set_packet = *current++ << 8;
    u32 set_offset = *current++;
    u32 clear_packet = *current++ << 8;
    u32 clear_offset = *current;

    script->instruction_index += count + 1;

    if (result)
    {
        if (set_offset)
        {
            script->select_packet(set_offset, set_packet);
        }
    }
    else if (clear_offset)
    {
        script->select_packet(clear_offset, clear_packet);
    }

    return 0;
}

/**
 * @brief Jump to a script target, skipping the command's operands.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 FieldScript::jump(u32 count)
{
    FieldScript* script = this;
    u32 packet = *current++;
    u32 offset = *current;

    script->instruction_index += count + 1;
    script->select_packet(offset, packet << 8);
    return 0;
}

s32 func_0028F860(FieldWordSource540* object)
{
    object->unk18 = *object->unk540;
    return 0;
}

s32 func_0028F880(FieldWordSource540* object)
{
    if (object->unk424 != 0)
    {
        object->unk18 = *object->unk540;
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028F8B0);

s32 func_0028F980(FieldUnsignedFloatSource540* object)
{
    object->unk14 = *object->unk540;
    return 1;
}

s32 func_0028F9C0(void* receiver)
{
	FieldUnitFlag591* object = (FieldUnitFlag591*)receiver;
    object->unk591_0 = 1;
    object->unk14 = 1.0f;
    return 0;
}

s32 func_0028F9F0(void* object)
{
    return 3;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0028FA00(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_0028FA30);

/**
 * @brief Wait for a choice, store one for the first item and zero otherwise as the script's list window result, then
 *        release this object once the window has closed.
 */
void FieldEventSkipPrompt::update()
{
    FieldEventSkipWindow* list = window;

    if (!list)
    {
        return;
    }

    switch (static_cast<s8>(state))
    {
    case 0:
    {
        FieldDisplayScript* script = g_field_context_ref->context->script;

        switch (list->result)
        {
        case -1:
            script->delay = 10.0f;
            return;
        case 0:
        case 2:
            script->result = 0;
            break;
        default:
            script->result = 1;
            break;
        }

        script->delay = 0.0f;
        state = 2;
        break;
    }
    case 2:
    {
        u8 closed = list->list_state == 0;

        if (closed)
        {
            if (list)
            {
                list->destroy();
                window = 0;
            }

            release();
        }

        break;
    }
    }
}

/** @brief Release the window's resource slot and clear the context's reference. */
FieldEventSkipPrompt::~FieldEventSkipPrompt()
{
    if (resource_slot)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    g_field_context_ref->context->script->event_skip_prompt = 0;
}

/** @brief Start with no window or resource slot, then open the window. */
FieldEventSkipPrompt::FieldEventSkipPrompt()
{
    window = 0;
    resource_slot = 0;
    state = 0;
    open_list_window();
}

FieldEnableSceneEntryCommand::~FieldEnableSceneEntryCommand()
{
}

/**
 * @brief Set or clear bit 0 of the named scene entry's flags.
 * @return One once the actor's scene is usable, zero while it is not.
 */
s32 FieldEnableSceneEntryCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    LibEntryManager* scene = static_cast<LibEntryManager*>(actor->scene);

    if (scene != 0 && (actor->is_hidden ? false : true))
    {
        LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_named_entry(scene, (const char*)entry_name));

        if (entry != 0)
        {
            if (enable)
            {
                entry->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                entry->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }

        return 1;
    }

    return 0;
}

s32 func_0028FF70(const FieldValueSource* object)
{
    func_001FCB00(object->unk10->unk7c, object->unk1c);
    return 1;
}

s32 func_0028FFA0(const FieldTwoFloatValueSource* object)
{
    func_001FCB70(object->unk10->unk7c, object->unk1c);
    return 1;
}

/**
 * @brief Set the actor's draw layers.
 * @return Always one.
 */
s32 FieldSetDrawLayersCommand::execute()
{
    static_cast<FieldActorCommandList*>(owner)->actor->set_draw_layers(layers);
    return 1;
}

s32 func_00290010(const FieldValueSource* object)
{
    func_002772B0(object->unk10->unk7c, object->unk1c);
    return 1;
}

/** @brief Delete the object unless the list took it. */
FieldHandToUpdateListCommand::~FieldHandToUpdateListCommand()
{
    if (!appended)
    {
        delete object;
        object = 0;
    }
}

/**
 * @brief Append the object to the actor's update list.
 * @return One once appended, zero while the actor has no list.
 */
s32 FieldHandToUpdateListCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldUpdateList* nodes = static_cast<FieldAnimatedActor*>(list->actor)->idle_commands;

    if (nodes != 0)
    {
        nodes->append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
        appended = 1;
        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

/**
 * @brief Apply each byte whose mask bit is set and whose target exists.
 * @return Always one.
 */
s32 FieldPackedBytesCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldFaceBlendState* blend = actor->eye_blend;
    FieldFaceCells* part = actor->face;

    if ((mask & 1) && blend != 0)
    {
        blend->eye_row = values;
    }

    if ((mask & 2) && part != 0)
    {
        part->row = values >> 8;
    }

    if ((mask & 4) && blend != 0)
    {
        blend->set_mode_and_rates(0.0f, (u8)(values >> 16), 9);
    }

    if ((mask & 8) && part != 0)
    {
        part->expression = values >> 24;
    }

    return 1;
}

s32 func_002902B0(const FieldValueSource* object)
{
    func_0020CE90(object->unk10->unk7c, object->unk1c);
    return 1;
}

s32 func_002902E0(const FieldByteValueSource10* object)
{
    func_00273B00(object->unk10->unk7c, object->unk1c);
    return 1;
}

/**
 * @brief Store the cell on the actor's eye blend and show it on the blend's child sheet when the sheet has that many
 * cells.
 * @return Always one.
 */
s32 FieldSetFaceCellCommand::execute()
{
    FieldFaceBlendState* blend = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor)->eye_blend;
    LibImageSequenceChannel* child;

    if (blend != 0)
    {
        blend->value = cell;
        child = blend->child;

        if (child != 0 && blend->value < child->sequence->entry_count)
        {
            child->frame = blend->value;
        }
    }

    return 1;
}

/**
 * @brief Move the actor's eye blend coordinates toward the command's goals.
 * @return Always one.
 */
s32 FieldMoveFaceCoordinatesCommand::execute()
{
    FieldFaceBlendState* blend = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor)->eye_blend;

    if (blend != 0)
    {
        blend->move_coordinates(second_x, second_y, first_x, first_y, frames);
    }

    return 1;
}

/**
 * @brief Look up the keyed object and attach the actor to it.
 * @return Always one.
 */
s32 FieldAttachActorCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    FieldObject* parent;

    if (key == 0xFFFFFFFF)
    {
        parent = 0;
    }
    else
    {
        parent = g_field_context_ref->context->object_manager->find_object_by_id(key & 0x7FFFFFFF, 0xFFFFFFFF);
    }

    s32 keep_offset = (key & 0x80000000) != 0;
    actor->attach_to_parent(parent, name[0] ? name : 0, 0, keep_offset);
    return 1;
}

s32 func_00290450(const FieldValueSource* object)
{
    object->unk10->unk7c->unk580 = object->unk1c;
    return 1;
}

s32 func_00290470(const FieldValueSource* object)
{
    object->unk10->unk7c->unk57c = object->unk1c;
    return 1;
}

s32 func_00290490(const FieldValueSource* object)
{
    func_002776B0(object->unk10->unk7c);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002904C0);

/**
 * @brief Pass four receiver words and the shared context to the helper.
 * @param object Receiver containing the words at offsets 0x1C through 0x28.
 * @return One after the helper call.
 */
s32 func_00290520(const void* object)
{
    const u32* words = (const u32*)object;
    func_00209FA0(D_001B64B0->context->unk58, words[7], words[8], 0x40,
                  words[9], words[10]);
    return 1;
}

/** Partial receiver with two observed words at offsets 0x1C and 0x20. */
struct FieldWordState1C20
{
    u8 pad00[0x1C];
    u32 unk1c;
    u32 unk20;
};

/**
 * @brief Forward the receiver's two words and shared context to func_0020A000.
 * @param object Receiver containing the words at offsets 0x1C and 0x20.
 * @return One after the helper call.
 */
s32 func_00290560(void* object)
{
    FieldWordState1C20* state = (FieldWordState1C20*)object;
    func_0020A000(D_001B64B0->context->unk58, state->unk1c, state->unk20);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00290590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_002909B0);

/**
 * @brief Set the owning actor's blend mode and rates when it has a blend state.
 * @return Always one.
 */
s32 FieldSetEyeBlendModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldFaceBlendState* blend = actor->eye_blend;

    if (blend != 0)
    {
        blend->set_mode_and_rates(rate, target, mode);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00290B30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00290BF0);

s32 func_00290C60(const FieldTwoFloatValueSource* object)
{
    func_00273EA0((FieldFloatTransition330*)object->unk10->unk7c, object->unk1c, object->unk20);
    return 1;
}

/**
 * @brief Apply the flag and the push.
 * @return Always one.
 */
s32 FieldHoldBodyCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(static_cast<FieldActorCommandList*>(owner)->actor);

    actor->set_asleep(hold);
    actor->held = hold;

    if (!hold)
    {
        add_scaled_direction(actor, &direction, amount);
    }

    return 1;
}

/**
 * @brief Put the actor back in its initial pose when bit 1 of the flags is set, otherwise break it apart.
 * @return Always one.
 */
s32 FieldBreakNamedActorCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (flags & 2)
    {
        actor->reset_to_initial_pose(0);
    }
    else
    {
        break_named_actor(actor, flags);
    }

    return 1;
}

s32 func_00290D70(const FieldValueSource* object)
{
    FieldTargetValues* target = object->unk10->unk7c;
    u32 value = object->unk1c;

    if (value == 0xFFFFFFFF)
    {
        value = target->unk3b0;
    }

    target->unk3ac = value;
    return 1;
}

/**
 * @brief Apply the packed index, mode and flags and the three floats to the actor's look-at helper.
 * @return Always one.
 */
s32 FieldLookAtCommand::execute()
{
    FieldLookAtState* look_at = static_cast<FieldLookAtState*>(static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor)->look_at);
    u32 packed;
    s32 index;

    if (look_at == 0)
    {
        return 1;
    }

    packed = this->packed;
    index = packed & 0xFFFF;

    if (index == 0xFFFF)
    {
        index = -1;
    }

    look_at->apply_look_at_settings(index, (packed >> 16) & 0xFF, packed >> 24, reach, turn_rate, gesture_rate);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00290E20);

static inline s32 field_has_flag_n56(FieldFlagTarget204* target, u32 mask)
{
    if (target->flags & mask)
    {
        return 1;
    }

    return 0;
}

s32 func_00291370(FieldFlagCallback10* object)
{
    FieldFlagHandle78* handle = object->handle;

    if (field_has_flag_n56(handle->target, 0x400))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Store the actor's colour.
 * @param actor Actor to tint.
 * @param color New colour.
 */
static inline void set_color(FieldActor* actor, const FieldVec4B& color)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = color;
}

/**
 * @brief Fade the actor's colour from the start to the end colour over the duration, keeping its alpha.
 * @return One once the end colour is reached, zero while fading.
 */
s32 FieldColorFadeCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        end.w = actor->color.w;
        set_color(actor, end);
        actor->actor_flags &= ~ACTOR_FLAG_COLOR_FADING;
        return 1;
    }

    FieldVec4B color;
    color = delta * (elapsed / duration);
    color += start;
    color.w = actor->color.w;
    set_color(actor, color);
    actor->apply_blend_mode((void*)-1);
    actor->actor_flags |= ACTOR_FLAG_COLOR_FADING;
    return 0;
}

s32 func_002914F0(FieldFlagCallback10* object)
{
    FieldFlagHandle78* handle = object->handle;

    if (field_has_flag_n56(handle->target, 0x100))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_00291530(const void* receiver)
{
    const FieldThreeFloatValueSource* object = (const FieldThreeFloatValueSource*)receiver;
    func_002783E0(object->unk10->unk7c, object->unk1c, object->unk20, object->unk24);
    return 1;
}

/** Forward the context target and two receiver values to its helper. */
s32 func_00291560(void* receiver)
{
    FieldReceiver91560* object = (FieldReceiver91560*)receiver;
    func_0025A0C0(D_001B64B0->context->unk08->unkdc,
                  object->unk10->unk7c->unk70, object->unk1c);
    return 1;
}

/**
 * @brief Wait while the loader's context entry for the actor's object id is active.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitDoorCommand::execute()
{
    if (is_actor_using_door(g_field_context_ref->context->loader->current_object,
                            static_cast<FieldActorCommandList*>(owner)->actor->object_id))
    {
        static_cast<FieldActorCommandList*>(owner)->delay = 1.0f;
        return 0;
    }

    return 1;
}

/** Forward the context target and two receiver values to its helper. */
s32 func_00291610(void* receiver)
{
    FieldReceiver91560* object = (FieldReceiver91560*)receiver;
    func_0025A230(D_001B64B0->context->unk08->unkdc,
                  object->unk10->unk7c->unk70, object->unk1c);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00291650);

s32 func_00291890(const FieldValueSource* object)
{
    object->unk10->unk7c->unk1fc = object->unk1c;
    return 1;
}

/**
 * @brief Once the actor can be used, mark its node list, clear and restart it, and refresh a flagged actor.
 * @return One once applied, zero while waiting.
 */
s32 FieldRestartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = actor->idle_commands;

    if (!actor->is_active() || !nodes)
    {
        list->delay = 1.0f;
        return 0;
    }

    nodes->restart_idle = 1;
    nodes->release_nodes();
    refresh_command_list_state(nodes);

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        reset_key_table(static_cast<FieldCharacterActor*>(actor), 0);
    }

    return 1;
}

/**
 * @brief Wait until the actor can be used and its node list isn't held.
 * @return One once ready, zero while waiting.
 */
s32 FieldWaitIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = actor->idle_commands;

    if (!actor->is_active() || !nodes || nodes->running)
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Once the actor can be used, pass the operand to its node list and keep its low byte.
 * @return One once applied, zero while waiting.
 */
s32 FieldStartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);

    if (!actor->is_active())
    {
        list->delay = 1.0f;
        return 0;
    }

    start_queued_commands(actor->idle_commands, options);
    actor->motion_options = options;
    return 1;
}

/**
 * @brief Store the byte in the actor's child at offset 0x144, retrying every frame until it exists.
 * @return One once stored, zero while the child is missing.
 */
s32 FieldSetTrackRepeatModeCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldMotionTrack* track = list->actor->motion_track;

    if (track != 0)
    {
        track->repeat_mode = repeat_mode;
        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00291AB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00291BE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00291C70);

/**
 * @brief Scale the actor from its scale on the first frame to the target scale over the duration.
 * @return One once the target scale is reached, zero while scaling.
 */
s32 FieldScaleCommand::execute()
{
    FieldActor* actor = static_cast<FieldActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (elapsed == 0.0f)
    {
        start_scale = actor->scale;
        start_scale.w = 1.0f;
    }

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        actor->set_scale(target_scale);
        return 1;
    }

    FieldVec4A scale;
    scale.x = start_scale.x + elapsed * (target_scale.x - start_scale.x) / duration;
    scale.y = start_scale.y + elapsed * (target_scale.y - start_scale.y) / duration;
    scale.z = start_scale.z + elapsed * (target_scale.z - start_scale.z) / duration;
    scale.w = 1.0f;
    actor->set_scale(scale);
    return 0;
}

/**
 * @brief Turn the actor towards the keyed object, offset by the stored vector.
 * @return Always 1.
 */
s32 FieldFaceObjectCommand::execute()
{
    FieldObject* target = reinterpret_cast<FieldObject*>(
        g_field_context_ref->context->object_manager->find_object_by_id(key, (u32)-1));
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (target != 0)
    {
        const FieldVec4B& position = reinterpret_cast<const FieldVec4B&>(actor->position);
        FieldVec4B direction(target->position);
        direction = direction - position + reinterpret_cast<const FieldVec4B&>(offset);

        if (!actor->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            direction.y = 0.0f;
        }

        direction.w = 0.0f;
        actor->face_direction(&direction, duration);
    }

    return 1;
}

/**
 * @brief Start the turn and clear the actor's vector at offset 0x1A0.
 * @return Always one.
 */
s32 FieldTurnCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (use_direction)
    {
        if (!actor->has_actor_flags(2))
        {
            direction.y = 0.0f;
        }

        actor->face_direction(&direction, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }
    else
    {
        update_heading(actor, heading, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return 1;
}

s32 func_00292070(const FieldTwoFloatValueSource* object)
{
    func_00276D80(object->unk10->unk7c, object->unk1c);
    return 1;
}

/**
 * @brief Pass the vector to the actor; FieldCharacterActor actors also get the value 10.
 * @return Always one.
 */
s32 FieldSetPositionCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    actor->set_position(&position);

    if (actor->type_flags & 8)
    {
        set_physics_delay(actor, 10.0f);
        static_cast<FieldCharacterActor*>(actor)->landing_timer = 10.0f;
    }

    return 1;
}

/**
 * @brief Pass the script offset and the actor's event word to the field script.
 * @return Always one.
 */
s32 FieldSelectEventCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    g_field_context_ref->context->script->select_packet(offset, (actor->object_id << 16) | 0x201);
    return 1;
}

/**
 * @brief Store the wander centre, drop and ground offset that movement mode 1 uses.
 * @param actor Actor to update.
 * @param center Wander centre.
 * @param drop Wander drop.
 * @param ground_offset Wander ground offset.
 */
static inline void set_wander_parameters(FieldCharacterActor* actor, const FieldVec4A& center, float drop, float ground_offset)
{
    actor->wander_center = center;
    actor->wander_drop = drop;
    actor->wander_ground_offset = ground_offset;
}

/**
 * @brief Store the mode and copy the parameters that mode uses.
 * @return Always one.
 */
s32 FieldMovementModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    actor->move_mode = mode;

    if (actor->move_mode == MOVE_MODE_WANDER)
    {
        actor->wander_target.w = 0.0f;
    }

    switch (mode)
    {
    case MOVE_MODE_WANDER:
        set_wander_parameters(actor, wander_center, wander_drop, wander_ground_offset);
        set_move_speed(actor, move_speed);
        break;
    case MOVE_MODE_FOLLOW:
        actor->follow_target_id = follow_target_id;
        actor->follow_min_distance = follow_min_distance;
        actor->follow_max_distance = follow_max_distance;
        set_move_speed(actor, move_speed);
        actor->formation_rotation = formation_rotation;
        break;
    }

    return 1;
}

/**
 * @brief Test the states selected by the flags.
 * @return Zero while the actor is still busy, otherwise one.
 */
s32 FieldWaitMovementCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldActor* actor = list->actor;

    if (actor->type_flags & 8)
    {
        FieldCharacterActor* mover = static_cast<FieldCharacterActor*>(actor);
        u32 busy;
        u32 wanted;

        if (!started)
        {
            if (mover->has_actor_flags(0x40))
            {
                started_in_event = 1;
            }
            else
            {
                started_in_event = 0;
            }
        }

        if (!started_in_event && mover->has_actor_flags(0x40))
        {
            list->delay = 10.0f;
            return 0;
        }

        wanted = 0;
        busy = 0;

        if (flags & 1)
        {
            wanted |= 1;

            if (mover->move_mode != 0)
            {
                busy |= 1;
            }
        }

        if (flags & 2)
        {
            wanted |= 2;

            if (mover->move_mode == 2 && mover->has_actor_flags(0x8000))
            {
                busy |= 2;
            }
        }

        if (flags & 4)
        {
            wanted |= 4;

            if (!mover->has_actor_flags(0x20003000))
            {
                busy |= 4;
            }
        }

        if (flags & 8)
        {
            wanted |= 8;

            if (!mover->has_actor_flags(0x4000))
            {
                busy |= 8;
            }
        }

        if (flags & 0x10)
        {
            wanted |= 0x10;

            const FieldVec4A* motion = &mover->displacement;

            if (motion->x != 0.0f || motion->y != 0.0f || motion->z != 0.0f)
            {
                busy |= 0x10;
            }
        }

        if (flags & 0x80000000)
        {
            if (busy != 0)
            {
                list->delay = 1.0f;
                return 0;
            }
        }
        else if (wanted != 0 && busy == wanted)
        {
            list->delay = 1.0f;
            return 0;
        }
    }
    else if (actor->type_flags & 0x2000)
    {
        if (actor->is_moving())
        {
            list->delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

s32 func_00292480(FieldFlagCallback10* object)
{
    FieldFlagHandle78* handle = object->handle;

    if (field_has_flag_n56(handle->target, 0x1))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Fade the actor's alpha towards the target over the duration, holding ACTOR_FLAG_ALPHA_FADING meanwhile.
 * @return One when complete, otherwise zero.
 */
s32 FieldAlphaFadeCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    FieldVec4B value(actor->color);
    float w;

    if (elapsed == 0.0f)
    {
        start_alpha = value.w;
    }

    actor->actor_flags |= ACTOR_FLAG_ALPHA_FADING;
    elapsed += g_frame_ticks;

    if (duration != 0.0f && !(duration <= elapsed))
    {
        w = start_alpha + (elapsed * (target_alpha - start_alpha)) / duration;
    }
    else
    {
        w = target_alpha;
    }

    value.w = w;
    // TODO: the copy's dead stack store says the vector at 0x50 is a FieldVec4B here, but FieldObject declares it
    // FieldVec4A (its constructor's chained assignment needs that).
    reinterpret_cast<FieldVec4B&>(actor->color) = value;
    actor->apply_blend_mode((void*)blend_arg);

    if (duration <= elapsed)
    {
        actor->actor_flags &= ~ACTOR_FLAG_ALPHA_FADING;
        return 1;
    }

    return 0;
}

/**
 * @brief Initialize the scalar command.
 * @param value Target value.
 * @param word Word passed to the actor callback.
 * @param duration Duration.
 */
FieldAlphaFadeCommand::FieldAlphaFadeCommand(float value, u32 word, float duration)
{
    code = 0x10013;
    this->duration = duration;
    elapsed = 0.0f;
    blend_arg = word;
    target_alpha = value;
}

/** Partial receiver with an object pointer at offset 0x7C. */
struct FieldPointerAt7C
{
    u8 pad00[0x7C];
    void* value7c;
};

/** Partial receiver with a pointer to FieldPointerAt7C at offset 0x10. */
struct FieldPointerAt10
{
    u8 pad00[0x10];
    FieldPointerAt7C* object;
};

/**
 * @brief Pass the nested pointer and shared context to func_00223580.
 * @param object Receiver containing the nested object pointer.
 * @return One after the helper call.
 */
s32 func_00292660(void* object)
{
    FieldPointerAt10* state = (FieldPointerAt10*)object;
    func_00223580(D_001B64B0->context->unk04, state->object->value7c);
    return 1;
}

s32 func_00292690(const FieldFloatSource10* object)
{
    object->unk10->unk78 = object->unk1c;
    return 1;
}

/**
 * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
 * @return One when the timer is active or a node other than a lone 0x100AB command remains.
 */
s32 FieldActorCommandList::is_finished()
{
    s32 count = node_count;

    if (1 < count)
    {
        return FieldCommandList::is_finished();
    }

    if (delay > 0.0f)
    {
        return 1;
    }

    if (count == 0)
    {
        return 0;
    }

    return static_cast<FieldCommandNode*>(reinterpret_cast<FieldListLinks*>(sentinel.next))->code != 0x100AB;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", __dt__22FieldActorCommandSoundFv);

#pragma push
#pragma inline_depth(6)
FieldTrackActorSound::~FieldTrackActorSound()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00292960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00292A00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00292AA0);

#pragma push
#pragma inline_depth(6)
FieldSelectModelNodeCommand::~FieldSelectModelNodeCommand()
{
}
#pragma pop

FieldPackedBytesCommand::~FieldPackedBytesCommand()
{
}

FieldSetBreakFlagCommand::~FieldSetBreakFlagCommand()
{
}

FieldRestoreTransformCommand::~FieldRestoreTransformCommand()
{
}

FieldSetFaceCellCommand::~FieldSetFaceCellCommand()
{
}

FieldMoveFaceCoordinatesCommand::~FieldMoveFaceCoordinatesCommand()
{
}

FieldAttachActorCommand::~FieldAttachActorCommand()
{
}

FieldSetRightFootCommand::~FieldSetRightFootCommand()
{
}

FieldSetLeftFootCommand::~FieldSetLeftFootCommand()
{
}

FieldQueueIdleAnimationCommand::~FieldQueueIdleAnimationCommand()
{
}

FieldWaitThenReactCommand::~FieldWaitThenReactCommand()
{
}

FieldChangeSoundCommand::~FieldChangeSoundCommand()
{
}

FieldStopSoundCommand::~FieldStopSoundCommand()
{
}

FieldPlaySoundCommand::~FieldPlaySoundCommand()
{
}

FieldSetEyeBlendModeCommand::~FieldSetEyeBlendModeCommand()
{
}

FieldSetFaceMorphCommand::~FieldSetFaceMorphCommand()
{
}

FieldFollowObjectCommand::~FieldFollowObjectCommand()
{
}

FieldFadeLightIntensityCommand::~FieldFadeLightIntensityCommand()
{
}

FieldHoldBodyCommand::~FieldHoldBodyCommand()
{
}

FieldBreakNamedActorCommand::~FieldBreakNamedActorCommand()
{
}

FieldSelectMotionSetCommand::~FieldSelectMotionSetCommand()
{
}

FieldLookAtCommand::~FieldLookAtCommand()
{
}

FieldSetActorFeaturesCommand::~FieldSetActorFeaturesCommand()
{
}

FieldWaitColorFadeCommand::~FieldWaitColorFadeCommand()
{
}

FieldColorFadeCommand::~FieldColorFadeCommand()
{
}

FieldWaitLandingCommand::~FieldWaitLandingCommand()
{
}

FieldJumpCommand::~FieldJumpCommand()
{
}

FieldCloseNearbyDoorCommand::~FieldCloseNearbyDoorCommand()
{
}

FieldWaitDoorCommand::~FieldWaitDoorCommand()
{
}

FieldDriveNearestDoorCommand::~FieldDriveNearestDoorCommand()
{
}

FieldSetTouchScriptCommand::~FieldSetTouchScriptCommand()
{
}

FieldSetTalkScriptCommand::~FieldSetTalkScriptCommand()
{
}

FieldRestartIdleCommandsCommand::~FieldRestartIdleCommandsCommand()
{
}

FieldWaitIdleCommandsCommand::~FieldWaitIdleCommandsCommand()
{
}

FieldStartIdleCommandsCommand::~FieldStartIdleCommandsCommand()
{
}

FieldSetTrackRepeatModeCommand::~FieldSetTrackRepeatModeCommand()
{
}

FieldStartTrackCommand::~FieldStartTrackCommand()
{
}

FieldSetEnemyBehaviorCommand::~FieldSetEnemyBehaviorCommand()
{
}

FieldScaleCommand::~FieldScaleCommand()
{
}

FieldFaceObjectCommand::~FieldFaceObjectCommand()
{
}

FieldTurnCommand::~FieldTurnCommand()
{
}

FieldSetMoveSpeedCommand::~FieldSetMoveSpeedCommand()
{
}

FieldSetPositionCommand::~FieldSetPositionCommand()
{
}

FieldSelectEventCommand::~FieldSelectEventCommand()
{
}

FieldMovementModeCommand::~FieldMovementModeCommand()
{
}

FieldWaitMovementCommand::~FieldWaitMovementCommand()
{
}

FieldWaitAlphaFadeCommand::~FieldWaitAlphaFadeCommand()
{
}

FieldAlphaFadeCommand::~FieldAlphaFadeCommand()
{
}

FieldRemoveActorCommand::~FieldRemoveActorCommand()
{
}

FieldSetTimerCommand::~FieldSetTimerCommand()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00294A80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", __dt__24FieldInventionInfoLoaderFv);

/**
 * @brief Store ten in the receiver word when its predicate returns one.
 * @param object Receiver checked by the predicate.
 */
void func_00294BA0(FieldConditionalWord40* object)
{
    if (func_002064D0(object) == 1)
    {
        object->unk40 = 10;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00284BF0", func_00294BE0);
