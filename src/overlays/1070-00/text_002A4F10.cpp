#include "include_asm.h"
#include "overlays/1070-00/text_002A4F10.h"
#include "overlays/lib/particle_history.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/grid_cells.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/row_fill.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"

/**
 * @brief Delete a rendering buffer and clear its owning pointer.
 * @param buffer Owned rendering buffer, or null.
 */
static inline void field_delete_render_buffer(LibDrawBuffer*& buffer)
{
    delete buffer;
    buffer = 0;
}

static const float COLOR_CEILING = 255.0f;

extern void* __vt__7LibLink;
extern u8 D_16CF78[];
extern u8 D_16D0B0[];
extern u8 D_1737F8[];

void func_002B0AD0(void* object, void* cell, void* row, s32 index, void* extra4, void* extra5, void* extra6, void* extra7, void* extra8);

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

void func_002B0EE0(void* object, void* output);

extern u8 D_173E50[];
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** Partial receiver with a state byte at offset 0x60. */
typedef struct FieldState602B4510
{
    u8 unk00[0x60];
    u8 unk60;
} FieldState602B4510;

/** Partial state object with bit zero of a halfword at offset 0x6C. */
struct FieldFlagWord6C
{
    u8 unk00[0x6C];
    u16 unk6c;
};

/** Partial receiver containing a pointer to the state object at offset 0x1B4. */
struct FieldChildState1B4
{
    u8 unk00[0x1B4];
    FieldFlagWord6C* child;
};

/** Four 128-bit values beginning at source offset 0x150. */
struct FieldVectorCopySource150
{
    u8 unk00[0x150];
    unsigned __int128 values[4];
};

/** Four 128-bit destination values beginning at offset 0x60. */
struct FieldVectorCopyDestination60
{
    u8 unk00[0x2C];
    u32 unk2c;
    u8 unk30[0x30];
    unsigned __int128 values[4];
};

/** Partial output block with four reset bytes beginning at offset 0x130. */
struct FieldParticleOutput130
{
    u8 unk00[0x130];
    u8 state[4];
};

/** Partial particle state with an input pointer and value at offsets 0xA0/0xA4. */
struct FieldParticleInputA0
{
    u8 unk00[0x57];
    u8 unk57;
    u8 unk58[0x48];
    const u8* unka0;
    u32 unka4;
};

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void FieldGridEmitter90::fill_secondary_row(FieldGridCell90* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
    if (secondary_emitter != 0)
    {
        cell->secondary_emission_timer = secondary_emission_interval;
    }

    bool copy_color = false;

    if (trail_color_mode != FIELD_TRAIL_COLOR_KEEP && trail_color_mode != FIELD_TRAIL_COLOR_ALPHA_FADING)
    {
        copy_color = true;
    }

    s32 count = columns - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->position = cell->position();

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->position = *source;

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
}

void func_002A5010(u8* object, float value)
{
    *(float*)(object + 0x28) = value;
}

void func_002A5020(u8* object, float value)
{
    *(float*)(object + 0x30) = value;
}

float func_002A5030(u8* object)
{
    return *(float*)(object + 0x30);
}

void func_002A5040(u8* object, u8 value)
{
    *(u8*)(object + 0x4D) = value;
}

u8 func_002A5050(u8* object)
{
    return *(u8*)(object + 0x4D);
}

void func_002A5060(u8* object, float value)
{
    *(float*)(object + 0x34) = value;
}

void func_002A5070(u8* object, u8 value)
{
    *(u8*)(object + 0x56) = value;
}

u8 func_002A5080(u8* object)
{
    return *(u8*)(object + 0x56);
}

void func_002A5090(u8* object, float value)
{
    *(float*)(object + 0x44) = value;
}

float func_002A50A0(u8* object)
{
    return *(float*)(object + 0x44);
}

float func_002A50B0(u8* object)
{
    return *(float*)(object + 0x28);
}

void func_002A50C0(u8* object, u32 value)
{
    *(u32*)(object + 0x48) = value;
}

u32 func_002A50D0(u8* object)
{
    return *(u32*)(object + 0x48);
}

void func_002A50E0(u8* object, u8 value)
{
    *(u8*)(object + 0x4F) = value;
}

void func_002A50F0(u8* object, u8 value)
{
    *(u8*)(object + 0x4E) = value;
}

void func_002A5100(u8* object, u32 value)
{
    *(u32*)(object + 0x50) = value;
}

u32 func_002A5110(u8* object)
{
    return *(u32*)(object + 0x50);
}

void func_002A5120(u8* object, u8 value)
{
    *(u8*)(object + 0x55) = value;
}

void func_002A5130(u8* object, float value)
{
    *(float*)(object + 0x3C) = value;
}

void func_002A5140(u8* object, u8 value)
{
    *(u8*)(object + 0x54) = value;
}

void func_002A5150(u8* object, float value)
{
    *(float*)(object + 0x40) = value;
}

