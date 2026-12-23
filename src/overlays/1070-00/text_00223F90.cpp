#include "include_asm.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"

/**
 * @brief Return the motion a script camera command acts on.
 * @param command_word The script command word; a zero high half selects the camera motion, otherwise its focus.
 * @return The selected motion.
 */
static inline FieldTransformMotion* selected_motion(u32 command_word)
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldTransformMotion* motion;

    if (((command_word >> 16) & 0xFFFF) == 0)
    {
        motion = &camera->motion;
    }
    else
    {
        motion = &camera->focus;
    }

    return motion;
}

/**
 * @brief Return the command list a script camera command queues on.
 * @param command_word The script command word; a zero high half selects the camera motion, otherwise its focus.
 * @return The selected motion's command list.
 */
static inline FieldMotionCommandList* selected_commands(u32 command_word)
{
    return selected_motion(command_word)->commands;
}

/**
 * @brief Find the next script record of a kind, starting at a byte offset.
 * @param script Script context to search.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param kind Record kind to find.
 * @return The record, or null when an end or kind-6 record comes first.
 */
static inline const u32* find_script_record(FieldScript* script, u32 offset, u32 kind)
{
    const u32* record = (const u32*)((u8*)script->script_data + (offset & ~3));

    for (;;)
    {
        u32 code = *record >> 8;

        if (code == 0 || code == 6)
        {
            break;
        }

        if (code == kind)
        {
            return record;
        }

        record += (*record & 0xFF) + 1;
    }

    return 0;
}

/** Switches the player's shadow models between blended and plain strips; vtable D_152320 in main data. */
class FieldPlayerShadowStripSetup : public FieldListObject
{
public:
    FieldPlayerShadowStripSetup()
    {
        pending = 0;
        count = 0;

        for (s32 i = 0; i < 4; i++)
        {
            models[i] = 0;
        }
    }

    virtual ~FieldPlayerShadowStripSetup();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Reapply the models' draw setup once while the owner allows it, then clear the request. */
    virtual void update();

    LibModel* models[4];
    FieldObject* owner;
    s8 count;
    u8 pending : 1;
    u8 blended : 1;
    u8 unk29_2_7 : 6;
    u8 unk2a[2];
};


/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

extern float D_001B66B4;
extern FieldContextRef* D_001B64B0;
extern void* D_001B6620;

void func_4D7EB0(void* object);

void func_4EAB40(void* object);

s32 func_00209810(void* object);

s32 func_00209860(void* object);

void func_00248FD0(void* object, u32 value, u32 nextValue);

void func_0023BC00(void* object);

void func_001FE900(void* object);

/** Partial receiver with a word cursor at offset 0x540. */
struct FieldWordCursor540
{
    u8 unk00[0x540];
    u32* cursor;
};

/** Shared flag byte whose bit two reflects the receiver's cursor value. */
struct FieldSharedFlag230
{
    u8 unk00[0x230];
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bits3_7 : 5;
};

void func_121E80(void* owner, void* object);

void func_002090B0(void* object);

u8 func_002CDB60(void* object);

void func_4D9140(void* object);

extern u8 D_16ACE0[];

/** Partial receiver exposing the secondary vtable pointer at offset 0x10. */
struct FieldSecondaryVTable10
{
    u8 unk00[0x10];
    void* vtable;
};

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch64
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34(s32 value);

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

/** Partial callback interface with a method at vtable offset 0x98. */
class FieldCallbackDispatch98 : public FieldCallbackDispatch64
{
public:
    virtual void slot80();

    virtual void slot84();

    virtual void slot88();

    virtual void slot8c();

    virtual void slot90();

    virtual void slot94();

    virtual void callback98();
};

struct FieldBitState204
{
    u8 pad00[0x204];
    u32 value204;
};

/** Partial receiver containing the float initialized by func_00228A00. */
struct FieldFloatState5C
{
    u8 unk00[0x5C];
    float value;
};

struct FieldFloatTargetD690
{
    u8 pad00[0x28];
    u32 value28;
    u8 pad2c[0xB8];
    float valueE4;
};

struct FieldFloatSourceD690
{
    u8 pad00[0xAF0];
    float valueAF0;
};

struct FieldOptionalValue2F170
{
    u8 pad00[0x618];
    u32 present;
};

struct FieldIndexedTable2FCE0
{
    u8 pad00[0x10];
    s32 count;
    u8 pad14[0x0C];
    void* table;
};

u32 func_00223F90(const void* object)
{
    return *(const u32*)((const u8*)object + 0x18);
}

s32 func_00223FA0(const void* object)
{
    return *(const s16*)((const u8*)object + 0x20);
}

s32 func_00223FB0(void* object)
{
    return 0;
}

s32 func_00223FC0(void* object)
{
    return 0;
}

s32 func_00223FD0(void* object)
{
    return 0;
}

void func_00223FE0(void* object)
{
}

float func_00223FF0(void* object)
{
    return 0.0f;
}

/**
 * @brief Store the receiver's virtual float result in the supplied output.
 * @param object Receiver with the float callback at vtable offset 0x7C.
 * @param output Destination for the returned float.
 */
void func_00224000(void* object, float* output)
{
    *output = ((FieldCallbackDispatch64*)object)->slot7c();
}

u32 func_00224030(const void* object)
{
    return *(const u32*)((const u8*)object + 0x04);
}

typedef struct FloatKeyScanEntry_text_00223F90_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_00223F90_10;

typedef struct FloatKeyScanOwner_text_00223F90_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_00223F90_10* entries;
    u8 unk08[0x18];
    s16 count20;
} FloatKeyScanOwner_text_00223F90_10;

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibFloatCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibFloatCurveTrackKey* entries = key_array;
    LibFloatCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Find the value stored with the first exactly equal scalar key.
 * @param key Scalar key to find.
 * @return The first matching value, or zero when the key is absent.
 */
float LibFloatCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatCurveTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

float func_00224180(const FieldFloatValueSequence20* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry16* last = object->entries + lastIndex;
    return last->unk00 - object->entries[0].unk00;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002241D0(void* object, float key)
{
    FloatKeyScanOwner_text_00223F90_10* receiver = static_cast<FloatKeyScanOwner_text_00223F90_10*>(object);
    s16 count = receiver->count20;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_00224220(FieldFloatSequenceState2C* object, s32 count, FieldFloatValueEntry16* entries)
{
    object->flags2b_1 = 1;
    object->entries = entries;
    object->count22 = count;
    object->count20 = count;
    const FieldFloatValueEntry16* last = object->entries + (count - 1);
    object->range1c = last->unk00 - object->entries[0].unk00;
}

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the incoming tangent.
 * @param second Receives the outgoing tangent.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    if (first)
    {
        *static_cast<float*>(first) = key_array[index].in_tangent;
    }

    if (second)
    {
        *static_cast<float*>(second) = key_array[index].out_tangent;
    }

    return 1;
}

/**
 * @brief Store a single entry in the cached entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort value.
 */
void LibFloatCurveTrack::set_single_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.key = key;
}

/**
 * @brief Insert three values and their key before an existing entry.
 * @param index Nonnegative insertion index, less than the current entry count.
 * @param key Key associated with the inserted entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if inserted, or zero if storage, index, or remaining capacity is invalid.
 */
s32 LibFloatCurveTrack::insert_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    s32 cursor;

    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatCurveTrackKey* destination = &key_array[cursor];
        LibFloatCurveTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
        destination->in_tangent = source->in_tangent;
        destination->out_tangent = source->out_tangent;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.key_count++;
    return 1;
}

/**
 * @brief Replace an indexed three-value entry and update the span for the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatCurveTrack::replace_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    return 1;
}

/**
 * @brief Append three values and their key, updating the span and entry count.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key associated with the new entry.
 * @return One if appended, or zero if storage is absent or capacity is exhausted.
 */
bool LibFloatCurveTrack::append_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    if (!key_array)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].in_tangent = *in_tangent;
    key_array[state.key_count].out_tangent = *out_tangent;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.key_count++;
    return 1;
}

/**
 * @brief Evaluate the track with cached interpolation, wrapping and endpoint extrapolation.
 * @param key Sort value.
 * @return Evaluated value; updates the cached value and its scaled change.
 */
float FieldHermiteTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    float result;

    if (!keys || !key_count)
    {
        return 0.0f;
    }

    if (search_index >= key_capacity)
    {
        search_index = 0;
    }

    if (key_count == 1 && (!(key < keys[0].key) || this->before_mode != 6))
    {
        return keys[0].value;
    }

    extrapolate = 0;

    if (key < keys[0].key && this->before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (this->cycle_count)
        {
            if (this->before_mode == LIB_TRACK_END_HOLD && this->cycle_count < 0)
            {
                return keys[0].value;
            }

            if (this->after_mode == LIB_TRACK_END_HOLD && this->cycle_count > 0)
            {
                return keys[key_count - 1].value;
            }
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (segment_lower != lower || segment_upper != upper)
        {
            segment_lower = lower;
            segment_upper = upper;
            FieldHermiteKey* first = lower >= 0 ? keys + lower : &single_key;
            s32 last = key_count - 1;

            if (upper == last && ((!(key < keys[0].key) && after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                (key < keys[0].key && before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                FieldHermiteKey* entries = keys;
                segment.set_segment(&first->value, &first->out_tangent, &entries[0].value, &entries[0].in_tangent,
                                   first->key, entries[upper].key);
            }
            else if (lower < upper)
            {
                FieldHermiteKey* second = keys + upper;
                segment.set_segment(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
            else
            {
                FieldHermiteKey* second = keys + last;
                segment.set_segment(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
        }

        result = lib_float_segment_interpolate(&segment, wrapped_key);

        if (this->cycle_count && ((before_mode == LIB_TRACK_END_OFFSET_CYCLE && this->cycle_count < 0) || (after_mode == LIB_TRACK_END_OFFSET_CYCLE && this->cycle_count > 0)))
        {
            float delta = keys[key_count - 1].value - keys[0].value;
            result += delta * cycle_count;
        }
    }
    else if (wrapped_key < key)
    {
        s32 count = key_count;
        FieldHermiteKey* entries = keys;
        FieldHermiteKey* last_entry = entries + (count - 1);
        FieldHermiteKey* previous_entry = entries + (count - 2);
        float last_key = last_entry->key;
        float previous_key = previous_entry->key;
        float slope = entries[count - 1].in_tangent / (last_key - previous_key);
        result = entries[count - 1].value + slope * (key - last_key);
    }
    else
    {
        FieldHermiteKey* entries = keys;
        float first_key = entries[0].key;
        result = entries[0].value + (entries[0].out_tangent / (entries[1].key - first_key)) * (key - first_key);
    }

    rate = g_inverse_frame_ticks * (result - last_value);
    last_value = result;
    return result;
}

/**
 * @brief Copy the segment's end values and tangents and cache its key range, using 1.0f when the range is empty.
 * @param from_value Start value.
 * @param from_tangent Start tangent.
 * @param to_value End value.
 * @param to_tangent End tangent.
 * @param start Start key.
 * @param end End key.
 */
void FieldHermiteSegment::set_segment(const float* from_value, const float* from_tangent, const float* to_value,
                                      const float* to_tangent, float start, float end)
{
    start_value = *from_value;
    start_key = start;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = end;
    end_tangent = *to_tangent;
    key_span = end - start;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibFloatCurveTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatCurveTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224CE0(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot64();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224D10(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot68();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224D40(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot6c();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224D70(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot70();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224DA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224DB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224DC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224DD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224DE0);

s32 func_00224DF0(void* object)
{
    return 4;
}

void func_00224E00(void* object)
{
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224E20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00224F40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002250D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00225B20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00226320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00226640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00226CE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002272B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00227430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002277F0);

extern void* g_menu_overlay_slot[];

/**
 * @brief Decode an overlay request into the overlay area and start it, or retain the loader for the menu.
 * @param arg Completed record loader.
 */
void FieldResourceRequestHandler::on_notify(void* arg)
{
    if (request_mode == FIELD_REQUEST_MODE_OVERLAY)
    {
        FieldResourceLoader* loader = static_cast<FieldResourceLoader*>(arg);
        ResidentResourceHeader* source = loader->requests->resource_header();
        void* destination = g_menu_overlay_slot[0];

        if (destination)
        {
            resident_decode_resource_block(g_resident_resource_decoder, source, destination, 0);
            FlushCache(0);
            resident_system_init_overlay(resident_get_system(), destination, 4, source->decoded_size);
        }

        request_mode = 0;

        if (loader)
        {
            lib_object_detach_owner(loader);
            loader->release();
        }

        overlay_was_ready = 1;
        overlay_ready = 1;

        if (next_file_key)
        {
            start_keyed_resource_request(next_file_key, next_request_mode);
        }
    }
    else
    {
        completed_loader = static_cast<FieldResourceLoader*>(arg);
        request_completed = 1;
    }
}

void func_002279E0(FieldWordByteState30* object, u32 value, u8 state)
{
    object->unk30 = value;
    object->unk34 = state;
}

/** @brief Release the owned buffers and destroy the request handler. */
FieldResourceRequestHandler::~FieldResourceRequestHandler()
{
    s32 i;

    for (i = 0; i < FIELD_OWNED_BUFFER_COUNT; i++)
    {
        if (owned_buffers[i])
        {
            delete[] owned_buffers[i];
            owned_buffers[i] = 0;
        }
    }
}

/**
 * @brief Set the key to -1 and clear the request state, parallel arrays, and loader pointers.
 */
FieldResourceRequestHandler::FieldResourceRequestHandler()
{
    file_key = -1;
    request_mode = 0;
    request_completed = 0;
    overlay_ready = 0;
    notification_pending = 0;
    overlay_was_ready = 0;
    unk24 = 0;
    menu = 0;
    receiver = 0;
    unk38 = 0;
    completed_loader = 0;
    next_file_key = 0;
    next_request_mode = 0;
    unk40 = 0;

    for (s32 index = 0; index < FIELD_OWNED_BUFFER_COUNT; index++)
    {
        owned_buffers[index] = 0;
        unk6c[index] = 0;
    }

    buffer_slots = 0;
    request_loader = 0;
    prefetch_loader = 0;
}

void func_00227BC0(void* object)
{
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00227BE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00227F40);

void func_00228020(void* object)
{
    ((u8*)object)[0x48] = 1;
}

/**
 * @brief Reset request slots, restore the start delay, and clear the initial slot index.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldKeyedResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            // TODO: this build's base loader records are four bytes longer, but the keyed loader steps by a plain
            // request; maybe its array had its own type here.
            FieldResourceRequest* record = &((FieldResourceRequest*)requests)[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
    load_kind = FIELD_LOAD_KIND_KEYED;
    unk2f = 0;
    start_delay = 2;
    initial_request_slot = -1;
}

/**
 * @brief Detach the keyed loader, then destroy its record-loader base.
 */
FieldKeyedResourceLoader::~FieldKeyedResourceLoader()
{
    lib_object_detach_owner(this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00228190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002283A0);

/** @brief Stop the pad vibration. */
FieldPadVibration::~FieldPadVibration()
{
    resident_pad_set_vibration(g_input_system, 0, 0, 0);
}

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_00228480(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/** @brief Advance the timers and send the current motor levels to the pad. */
void FieldPadVibration::update()
{
    s32 level;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    if (ramp_duration > 0.0f)
    {
        ramp_elapsed += g_frame_ticks;
        level = large_motor_start + ((float)large_motor - (float)large_motor_start) * (ramp_elapsed / ramp_duration);

        if (!(ramp_elapsed < ramp_duration))
        {
            ramp_elapsed = 0.0f;
            ramp_duration = 0.0f;
            large_motor_start = large_motor;
        }
    }
    else
    {
        level = large_motor_start;
    }

    if (field_system_settings()->vibration)
    {
        resident_pad_set_vibration(g_input_system, 0, small_motor, level);
    }
}

void func_00228670(FieldFloatResetState1C* object, u8 first_state, u8 second_state, float first, float second)
{
    object->unk1c = 0;
    object->unk1e = 0;
    object->unk1d = 0;
    object->unk2c = 0.0f;
    object->unk28 = 0.0f;
    object->unk24 = 0.0f;
    object->unk20 = 0.0f;
    object->unk1c = first_state;
    object->unk1d = second_state;
    object->unk20 = first;
    object->unk28 = second;

    if (second == 0.0f)
    {
        object->unk1e = object->unk1d;
    }
}

void func_002286C0(FieldFloatResetState1C* object)
{
    object->unk1c = 0;
    object->unk1e = 0;
    object->unk1d = 0;
    object->unk2c = 0.0f;
    object->unk28 = 0.0f;
    object->unk24 = 0.0f;
    object->unk20 = 0.0f;
}

FieldPlayerShadowStripSetup::~FieldPlayerShadowStripSetup()
{
}

s32 func_00228770(void* object)
{
    return 14;
}


/** @brief Reapply the models' draw setup once while the owner allows it, then clear the request. */
void FieldPlayerShadowStripSetup::update()
{
    if (pending && (owner->is_hidden ? false : true))
    {
        for (s32 i = 0; i < count; i++)
        {
            if (blended)
            {
                models[i]->use_blended_strips();
            }
            else
            {
                models[i]->use_plain_strips();
            }
        }
    }

    pending = 0;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Play the next edge step's animation from the given frame, then make it the owner's edge step.
 * @param arg Pointer to the frame to start from.
 */
void FieldPlayerMotionCallback::on_notify(void* arg)
{
    FieldPlayerActor* actor = owner;
    FieldMotionList* motion = actor->motion_list;

    if (next_edge_step != -1)
    {
        u16 flags = 4;

        if (is_reversed)
        {
            flags |= 3;
        }

        float frame = *static_cast<float*>(arg);
        motion->set_parameters((motion_key << 16) | actor->motion_set, flags, frame, frame, 0.0f, 1.0f, -1.0f);
    }

    owner->edge_step = next_edge_step;
}
#pragma pop

/**
 * @brief On a slope of 0.3 or more, raise the movement state to 2 (walking) or 3 (running), unless the actor uses the
 *        alternate idle.
 * @param state Movement state word.
 */
void FieldPlayerActor::update_movement_state(s32* state)
{
    if (uses_alternate_idle)
    {
        return;
    }

    if (*state == 0)
    {
        if (!(slope < 0.3f))
        {
            *state = 2;
        }
    }
    else if (!(slope < 0.3f))
    {
        *state = 3;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00228960);

/**
 * @brief Set the receiver's float at 0x5C to one and call its vtable slot 0x34.
 * @param object Receiver with the initialized field and callback table.
 */
void func_00228A00(void* object)
{
    ((FieldFloatState5C*)object)->value = 1.0f;
    ((FieldCallbackDispatch64*)object)->slot34(0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00228A30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00228B30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00228D00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00228D80);

/**
 * @brief Test whether the object may act now: the base test passes and the field has a current object.
 * @return True when it may.
 */
bool FieldPlayerActor::is_active()
{
    if (!FieldCharacterActor::is_active())
    {
        return false;
    }

    return g_field_context_ref->context->loader->current_object ? true : false;
}

/**
 * @brief Check whether the actor may act on the field action button now.
 * @param confirm Nonzero to only check the conditions; zero also needs the button and calls create_action_prompt.
 * @return 1 when allowed (or create_action_prompt's result), otherwise 0. A pending one-shot block is cleared and
 * returns 0.
 */
s32 FieldPlayerActor::can_act(s32 confirm)
{
    if (skip_next_action && !confirm)
    {
        skip_next_action = false;
        return 0;
    }

    ResidentContext* context = g_field_context_ref->context;
    FieldDisplayScript* flags = context->script;
    FieldLoader* loader = context->loader;

    if (!loader)
    {
        return 1;
    }

    if (!loader->current_object)
    {
        return 1;
    }

    if (!(static_cast<FieldMapObject*>(loader->current_object)->map_flags & 0x1000))
    {
        FieldMapWindow* target = loader->map_window;

        if (!target)
        {
            return 0;
        }

        if (!target->shows_explored_cells())
        {
            return 0;
        }
    }

    if (g_field_context_ref->context->action_prompt_disabled)
    {
        return 0;
    }

    if (!test_script_flag(flags, 0x4E9) && !test_script_flag(flags, 0x80F) && !test_script_flag(flags, 0x810))
    {
        return 0;
    }

    if (confirm)
    {
        return 1;
    }

    if (g_field_context_ref->context->is_disc_notice_shown() ||
        g_field_context_ref->context->action_prompt_active ||
        // TODO: The 0xFFFF does nothing to a u16, but without it the button bits load after the mask. I think the
        // original read the pressed buttons through a macro.
        !(g_field_context_ref->context->input->pressed[0] &
          (g_field_context_ref->settings_record->extra_buttons & 0xFFFF)))
    {
        return 0;
    }

    return create_action_prompt(0);
}

bool sphere_touches_record(FieldPlayerActor* actor, const LibVector4* sphere, const LibShapeTestResult* hit);

/**
 * @brief Test whether any of a vector's first three components is nonzero.
 * @param vector Vector to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool is_nonzero_xyz(const FieldVec4A& vector)
{
    return vector.x != 0.0f || vector.y != 0.0f || vector.z != 0.0f;
}

s32 queue_camera_switch(void* object, void* handle, u32 flags, float duration);

/**
 * @brief Pick the ground entry under the player. Once the player has kept moving into a kind-3 shape for 30 ticks,
 *        start the edge action for the side of the shape's record the player is on and keep a copy of the contact.
 */
void FieldPlayerActor::resolve_collisions()
{
    FieldMapShapeChannel* shape = static_cast<FieldMapShapeChannel*>(
        static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object)->shape_channel);

    if (shape && shape->get_shape()->data)
    {
        g_shape_test_mask = 0xFF;
        g_second_shape_test_mask = 0xFF;
        FieldVec4A query = position;
        query.y -= 30.0f;
        void* entry = find_camera_entry(shape, &query);

        if (entry)
        {
            queue_camera_switch(g_field_context_ref->context->camera, entry, 4, 45.0f);
        }
    }

    memset(&this->ground_contact, 0, sizeof(this->ground_contact));
    this->FieldActor::resolve_collisions();

    if (this->ground_contact.owner && !is_moving() && is_nonzero_xyz(facing) &&
        this->ground_contact.owner->kind == 3 && !this->ground_contact.record->info.shape_type)
    {
        float ticks = g_frame_ticks;
        this->edge_push_time += ticks;

        if (this->edge_push_time >= 30.0f && this->waist_transform)
        {
            FieldShapeRecord* record = this->ground_contact.record;
            LibTransform* transform = reinterpret_cast<LibTransform*>(this->ground_contact.owner->transform);

            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            LibMatrix44Value matrix;
            vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&matrix);
            FieldVec4B local;
            lib_transform_vector(&matrix, &position, &local);
            const FieldVec4B& offset = reinterpret_cast<const FieldVec4B&>(record->centre);
            local -= offset;

            if (!(local.x < -record->half_x) && local.x <= record->half_x)
            {
                FieldVec4A direction;
                LibVector4 sphere;

                if (local.z > 0.0f)
                {
                    this->motion_list->set_parameters(this->motion_set | 0x340000, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                    this->edge_step = 0;
                    this->edge_backward = 0;
                    // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address
                    // here.
                    const FieldVec4A* forward = &FieldVec4A(0.0f, 0.0f, -1.0f, 1.0f);
                    direction = *forward;
                }
                else
                {
                    set_vector(&sphere, 0.0f, 80.0f, 30.0f, 30.0f);

                    u8 touching =
                        sphere_touches_record(this, &sphere, reinterpret_cast<const LibShapeTestResult*>(&this->ground_contact));

                    if (!touching)
                    {
                        return;
                    }

                    this->motion_list->set_parameters(this->motion_set | 0x380000, 7, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                    this->edge_step = 1;
                    this->edge_backward = 1;
                    // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address
                    // here.
                    const FieldVec4A* forward = &FieldVec4A(0.0f, 0.0f, -1.0f, 1.0f);
                    direction = *forward;
                    FieldChannelVolume& volume = static_cast<FieldBoundShapeChannel*>(this->shape_channel)->volume;
                    FieldVec4B* spheres = volume.spheres;
                    float depth = ee_abs(local.z);
                    depth += 30.0f + (record->half_z + spheres[0].w);
                    this->edge_distance = depth;
                }

                this->set_models_visible(0);
                matrix = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(transform->orientation));
                lib_transform_vector(&matrix, &direction, &direction);
                lib_normalize4(&direction.x);
                direction.w = 0.0f;
                face_direction(reinterpret_cast<const FieldVec4B*>(&direction), 0.25f);
                this->edge_direction = direction;
                this->actor_flags |= ACTOR_FLAG_ON_EDGE;
                this->actor_flags &= ~ACTOR_FLAG_EDGE_CLIMBING;

                if (this->waist_transform)
                {
                    this->edge_root_height = this->waist_transform->translation.y;
                }
                else
                {
                    this->edge_root_height = 0.0f;
                }

                this->edge_contact = this->ground_contact;
                FieldShapeDescriptor* owner = this->edge_contact.owner;
                owner->shape_masks[0] = owner->shape_masks[0] & ~2;
                this->unk6d2_1 = 0;
                this->edge_path_blocked = 0;
            }
            else
            {
                this->edge_push_time = 0.0f;
            }
        }

        return;
    }

    this->edge_push_time = 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002297A0);

FieldVector* func_00229DF0(FieldVector* vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
    return vector;
}

/**
 * @brief Test whether the player can push an actor (ACTOR_FLAG_PLAYER_PUSHABLE).
 * @param actor Actor to test.
 * @return One when it can, otherwise zero.
 */
static inline s32 player_can_push(const FieldActor* actor)
{
    if (actor->actor_flags & ACTOR_FLAG_PLAYER_PUSHABLE)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Push a character along the player's facing when it is player-pushable or following someone.
 * @param player Player doing the push.
 * @param actor Actor to push.
 */
static inline void push_actor(FieldPlayerActor* player, FieldActor* actor)
{
    if (!(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        return;
    }

    u8 pushable = player_can_push(actor);

    if (pushable || static_cast<FieldCharacterActor*>(actor)->move_mode == MOVE_MODE_FOLLOW)
    {
        FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(player->velocity);
        direction.w = 1.0f;
        lib_normalize4(&direction.x);
        static_cast<FieldCharacterActor*>(actor)->start_push(&direction);
    }
}

u8 character_query_move(FieldCharacterActor* actor, FieldShapeChannel* channel, FieldShapeResource* other, const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out, FieldActor** target);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", query_move__16FieldPlayerActorFP17FieldShapeChannelP18FieldShapeResourcePC10FieldVec4APC10FieldVec4AP10FieldVec4APP10FieldActor);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022A430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022A710);

/** @brief Reset the player to its idle animation, then load its animations until they are all loaded. */
void FieldPlayerActor::play_idle_motion()
{
    FieldCharacterActor::play_idle_motion();

    while (!load_next_animations())
    {
    }
}

/**
 * @brief Pick an actor's step sound kind from the current map: 1 when the map has no auxiliary file, otherwise 9.
 * @param actor Actor to update.
 */
static inline void pick_step_sound_kind(FieldCharacterActor* actor)
{
    FieldLoader* loader = g_field_context_ref->context->loader;
    FieldResourceDescriptor* resource = &g_field_resources[loader->map_index];

    if (resource->auxiliary_file_offset == 0)
    {
        actor->step_sound_kind = 1;
    }
    else
    {
        actor->step_sound_kind = 9;
    }
}

/** @brief Pick the step sound kind from the current map: 1 when the map has no auxiliary file, otherwise 9. */
void FieldPlayerActor::select_step_sound_kind()
{
    pick_step_sound_kind(this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022B2A0);

/**
 * @brief Unless the actor is on an edge, test the field's conditional shapes with the buttons pressed this frame.
 * @return One when a shape dispatched its event, otherwise zero.
 */
s32 FieldPlayerActor::run_contact_handler()
{
    ResidentContext* context;
    u32 buttons;

    if (actor_flags & ACTOR_FLAG_ON_EDGE)
    {
        return 0;
    }

    context = g_field_context_ref->context;
    buttons = context->input->pressed[0];

    if (buttons != 0)
    {
        return context->event_shapes->test_conditional_shapes(this, buttons);
    }

    return 0;
}

/**
 * @brief Test whether a sphere moved by the actor's transform touches the record of an earlier shape hit.
 * @param actor Actor whose transform moves the sphere.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param hit Copy of the shape test result that found the record.
 * @return Whether the sphere touches the record.
 */
bool sphere_touches_record(FieldPlayerActor* actor, const LibVector4* sphere, const LibShapeTestResult* hit)
{
    LibTransform* transform = reinterpret_cast<LibTransform*>(hit->owner->transform);
    g_shape_test_transform = transform;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    if (!transpose_is_current(transform))
    {
        transpose_transform(transform);
    }

    refresh_shape_scale(transform);
    LibMatrix44Value transposed;
    LibMatrix44Value inverse;
    LibVector4 scales;
    const LibMatrix44Value* matrix = &transform->transposed_transform;
    float scale = shape_transform_matrices(actor->transform, &transposed, &inverse);
    scales.x = transform->max_scale;
    scales.y = scale;
    vu0_load_shape_pair(matrix, &transposed, &scales);
    return sphere_hits_record(hit->record, sphere, &transposed);
}

/**
 * @brief Take the player off the edge: clear ACTOR_FLAG_ON_EDGE and ACTOR_FLAG_EDGE_CLIMBING, set bit 1 of the edge
 *        shape's flags and show the models again.
 */
void FieldAnimatedActor::leave_edge()
{
    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(this);

    player->actor_flags &= ~(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_EDGE_CLIMBING);

    if (player->edge_contact.owner)
    {
        player->edge_contact.owner->shape_masks[0] |= 2;
    }

    player->set_models_visible(1);
}

/**
 * @brief Get the length of a vector's xyz part.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length_xyz(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Fill a motion callback.
 * @param callback Callback to fill.
 * @param owner Actor that plays the motion.
 * @param key Animation id.
 * @param index Edge step the motion leads to, or -1.
 * @param reversed Whether to play it backwards.
 */
static inline void queue_motion(FieldPlayerMotionCallback* callback, FieldPlayerActor* owner, u16 key, s16 index, u8 reversed)
{
    callback->owner = owner;
    callback->motion_key = key;
    callback->next_edge_step = index;
    callback->is_reversed = reversed;
}

extern s16 g_edge_step_next_forward[];

extern s16 g_edge_step_next_backward[];

extern u16 g_edge_step_animations[];

/**
 * @brief Move the actor by a velocity for this frame, or along the edge while ACTOR_FLAG_ON_EDGE is set.
 * @param requested Requested velocity.
 * @param mode Movement mode; the player's input passes one.
 * @return The velocity actually applied.
 */
FieldVec4B FieldPlayerActor::move_by_velocity(const FieldVec4B& requested, s32 mode)
{
    FieldVec4B moved(0.0f, 0.0f, 0.0f, 1.0f);

    if (actor_flags_set(this, ACTOR_FLAG_ON_EDGE))
    {
        velocity = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        g_shape_test_mask = 2;
        g_second_shape_test_mask = 0xFF;
        position.w = 1.0f;
        float height = g_field_context_ref->context->loader
                           ->ground_height_at(reinterpret_cast<FieldVec4B*>(&position), 0);

        if ((edge_step >= 3 && edge_step < 5 && height - 4.0f < position.y && !(4.0f + height <= position.y)) || edge_step == -1)
        {
            move_state = 0;
            key_table = g_default_key_table;
            edge_push_time = 0.0f;
            coast_speed = 0.0f;
            speed = 0.0f;
            motion_list->set_parameters(motion_set, 4, 0.0f, 0.0f, edge_step == -1 ? 0.0f : 8.0f, 1.0f, -1.0f);
            actor_flags &= ~(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_EDGE_CLIMBING);

            if (edge_contact.owner)
            {
                edge_contact.owner->shape_masks[0] |= 2;
            }

            set_models_visible(1);
            velocity = edge_direction;
            velocity.y = 0.0f;
            query_ground_height();
        }
        else
        {
            bool turning = true;
            u8 backward = edge_backward;
            LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(rotation));

            if (edge_step >= 3)
            {
                float side = ee_abs(requested.x);
                float forward = ee_abs(requested.z);

                if (forward > side)
                {
                    edge_path_blocked = 0;
                }
                else if (forward < side)
                {
                    edge_path_blocked = 1;
                }

                if (!edge_path_blocked)
                {
                    if (requested.z > 0.0f)
                    {
                        backward = 0;
                    }
                    else if (requested.z < 0.0f)
                    {
                        backward = 1;
                    }

                    if (edge_step == 5)
                    {
                        edge_step = 3;
                        motion_list->restart_current(0);

                        u16 flags = 4;

                        if (backward)
                        {
                            flags |= 3;
                        }

                        motion_list->set_parameters(motion_set | 0x360000, flags, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                        FieldVec4B step(0.0f, 0.0f, -20.0f, 1.0f);
                        turning = false;
                        lib_transform_vector(&rotation_matrix, &step, &step);
                        reinterpret_cast<FieldVec4B&>(position) += step;
                    }
                }
                else
                {
                    if (requested.x < 0.0f)
                    {
                        backward = 0;
                    }
                    else if (requested.x > 0.0f)
                    {
                        backward = 1;
                    }

                    if (edge_step != 5)
                    {
                        edge_step = 5;
                        motion_list->restart_current(0);

                        u16 flags = 4;

                        if (backward)
                        {
                            flags |= 3;
                        }

                        motion_list->set_parameters(motion_set | 0x330000, flags, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                        FieldVec4B step(0.0f, 0.0f, 20.0f, 1.0f);
                        turning = false;
                        lib_transform_vector(&rotation_matrix, &step, &step);
                        reinterpret_cast<FieldVec4B&>(position) += step;
                    }
                }
            }
            else
            {
                edge_path_blocked = 0;
            }

            if (turning)
            {
                if (edge_backward != backward)
                {
                    u16 key = g_edge_step_animations[edge_step * 3];
                    u16 flags = 4;

                    if (backward)
                    {
                        flags |= 2;
                    }

                    float start;

                    if (motion_list->current)
                    {
                        LibAnimation* animation = motion_list->current->animation;
                        float length = animation->length;
                        start = field_wrap(motion_list->current->frame, length);
                    }
                    else
                    {
                        start = 0.0f;
                    }

                    motion_list->set_parameters(motion_set | (key << 16), flags, start, 0.0f, 0.0f, 1.0f, -1.0f);
                }
                else
                {
                    s32 next;

                    if (backward)
                    {
                        next = g_edge_step_next_backward[edge_step * 3];
                    }
                    else
                    {
                        next = g_edge_step_next_forward[edge_step * 3];
                    }

                    u16 key = next == -1 ? 0xFFFF : g_edge_step_animations[next * 3];
                    queue_motion(&motion_callback, this, key, next, edge_backward);
                    motion_list->restart_current(&motion_callback);
                }
            }

            edge_backward = backward;
            g_shape_test_transform = edge_contact.transform;
            bool blocked = false;

            if (!edge_path_blocked)
            {
                if (requested.z > 0.0f && edge_step > 1)
                {
                    blocked = true;
                    LibVector4 sphere;
                    set_vector(&sphere, 0.0f, -185.0f, 30.0f, 30.0f);

                    if (!sphere_touches_record(this, &sphere, reinterpret_cast<const LibShapeTestResult*>(&edge_contact)))
                    {
                        FieldVec4B probe(0.0f, -145.0f, 90.0f, 1.0f);
                        lib_transform_vector(transform->get_transform_matrix(), &probe, &probe);
                        float ground = g_field_context_ref->context->loader
                                           ->ground_height_at(&probe, 0);

                        if (probe.y - 10.0f < ground && !(30.0f + probe.y <= ground) && probe.y != ground)
                        {
                            motion_list->set_parameters(motion_set | 0x380000, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                            set_models_visible(0);
                            edge_step = 1;
                            actor_flags |= ACTOR_FLAG_EDGE_CLIMBING;
                            FieldVec4B direction = edge_direction;
                            direction.y = 0.0f;
                            face_direction(&direction, 1.0f);
                            velocity = edge_direction;
                            velocity.y = 0.0f;
                        }
                        else
                        {
                            blocked = false;
                        }
                    }
                }
                else if (requested.z < 0.0f && edge_step > 1)
                {
                    blocked = true;
                }
            }

            if (edge_step < 3)
            {
                FieldMotionList* motion = motion_list;
                moved = motion->advance_selected(reinterpret_cast<void*>(edge_backward), 1.5f);
            }
            else
            {
                FieldVec4A probe;

                if (requested.x > 0.0f)
                {
                    probe = vector_ref(FieldVec4A(60.0f, -50.0f, 30.0f, 30.0f));
                }
                else
                {
                    probe = vector_ref(FieldVec4A(-60.0f, -50.0f, 30.0f, 30.0f));
                }

                if ((!edge_path_blocked && !blocked) || (edge_path_blocked && !sphere_touches_record(this, reinterpret_cast<const LibVector4*>(&probe),
                                                                                             reinterpret_cast<const LibShapeTestResult*>(&edge_contact))))
                {
                    moved.set(vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                }
                else
                {
                    moved = motion_list->advance_selected(reinterpret_cast<void*>(edge_backward), vector_length_xyz(requested));
                }
            }

            if (edge_step != 5)
            {
                moved.x = 0.0f;
            }
            else
            {
                moved.y = 0.0f;
            }

            if (edge_step > 1)
            {
                moved.z = 0.0f;
            }
            else if (edge_backward)
            {
                if (edge_distance > 0.0f)
                {
                    moved.z *= 1.3f;
                    edge_distance = edge_distance - moved.z;
                }
                else
                {
                    moved.z = 0.0f;
                }
            }
            else
            {
                moved.z *= 1.3f;
            }

            lib_transform_vector(&rotation_matrix, &moved, &moved);
            LibVector4& translation = waist_transform->translation;
            translation.y = edge_root_height;

            if (edge_step == 5)
            {
                translation.x = 0.0f;
            }
        }
    }
    else
    {
        moved = FieldAnimatedActor::move_by_velocity(requested, mode);
    }

    return moved;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022C3F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022C8F0);

FieldPlayerActor::~FieldPlayerActor()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022D310);

void func_0022D480(void* object)
{
    FieldBitState204* state = (FieldBitState204*)object;
    state->value204 &= ~0x40;
}

/**
 * @brief Destroy the actor's two attached models and its owned effect object.
 * @param object Actor whose models are released.
 */
static inline void release_attachments(FieldPlayerActor* object)
{
    for (s32 i = 0; i < 2; i++)
    {
        if (object->shadow_copies[i])
        {
            object->shadow_copies[i]->destroy();
            object->shadow_copies[i] = 0;
        }
    }

    if (object->strip_setup)
    {
        lib_object_detach_owner(object->strip_setup);
        object->strip_setup->destroy();
        object->strip_setup = 0;
    }
}

/** @brief Destroy the two attached models and the owned effect object, then run the base handler. */
void FieldPlayerActor::release()
{
    release_attachments(this);
    FieldCharacterActor::release();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022D540);

s32 func_0022D5F0(void* object)
{
    return 0;
}

FieldPrecipitationGrid::~FieldPrecipitationGrid()
{
}

s32 func_0022D680(void* object)
{
    return 3;
}

void func_0022D690(void* object, const void* source)
{
    FieldFloatTargetD690* target = (FieldFloatTargetD690*)object;
    const FieldFloatSourceD690* input = (const FieldFloatSourceD690*)source;
    target->value28 = 0;
    target->valueE4 = input->valueAF0;
}

float func_0022D6A0(void* object)
{
    return 2500.0f;
}

s32 func_0022D6C0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022D6D0);

/** @brief Start with a zero vector and a zero scalar. */
FieldPrecipitationCell::FieldPrecipitationCell()
{
    floor = 0.0f;
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldPrecipitationCell::~FieldPrecipitationCell()
{
}

/**
 * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
 *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldPrecipitationGrid::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float frame = g_frame_seconds;
    FieldVec4A step;
    step.w = 60.0f * frame;
    // TODO: Named constants in this order are the only shape I found that gives the target's float registers.
    float zero = 0.0f;
    float decay = 2.0f * frame;
    float offset = 500.0f;
    float first_rise = 125.0f;
    float third_rise = 50.0f;
    float second_rise = 75.0f;
    vu0_load_drift_step(&step);

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldPrecipitationCell* cell = &cells[cursor];
        FieldVec4A* position = &cell->position;
        FieldVec4A* velocity = &cell->velocity;
        vu0_load_cell_motion(position, velocity);
        FieldVec4A* colour = &cell->color;
        record->colour.set(*colour);
        float life = cell->life;
        record->colour.w = sprite_scale * life;
        vu0_scale_cell_velocity();
        record->size.y = record->size.z = cell->size;
        vu0_move_cell();
        *(u32*)&record->size.w = cell->variant & 0xFF;
        vu0_store_vf1_twice(position, &record->position);
        record->size.x = velocity->w;
        vu0_extend_bounds_vf1();

        for (s32 i = 1; i < columns; i++)
        {
            record[i].position = record[0].position;
            record[i].colour = record[0].colour;
            record[i].size = record[0].size;
            FieldParticleOutput* copy = &record[i];

            switch (i)
            {
            case 1:
                copy->position.x -= offset;
                copy->position.y += first_rise;
                break;

            case 2:
                copy->position.z -= offset;
                copy->position.y += second_rise;
                break;

            case 3:
                copy->position.x -= offset;
                copy->position.y += third_rise;
                copy->position.z -= offset;
                break;
            }

            if (columns - 1 == i)
            {
                vu0_load_vf1(&record[i]);
                vu0_extend_bounds_vf1();
            }
        }

        float limit = cell->floor;

        if (cell->position.y > limit)
        {
            cell->life -= decay;

            if (cell->life <= zero)
            {
                live_cells->reset(cursor);
            }
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void func_0022DE80(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022DE90);

/** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
void FieldPrecipitationEffect::update()
{
    if (!model_created)
    {
        if (g_field_context_ref->context->loader->current_object)
        {
            create_model();
            model_created = 1;
        }
    }
    else
    {
        if (prewarm_pending)
        {
            if (ramp_and_wind.z > 0.0f)
            {
                ramp_and_wind.z -= g_frame_ticks;
                return;
            }

            if (image_model != 0)
            {
                image_model->update_transform_matrix();
            }

            for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
            {
                if (extra_models[i] != 0)
                {
                    extra_models[i]->update_transform_matrix();
                }
            }

            lib_renderer_update_lights(static_cast<LibRenderer*>(g_renderer));

            for (s32 step = 0; step < prewarm_step_count(); step++)
            {
                emit_step();

                if (image_model != 0 && !(image_model->draw_flags & LIB_DRAW_CULLED))
                {
                    image_model->update();
                }

                for (s32 j = 0; j < GRID_EFFECT_EXTRA_MODEL_COUNT; j++)
                {
                    if (extra_models[j] != 0 && !(extra_models[j]->draw_flags & LIB_DRAW_CULLED))
                    {
                        extra_models[j]->update();
                    }
                }
            }

            prewarm_pending = 0;
        }

        emit_step();
    }
}

s32 func_0022EAB0(void* object)
{
    return 240;
}

/**
 * @brief Set up the linked image model: primitive scaled by primitive_scale (its sign picks the mode), fog on, flags and
 *        FISP image 0.
 * @param target Linked image model.
 */
void FieldPrecipitationEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, !(primitive_scale < 0.0f), 1, primitive_scale);
    target->set_fog_enabled(1);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 0);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022EB80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022EE90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022F050);

FieldScaledImageModel::~FieldScaledImageModel()
{
}

s32 func_0022F140(void* object)
{
    return 7;
}

s32 func_0022F150(void* object)
{
    return 0;
}

s32 func_0022F160(void* object)
{
    return 0;
}

void* func_0022F170(const void* object)
{
    const FieldOptionalValue2F170* state = (const FieldOptionalValue2F170*)object;

    if (state->present != 0)
    {
        return (u8*)object + 0x620;
    }

    return 0;
}

/** @brief Release both extra image models, then destroy the object. */
FieldPrecipitationEffect::~FieldPrecipitationEffect()
{
    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            lib_image_model_release(extra_models[i]);

            if (extra_models[i] != 0)
            {
                lib_object_detach_owner(extra_models[i]);
                extra_models[i]->destroy();
                extra_models[i] = 0;
            }
        }
    }
}

/** @brief Release both extra image models, the linked image model and any unborrowed grid. */
void FieldPrecipitationEffect::release_model_and_grid()
{
    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            lib_image_model_release(extra_models[i]);
        }

        if (extra_models[i] != 0)
        {
            extra_models[i]->destroy();
            extra_models[i] = 0;
        }
    }

    if (image_model != 0)
    {
        lib_image_model_release(image_model);

        if (image_model != 0)
        {
            image_model->destroy();
            image_model = 0;
        }
    }

    if (particle_grid != 0 && particle_grid->borrowed == 0)
    {
        delete particle_grid;
        particle_grid = 0;
    }
}

/**
 * @brief Set or clear bit 0 of the draw flags of every linked image model.
 * @param enabled Nonzero to set the flag.
 */
void FieldPrecipitationEffect::set_hidden(s32 enabled)
{
    s32 i;

    if (image_model != 0)
    {
        if (enabled)
        {
            image_model->draw_flags |= 1;
        }
        else
        {
            image_model->draw_flags = image_model->draw_flags & ~1;
        }
    }

    for (i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            if (enabled)
            {
                extra_models[i]->draw_flags |= 1;
            }
            else
            {
                extra_models[i]->draw_flags = extra_models[i]->draw_flags & ~1;
            }
        }
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedPrecipitationBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = this->columns;
    s32 index = cursor;
    s32 cells = cell_count;
    u64* words = live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &sub_elements[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &sub_elements[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

void func_0022FA30(FieldByteSourceState* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_0022FA70(void* object)
{
    return 0;
}

void func_0022FA80(void* object)
{
}

float func_0022FA90(void* object)
{
    return 100.0f;
}

void func_0022FAA0(void* object)
{
}

void func_0022FAB0(void* object)
{
}

void func_0022FAC0(void* object)
{
}

void func_0022FAD0(void* object)
{
}

void func_0022FAE0(void* object)
{
}

void func_0022FAF0(void* object)
{
}

s32 func_0022FB00(void* object)
{
    return 0;
}

void func_0022FB10(void* object)
{
}

void func_0022FB20(void* object)
{
}

void func_0022FB30(void* object)
{
}

s32 func_0022FB40(void* object)
{
    return 0;
}

void func_0022FB50(void* object)
{
}

void func_0022FB60(void* object)
{
}

void func_0022FB70(void* object)
{
}

void func_0022FB80(void* object)
{
}

void func_0022FB90(void* object)
{
}

s32 func_0022FBA0(void* object)
{
    return 0;
}

void func_0022FBB0(void* object)
{
}

s32 func_0022FBC0(void* object)
{
    return 0;
}

void func_0022FBD0(void* object)
{
}

float func_0022FBE0(void* object)
{
    return 0.0f;
}

void func_0022FBF0(void* object)
{
}

void func_0022FC00(void* object)
{
}

s32 func_0022FC10(void* object)
{
    return 0;
}

void func_0022FC20(void* object)
{
}

s32 func_0022FC30(void* object)
{
    return 0;
}

void func_0022FC40(void* object)
{
}

float func_0022FC50(void* object)
{
    return 0.0f;
}

void func_0022FC60(void* object)
{
}

/** @brief Start with no storage. */
FieldPrecipitationCellArray::FieldPrecipitationCellArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* func_0022FCD0(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

void* func_0022FCE0(const void* object, s32 index, s32 row)
{
    const FieldIndexedTable2FCE0* table = (const FieldIndexedTable2FCE0*)object;
    s32 offset = index * (table->count - 1) + row;
    return (u8*)table->table + (offset << 6);
}

u32 func_0022FD00(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0022FD10(const void* object)
{
    return *(const u32*)((const u8*)object + 0x0C);
}

u32 func_0022FD20(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0022FD30(void* object)
{
    return 32;
}

s32 func_0022FD40(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0022FD50(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_0022FD90);

FieldPrecipitationCellArray::~FieldPrecipitationCellArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002303D0(void* object)
{
    return 1.0f;
}

float func_00230440(void* object)
{
    return D_001B66B4;
}

/**
 * @brief Load script data as FieldScript::load_script does, then clear the saved player state and the script label.
 * @param data Script data.
 * @param fallback_resources Resource data loaded when the script data has none.
 * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
 */
void FieldDisplayScript::load_script(void* data, void* fallback_resources, s32 keep_state)
{
    FieldScript::load_script(data, fallback_resources, keep_state);
    return_position = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    return_rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    return_camera_heading = 0.0f;
    event_call_flags = 0;
    rising_message_open = 0;
    release_script_label(this);
}

s32 func_002304D0(void* object)
{
    return D_001B64B0->context->unk50 != 0;
}

s32 func_002304F0(void* object)
{
    return 1;
}

s32 func_00230500(void* object)
{
    return 1;
}

/**
 * @brief Get a stored character name from the resident save section.
 * @param index One-based character slot.
 * @return The slot's fixed-width name.
 */
char* FieldDisplayScript::get_character_name(s32 index)
{
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    return section->names[index - 1];
}

void func_00230570(void)
{
    func_002090B0(D_001B64B0->context->unk58);
}

/** @brief Reassign the sound banks to the party's characters and rebuild the battle resource requests. */
void FieldDisplayScript::refresh_field_character_state()
{
    ResidentSoundBankSet* set = g_field_context_ref->context->sound_banks;

    if (set)
    {
        if (resident_sound_bank_set_get_pending(set))
        {
            resident_sound_bank_set_apply_pending(set);
            resident_sound_bank_set_cancel(set);
        }

        LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

        for (s32 i = 0; i < 3; i++)
        {
            resident_sound_bank_set_assign(set, i, records[i].character_id);
        }

        s32 cost = resident_sound_bank_set_get_pick_cost(set);

        if (cost > 0)
        {
            resident_sound_bank_set_pick_variants(set, cost + 300);
        }

        FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

        if (preloader)
        {
            preloader->rebuild_requests();
        }
    }
}

s32 func_00230680(void)
{
    u8 result = func_002CDB60(D_001B64B0->context);
    return (result != 0) ^ 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002306B0);

/**
 * @brief Return -1 for a negative byte, otherwise query the shared context.
 * @param object Unused receiver retained by the callback signature.
 * @param value Signed byte used to select the result path.
 * @return Negative one or the shared helper result.
 */
s32 func_00230790(void* object, s8 value)
{
    if (value < 0)
    {
        return -1;
    }

    return func_00209810(D_001B64B0->context->unk58);
}

/**
 * @brief Return -1 for a negative byte, otherwise query the shared context.
 * @param object Unused receiver retained by the callback signature.
 * @param value Signed byte used to select the result path.
 * @return Negative one or the shared helper result.
 */
s32 func_002307D0(void* object, s8 value)
{
    if (value < 0)
    {
        return -1;
    }

    return func_00209860(D_001B64B0->context->unk58);
}

/**
 * @brief Clear one or all field requests and optionally destroy the message windows.
 * @param index Request slot, or -1 for all slots.
 * @param release Whether to stop the read-ahead voice and destroy the windows.
 */
void FieldDisplayScript::stop_voices(s8 index, u32 release)
{
    g_field_context_ref->context->sounds->stop_voice(index);

    if (release)
    {
        resident_sound_free_read_ahead(g_sound);

        FieldScriptMessageWindow** windows = this->windows;

        for (s32 i = 0; i < 16; i++)
        {
            if (windows[i])
            {
                windows[i]->destroy();
                windows[i] = 0;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002308A0);

/**
 * @brief Forward an event value to the keyed field object.
 * @param event Event value.
 * @param identifier Field object key.
 * @param value Scalar value.
 */
void FieldDisplayScript::send_object_face_event(u8 event, u32 identifier, float value)
{
    FieldObject* object = g_field_context_ref->context->object_manager->find_object_by_id(identifier, 8);

    if (object && (object->type_flags & FIELD_TYPE_CHARACTER))
    {
        reinterpret_cast<FieldCharacterActor*>(object)->send_face_event(event, value);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00230A20);

/**
 * @brief Find the next script record of a kind, starting at a byte offset.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param kind Record kind to find.
 * @return The record, or null when an end or kind-6 record comes first.
 */
const u32* FieldScript::find_next_record(u32 offset, u32 kind)
{
    return find_script_record(this, offset, kind);
}


s32 find_script_coordinates(FieldDisplayScript* state, u32 offset, float* position, u32* word, u32* packed)
{
    const u32* record = find_script_record((FieldScript*)state, offset, 0x3A);

    if (record)
    {
        *word = record[1];
        *packed = record[2];
        position[0] = (s32)record[3];
        position[1] = (s32)record[4];
        position[2] = (s32)record[5];
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00231120);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00231210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00231360);

/** @brief Unlink the transition, destroy it and release the attached objects. */
void FieldTextureTransition::destroy()
{
    unlink();
    LibTransformOwner::destroy();

    for (s32 i = 0; i < 16; i++)
    {
        if (captures[i])
        {
            lib_object_detach_owner(captures[i]);
            captures[i]->destroy();
            captures[i] = 0;
        }
    }
}

/**
 * @brief Find the field object that owns the script.
 * @return The owning field object, or null if none matches.
 */
FieldObject* FieldScriptContext::find_owner()
{
    return g_field_context_ref->context->object_manager->find_object_by_id((active_packet >> 16) & 0xFFFF, -1);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002316F0);

/** @brief Release the display effects and attachments, then queue the object for release. */
void FieldDisplayScript::release()
{
    for (s32 i = 0; i < 8; i++)
    {
        if (effects.objects[i])
        {
            lib_object_detach_owner(effects.objects[i]);
            effects.objects[i]->release();
            effects.objects[i] = 0;
        }
    }

    if (texture_transition)
    {
        lib_object_detach_owner(texture_transition);
        texture_transition->destroy();
        texture_transition = 0;
    }

    if (movie)
    {
        movie->release();
        movie = 0;
    }

    release_script_label(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_00231920(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Invoke the receiver's callback, then run its shared follow-up helper.
 * @param object Receiver used for both calls.
 */
void func_00231950(FieldCallbackDispatch98* object)
{
    object->callback98();
    func_4EAB40(object);
}

/** @brief Destroy the script context. */
FieldDisplayScript::~FieldDisplayScript()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00231A10);

void* func_00231BA0(void* object)
{
    FieldSecondaryVTable10* state = (FieldSecondaryVTable10*)object;
    func_4D9140(object);
    state->vtable = D_16ACE0;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", __ct__18FieldScriptContextFv);

/**
 * @brief Set the depth range of the active camera, or of a named scene camera.
 * @param count Number of command operands; the second bound defaults to one million.
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_depth_range(u32 count)
{
    float first = *(const float*)current++;
    float second = 1000000.0f;
    const char* name = 0;

    if (count > 1)
    {
        second = *(const float*)current++;

        if (count > 2)
        {
            name = (const char*)current;
        }
    }

    set_depth_range(g_field_context_ref->context->camera, name, first, second);
    return 1;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Queue a zoom along a curve whose points stay in the script.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_zoom_curve(u32 count)
{
    u32 pair_count = (count - 2) >> 1;

    if (pair_count == 0)
    {
        return 1;
    }

    FieldZoomCurveCommand* command = new FieldZoomCurveCommand;

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    float first = *(float*)current++;
    float second = (float)*current++;
    FieldTimingPoint* pairs = (FieldTimingPoint*)current;
    command->point_count = pair_count;
    command->zoom = first;
    command->duration = second;
    command->points = pairs;
    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/**
 * @brief Queue a near fog change.
 * @param count Argument count (unused).
 * @return Always one; allocation failure sets the cursor wait value to one.
 */
s32 FieldDisplayScript::queue_near_fog(u32 count)
{
    float first = *(float*)current++;
    float second = (float)*current;
    FieldSetNearFogCommand* command = new FieldSetNearFogCommand(first, second);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}
#pragma pop

/**
 * @brief Pass two float operands to the current resident field object.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::set_camera_sway(u32 count)
{
    float first = *(const float*)current++;
    float second = *(const float*)current;
    start_screen_offset(&g_field_context_ref->context->camera->motion, first, second);
    return 1;
}

/**
 * @brief Set the camera's lean mode; turning leaning off eases the roll back to zero.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_lean(u32 count)
{
    u8 mode = *current;
    FieldCameraMotion* motion = &g_field_context_ref->context->camera->motion;
    u8 previous = motion->lean_mode;

    motion->lean_mode = mode;

    if (previous != 0 && mode == 0)
    {
        motion->set_roll_target(0.0f, 30.0f);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232090);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232390);

/**
 * @brief Set the camera's depth-of-field aperture (an f-number) at once, the active camera's copy clamped to
 *        1..44, or ease it there over a number of frames, 15 unless the second operand gives one.
 * @param count Operand count.
 * @return One.
 */
s32 FieldDisplayScript::set_aperture(u32 count)
{
    float target = *(const float*)current++;
    s32 steps = 15;

    if (count > 1)
    {
        steps = (s32)*current;
    }

    FieldCamera* object = g_field_context_ref->context->camera;

    if ((float)steps == 0.0f)
    {
        object->aperture = target;

        if (object->active_camera)
        {
            float value = object->aperture;

            if (value < 1.0f)
            {
                value = 1.0f;
            }

            if (!(value <= 44.0f))
            {
                value = 44.0f;
            }

            object->active_camera->aperture = value;
        }
    }
    else
    {
        object->aperture_goal = target;
        object->aperture_step = (target - object->aperture) / (float)steps;
        object->aperture_ticks = (float)steps;
    }

    return 1;
}

/**
 * @brief Copy the receiver's low bit into bit two of the shared flag byte.
 * @param object Receiver whose word cursor is at offset 0x540.
 * @return One after updating the shared flag.
 */
s32 func_00232550(const FieldWordCursor540* object)
{
    FieldSharedFlag230* flags = (FieldSharedFlag230*)D_001B64B0->context->unk14;
    flags->bit2 = (object->cursor[0] & 1) != 0;
    return 1;
}



/**
 * @brief Wait until the selected motion's command list is done.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_camera_commands(u32 count)
{
    if (selected_commands(active_packet)->is_finished())
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232610);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232770);

/**
 * @brief Refresh two embedded context objects and report success.
 * @param object Unused receiver retained by the callback signature.
 * @return One after refreshing both objects.
 */
s32 func_002328D0(void* object)
{
    u8* state = (u8*)D_001B64B0->context->unk14;
    func_0023BC00(state + 0x240);
    func_001FE900(state + 0x30);
    return 1;
}

extern const char D_31A7E0[];

/**
 * @brief Save the camera view and the focus position, waiting while the default camera is shown.
 * @param count Argument count (unused).
 * @return Zero when the default name is active, otherwise one.
 */
s32 FieldDisplayScript::save_camera_view(u32 count)
{
    FieldCamera* camera = g_field_context_ref->context->camera;

    if (strcmp(camera->camera_name, D_31A7E0) == 0)
    {
        delay = 1.0f;
        return 0;
    }

    camera->motion.save_view();
    camera->focus.save_position();
    return 1;
}

/**
 * @brief Drop the selected motion's queued commands and its track.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::clear_camera_commands(u32 count)
{
    FieldTransformMotion* motion = selected_motion(active_packet);
    motion->commands->release_nodes();
    motion->commands->delay = 0.0f;
    motion->interpolating = 0;
    motion->track->clear();
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232B40);

/**
 * @brief Set the object the focus follows and the camera mode (default, 1, or 3 with offsets behind the object).
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_follow_target(u32 count)
{
    u32 key = *current++;
    u32 flags = *current++;
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion* motion = &camera->motion;
    FieldFollowMotion* follow = &camera->focus;
    u32 snap = flags & 2;

    follow->select_target(key, snap != 0);

    switch (flags & 5)
    {
    case 1:
        camera->mode = 1;
        break;
    case 4:
    {
        camera->mode = 3;
        FieldVec4A motion_offset(0.0f, 0.0f, 0.0f, 0.0f);
        FieldVec4A follow_offset(0.0f, 0.0f, 0.0f, 0.0f);

        if (count > 2)
        {
            motion_offset.x = (float)(s32)*current++;
            motion_offset.y = (float)(s32)*current++;
            motion_offset.z = (float)(s32)*current++;
            follow_offset.x = (float)(s32)*current++;
            follow_offset.y = (float)(s32)*current++;
            follow_offset.z = (float)(s32)*current++;
        }

        motion->target_offset = motion_offset;
        follow->target_offset = follow_offset;

        if (snap)
        {
            FieldActor* target = follow->followed_actor;
            FieldVec4B position;
            follow->get_followed_position(target, &position);
            follow->add_rotated_offset(target, &position);
            follow->target_position = reinterpret_cast<const FieldVec4A&>(position);
            follow->current_position = reinterpret_cast<const FieldVec4A&>(position);
            motion->move_behind_target(target, &position);
            motion->target_position = reinterpret_cast<const FieldVec4A&>(position);
            motion->current_position = reinterpret_cast<const FieldVec4A&>(position);
            const FieldVec4B* base = reinterpret_cast<const FieldVec4B*>(&follow->current_position);
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(motion->current_position) - *base;
            resident_sound_set_listener(g_sound, camera->active_camera, 300.0f, 1000.0f);
        }

        break;
    }
    default:
        camera->mode = 0;
        resident_sound_set_listener(g_sound, motion->attached_transform, 300.0f, 1000.0f);
        break;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00232FE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00233140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002332A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00233430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_002335C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00233850);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00233920);

/**
 * @brief Queue a switch to the named scene camera; a fifth operand word sets switch option 1.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
s32 FieldDisplayScript::switch_named_camera(u32 count)
{
    u32 value = 0;

    if (count > 4)
    {
        value = ((const u8*)current)[16];
    }

    u32 flags = (value != 0) | 0x2;
    queue_named_camera_switch(g_field_context_ref->context->camera, reinterpret_cast<const char*>(current), flags);
    return 1;
}

/**
 * @brief Clear every temporary flag (script keys 0x5000 and up).
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::clear_temporary_flags(u32 count)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    memset(values->temporary_flags, 0, sizeof(values->temporary_flags));
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and pass its values to a helper.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_00233B40(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_00248FD0(object, first + 0x5000, second);
    return 1;
}

/**
 * @brief Combine a temporary flag's truth value into the script result, like combine_variable_truth for key 0x5000
 *        plus the low halfword.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::combine_temporary_flag_truth(u32 count)
{
    u32 command = *current;
    u32 value = read_script_variable(this, (command & 0xFFFF) + SCRIPT_KEY_TEMPORARY_FLAGS);

    if (command & 0x40000)
    {
        value = (u8)!value;
    }

    switch (command & 0x30000)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00233C40);

/**
 * @brief Set or clear the battle option bits in the next word, as the following word's bit 0 says.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_battle_options(u32 count)
{
    const u32* operand = current++;
    u32 mask = *operand;
    u32 enabled = (*current & 1) != 0;

    if (enabled)
    {
        g_field_context_ref->context->battle_options |= mask;
    }
    else
    {
        g_field_context_ref->context->battle_options &= ~mask;
    }

    return 1;
}

s32 func_00233D50(const FieldWordSource540* object)
{
    D_001B64B0->context->unkb0 = *object->unk540;
    return 1;
}

s32 func_00233D70(const FieldWordSource540* object)
{
    D_001B64B0->context->unka4 = *object->unk540;
    return 1;
}

FieldBattleResourcePreloader* preload_battle_resources(FieldLoader* loader, u32 id, s32 level, u8 mode, s8 offset);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", request_resource__18FieldDisplayScriptFUi);

s32 func_00233EA0(const FieldWordSource540* object)
{
    D_001B64B0->context->unka6 = *object->unk540;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00223F90", func_00233EC0);