void func_002A5160(void* receiver, const u8* input, u32 value)
{
	FieldParticleInputA0* object = (FieldParticleInputA0*)receiver;
    object->unka0 = input;
    object->unka4 = value;

    if (*object->unka0 == 1)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

void func_002A51A0(u8* object, u32 enabled)
{
    *(u32*)(object + 0xA0) = 0;
    *(u32*)(object + 0xA4) = 0;

    if (enabled != 0)
    {
        object[0x57] = 1;
    }
    else
    {
        object[0x57] = 0;
    }
}

void func_002A51D0(u8* object, float value)
{
    *(float*)(object + 0x38) = value;
}

void func_002A51E0(void* object)
{
}

s32 func_002A51F0(void* object)
{
    return 0;
}

void func_002A5200(void* object)
{
}

s32 func_002A5210(void* object)
{
    return 0;
}

void func_002A5220(void* destination, const void* source)
{
    FieldVectorCopyDestination60* output = (FieldVectorCopyDestination60*)destination;
    const FieldVectorCopySource150* input = (const FieldVectorCopySource150*)source;
    output->unk2c = 0;
    output->values[0] = input->values[0];
    output->values[1] = input->values[1];
    output->values[2] = input->values[2];
    output->values[3] = input->values[3];
}

void func_002A5250(void* object)
{
}

/**
 * @brief Fill each live particle's trail samples from its history, placed and coloured by the trail settings, and
 *        extend the VU0 bounds.
 * @param object Grid.
 * @param capacity Output-record budget.
 * @param output First output record.
 * @param stamp Nonzero to write the grid's particle size into each group's control word.
 */
void fill_trail_samples(HistoryReceiver60* object, s32 capacity, HistoryOutput* output, u32 stamp)
{
    s32 samples = object->samples;
    s32 index = object->index;
    s32 limit = object->limit;
    const u64* masks = object->mask->bits;
    u64 bit = (u64)1 << (index & 63);
    s32 mask_index = index / 64;
    s32 processed = 0;
    u64 mask = masks[mask_index++];

    switch (object->policy)
    {
        case FIELD_TRAIL_FOLLOW:
        {
            if (stamp)
            {
                u32 stamp_value = object->particle_size.bits;

                switch (object->mode)
                {
                case FIELD_TRAIL_COLOR_ALPHA_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_KEEP:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                }
            }
            else
            {
                switch (object->mode)
                {
                case FIELD_TRAIL_COLOR_ALPHA_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_KEEP:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                }
            }

            break;
        }
        case FIELD_TRAIL_HOLD:
        {
            if (stamp)
            {
                u32 stamp_value = object->particle_size.bits;

                switch (object->mode)
                {
                case FIELD_TRAIL_COLOR_ALPHA_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_KEEP:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                }
            }
            else
            {
                switch (object->mode)
                {
                case FIELD_TRAIL_COLOR_ALPHA_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_KEEP:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_position = &current->position;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad* current_position = &current->position;
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                }
            }

            break;
        }
        case FIELD_TRAIL_FIXED_DIRECTION:
        {
            if (stamp)
            {
                u32 stamp_value = object->particle_size.bits;

                switch (object->mode)
                {
                case FIELD_TRAIL_COLOR_ALPHA_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_KEEP:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            out->control.word[0] = stamp_value;
                            current_control->word[0] = stamp_value;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            output->control.word[0] = stamp_value;
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                }
            }
            else
            {
                switch (object->mode)
                {
                case FIELD_TRAIL_COLOR_ALPHA_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT_FADING:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            HistorySource60* source = &object->source[index - 1];
                            s32 history_index = index * (samples - 1) - 1;
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_KEEP:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                case FIELD_TRAIL_COLOR_INHERIT:
                {
                    while (processed < capacity && index < limit)
                    {
                        u64 selected = mask & bit;
                        bit <<= 1;

                        if (!bit)
                        {
                            bit = 1;
                            mask = masks[mask_index++];
                        }

                        index++;

                        if (selected)
                        {
                            s32 history_index = index * (samples - 1) - 1;
                            HistorySource60* source = &object->source[index - 1];
                            HistoryQuad position;
                            position = source->position;
                            lib_normalize_vector3(position.value);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                HistoryOutput* out = &output[sample];
                                HistoryRecord* current = &object->history[history_index--];
                                HistoryRecord* previous = current - 1;
                                HistoryQuad* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                HistoryQuad* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            HistoryOutput* out = &output[1];
                            HistoryRecord* current = &object->history[history_index];
                            HistoryQuad* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            HistoryQuad* current_control = &current->control;
                            out->control = *current_control;
                            ee_prefetch(source - 1);
                            vu0_extend_bounds_vf1();
                            processed += samples;
                            output += samples;
                        }
                    }

                    break;
                }
                }
            }

            break;
        }
    }
}

s32 func_002A7D30(void* object)
{
    return 1;
}

u8* func_002A7D40(u8* object, s32 index)
{
    u8* entry = *(u8**)(object + 0x14) + index * 96;

    if (entry != 0)
    {
        entry += 0x30;
    }

    return entry;
}

/**
 * @brief Position a secondary row using optional linear and angular steps.
 * @param cell Cell supplying the initial position and color.
 * @param row First secondary element of the row.
 * @param index Nonzero to put the particle size in each stepped element's control vector.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void FieldGridEmitter60::position_secondary_row(FieldGridCell60* cell, FieldGridSubElement* row, s32 index,
                                              const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                              const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    if (secondary_emitter != 0)
    {
        cell->secondary_emission_timer = secondary_emission_interval;
    }

    bool copy_color = false;

    if (trail_color_mode != FIELD_TRAIL_COLOR_KEEP && trail_color_mode != FIELD_TRAIL_COLOR_ALPHA_FADING)
    {
        copy_color = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const FieldGridCell60* source_cell = cell;
            FieldVector4 position;
            FieldVector4 radii;
            FieldVector4 angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = columns - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->position.packed = position.packed;

                if (copy_color)
                {
                    row->color = source_cell->color;
                }

                row->frame_vector.packed = 0;

                if (index != 0)
                {
                    row->frame_vector.floats[0] = particle_size;
                }

                row++;
            }
        }
        else
        {
            s32 count = columns - 1;
            FieldVector4 position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->position.packed = position.packed;

                if (copy_color)
                {
                    row->color = cell->color;
                }

                row->frame_vector.packed = 0;

                if (index != 0)
                {
                    row->frame_vector.floats[0] = particle_size;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = columns - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->position = cell->position();

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void FieldGridEmitter60::fill_secondary_row(FieldGridCell60* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
    if (secondary_emitter != 0)
    {
        cell->secondary_emission_timer = secondary_emission_interval;
    }

    bool copy_color = false;

    if (trail_color_mode != FIELD_TRAIL_COLOR_KEEP && trail_color_mode != FIELD_TRAIL_COLOR_ALPHA_FADING)
    {
        copy_color = true;
    }

    s32 count = columns - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->position = cell->position();

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->position = *source;

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
}

void func_002A8280(u8* object, float value)
{
    *(float*)(object + 0x28) = value;
}

void func_002A8290(u8* object, float value)
{
    *(float*)(object + 0x30) = value;
}

float func_002A82A0(u8* object)
{
    return *(float*)(object + 0x30);
}

void func_002A82B0(u8* object, u8 value)
{
    *(u8*)(object + 0x4D) = value;
}

u8 func_002A82C0(u8* object)
{
    return *(u8*)(object + 0x4D);
}

void func_002A82D0(u8* object, float value)
{
    *(float*)(object + 0x34) = value;
}

void func_002A82E0(u8* object, u8 value)
{
    *(u8*)(object + 0x56) = value;
}

u8 func_002A82F0(u8* object)
{
    return *(u8*)(object + 0x56);
}

void func_002A8300(u8* object, float value)
{
    *(float*)(object + 0x44) = value;
}

float func_002A8310(u8* object)
{
    return *(float*)(object + 0x44);
}

float func_002A8320(u8* object)
{
    return *(float*)(object + 0x28);
}

void func_002A8330(u8* object, u32 value)
{
    *(u32*)(object + 0x48) = value;
}

u32 func_002A8340(u8* object)
{
    return *(u32*)(object + 0x48);
}

void func_002A8350(u8* object, u8 value)
{
    *(u8*)(object + 0x4F) = value;
}

void func_002A8360(u8* object, u8 value)
{
    *(u8*)(object + 0x4E) = value;
}

void func_002A8370(u8* object, u32 value)
{
    *(u32*)(object + 0x50) = value;
}

u32 func_002A8380(u8* object)
{
    return *(u32*)(object + 0x50);
}

void func_002A8390(u8* object, u8 value)
{
    *(u8*)(object + 0x55) = value;
}

void func_002A83A0(u8* object, float value)
{
    *(float*)(object + 0x3C) = value;
}

void func_002A83B0(u8* object, u8 value)
{
    *(u8*)(object + 0x54) = value;
}

void func_002A83C0(u8* object, float value)
{
    *(float*)(object + 0x40) = value;
}

void func_002A83D0(void* receiver, const u8* input, u32 value)
{
    FieldParticleInputA0* object = (FieldParticleInputA0*)receiver;
    object->unka0 = input;
    object->unka4 = value;

    if (*object->unka0 == 1)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

void func_002A8410(u8* object, u32 enabled)
{
    *(u32*)(object + 0xA0) = 0;
    *(u32*)(object + 0xA4) = 0;

    if (enabled != 0)
    {
        object[0x57] = 1;
    }
    else
    {
        object[0x57] = 0;
    }
}

void func_002A8440(u8* object, float value)
{
    *(float*)(object + 0x38) = value;
}

void func_002A8450(void* object)
{
}

s32 func_002A8460(void* object)
{
    return 0;
}

void func_002A8470(void* object)
{
}

s32 func_002A8480(void* object)
{
    return 0;
}

u8* func_002A8490(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 368;
}

u8* func_002A84B0(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_002A84D0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_002A84E0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_002A84F0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_002A8500(void* object)
{
    return 63;
}

s32 func_002A8510(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

FieldGrid120::FieldGrid120()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

u8* func_002A8580(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 288;
}

u8* func_002A85A0(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_002A85C0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_002A85D0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_002A85E0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_002A85F0(void* object)
{
    return 47;
}

s32 func_002A8600(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

FieldGridB0::FieldGridB0()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

u8* func_002A8670(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 176;
}

u8* func_002A8690(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_002A86B0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_002A86C0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_002A86D0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_002A86E0(void* object)
{
    return 39;
}

s32 func_002A86F0(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

FieldGrid90::FieldGrid90()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

u8* func_002A8760(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 144;
}

u8* func_002A8780(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_002A87A0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_002A87B0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_002A87C0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_002A87D0(void* object)
{
    return 35;
}

s32 func_002A87E0(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

FieldGrid60::FieldGrid60()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

u8* func_002A8850(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 96;
}

u8* func_002A8870(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_002A8890(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_002A88A0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_002A88B0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_002A88C0(void* object)
{
    return 33;
}

s32 func_002A88D0(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002A88E0);

void* func_002A8E50(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_1737F8;
    return receiver;
}

FieldGridCell60::~FieldGridCell60()
{
}

FieldGrid60::~FieldGrid60()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002A8FF0);

FieldGridCell90::FieldGridCell90()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002A95B0);

FieldGridCell90::~FieldGridCell90()
{
}

FieldGrid90::~FieldGrid90()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002A97A0);

#pragma push
#pragma inline_depth(7)
FieldGridCellB0::FieldGridCellB0()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002A9D60);

#pragma push
#pragma inline_depth(7)
FieldGridCellB0::~FieldGridCellB0()
{
}
#pragma pop

FieldGridB0::~FieldGridB0()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002A9F70);

#pragma push
#pragma inline_depth(7)
FieldGridCell120::FieldGridCell120()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AA540);

#pragma push
#pragma inline_depth(7)
FieldGridCell120::~FieldGridCell120()
{
}
#pragma pop

FieldGrid120::~FieldGrid120()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AA770);

#pragma push
#pragma inline_depth(7)
FieldGridCell170::FieldGridCell170()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AAD50);

#pragma push
#pragma inline_depth(7)
FieldGridCell170::~FieldGridCell170()
{
}
#pragma pop

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param other Grid to copy.
 */
void FieldGridEmitter60::copy_settings(const FieldGridEmitter60* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AAF90);

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param other Grid to copy.
 */
void FieldGridEmitter90::copy_settings(const FieldGridEmitter90* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AB800);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002ABFA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AC070);

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param other Grid to copy.
 */
void FieldGridEmitter120::copy_settings(const FieldGridEmitter120* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AC920);

/**
 * @brief Copy the active 0x60-byte sources' position and attributes into an output batch, growing the vf26/vf27 bounds.
 * @param capacity Output budget, counted in steps of the receiver's sample count.
 * @param output Output records, one per sample.
 * @return Entries used.
 */
s32 LibGrid30View::func_0049B060(s32 capacity, LibHistoryOutput30* output)
{
    s32 processed = 0;

    while (processed < capacity && index < limit)
    {
        if (!history_source_active(mask, index))
        {
            index++;
            continue;
        }

        LibHistorySource60* source = &((LibHistorySource60*)this->source)[index];
        output->position = source->position;
        vu0_load_vf1(&output->position);
        output->attributes.raw = *(const unsigned __int128*)source->attributes.data();
        vu0_extend_bounds_vf1();
        index++;
        output += samples;
        processed += samples;
    }

    return processed;
}

/**
 * @brief Copy the active 0x60-byte sources' position and attributes, with the receiver's unk28 as the control w, into an output batch.
 * @param capacity Output budget, counted in steps of the receiver's sample count.
 * @param output Output records, one per sample.
 * @return Entries used.
 */
s32 LibGrid30View::func_0049B200(s32 capacity, LibHistoryOutput30* output)
{
    s32 processed = 0;

    while (processed < capacity && index < limit)
    {
        if (!history_source_active(mask, index))
        {
            index++;
            continue;
        }

        LibHistorySource60* source = &((LibHistorySource60*)this->source)[index];
        output->position = source->position;
        vu0_load_vf1(&output->position);
        output->attributes.raw = *(const unsigned __int128*)source->attributes.data();
        vu0_extend_bounds_vf1();
        output->control.value[3] = particle_size.value;
        output += samples;
        index++;
        processed += samples;
    }

    return processed;
}

/**
 * @brief Step the live particles of a grid with 0x90-byte cells (colliders, trails, no color fade) into draw
 *        records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 step_kind1_particles(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = object->cell_count;
    active_word = words[word_index++];
    float limit = object->emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = object->trail_spacing != 1.0f ? true : false;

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

        LibGridCell90View* cell = &static_cast<LibGridCell90View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_step(travel);
        LibGridVector4* color = &cell->color;
        output->color.packed = color->packed;
        vu0_extend_bounds_vf1();
        vu0_particle_store_position(output);
        output += columns;
        consumed += columns;

        switch (object->emission_kind)
        {
            case FIELD_PARTICLE_END_AGE:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter90*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            case FIELD_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_motion_travel_length(travel, position, velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter90*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter90*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_COLLISION:
                vu0_particle_store_motion(travel, position, velocity);

                if (g_grid_collider && g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter90*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            default:
                vu0_particle_store_motion(travel, position, velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldGridEmitter90*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (color fade, colliders, trails) into draw
 *        records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 step_kind2_particles(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = object->cell_count;
    active_word = words[word_index++];
    float limit = object->emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = COLOR_CEILING;
    ceiling.y = COLOR_CEILING;
    ceiling.z = COLOR_CEILING;
    ceiling.w = COLOR_CEILING;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->trail_spacing != 1.0f ? true : false;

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

        LibGridCellB0View* cell = &static_cast<LibGridCellB0View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);
        vu0_particle_step_color(color_acceleration, output);
        output += columns;
        consumed += columns;

        switch (object->emission_kind)
        {
            case FIELD_PARTICLE_END_AGE:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case FIELD_PARTICLE_END_FADED:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case FIELD_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_color_state_travel_length(travel, position, velocity, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_COLLISION:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldGridEmitterB0*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}


/**
 * @brief Step the live particles of a grid with 0x120-byte cells (swirl, color fade, colliders, trails) into
 *        draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 step_kind3_particles(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->cell_count;
    float limit = object->emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = COLOR_CEILING;
    ceiling.y = COLOR_CEILING;
    ceiling.z = COLOR_CEILING;
    ceiling.w = COLOR_CEILING;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->trail_spacing != 1.0f ? true : false;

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

        LibGridCell120View* cell = &static_cast<LibGridCell120View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        LibGridVector4* angle = &cell->angle;
        LibGridVector4* radius = &cell->radius;
        vu0_particle_load_radius(radius);
        vu0_particle_load_angle(angle);
        void* radius_velocity = &cell->radius_velocity;
        vu0_particle_load_radius_velocity(radius_velocity);
        void* angle_velocity = &cell->angle_velocity;
        vu0_particle_load_angle_velocity(angle_velocity);
        void* velocity = &cell->velocity;
        LibGridVector4* swirl = &cell->swirl;
        vu0_particle_swirl_advance(velocity);
        vu0_particle_store_radius(radius);
        vu0_particle_store_angle(angle);
        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        lib_compute_sine_cosine_pair(angle->floats[0], &first);
        lib_compute_sine_cosine_pair(angle->floats[1], &second);
        float x = first.z * (radius->floats[0] * second.z);
        delta.x = x - swirl->floats[0];
        swirl->floats[0] = x;
        float y = radius->floats[1] * first.w;
        delta.y = y - swirl->floats[1];
        swirl->floats[1] = y;
        float z = first.z * (radius->floats[2] * second.w);
        delta.z = z - swirl->floats[2];
        swirl->floats[2] = z;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        vu0_particle_load_color_acceleration(&cell->color_acceleration);
        vu0_particle_load_swirl_delta(&delta);
        vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
        void* angle_acceleration = &cell->angle_acceleration;
        vu0_particle_load_angle_acceleration(angle_acceleration);
        vu0_particle_load_radius_velocity(radius_velocity);
        vu0_particle_load_angle_velocity(angle_velocity);
        vu0_particle_step_swirl(angle_acceleration);
        vu0_particle_store_position(output);
        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (object->emission_kind)
        {
            case FIELD_PARTICLE_END_AGE:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter120*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case FIELD_PARTICLE_END_FADED:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter120*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case FIELD_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_swirl_state_travel_length(travel, position, velocity, color, color_velocity,
                                                             radius_velocity, angle_velocity, angle_acceleration);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter120*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_store_radius_velocity(radius_velocity);
                vu0_particle_store_angle_velocity(angle_velocity);
                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter120*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_COLLISION:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitter120*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first_point = output - columns;

            vu0_particle_load_position(first_point);
            vu0_particle_trail_start(object->trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first_point[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldGridEmitter120*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
 *        LibKind4Particles80 (vtable slot 0xB4, also inherited by LibSceneKind4Particles80).
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void copy_kind4_settings(LibGridEmitterB0* object, const LibGridEmitterB0* other)
{
    object->cell_count = other->cell_count;
    object->columns = other->columns;
    object->resize(object->cell_count, object->columns);
    object->particle_size = other->particle_size;
    object->emission_value = other->emission_value;
    object->trail_alpha_step = other->trail_alpha_step;
    object->trail_spacing = other->trail_spacing;
    object->primary_emitter = other->primary_emitter;
    object->emission_kind = other->emission_kind;
    object->trail_color_mode = other->trail_color_mode;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->secondary_emission_interval = other->secondary_emission_interval;
    object->frame_header = other->frame_header;
    object->frame_records = other->frame_records;
    object->lights = other->lights;
    object->colliders = other->colliders;
}

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (force field, colliders, trails) into draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 step_kind4_particles(LibGridEmitterB0* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->cell_count;
    float limit = object->emission_value;
    bool trail = object->trail_spacing != 1.0f ? true : false;
    LibVector4 scratch;
    LibVector4 corrected;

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

        LibGridCellB0View* cell = &static_cast<LibGridCellB0View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (object->lights && object->lights->has_positional)
        {
            object->lights->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (object->colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(object->colliders, (LibVector4*)position, (LibVector4*)output,
                             (LibVector4*)velocity, &scratch, &corrected))
            {
                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.packed = *(unsigned __int128*)&corrected;
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (object->emission_kind)
        {
            case FIELD_PARTICLE_END_AGE:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case FIELD_PARTICLE_END_FADED:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case FIELD_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_state_travel_length(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case FIELD_PARTICLE_END_COLLISION:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (g_grid_collider && g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, &cell->color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldGridEmitterB0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldGridEmitterB0*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
 *        and force, and load the force, frame time and color limit into VU0.
 * @param object Grid.
 * @param source Transform the grid emits from.
 */
void begin_kind4_pass(LibGridEmitterB0* object, LibTransform* source)
{
    object->index = 0;
    object->unk60.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    object->unk70.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    object->unk80.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    object->unk90.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->colliders)
    {
        object->colliders->run_against(source);
    }

    if (object->lights)
    {
        object->lights->transform_into(source);
        vu0_load_grid_force(&object->lights->ambient);
    }
    else
    {
        vu0_clear_grid_force();
    }

    vu0_clear_grid_vf10();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(COLOR_CEILING, COLOR_CEILING, COLOR_CEILING, COLOR_CEILING);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/**
 * @brief Copy another grid's size, emission settings and storage settings.
 * @param source Grid to copy.
 */
void LibScriptedParticles::copy_settings(const LibClass173A40* source)
{
    const LibScriptedParticles* other = static_cast<const LibScriptedParticles*>(source);

    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
    lights = other->lights;
    colliders = other->colliders;
    script_capacity = other->script_capacity;
    script_length = other->script_length;
    swirl = other->swirl;
    // TODO: As in LibScriptedParticles140::copy_settings, the copy marks its own storage borrowed by storing the same pointers
    // back; I haven't found a helper form that loads unkb0 and unkb4 in this order.
    u8* first = script_opcodes;
    LibVectorEntry* second = script_operands;
    borrowed_script = 1;
    script_opcodes = first;
    script_operands = second;
    script_length = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002AF050);

/**
 * @brief Set up a grid's particle pass: restart its index, copy the source's transposed matrix, refresh its colliders
 *        and force field (vf18 from the force, else zero), and load the pass constants (vf17, the frame delta in vf5,
 *        vf30 and the 255 colour limit in vf29). Vtable slot 0x0C of LibScriptedParticles and LibSceneScriptedParticles.
 * @param object Grid.
 * @param source Transform the grid is attached to.
 */
void begin_scripted_pass(LibScriptedParticles* object, LibTransform* source)
{
    object->index = 0;
    *(unsigned __int128*)&object->transform_rows[0] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    *(unsigned __int128*)&object->transform_rows[1] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    *(unsigned __int128*)&object->transform_rows[2] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    *(unsigned __int128*)&object->transform_rows[3] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->colliders)
    {
        (static_cast<LibColliderList*>(object->colliders))->run_against(source);
    }

    if (object->lights)
    {
        static_cast<LibLightPointerList*>(object->lights)->transform_into(source);
        vu0_load_grid_force_vf18(&static_cast<LibLightPointerList*>(object->lights)->ambient);
    }
    else
    {
        vu0_clear_grid_force_vf18();
    }

    vu0_clear_grid_vf17();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(COLOR_CEILING, COLOR_CEILING, COLOR_CEILING, COLOR_CEILING);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/** @brief Free the storage unless it's borrowed, then destroy the grid. */
LibScriptedParticles::~LibScriptedParticles()
{
    if (!borrowed_script)
    {
        delete[] script_opcodes;
        delete[] script_operands;
    }
}

/** @brief Start with no storage. */
FieldScriptedParticles::FieldScriptedParticles()
{
    swirl = 0;
    borrowed_script = 0;
    lights = 0;
    colliders = 0;
    script_opcodes = 0;
    script_operands = 0;
}

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param other Grid to copy.
 */
void FieldGridEmitter170::copy_settings(const FieldGridEmitter170* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
}

void func_002B0920(void* destination, const void* source)
{
    FieldVectorCopyDestination60* output = (FieldVectorCopyDestination60*)destination;
    const FieldVectorCopySource150* input = (const FieldVectorCopySource150*)source;
    output->unk2c = 0;
    output->values[0] = input->values[0];
    output->values[1] = input->values[1];
    output->values[2] = input->values[2];
    output->values[3] = input->values[3];
}

void func_002B0950(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

void func_002B0990(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

void func_002B09D0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

void func_002B0A10(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

void field_prepare_cell_row(void* object, void* cell, void* row, s32 index, void* extra4, void* extra5, void* extra6, void* extra7, void* extra8)
{
    u8* state = (u8*)cell;
    state[0x130] = 0;
    state[0x132] = 0;
    state[0x131] = 0;
    state[0x133] = 0;
    func_002B0AD0(object, cell, row, index, extra4, extra5, extra6, extra7, extra8);
}

void field_prepare_cell_row_from_vector(void* object, void* output)
{
    FieldParticleOutput130* state = (FieldParticleOutput130*)output;
    state->state[0] = 0;
    state->state[2] = 0;
    state->state[1] = 0;
    state->state[3] = 0;
    func_002B0EE0(object, output);
}

void func_002B0AB0(void* object)
{
}

s32 func_002B0AC0(void* object)
{
    return 1;
}

/**
 * @brief Position a secondary row using optional linear and angular steps.
 * @param cell Cell supplying the initial position and color.
 * @param row First secondary element of the row.
 * @param index Nonzero to put the particle size in each stepped element's control vector.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void FieldGridEmitter170::position_secondary_row(FieldGridCell170* cell, FieldGridSubElement* row, s32 index,
                                              const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                              const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    if (secondary_emitter != 0)
    {
        cell->secondary_emission_timer = secondary_emission_interval;
    }

    bool copy_color = false;

    if (trail_color_mode != FIELD_TRAIL_COLOR_KEEP && trail_color_mode != FIELD_TRAIL_COLOR_ALPHA_FADING)
    {
        copy_color = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const FieldGridCell170* source_cell = cell;
            FieldVector4 position;
            FieldVector4 radii;
            FieldVector4 angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = columns - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->position.packed = position.packed;

                if (copy_color)
                {
                    row->color = source_cell->color;
                }

                row->frame_vector.packed = 0;

                if (index != 0)
                {
                    row->frame_vector.floats[0] = particle_size;
                }

                row++;
            }
        }
        else
        {
            s32 count = columns - 1;
            FieldVector4 position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->position.packed = position.packed;

                if (copy_color)
                {
                    row->color = cell->color;
                }

                row->frame_vector.packed = 0;

                if (index != 0)
                {
                    row->frame_vector.floats[0] = particle_size;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = columns - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->position = cell->position();

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void FieldGridEmitter170::fill_secondary_row(FieldGridCell170* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
    if (secondary_emitter != 0)
    {
        cell->secondary_emission_timer = secondary_emission_interval;
    }

    bool copy_color = false;

    if (trail_color_mode != FIELD_TRAIL_COLOR_KEEP && trail_color_mode != FIELD_TRAIL_COLOR_ALPHA_FADING)
    {
        copy_color = true;
    }

    s32 count = columns - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->position = cell->position();

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->position = *source;

            if (copy_color)
            {
                row->color = cell->color;
            }

            row->frame_vector.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldGridEmitter170::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                                            const LibVector4* color_scale)
{
    LibVector4 transformed_position;
    LibVector4 transformed_first;
    LibVector4 transformed_second;
    LibVector4 saved_state[2];
    const LibVector4* position_arg;
    const LibVector4* first_offset_arg;
    const LibVector4* second_offset_arg;
    const LibVector4* color_arg;
    u8 flags = primary_emission_flags;

    if (flags & FIELD_EMISSION_POSITION)
    {
        vu0_transform_emission_point(transform_rows, position, &transformed_position);
        position_arg = &transformed_position;
    }
    else
    {
        position_arg = 0;
    }

    if (flags & FIELD_EMISSION_FIRST_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
        first_offset_arg = &transformed_first;
    }
    else
    {
        first_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_SECOND_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
        second_offset_arg = &transformed_second;
    }
    else
    {
        second_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_COLOR_SCALE)
    {
        color_arg = color_scale;
    }
    else
    {
        color_arg = 0;
    }

    vu0_save_emission_state(saved_state);
    primary_emitter->emit_entries(primary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                         0, 0, 0, 0, 0, 0);
    vu0_reset_emission_state();
    vu0_set_emission_delta(g_frame_seconds);
    vu0_restore_emission_state(saved_state);
}

/**
 * @brief Emit entries through the secondary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldGridEmitter170::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                              const LibVector4* color_scale)
{
    if (secondary_emitter != 0)
    {
        LibVector4 transformed_position;
        LibVector4 transformed_first;
        LibVector4 transformed_second;
        LibVector4 saved_state[2];
        const LibVector4* position_arg;
        const LibVector4* first_offset_arg;
        const LibVector4* second_offset_arg;
        const LibVector4* color_arg;
        u8 flags = secondary_emission_flags;

        if (flags & FIELD_EMISSION_POSITION)
        {
            vu0_transform_emission_point(transform_rows, position, &transformed_position);
            position_arg = &transformed_position;
        }
        else
        {
            position_arg = 0;
        }

        if (flags & FIELD_EMISSION_FIRST_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
            first_offset_arg = &transformed_first;
            float scale = secondary_emission_scale;
            transformed_first.x *= scale;
            transformed_first.y *= scale;
            transformed_first.z *= scale;
        }
        else
        {
            first_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_SECOND_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
            second_offset_arg = &transformed_second;
        }
        else
        {
            second_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_COLOR_SCALE)
        {
            color_arg = color_scale;
        }
        else
        {
            color_arg = 0;
        }

        vu0_save_emission_state(saved_state);
        secondary_emitter->emit_entries(secondary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                               0, 0, 0, 0, 0, 0);
        vu0_reset_emission_state();
        vu0_set_emission_delta(g_frame_seconds);
        vu0_restore_emission_state(saved_state);
        first_offset->w = secondary_emission_interval;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B1330);

void func_002B1B10(void* object)
{
}

s32 func_002B1B20(void* object)
{
    return 0;
}

void func_002B1B30(void* object)
{
}

s32 func_002B1B40(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B1B50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B1CD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B1EA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B2020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B21F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B2370);

FieldGrid170::FieldGrid170()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

FieldGrid170::~FieldGrid170()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

float func_002B2680(void* object)
{
    return 1.0f;
}

float func_002B2690(void* object)
{
    return 1.0f;
}

float func_002B26A0(void* object)
{
    return 1.0f;
}

float func_002B26B0(void* object)
{
    return 1.0f;
}

void func_002B26C0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

float func_002B2700(void* object)
{
    return 1.0f;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002B2710(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B2740);

/** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
void FieldArchiveLoader::update()
{
    if (started && ready && !decoded)
    {
        if (resident_continue_stream_decode(g_resident_resource_decoder, &stream, stream_decode_budget(g_field_context_ref)))
        {
            decoded = 1;
        }
    }
}

s32 func_002B2950(FieldArchiveListView* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->sentinel;
    s32 count = 0;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

        if (entry->started &&
            (((entry->kind == 0x43484152 || entry->kind == 0x41545243) &&
              first == (u16)entry->resource_key) ||
             (entry->kind == 0x414E494D && second == (u16)entry->resource_key)))
        {
            count++;
        }
    }

    return count;
}

void func_002B29F0(FieldArchiveListView* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->started;

        if (enabled && (enabled ? entry->decoded : 1) &&
            (((entry->kind == 0x43484152 || entry->kind == 0x41545243) &&
              first == (u16)entry->resource_key) ||
             (entry->kind == 0x414E494D && second == (u16)entry->resource_key)))
        {
            entry->ref_count--;
        }
    }
}

void func_002B2AB0(FieldArchiveListView* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->started;

        if (enabled && (enabled ? entry->decoded : 1) &&
            (((entry->kind == 0x43484152 || entry->kind == 0x41545243) &&
              first == (u16)entry->resource_key) ||
             (entry->kind == 0x414E494D && second == (u16)entry->resource_key)))
        {
            entry->ref_count++;
        }
    }
}

/**
 * @brief Drop a reference from each loaded character and animation entry with a key, freeing the data of entries
 * that reach zero.
 * @param character_key Key of the CHAR and CTRA entries.
 * @param animation_key Key of the ANIM entries.
 */
void FieldArchiveList::release_character_resources(s32 character_key, u32 animation_key)
{
    LibListSentinel* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);
        u8 started = entry->started;

        if (started && (started ? entry->decoded : 1) &&
            (((entry->kind == 'CHAR' || entry->kind == 'ATRC') &&
              character_key == (u16)entry->resource_key) ||
             (entry->kind == 'ANIM' && animation_key == (u16)entry->resource_key)))
        {
            entry->ref_count--;

            if (entry->ref_count <= 0)
            {
                entry->ready = 0;
                entry->decoded = 0;

                if (entry->allocation)
                {
                    resident_queue_allocation_release(g_resident_release_queues, entry->allocation);
                    entry->allocation = 0;
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B2CC0);

/**
 * @brief Destroy every listed object whose key matches.
 * @param key Key of the objects to destroy.
 */
void FieldArchiveList::destroy_matching(s32 key)
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;

        if (key == static_cast<FieldArchiveLoader*>(current)->key)
        {
            static_cast<FieldListObject*>(current)->release();
        }
    }
}

/**
 * @brief Destroy every listed loader whose resource kind, resource key and key all match.
 * @param kind Resource kind to match.
 * @param resource_key Resource key to match.
 * @param key Key to match.
 */
void FieldArchiveList::destroy_matching_listed(u32 kind, u32 resource_key, u32 key)
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        FieldArchiveLoader* entry = static_cast<FieldArchiveLoader*>(current);

        if (kind == entry->kind && resource_key == entry->resource_key && key == entry->key)
        {
            static_cast<FieldListObject*>(current)->release();
        }
    }
}

u32 func_002B3140(FieldArchiveListView* object, u32 kind, u32 key)
{
    FieldResourceListNode* node = &object->sentinel;
    FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (!node || sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

        if (kind == entry->kind && key == entry->resource_key)
        {
            return entry->started ? entry->buffer : entry->allocation;
        }
    }

    return 0;
}

/**
 * @brief Decode a packed resource entry into a new buffer from the default heap.
 * @param entry Entry whose packed data to decode.
 * @return The new buffer, or null when the entry has no data or no buffer could be allocated.
 */
static inline u8* field_decode_resource(FieldArchiveLoader* entry)
{
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->buffer;

    if (!source)
    {
        return 0;
    }

    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);

    if (!buffer)
    {
        return 0;
    }

    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)entry->buffer,
                                   (void*)(((u32)buffer + 0x7F) & ~0x7F), 0);
    return buffer;
}

/**
 * @brief Find the data of a resource entry, decoding a packed CTRA entry into a new buffer.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
 * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
 */
void* FieldArchiveList::find_entry_data(u32 kind, u32 key, s8* result)
{
    LibListSentinel* node = &this->sentinel;
    LibListSentinel* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (!node || sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);

        if (kind != entry->kind || key != entry->resource_key)
        {
            continue;
        }

        if (kind == 'ATRC' && entry->started)
        {
            if (result)
            {
                *result = 1;
            }

            return field_decode_resource(entry);
        }

        if (result)
        {
            *result = 0;
        }

        return (void*)RESIDENT_ALIGN_RESOURCE(entry->allocation);
    }

    return 0;
}

/**
 * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
 * @param keep_flagged Nonzero keeps the objects with the stay flag.
 */
void FieldArchiveList::destroy_listed(s32 keep_flagged)
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;

        if (reinterpret_cast<FieldArchiveLoader*>(current)->persistent && keep_flagged)
        {
            continue;
        }

        static_cast<FieldListObject*>(current)->release();
    }
}

/** @brief Update the inherited node list while both context gates are clear. */
void FieldArchiveList::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader)
    {
        return;
    }

    if (context->is_suspended || context->loader->is_loading)
    {
        return;
    }

    LibUpdateList& list = *this;
    list.update_nodes();
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002B3410(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_002B3440(void* object)
{
    return 12;
}

/** @brief Release every node still in the list. */
FieldArchiveList::~FieldArchiveList()
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        static_cast<FieldListObject*>(current)->release();
    }
}

/** @brief Release the timed quad records. */
FieldTimedQuadController::~FieldTimedQuadController()
{
    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        if (records[i] != 0)
        {
            delete records[i];
            records[i] = 0;
        }
    }
}

s32 func_002B3640(void* object)
{
    return 1;
}

/** @brief Detach and queue the controller, releasing its rendering resources. */
void FieldTimedQuadController::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
    field_release_slot_object(attached_object);

    if (!renderer_external)
    {
        field_delete_render_buffer(renderer);
    }

    renderer = 0;
    renderer_external = 0;
}


/** @brief Release all records and resources, then unset the texture and count. */
void FieldTimedQuadController::release_resources()
{
    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        if (records[i] != 0)
        {
            delete records[i];
            records[i] = 0;
        }
    }

    field_release_slot_object(attached_object);

    if (!renderer_external)
    {
        field_delete_render_buffer(renderer);
    }

    renderer = 0;
    renderer_external = 0;
    texture_index = -1;
    record_count = 0;
}

void func_002B3800(void* receiver)
{
    FieldChildState1B4* object = (FieldChildState1B4*)receiver;

    if (object->child != 0)
    {
        object->child->unk6c |= 1;
    }
}

void func_002B3820(void* receiver)
{
    FieldChildState1B4* object = (FieldChildState1B4*)receiver;

    if (object->child != 0)
    {
        object->child->unk6c &= 0xFFFE;
    }
}

/**
 * @brief Offset a point by a vector.
 * @param point Point to offset.
 * @param offset Offset to add to x, y and z.
 * @return Offset point.
 */
static inline FieldVec4B offset_point(const FieldVec4B& point, const FieldVec4A& offset)
{
    FieldVec4B result(point);
    result.x += offset.x;
    result.y += offset.y;
    result.z += offset.z;
    return result;
}

/**
 * @brief Copy a quad corner.
 * @param destination Corner to fill.
 * @param source Corner to copy.
 */
static inline void copy_corner(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Return the planted foot position.
 * @param foot Foot placement record.
 * @return Foot position.
 */
static inline const FieldVec4B& planted_position(const FieldFootPlacement* foot)
{
    return foot->foot_position;
}

/**
 * @brief Test whether an actor leaves no footprints.
 * @param object Actor to test.
 * @return 1 when it is on an edge or has its foot effects off, otherwise 0.
 */
static inline s32 is_hidden(const FieldActor* object)
{
    if (object->actor_flags & (ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_NO_FOOT_EFFECTS))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Add a footprint quad under the first foot an actor has just lifted, faded by the actor's tint alpha.
 * @param object Actor leaving the footprint.
 * @param height Height added to each corner.
 */
void FieldTimedQuadController::add_footprint(FieldActor* object, float height)
{
    if (!started || !(object->type_flags & FIELD_TYPE_CHARACTER))
    {
        return;
    }

    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(object);

    u8 hidden = is_hidden(object);

    if (hidden)
    {
        return;
    }

    for (s32 side = 0; side < 2; side++)
    {
        FieldFootPlacement* foot = side == 0 ? actor->left_foot : actor->right_foot;

        if (!foot || !foot->just_lifted)
        {
            continue;
        }

        if (!accepts_source(actor, foot))
        {
            continue;
        }

        LibMatrix44Value matrix;
        vu0_start_microprogram_720_vf5(&actor->rotation);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
        vu0_load_matrix(&matrix);
        FieldVec4B base = planted_position(foot);
        base.y = foot->ground_height;
        FieldVector4 vertices[4];

        for (s32 i = 0; i < 4; i++)
        {
            FieldVec4A corner;

            switch (i)
            {
            case 0:
                copy_corner(&corner, &FieldVec4A(-9.0f, -2.0f, 20.0f, 1.0f));
                break;
            case 1:
                copy_corner(&corner, &FieldVec4A(-9.0f, -2.0f, -20.0f, 1.0f));
                break;
            case 2:
                copy_corner(&corner, &FieldVec4A(9.0f, -2.0f, 20.0f, 1.0f));
                break;
            case 3:
                copy_corner(&corner, &FieldVec4A(9.0f, -2.0f, -20.0f, 1.0f));
                break;
            }

            corner.y += height;
            lib_transform_vector_loaded(&corner, &corner);
            reinterpret_cast<FieldVec4B&>(vertices[i]) = offset_point(base, corner);
        }

        u8 alpha = actor->tint_flags >> 24;

        if (!alpha)
        {
            alpha = 0x40;
        }

        add_quad(vertices, side, alpha);
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B3B80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B3C90);

/** @brief Initialize the quad pool and rendering state. */
FieldTimedQuadController::FieldTimedQuadController()
{
    unk18 = 5;
    memset(records, 0, sizeof(records));
    texture_index = -1;
    record_count = 0;
    renderer = 0;
    attached_object = 0;
    renderer_external = 0;
}

/** Model drawn in bucket 4, with vtables D_158EF0 and D_158FA4 in main data. */
class FieldFootprintModel : public LibModel
{
public:
    virtual ~FieldFootprintModel();

    /** @brief Draw in bucket 4. */
    virtual void set_default_draw_bucket();
};


/** @brief Destroy the model. */
FieldFootprintModel::~FieldFootprintModel()
{
}

void func_002B4510(void* object)
{
    FieldState602B4510* state = (FieldState602B4510*)object;
    state->unk60 = 4;
}

s32 func_002B4520(void* object)
{
    return 14;
}

void func_002B4530(void* object)
{
}

void func_002B4540(void* object)
{
    func_121E80(D_001B6620, object);
}

void func_002B4560(void* object)
{
}

void func_002B4570(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B4580);

/** @brief Construct the transform with its words cleared. */
FieldPacketDrawerTransform::FieldPacketDrawerTransform()
{
    unkb0 = unkb4 = unkb8 = 0;
    unkb4 = 0;
    unkb8 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B4680);

/** @brief Release the packet. */
FieldPacketBuilder::~FieldPacketBuilder()
{
    if (gs_packet != 0)
    {
        delete gs_packet;
        gs_packet = 0;
    }
}

FieldResetState24* func_002B47D0(FieldResetState24* object)
{
    object->unk24 = D_173E50;
    object->unk00 = 0;
    FieldResetState24* result = object;
    object->unk14 = 0;
    object->unk18 = 0;
    object->unk1c = 0;
    object->unk20 = 0;
    object->unk10 = 0;
    object->unk0e = 0;
    object->unk0c = 0;
    object->unk04 = 0;
    object->unk08 = 0;
    return result;
}

void func_002B4810(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B4820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", __dt__26FieldContextResourceLoaderFv);

/** @brief Notify the context callback and finish the loader requests. */
void FieldContextResourceLoader::finish_requests()
{
    FieldCallback* child = completion_callback;

    if (child != 0)
    {
        child->on_notify(this);
    }

    request_state = FIELD_REQUEST_COMPLETE;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B4910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002A4F10", func_002B4C50);

/**
 * @brief Queue the base file (when it holds more than one sector), map file and optional auxiliary file requests for a
 *        field resource.
 * @param resource_index Field resource index.
 * @param policy 0 loads the auxiliary file when it differs from the current field's, 1 always, 2 never.
 */
void FieldContextResourceLoader::queue_field_requests(s32 resource_index, u8 policy)
{
    this->resource_index = resource_index;
    auxiliary_policy = policy;

    switch (policy)
    {
    case 0:
        if (g_field_resources[resource_index].auxiliary_file_offset != g_field_resources[g_field_context_ref->context->loader->map_index].auxiliary_file_offset)
        {
            load_auxiliary = 1;
        }
        else
        {
            load_auxiliary = 0;
        }

        break;
    case 1:
        load_auxiliary = 1;
        break;
    case 2:
        load_auxiliary = 0;
        break;
    }

    if ((s32)resident_get_resource_size(g_resource_archive, g_field_resources[this->resource_index].file_key) > 0x800)
    {
        append_file_request(g_field_resources[this->resource_index].file_key, FIELD_RECORD_BASE_FILE);
    }

    FieldSceneResourceRequest* record = append_file_request(g_field_resources[this->resource_index].file_key + 1, FIELD_RECORD_MAP_FILE);
    record->byte_capacity = (g_field_resources[this->resource_index].byte_count + 0x7FF) & ~0x7FF;

    if (load_auxiliary)
    {
        append_file_request(field_auxiliary_file_key(this->resource_index, 0), FIELD_RECORD_AUXILIARY_FILE);
    }
}
