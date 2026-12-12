#include "include_asm.h"
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/text_0029E9E0.h"
#include "main/resident_data.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/grid_types.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/skin_vu0.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "clamp.h"
#include "gs.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/morph_vu0.h"
#include "overlays/lib/bounding_sphere_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "main/object_list.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/counted_list_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/vector.h"

extern "C" void func_43CCE0(LibColliderList* list, LibTransform* source);

extern "C" void func_4349D0(void* force, LibTransform* source);

static inline void field_clear_grid_cell_bit(FieldBitset154E80* object, u32 index);

bool func_0029E9E0(FieldObject157BC0* object)
{
    return true;
}

/** Leading 0x80 bytes of a FieldElement29E9F0. */
struct FieldElementHead29E9F0
{
    u8 unk00[0x80];
};

/** Part at offset 0x80 of a FieldElement29E9F0. */
struct FieldElementPart29E9F0
{
    u8 unk00[0x30];
};

/** Partial 0xB0-byte element whose second base starts at offset 0x80. */
struct FieldElement29E9F0 : public FieldElementHead29E9F0, public FieldElementPart29E9F0
{
};

/** Partial owner of an element array at offset 0x14. */
struct FieldOwner29E9F0
{
    u8 unk00[0x14];
    FieldElement29E9F0* unk14;
};

/**
 * @brief Return an element's part at offset 0x80.
 * @param object Owner of the elements.
 * @param index Element index.
 * @return The element's part, or null when the element pointer is null.
 */
extern "C" FieldElementPart29E9F0* func_0029E9F0(const FieldOwner29E9F0* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Position a secondary row using optional linear and angular steps.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First secondary element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void FieldClass157E30::position_secondary_row(FieldClass158A38* cell, FieldClass154E60* row, s32 index,
                                              const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                              const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    if (secondary_emitter != 0)
    {
        cell->unk3C = unk3C;
    }

    bool copy_secondary_vector = false;

    if (unk4D != 1 && unk4D != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const FieldClass158A38* source_cell = cell;
            FieldVector4 position;
            FieldVector4 radii;
            FieldVector4 angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = unk10 - 1;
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
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = unk10 - 1;
            FieldVector4 position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param object Grid owning the row.
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void func_0029EE30(FieldClass157E30* object, FieldClass158A38* cell, FieldClass154E60* row, s32 index, const FieldVector4* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3C = object->unk3C;
    }

    bool blend = false;

    if (object->unk4D != 1 && object->unk4D != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

void func_0029EF30(FieldObject157BC0* object, float value)
{
    object->unk28 = value;
}

void func_0029EF40(FieldObject157BC0* object, float value)
{
    object->unk30 = value;
}

float func_0029EF50(FieldObject157BC0* object)
{
    return object->unk30;
}

void func_0029EF60(FieldObject157BC0* object, u8 value)
{
    object->unk4D = value;
}

u8 func_0029EF70(FieldObject157BC0* object)
{
    return object->unk4D;
}

void func_0029EF80(FieldObject157BC0* object, float value)
{
    object->unk34 = value;
}

void func_0029EF90(FieldObject157BC0* object, u8 value)
{
    object->unk56 = value;
}

u8 func_0029EFA0(FieldObject157BC0* object)
{
    return object->unk56;
}

void func_0029EFB0(FieldObject157BC0* object, float value)
{
    object->unk44 = value;
}

float func_0029EFC0(FieldObject157BC0* object)
{
    return object->unk44;
}

float func_0029EFD0(FieldObject157BC0* object)
{
    return object->unk28;
}

/**
 * @brief Set the grid's primary linked emitter.
 * @param value Emitter to store.
 */
void FieldClass157E30::set_primary_emitter(LibClass173990* value)
{
    primary_emitter = value;
}

/**
 * @brief Return the grid's primary linked emitter.
 * @return Stored emitter.
 */
LibClass173990* FieldClass157E30::get_primary_emitter() const
{
    return primary_emitter;
}

/**
 * @brief Set the number of entries generated by primary emission.
 * @param value Entry count.
 */
void FieldClass157E30::set_primary_emission_count(u8 value)
{
    primary_emission_count = value;
}

/**
 * @brief Set the optional inputs supplied to primary emission.
 * @param value Input flags.
 */
void FieldClass157E30::set_primary_emission_flags(u8 value)
{
    primary_emission_flags = value;
}

/**
 * @brief Set the grid's secondary linked emitter.
 * @param value Emitter to store.
 */
void FieldClass157E30::set_secondary_emitter(LibClass173990* value)
{
    secondary_emitter = value;
}

/**
 * @brief Return the grid's secondary linked emitter.
 * @return Stored emitter.
 */
LibClass173990* FieldClass157E30::get_secondary_emitter() const
{
    return secondary_emitter;
}

/**
 * @brief Set the number of entries generated by secondary emission.
 * @param value Entry count.
 */
void FieldClass157E30::set_secondary_emission_count(u8 value)
{
    secondary_emission_count = value;
}

void func_0029F050(FieldObject157BC0* object, float value)
{
    object->unk3C = value;
}

/**
 * @brief Set the optional inputs supplied to secondary emission.
 * @param value Input flags.
 */
void FieldClass157E30::set_secondary_emission_flags(u8 value)
{
    secondary_emission_flags = value;
}

/**
 * @brief Set the scale applied to the first secondary-emission offset.
 * @param value Offset scale.
 */
void FieldClass157E30::set_secondary_emission_scale(float value)
{
    secondary_emission_scale = value;
}

/**
 * @brief Bind the resource bytes and records and set the mode from byte zero.
 * @param object Receiver to update.
 * @param header Resource header bytes.
 * @param records Resource records to bind.
 */
void func_0029F080(FieldObject157BC0* object, u8* header, FieldResourceRecord273720* records)
{
    object->unkA0 = header;
    object->unkA4 = records;

    if (*object->unkA0 == 1)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

/** Partial receiver with two cleared words and a flag byte. */
struct FieldReset29F0C0
{
    u8 unk00[0x57];
    u8 unk57;
    u8 unk58[0x48];
    s32 unkA0;
    s32 unkA4;
};

/**
 * @brief Clear the words at offsets 0xA0 and 0xA4 and store whether the flag is set.
 * @param object Receiver.
 * @param flag Nonzero to set the byte at offset 0x57.
 */
extern "C" void func_0029F0C0(FieldReset29F0C0* object, s32 flag)
{
    object->unkA0 = 0;
    object->unkA4 = 0;

    if (flag)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

void func_0029F0F0(FieldObject157BC0* object, float value)
{
    object->unk38 = value;
}

void func_0029F100(void* object)
{
}

s32 func_0029F110(void* object)
{
    return 0;
}

void func_0029F120(void* object)
{
}

s32 func_0029F130(void* object)
{
    return 0;
}

/**
 * @brief Clear the index and copy four aligned values from the source.
 * @param object Receiver to update.
 * @param source Source of the four aligned values.
 */
void func_0029F140(FieldObject157BC0* object, const FieldVectorSource150* source)
{
    object->unk2C = 0;
    object->transform_rows[0] = source->unk150;
    object->transform_rows[1] = source->unk160;
    object->transform_rows[2] = source->unk170;
    object->transform_rows[3] = source->unk180;
}

void func_0029F170(void* object)
{
}

/**
 * @brief Write the history samples of each selected group into consecutive output records.
 * @param object Receiver owning the selection mask, sources and history.
 * @param capacity Output-record budget.
 * @param output First output record.
 * @param stamp Nonzero to stamp each group's control word with the receiver's value at offset 0x28.
 */
extern "C" void func_0029F180(HistoryReceiver90* object, s32 capacity, HistoryOutput* output, u32 stamp)
{
    s32 samples = object->samples;
    s32 index = object->index;
    s32 limit = object->limit;
    const u64* masks = object->mask->unk08;
    u64 bit = (u64)1 << (index & 63);
    s32 mask_index = index / 64;
    s32 processed = 0;
    u64 mask = masks[mask_index++];

    switch (object->policy)
    {
        case 0:
        {
            if (stamp)
            {
                u32 stamp_value = object->unk28.bits;

                switch (object->mode)
                {
                case 3:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 2:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 1:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 0:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 3:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 2:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 1:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 0:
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
                            HistorySource90* source = &object->source[index - 1];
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
        case 1:
        {
            if (stamp)
            {
                u32 stamp_value = object->unk28.bits;

                switch (object->mode)
                {
                case 3:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 2:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 1:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 0:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 3:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 2:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 1:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 0:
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
                            HistorySource90* source = &object->source[index - 1];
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
        case 2:
        {
            if (stamp)
            {
                u32 stamp_value = object->unk28.bits;

                switch (object->mode)
                {
                case 3:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 2:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 1:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 0:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 3:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 2:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 1:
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
                            HistorySource90* source = &object->source[index - 1];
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
                case 0:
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
                            HistorySource90* source = &object->source[index - 1];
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

bool func_002A1C50(FieldObject157F00* object)
{
    return true;
}

/** Leading 0x60 bytes of a FieldElement2A1C60. */
struct FieldElementHead2A1C60
{
    u8 unk00[0x60];
};

/** Part at offset 0x60 of a FieldElement2A1C60. */
struct FieldElementPart2A1C60
{
    u8 unk00[0x30];
};

/** Partial 0x90-byte element whose second base starts at offset 0x60. */
struct FieldElement2A1C60 : public FieldElementHead2A1C60, public FieldElementPart2A1C60
{
};

/** Partial owner of an element array at offset 0x14. */
struct FieldOwner2A1C60
{
    u8 unk00[0x14];
    FieldElement2A1C60* unk14;
};

/**
 * @brief Return an element's part at offset 0x60.
 * @param object Owner of the elements.
 * @param index Element index.
 * @return The element's part, or null when the element pointer is null.
 */
extern "C" FieldElementPart2A1C60* func_002A1C60(const FieldOwner2A1C60* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Position a secondary row using optional linear and angular steps.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First secondary element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void FieldClass158170::position_secondary_row(FieldClass158A58* cell, FieldClass154E60* row, s32 index,
                                              const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                              const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    if (secondary_emitter != 0)
    {
        cell->unk3C = unk3C;
    }

    bool copy_secondary_vector = false;

    if (unk4D != 1 && unk4D != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const FieldClass158A58* source_cell = cell;
            FieldVector4 position;
            FieldVector4 radii;
            FieldVector4 angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = unk10 - 1;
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
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = unk10 - 1;
            FieldVector4 position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param object Grid owning the row.
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void func_002A20A0(FieldClass158170* object, FieldClass158A58* cell, FieldClass154E60* row, s32 index, const FieldVector4* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3C = object->unk3C;
    }

    bool blend = false;

    if (object->unk4D != 1 && object->unk4D != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

void func_002A21A0(FieldObject157F00* object, float value)
{
    object->unk28 = value;
}

void func_002A21B0(FieldObject157F00* object, float value)
{
    object->unk30 = value;
}

float func_002A21C0(FieldObject157F00* object)
{
    return object->unk30;
}

void func_002A21D0(FieldObject157F00* object, u8 value)
{
    object->unk4D = value;
}

u8 func_002A21E0(FieldObject157F00* object)
{
    return object->unk4D;
}

void func_002A21F0(FieldObject157F00* object, float value)
{
    object->unk34 = value;
}

void func_002A2200(FieldObject157F00* object, u8 value)
{
    object->unk56 = value;
}

u8 func_002A2210(FieldObject157F00* object)
{
    return object->unk56;
}

void func_002A2220(FieldObject157F00* object, float value)
{
    object->unk44 = value;
}

float func_002A2230(FieldObject157F00* object)
{
    return object->unk44;
}

float func_002A2240(FieldObject157F00* object)
{
    return object->unk28;
}

/**
 * @brief Set the grid's primary linked emitter.
 * @param value Emitter to store.
 */
void FieldClass158170::set_primary_emitter(LibClass173990* value)
{
    primary_emitter = value;
}

/**
 * @brief Return the grid's primary linked emitter.
 * @return Stored emitter.
 */
LibClass173990* FieldClass158170::get_primary_emitter() const
{
    return primary_emitter;
}

/**
 * @brief Set the number of entries generated by primary emission.
 * @param value Entry count.
 */
void FieldClass158170::set_primary_emission_count(u8 value)
{
    primary_emission_count = value;
}

/**
 * @brief Set the optional inputs supplied to primary emission.
 * @param value Input flags.
 */
void FieldClass158170::set_primary_emission_flags(u8 value)
{
    primary_emission_flags = value;
}

/**
 * @brief Set the grid's secondary linked emitter.
 * @param value Emitter to store.
 */
void FieldClass158170::set_secondary_emitter(LibClass173990* value)
{
    secondary_emitter = value;
}

/**
 * @brief Return the grid's secondary linked emitter.
 * @return Stored emitter.
 */
LibClass173990* FieldClass158170::get_secondary_emitter() const
{
    return secondary_emitter;
}

/**
 * @brief Set the number of entries generated by secondary emission.
 * @param value Entry count.
 */
void FieldClass158170::set_secondary_emission_count(u8 value)
{
    secondary_emission_count = value;
}

void func_002A22C0(FieldObject157F00* object, float value)
{
    object->unk3C = value;
}

/**
 * @brief Set the optional inputs supplied to secondary emission.
 * @param value Input flags.
 */
void FieldClass158170::set_secondary_emission_flags(u8 value)
{
    secondary_emission_flags = value;
}

/**
 * @brief Set the scale applied to the first secondary-emission offset.
 * @param value Offset scale.
 */
void FieldClass158170::set_secondary_emission_scale(float value)
{
    secondary_emission_scale = value;
}

/**
 * @brief Bind the resource bytes and records and set the mode from byte zero.
 * @param object Receiver to update.
 * @param header Resource header bytes.
 * @param records Resource records to bind.
 */
void func_002A22F0(FieldObject157F00* object, u8* header, FieldResourceRecord273720* records)
{
    object->unkA0 = header;
    object->unkA4 = records;

    if (*object->unkA0 == 1)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

/**
 * @brief Clear the words at offsets 0xA0 and 0xA4 and store whether the flag is set.
 * @param object Receiver.
 * @param flag Nonzero to set the byte at offset 0x57.
 */
extern "C" void func_002A2330(FieldReset29F0C0* object, s32 flag)
{
    object->unkA0 = 0;
    object->unkA4 = 0;

    if (flag)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

/**
 * @brief Store the floating-point value at offset 0x38.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A2360(FieldObject157F00* object, float value)
{
    object->unk38 = value;
}

void func_002A2370(void* object)
{
}

s32 func_002A2380(void* object)
{
    return 0;
}

void func_002A2390(void* object)
{
}

s32 func_002A23A0(void* object)
{
    return 0;
}

/**
 * @brief Clear the index and copy four aligned values from the source.
 * @param object Receiver to update.
 * @param source Source of the four aligned values.
 */
void func_002A23B0(FieldObject157F00* object, const FieldVectorSource150* source)
{
    object->unk2C = 0;
    object->transform_rows[0] = source->unk150;
    object->transform_rows[1] = source->unk160;
    object->transform_rows[2] = source->unk170;
    object->transform_rows[3] = source->unk180;
}

void func_002A23E0(void* object)
{
}

/**
 * @brief Write the history samples of each selected group into consecutive output records.
 * @param object Receiver owning the selection mask, sources and history.
 * @param capacity Output-record budget.
 * @param output First output record.
 * @param stamp Nonzero to stamp each group's control word with the receiver's value at offset 0x28.
 */
extern "C" void func_002A23F0(HistoryReceiver60* object, s32 capacity, HistoryOutput* output, u32 stamp)
{
    s32 samples = object->samples;
    s32 index = object->index;
    s32 limit = object->limit;
    const u64* masks = object->mask->unk08;
    u64 bit = (u64)1 << (index & 63);
    s32 mask_index = index / 64;
    s32 processed = 0;
    u64 mask = masks[mask_index++];

    switch (object->policy)
    {
        case 0:
        {
            if (stamp)
            {
                u32 stamp_value = object->unk28.bits;

                switch (object->mode)
                {
                case 3:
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
                case 2:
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
                case 1:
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
                case 0:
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
                case 3:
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
                case 2:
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
                case 1:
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
                case 0:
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
        case 1:
        {
            if (stamp)
            {
                u32 stamp_value = object->unk28.bits;

                switch (object->mode)
                {
                case 3:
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
                case 2:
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
                case 1:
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
                case 0:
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
                case 3:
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
                case 2:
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
                case 1:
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
                case 0:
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
        case 2:
        {
            if (stamp)
            {
                u32 stamp_value = object->unk28.bits;

                switch (object->mode)
                {
                case 3:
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
                case 2:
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
                case 1:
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
                case 0:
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
                case 3:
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
                case 2:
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
                case 1:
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
                case 0:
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

/**
 * @brief Report the default enabled callback state.
 * @param object Object being queried.
 * @return Always true.
 */
bool func_002A4EC0(FieldObject158240* object)
{
    return true;
}

/** Leading 0x30 bytes of a FieldElement2A4ED0. */
struct FieldElementHead2A4ED0
{
    u8 unk00[0x30];
};

/** Part at offset 0x30 of a FieldElement2A4ED0. */
struct FieldElementPart2A4ED0
{
    u8 unk00[0x30];
};

/** Partial 0x30-byte element whose second base starts at offset 0x30. */
struct FieldElement2A4ED0 : public FieldElementHead2A4ED0, public FieldElementPart2A4ED0
{
};

/** Partial owner of an element array at offset 0x14. */
struct FieldOwner2A4ED0
{
    u8 unk00[0x14];
    FieldElement2A4ED0* unk14;
};

/**
 * @brief Return an element's part at offset 0x30.
 * @param object Owner of the elements.
 * @param index Element index.
 * @return The element's part, or null when the element pointer is null.
 */
extern "C" FieldElementPart2A4ED0* func_002A4ED0(const FieldOwner2A4ED0* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Position a secondary row using optional linear and angular steps.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First secondary element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void FieldClass158720::position_secondary_row(FieldClass158A78* cell, FieldClass154E60* row, s32 index,
                                              const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                              const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    if (unk50 != 0)
    {
        cell->unk3C = unk3C;
    }

    bool copy_secondary_vector = false;

    if (unk4D != 1 && unk4D != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const FieldClass158A78* source_cell = cell;
            FieldVector4 position;
            FieldVector4 radii;
            FieldVector4 angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = unk10 - 1;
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
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = unk10 - 1;
            FieldVector4 position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param object Grid owning the row.
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void func_002A5310(FieldClass158720* object, FieldClass158A78* cell, FieldClass154E60* row, s32 index, const FieldVector4* source)
{
    if (object->unk50 != 0)
    {
        cell->unk3C = object->unk3C;
    }

    bool blend = false;

    if (object->unk4D != 1 && object->unk4D != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the floating-point value at offset 0x28.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5410(FieldObject158240* object, float value)
{
    object->unk28 = value;
}

/**
 * @brief Store the floating-point value at offset 0x30.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5420(FieldObject158240* object, float value)
{
    object->unk30 = value;
}

/**
 * @brief Read the floating-point value at offset 0x30.
 * @param object Object to inspect.
 * @return Stored value.
 */
float func_002A5430(FieldObject158240* object)
{
    return object->unk30;
}

/**
 * @brief Store the byte state at offset 0x4D.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5440(FieldObject158240* object, u8 value)
{
    object->unk4D = value;
}

/**
 * @brief Read the byte state at offset 0x4D.
 * @param object Object to inspect.
 * @return Stored value.
 */
u8 func_002A5450(FieldObject158240* object)
{
    return object->unk4D;
}

/**
 * @brief Store the floating-point value at offset 0x34.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5460(FieldObject158240* object, float value)
{
    object->unk34 = value;
}

/**
 * @brief Store the byte state at offset 0x56.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5470(FieldObject158240* object, u8 value)
{
    object->unk56 = value;
}

/**
 * @brief Read the byte state at offset 0x56.
 * @param object Object to inspect.
 * @return Stored value.
 */
u8 func_002A5480(FieldObject158240* object)
{
    return object->unk56;
}

/**
 * @brief Store the floating-point value at offset 0x44.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5490(FieldObject158240* object, float value)
{
    object->unk44 = value;
}

/**
 * @brief Read the floating-point value at offset 0x44.
 * @param object Object to inspect.
 * @return Stored value.
 */
float func_002A54A0(FieldObject158240* object)
{
    return object->unk44;
}

/**
 * @brief Read the floating-point value at offset 0x28.
 * @param object Object to inspect.
 * @return Stored value.
 */
float func_002A54B0(FieldObject158240* object)
{
    return object->unk28;
}

/** Partial receiver with a word at offset 0x48. */
struct FieldWord002A54C0
{
    u8 unk00[0x48];
    s32 unk48;
};

/**
 * @brief Store a word at offset 0x48.
 * @param object Receiver.
 * @param value Word to store.
 */
extern "C" void func_002A54C0(FieldWord002A54C0* object, s32 value)
{
    object->unk48 = value;
}

/** Partial receiver with a word at offset 0x48. */
struct FieldWord002A54D0
{
    u8 unk00[0x48];
    s32 unk48;
};

/**
 * @brief Return the word at offset 0x48.
 * @param object Receiver.
 * @return Stored word.
 */
extern "C" s32 func_002A54D0(const FieldWord002A54D0* object)
{
    return object->unk48;
}

/**
 * @brief Store the byte state at offset 0x4F.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A54E0(FieldObject158240* object, u8 value)
{
    object->unk4F = value;
}

/**
 * @brief Store the byte state at offset 0x4E.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A54F0(FieldObject158240* object, u8 value)
{
    object->unk4E = value;
}

/** Partial receiver with a word at offset 0x50. */
struct FieldWord002A5500
{
    u8 unk00[0x50];
    s32 unk50;
};

/**
 * @brief Store a word at offset 0x50.
 * @param object Receiver.
 * @param value Word to store.
 */
extern "C" void func_002A5500(FieldWord002A5500* object, s32 value)
{
    object->unk50 = value;
}

/** Partial receiver with a word at offset 0x50. */
struct FieldWord002A5510
{
    u8 unk00[0x50];
    s32 unk50;
};

/**
 * @brief Return the word at offset 0x50.
 * @param object Receiver.
 * @return Stored word.
 */
extern "C" s32 func_002A5510(const FieldWord002A5510* object)
{
    return object->unk50;
}

/**
 * @brief Store the byte state at offset 0x55.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5520(FieldObject158240* object, u8 value)
{
    object->unk55 = value;
}

/**
 * @brief Store the floating-point value at offset 0x3C.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5530(FieldObject158240* object, float value)
{
    object->unk3C = value;
}

/**
 * @brief Store the byte state at offset 0x54.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5540(FieldObject158240* object, u8 value)
{
    object->unk54 = value;
}

/**
 * @brief Store the floating-point value at offset 0x40.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A5550(FieldObject158240* object, float value)
{
    object->unk40 = value;
}

/**
 * @brief Bind the resource bytes and records and set the mode from byte zero.
 * @param object Receiver to update.
 * @param header Resource header bytes.
 * @param records Resource records to bind.
 */
void func_002A5560(FieldObject158240* object, u8* header, FieldResourceRecord273720* records)
{
    object->unkA0 = header;
    object->unkA4 = records;

    if (*object->unkA0 == 1)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

/**
 * @brief Clear the words at offsets 0xA0 and 0xA4 and store whether the flag is set.
 * @param object Receiver.
 * @param flag Nonzero to set the byte at offset 0x57.
 */
extern "C" void func_002A55A0(FieldReset29F0C0* object, s32 flag)
{
    object->unkA0 = 0;
    object->unkA4 = 0;

    if (flag)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

/**
 * @brief Store the floating-point value at offset 0x38.
 * @param object Object to update.
 * @param value Value to store.
 */
void func_002A55D0(FieldObject158240* object, float value)
{
    object->unk38 = value;
}

void func_002A55E0(void* object)
{
}

s32 func_002A55F0(void* object)
{
    return 0;
}

void func_002A5600(void* object)
{
}

s32 func_002A5610(void* object)
{
    return 0;
}

/**
 * @brief Get an indexed primary array element.
 * @param object Object owning the array.
 * @param index Signed element index.
 * @return Address of the indexed element.
 */
FieldClass1589F8* func_002A5620(FieldClass158DD0* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Get an element from a secondary array row.
 * @param object Object owning the array.
 * @param row Signed primary element index.
 * @param column Signed index within its secondary row.
 * @return Address of the indexed secondary element.
 */
FieldObject154E60* func_002A5640(FieldClass158DD0* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

/**
 * @brief Get the associated bitset object.
 * @param object Object to query.
 * @return Stored value.
 */
FieldBitset154E80* func_002A5660(FieldClass158DD0* object)
{
    return object->unk1C;
}

/**
 * @brief Get the first signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5670(FieldClass158DD0* object)
{
    return object->unk0C;
}

/**
 * @brief Get the second signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5680(FieldClass158DD0* object)
{
    return object->unk10;
}

/**
 * @brief Report supported operation flags.
 * @param object Object to query.
 * @return Supported flags.
 */
u32 func_002A5690(FieldClass158DD0* object)
{
    return 0x3F;
}

/**
 * @brief Test whether the primary array is present.
 * @param object Object to query.
 * @return Whether the array is present.
 */
bool func_002A56A0(FieldClass158DD0* object)
{
    return object->unk14 != 0;
}

FieldClass158D00::FieldClass158D00()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

/**
 * @brief Get an indexed primary array element.
 * @param object Object owning the array.
 * @param index Signed element index.
 * @return Address of the indexed element.
 */
FieldClass158A18* func_002A5710(FieldClass158D00* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Get an element from a secondary array row.
 * @param object Object owning the array.
 * @param row Signed primary element index.
 * @param column Signed index within its secondary row.
 * @return Address of the indexed secondary element.
 */
FieldObject154E60* func_002A5730(FieldClass158D00* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

/**
 * @brief Get the associated bitset object.
 * @param object Object to query.
 * @return Stored value.
 */
FieldBitset154E80* func_002A5750(FieldClass158D00* object)
{
    return object->unk1C;
}

/**
 * @brief Get the first signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5760(FieldClass158D00* object)
{
    return object->unk0C;
}

/**
 * @brief Get the second signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5770(FieldClass158D00* object)
{
    return object->unk10;
}

/**
 * @brief Report supported operation flags.
 * @param object Object to query.
 * @return Supported flags.
 */
u32 func_002A5780(FieldClass158D00* object)
{
    return 0x2F;
}

/**
 * @brief Test whether the primary array is present.
 * @param object Object to query.
 * @return Whether the array is present.
 */
bool func_002A5790(FieldClass158D00* object)
{
    return object->unk14 != 0;
}

FieldClass158C30::FieldClass158C30()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

/**
 * @brief Get an indexed primary array element.
 * @param object Object owning the array.
 * @param index Signed element index.
 * @return Address of the indexed element.
 */
FieldClass158A38* func_002A5800(FieldClass158C30* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Get an element from a secondary array row.
 * @param object Object owning the array.
 * @param row Signed primary element index.
 * @param column Signed index within its secondary row.
 * @return Address of the indexed secondary element.
 */
FieldObject154E60* func_002A5820(FieldClass158C30* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

/**
 * @brief Get the associated bitset object.
 * @param object Object to query.
 * @return Stored value.
 */
FieldBitset154E80* func_002A5840(FieldClass158C30* object)
{
    return object->unk1C;
}

/**
 * @brief Get the first signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5850(FieldClass158C30* object)
{
    return object->unk0C;
}

/**
 * @brief Get the second signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5860(FieldClass158C30* object)
{
    return object->unk10;
}

/**
 * @brief Report supported operation flags.
 * @param object Object to query.
 * @return Supported flags.
 */
u32 func_002A5870(FieldClass158C30* object)
{
    return 0x27;
}

/**
 * @brief Test whether the primary array is present.
 * @param object Object to query.
 * @return Whether the array is present.
 */
bool func_002A5880(FieldClass158C30* object)
{
    return object->unk14 != 0;
}

FieldClass158B60::FieldClass158B60()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

/**
 * @brief Get an indexed primary array element.
 * @param object Object to query.
 * @param index Signed element index.
 * @return Address of the indexed element.
 */
FieldClass158A58* func_002A58F0(FieldClass158B60* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Get an element from a secondary array row.
 * @param object Object owning the array.
 * @param row Signed primary element index.
 * @param column Signed index within its secondary row.
 * @return Address of the indexed secondary element.
 */
FieldObject154E60* func_002A5910(FieldClass158B60* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

/**
 * @brief Get the associated bitset object.
 * @param object Object to query.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002A5930(FieldClass158B60* object)
{
    return object->unk1C;
}

/**
 * @brief Get the first signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5940(FieldClass158B60* object)
{
    return object->unk0C;
}

/**
 * @brief Get the second signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5950(FieldClass158B60* object)
{
    return object->unk10;
}

/**
 * @brief Report supported operation flags.
 * @param object Object to query.
 * @return Supported flags.
 */
u32 func_002A5960(FieldClass158B60* object)
{
    return 0x23;
}

/**
 * @brief Test whether the primary array is present.
 * @param object Object to query.
 * @return Whether the array is present.
 */
bool func_002A5970(FieldClass158B60* object)
{
    return object->unk14 != 0;
}

FieldClass158A90::FieldClass158A90()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

/**
 * @brief Get an indexed primary array element.
 * @param object Object to query.
 * @param index Signed element index.
 * @return Address of the indexed element.
 */
FieldClass158A78* func_002A59E0(FieldClass158A90* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Get an element from a secondary array row.
 * @param object Object owning the array.
 * @param row Signed primary element index.
 * @param column Signed index within its secondary row.
 * @return Address of the indexed secondary element.
 */
FieldObject154E60* func_002A5A00(FieldClass158A90* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

/**
 * @brief Get the associated bitset object.
 * @param object Object to query.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002A5A20(FieldClass158A90* object)
{
    return object->unk1C;
}

/**
 * @brief Get the first signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5A30(FieldClass158A90* object)
{
    return object->unk0C;
}

/**
 * @brief Get the second signed dimension.
 * @param object Object to query.
 * @return Stored value.
 */
s32 func_002A5A40(FieldClass158A90* object)
{
    return object->unk10;
}

/**
 * @brief Report supported operation flags.
 * @param object Object to query.
 * @return Supported flags.
 */
u32 func_002A5A50(FieldClass158A90* object)
{
    return 0x21;
}

/**
 * @brief Test whether the primary array is present.
 * @param object Object to query.
 * @return Whether the array is present.
 */
bool func_002A5A60(FieldClass158A90* object)
{
    return object->unk14 != 0;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002A5A70(FieldClass158A90* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass158A78[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass158A78::FieldClass158A78()
{
}

FieldClass158A78::~FieldClass158A78()
{
}

FieldClass158A90::~FieldClass158A90()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002A6170(FieldClass158B60* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass158A58[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass158A58::FieldClass158A58()
{
}

FieldClass158A58::~FieldClass158A58()
{
}

FieldClass158B60::~FieldClass158B60()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002A6910(FieldClass158C30* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass158A38[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass158A38::FieldClass158A38()
{
}

FieldClass158A38::~FieldClass158A38()
{
}

FieldClass158C30::~FieldClass158C30()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002A70D0(FieldClass158D00* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass158A18[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass158A18::FieldClass158A18()
{
}

FieldClass158A18::~FieldClass158A18()
{
}

FieldClass158D00::~FieldClass158D00()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002A78C0(FieldClass158DD0* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1589F8[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1589F8::FieldClass1589F8()
{
}

FieldClass1589F8::~FieldClass1589F8()
{
}

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void func_002A8000(FieldClass158720* object, const FieldClass158720* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->unk48 = other->unk48;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->unk4E = other->unk4E;
    object->unk4F = other->unk4F;
    object->unk50 = other->unk50;
    object->unk54 = other->unk54;
    object->unk55 = other->unk55;
    object->unk3C = other->unk3C;
    object->unkA0 = other->unkA0;
    object->unkA4 = other->unkA4;
}

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
 */
extern "C" void func_002A80D0(GridOwner00481B90* object, s32 capacity, GridOutputRecord* output, s32 preserve_row_vector)
{
    s32 columns = object->unk10;
    s32 index = object->unk2C;
    s32 cells = object->unk0C;
    u64* words = object->unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (object->skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;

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

                state = grid_cell_motion_00481B90(&object->unk14[index]);
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameVector* previous;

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

                state = grid_cell_motion_00481B90(&object->unk14[index]);
                previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                previous->components.frame_index = 0;
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->unk30;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameState* frame;
                s32 frame_index;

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

                state = grid_cell_motion_00481B90(&object->unk14[index]);
                frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                            case 0:
                                frame_index = 0;
                                break;
                            case 1:
                                frame->reverse = 1;
                                frame_index--;
                                break;
                            case 2:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameState* frame;
                GridFrameVector* previous;
                s32 frame_index;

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

                state = grid_cell_motion_00481B90(&object->unk14[index]);
                frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                previous->components.frame_index = frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                            case 0:
                                frame_index = 0;
                                break;
                            case 1:
                                frame->reverse = 1;
                                frame_index--;
                                break;
                            case 2:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
}

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void func_002A87F0(FieldClass158170* object, const FieldClass158170* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->unkA0 = other->unkA0;
    object->unkA4 = other->unkA4;
}

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
 */
extern "C" void func_002A88C0(GridOwner00488110* object, s32 capacity, GridOutputRecord* output, s32 preserve_row_vector)
{
    s32 columns = object->unk10;
    s32 index = object->unk2C;
    s32 cells = object->unk0C;
    u64* words = object->unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (object->skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;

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

                state = grid_cell_motion_00488110(&object->unk14[index]);
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameVector* previous;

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

                state = grid_cell_motion_00488110(&object->unk14[index]);
                previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                previous->components.frame_index = 0;
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->unk30;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameState* frame;
                s32 frame_index;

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

                state = grid_cell_motion_00488110(&object->unk14[index]);
                frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                            case 0:
                                frame_index = 0;
                                break;
                            case 1:
                                frame->reverse = 1;
                                frame_index--;
                                break;
                            case 2:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameState* frame;
                GridFrameVector* previous;
                s32 frame_index;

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

                state = grid_cell_motion_00488110(&object->unk14[index]);
                frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                previous->components.frame_index = frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                            case 0:
                                frame_index = 0;
                                break;
                            case 1:
                                frame->reverse = 1;
                                frame_index--;
                                break;
                            case 2:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
}

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void func_002A8FE0(FieldClass157E30* object, const FieldClass157E30* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->unkA0 = other->unkA0;
    object->unkA4 = other->unkA4;
}

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
 */
extern "C" void func_002A90B0(LibGridReceiver48E550* object, s32 capacity, LibGridOutputRecord* output, s32 preserve_row_vector)
{
    s32 columns = object->columns;
    s32 index = object->index;
    s32 cells = object->cell_count;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (object->skip_frame_playback != 0)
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

                LibGridFrameMotion* state = &object->cells[index];

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&object->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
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

                LibGridFrameMotion* state = &object->cells[index];

                LibGridFrameVector* previous = &object->rows[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                previous->components.frame_index = 0;
                index++;
                ee_prefetch(&object->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->unk30;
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

                LibGridFrameMotion* state = &object->cells[index];

                LibGridFrameState* frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    lib_clear_grid_cell_bit(object->active, index);
                    index++;
                    continue;
                }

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
                        case LIB_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;
                        case LIB_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;
                        case LIB_GRID_FRAME_HOLD_LAST:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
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

                LibGridFrameMotion* state = &object->cells[index];

                LibGridFrameState* frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    lib_clear_grid_cell_bit(object->active, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;

                s32 frame_index = frame->frame_index;
                LibGridFrameVector* previous = &object->rows[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                previous->components.frame_index = frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case LIB_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;
                        case LIB_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;
                        case LIB_GRID_FRAME_HOLD_LAST:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
}

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void func_002A9810(FieldClass157AF0* object, const FieldClass157AF0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->unkA0 = other->unkA0;
    object->unkA4 = other->unkA4;
}

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
 */
extern "C" void func_002A98E0(GridOwner00494BB0* object, s32 capacity, GridOutputRecord* output, s32 preserve_row_vector)
{
    s32 columns = object->unk10;
    s32 index = object->unk2C;
    s32 cells = object->unk0C;
    u64* words = object->unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (object->skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;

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

                state = grid_cell_motion_00494BB0(&object->unk14[index]);
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameVector* previous;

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

                state = grid_cell_motion_00494BB0(&object->unk14[index]);
                previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                previous->components.frame_index = 0;
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->unk30;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameState* frame;
                s32 frame_index;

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

                state = grid_cell_motion_00494BB0(&object->unk14[index]);
                frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                            case 0:
                                frame_index = 0;
                                break;
                            case 1:
                                frame->reverse = 1;
                                frame_index--;
                                break;
                            case 2:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                GridFrameMotion* state;
                GridFrameState* frame;
                GridFrameVector* previous;
                s32 frame_index;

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

                state = grid_cell_motion_00494BB0(&object->unk14[index]);
                frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                previous->components.frame_index = frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                            case 0:
                                frame_index = 0;
                                break;
                            case 1:
                                frame->reverse = 1;
                                frame_index--;
                                break;
                            case 2:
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
}

/**
 * @brief Copy the active 0x60-byte sources' position and attributes into an output batch, growing the vf26/vf27 bounds.
 * @param object Receiver; its index moves past every source looked at.
 * @param capacity Output budget, counted in steps of the receiver's sample count.
 * @param output Output records, one per sample.
 * @return Entries used.
 */
extern "C" s32 func_002AA000(LibHistoryReceiver43EA10* object, s32 capacity, LibHistoryOutput30* output)
{
    s32 processed = 0;

    while (processed < capacity && object->index < object->limit)
    {
        if (!history_source_active(object->mask, object->index))
        {
            object->index++;
            continue;
        }

        LibHistorySource60* source = &((LibHistorySource60*)object->source)[object->index];
        output->position = source->position;
        vu0_load_vf1(&output->position);
        output->attributes.raw = *(const unsigned __int128*)source->attributes.data();
        vu0_extend_bounds_vf1();
        object->index++;
        output += object->samples;
        processed += object->samples;
    }

    return processed;
}

/**
 * @brief Copy the active 0x60-byte sources' position and attributes, with the receiver's unk28 as the control w, into an output batch.
 * @param object Receiver; its index moves past every source looked at.
 * @param capacity Output budget, counted in steps of the receiver's sample count.
 * @param output Output records, one per sample.
 * @return Entries used.
 */
extern "C" s32 func_002AA0D0(LibHistoryReceiver43EA10* object, s32 capacity, LibHistoryOutput30* output)
{
    s32 processed = 0;

    while (processed < capacity && object->index < object->limit)
    {
        if (!history_source_active(object->mask, object->index))
        {
            object->index++;
            continue;
        }

        LibHistorySource60* source = &((LibHistorySource60*)object->source)[object->index];
        output->position = source->position;
        vu0_load_vf1(&output->position);
        output->attributes.raw = *(const unsigned __int128*)source->attributes.data();
        vu0_extend_bounds_vf1();
        output->control.value[3] = object->unk28.value;
        output += object->samples;
        object->index++;
        processed += object->samples;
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
extern "C" s32 func_002AA1A0(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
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
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = object->unk38 != 1.0f ? true : false;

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

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass158170*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_motion_travel_length(travel, position, velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass158170*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass158170*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_motion(travel, position, velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass158170*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldClass158170*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
extern "C" s32 func_002AA6F0(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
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
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->unk38 != 1.0f ? true : false;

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

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_color_state_travel_length(travel, position, velocity, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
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
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldClass157E30*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
extern "C" s32 func_002AAD70(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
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
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->unk38 != 1.0f ? true : false;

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

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157AF0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157AF0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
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
                        reinterpret_cast<FieldClass157AF0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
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
                        reinterpret_cast<FieldClass157AF0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157AF0*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first_point[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldClass157AF0*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
 *        LibClass175900 (vtable slot 0xB4, also inherited by LibClass175830).
 * @param object Grid to update.
 * @param other Grid to copy.
 */
extern "C" void func_002AB570(LibGridEmitterB0* object, const LibGridEmitterB0* other)
{
    object->cell_count = other->cell_count;
    object->columns = other->columns;
    object->resize(object->cell_count, object->columns);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->frame_header = other->frame_header;
    object->frame_records = other->frame_records;
    object->unkb0 = other->unkb0;
    object->unkb4 = other->unkb4;
}

/**
 * @brief Add up the force a grid's force field gives at a point.
 * @param force Force field.
 * @param point Point.
 * @param velocity Velocity at the point.
 * @param result Receives the force.
 */
extern "C" void func_004348E0(void* force, const LibVector4* point, const LibVector4* velocity, LibVector4* result);

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (force field, colliders, trails) into draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_002AB650(LibGridEmitterB0* object, s32 capacity, LibGridParticleOutput20* output)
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
    float limit = object->unk30;
    bool trail = object->unk38 != 1.0f ? true : false;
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

        if (object->unkb0 && static_cast<u8*>(object->unkb0)[0x20])
        {
            func_004348E0(object->unkb0, (LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (object->unkb4)
        {
            vu0_particle_store_velocity(velocity);

            if (func_0043CBF0(static_cast<LibColliderList*>(object->unkb4), (LibVector4*)position, (LibVector4*)output,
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

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_state_travel_length(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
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
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, &cell->color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        reinterpret_cast<FieldClass157E30*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldClass157E30*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
extern "C" void func_002ABD90(LibGridEmitterB0* object, LibTransform* source)
{
    object->index = 0;
    object->unk60.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    object->unk70.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    object->unk80.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    object->unk90.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->unkb4)
    {
        func_43CCE0(static_cast<LibColliderList*>(object->unkb4), source);
    }

    if (object->unkb0)
    {
        func_4349D0(object->unkb0, source);
        vu0_load_grid_force(static_cast<u8*>(object->unkb0) + 0x10);
    }
    else
    {
        vu0_clear_grid_force();
    }

    vu0_clear_grid_vf10();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/**
 * @brief Copy another grid's size, emission settings and storage settings: FieldClass158930's settings copy (vtable
 *        slot 0xB4).
 * @param object Grid to update.
 * @param other Grid to copy.
 */
extern "C" void func_002ABE80(FieldClass158930* object, const FieldClass158930* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->frame_header = other->frame_header;
    object->frame_records = other->frame_records;
    object->unkB8 = other->unkB8;
    object->unkBC = other->unkBC;
    object->unkC0 = other->unkC0;
    object->unkC4 = other->unkC4;
    object->unkC8 = other->unkC8;
    // TODO: As in Lib's copy, the copy marks its own storage borrowed by storing the same pointers back.
    u8* first = object->unkB0;
    FieldVec4B* second = object->unkB4;
    object->unkC9 = 1;
    object->unkB0 = first;
    object->unkB4 = second;
    object->unkC4 = 0;
}

/**
 * @brief Run each live particle's script and step it (force field, colliders, swirl, color jitter, trails) into
 *        draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_002ABF90(LibClass174120* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    LibVector4 scratch;
    LibVector4 corrected;
    s32 index = object->unk2c;
    s32 columns = object->unk10;
    u64* words = object->unk1c->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->unk0c;
    float limit = object->unk30;
    bool trail = object->unk38 != 0.0f ? true : false;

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

        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        u8 stop_on_hit = 0;
        LibGridCell170* element = &object->unk14[index];
        LibGridParticleCell* cell = reinterpret_cast<LibGridParticleCell*>(element);
        void* acceleration = &cell->acceleration;
        void* position = &cell->position;
        s32 state = 0;
        void* velocity = &cell->velocity;
        void* travel = &cell->travel;
        void* color = &cell->color;

        while (state != 2)
        {
            s32 wait = cell->wait_mode;

            if (wait == 0)
            {
                s32 pc = cell->script_pc;

                while (state == 0)
                {
                    LibClass173490Entry* arg = &object->unkb4[pc];

                    switch (object->unkb0[pc])
                    {
                    case 1:
                        cell->velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 2:
                        cell->acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 3:
                        cell->angle_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 4:
                        cell->angle_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 5:
                        cell->radius_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 6:
                        cell->radius_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 7:
                        cell->acceleration.floats[0] = arg->x * cell->velocity.floats[0];
                        cell->acceleration.floats[1] = arg->y * cell->velocity.floats[1];
                        cell->acceleration.floats[2] = arg->z * cell->velocity.floats[2];
                        break;
                    case 8:
                        cell->angle_acceleration.floats[0] = arg->x * cell->angle_velocity.floats[0];
                        cell->angle_acceleration.floats[1] = arg->y * cell->angle_velocity.floats[1];
                        cell->angle_acceleration.floats[2] = arg->z * cell->angle_velocity.floats[2];
                        break;
                    case 9:
                        cell->radius_acceleration.floats[0] = arg->x * cell->radius_velocity.floats[0];
                        cell->radius_acceleration.floats[1] = arg->y * cell->radius_velocity.floats[1];
                        cell->radius_acceleration.floats[2] = arg->z * cell->radius_velocity.floats[2];
                        break;
                    case 10:
                        cell->flags |= 2;
                        break;
                    case 11:
                        cell->flags &= ~2;
                        break;
                    case 12:
                        cell->color_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 13:
                        cell->color_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 14:
                        cell->color_acceleration.floats[0] = arg->x * cell->color_velocity.floats[0];
                        cell->color_acceleration.floats[1] = arg->y * cell->color_velocity.floats[1];
                        cell->color_acceleration.floats[2] = arg->z * cell->color_velocity.floats[2];
                        cell->color_acceleration.floats[3] = arg->w * cell->color_velocity.floats[3];
                        break;
                    case 15:
                        cell->color_mode = 0;
                        break;
                    case 16:
                        cell->color_mode = 1;
                        cell->unkf0.packed = *(unsigned __int128*)arg;
                        break;
                    case 17:
                        cell->color_mode = 2;
                        cell->unkf0.packed = *(unsigned __int128*)arg;
                        break;
                    case 18:
                    {
                        cell->color_mode = 2;
                        cell->unk100.packed = *(unsigned __int128*)arg;
                        lib_grid_clear_vector(&cell->unk110);
                        lib_grid_clear_vector(&cell->unk120);
                        break;
                    }
                    case 19:
                        state = 2;
                        break;
                    case 20:
                        state = 1;
                        cell->wait_mode = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 21:
                        cell->wait_mode = 2;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 22:
                        state = 1;
                        cell->wait_mode = 3;
                        break;
                    case 23:
                        state = 1;
                        cell->wait_mode = 4;
                        break;
                    case 24:
                        cell->wait_mode = 5;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 25:
                        state = 1;
                        cell->wait_mode = 6;
                        break;
                    case 26:
                        state = 1;
                        cell->wait_mode = 7;
                        break;
                    case 27:
                        cell->wait_mode = 8;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 28:
                        cell->wait_mode = 9;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 29:
                        if (object->unk48)
                        {
                            object->unk4f = (s32)arg->w;
                            reinterpret_cast<FieldClass158860*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity,
                                          (LibVector4*)acceleration, (LibVector4*)color);
                        }

                        break;
                    case 30:
                        static_cast<LibGridFrameMotion*>(element)->rate.floats[0] = arg->w;
                        break;
                    case 31:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(element);
                        motion->rate.floats[1] = arg->x;
                        motion->rate.floats[2] = arg->y;
                        break;
                    }
                    case 32:
                    {
                        LibGridVector4* target = &cell->velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 33:
                    {
                        LibGridVector4* target = &cell->acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 34:
                    {
                        LibGridVector4* target = &cell->angle_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 35:
                    {
                        LibGridVector4* target = &cell->angle_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 36:
                    {
                        LibGridVector4* target = &cell->radius_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 37:
                    {
                        LibGridVector4* target = &cell->radius_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 38:
                    {
                        LibGridVector4* target = &cell->color_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->floats[3] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case 39:
                    {
                        LibGridVector4* target = &cell->color_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->floats[3] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case 40:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(element);
                        LibGridVector4* target = &motion->rate;
                        target->floats[0] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case 41:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(element);
                        LibGridVector4* target = &motion->rate;
                        target->floats[1] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[2] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        break;
                    }
                    }

                    if (state == 2)
                    {
                        object->unk1c->clear_bit(index);
                    }
                    else
                    {
                        pc++;
                    }
                }

                cell->script_pc = pc;
            }
            else
            {
                state = 0;

                if (!(reinterpret_cast<float*>(travel)[3] < limit))
                {
                    wait = 0;
                }

                switch (wait)
                {
                case 1:
                {
                    float value = cell->wait_value;

                    if (!(reinterpret_cast<float*>(travel)[3] < value))
                    {
                        wait = 0;
                    }

                    break;
                }
                case 2:
                {
                    LibVector4 length;
                    vu0_particle_load_travel(travel);
                    vu0_particle_squared_travel();
                    vu0_particle_store_squared_travel(&length);

                    if (!(length.x < cell->wait_value))
                    {
                        wait = 0;
                    }

                    break;
                }
                case 3:
                    if (reinterpret_cast<float*>(color)[3] < 1.0f)
                    {
                        wait = 0;
                    }

                    break;
                case 4:
                    if (reinterpret_cast<float*>(color)[0] < 1.0f && reinterpret_cast<float*>(color)[1] < 1.0f &&
                        reinterpret_cast<float*>(color)[2] < 1.0f)
                    {
                        wait = 0;
                    }

                    break;
                case 5:
                    if (reinterpret_cast<s32*>(position)[3] > (s32)cell->wait_value)
                    {
                        wait = 0;
                    }

                    break;
                case 6:
                    stop_on_hit = 1;
                    break;
                case 7:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, object->unk60, &local);

                    if (D_001B654C->height(&local, 0) <= local.y)
                    {
                        wait = 0;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case 8:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, object->unk60, &local);

                    if (!(local.y < cell->wait_value))
                    {
                        wait = 0;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case 9:
                    if (D_001B6540 && D_001B6540->collide(object->unk60, reinterpret_cast<const LibVector4*>(position), lib_grid_particle_color(cell), travel, limit))
                    {
                        wait = 0;
                    }

                    break;
                }

                if (wait != 0)
                {
                    break;
                }

                cell->wait_mode = 0;
            }
        }

        if (object->unkc8)
        {
            LibGridVector4* radius = &cell->radius;
            LibGridVector4* angle = &cell->angle;
            vu0_particle_load_radius(radius);
            vu0_particle_load_angle(angle);
            LibGridVector4* radius_velocity = &cell->radius_velocity;
            vu0_particle_load_radius_velocity(radius_velocity);
            LibGridVector4* angle_velocity = &cell->angle_velocity;
            vu0_particle_load_angle_velocity(angle_velocity);
            LibGridVector4* swirl = &cell->swirl;
            vu0_particle_swirl_advance(&cell->velocity);
            vu0_particle_store_radius(radius);
            vu0_particle_store_angle(angle);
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
            vu0_particle_load_swirl_delta(&delta);
            vu0_particle_load_radius_velocity(radius_velocity);
            vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
            vu0_particle_load_angle_velocity(angle_velocity);
            vu0_particle_load_angle_acceleration(&cell->angle_acceleration);
            vu0_particle_swirl_accelerate();
            vu0_particle_store_radius_velocity(radius_velocity);
            vu0_particle_store_angle_velocity(angle_velocity);
        }
        else
        {
            vu0_particle_clear_swirl_delta();
        }

        s32 mode = cell->color_mode;

        if (mode)
        {
            LibGridVector4* range = &cell->unkf0;

            if (mode == 1)
            {
                LibVector4 offset;
                offset.x = range->floats[0] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[0];
                offset.y = range->floats[1] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[1];
                offset.z = range->floats[2] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[2];
                offset.w = range->floats[3] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[3];
                vu0_particle_load_color_offset(&offset);
            }
            else
            {
                LibVector4 rotation;
                LibVector4 saved;
                LibGridVector4* base = &cell->unk100;
                LibGridVector4* angles = &cell->unk120;
                vu0_particle_load_spin_angles(angles);
                vu0_particle_save_swirl_delta(&saved);
                func_004CA090((FieldVec4A*)&rotation, angles->floats[0], angles->floats[1], angles->floats[2]);
                rotation.w = lib_sine_degree9(angles->floats[3]);
                vu0_particle_load_swirl_delta(&saved);
                vu0_particle_clear_script_force();
                vu0_particle_load_spin_rate(range);
                vu0_particle_load_spin_rotation(&rotation);
                vu0_particle_load_spin_offset(base);
                LibGridVector4* rotated = &cell->unk110;
                vu0_particle_load_spin_previous(rotated);
                vu0_particle_spin();
                vu0_particle_store_spin_angles(angles);
                vu0_particle_store_spin_offset(rotated);
            }
        }
        else
        {
            vu0_particle_clear_color_offset();
        }

        vu0_particle_load_position(position);
        vu0_particle_load_velocity(velocity);
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_load_travel(travel);
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (object->unkb8 && static_cast<u8*>(object->unkb8)[0x20])
        {
            func_004348E0(object->unkb8, (LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_script_force(&scratch);
        }

        vu0_particle_step_scripted(color_acceleration);
        vu0_particle_store_position(output);

        if (object->unkbc)
        {
            vu0_particle_store_velocity(velocity);

            if (func_0043CBF0(static_cast<LibColliderList*>(object->unkbc), (LibVector4*)position, (LibVector4*)output,
                              (LibVector4*)velocity, &scratch, &corrected))
            {
                if (stop_on_hit)
                {
                    cell->wait_mode = 0;
                }

                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.packed = *(unsigned __int128*)&corrected;
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        vu0_particle_store_travel(travel);
        vu0_particle_store_position(position);
        vu0_particle_store_velocity(velocity);
        vu0_particle_store_acceleration(acceleration);
        vu0_particle_store_color(color);
        vu0_particle_store_color_velocity(color_velocity);

        if (trail)
        {
            vu0_particle_load_position(output);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&output[i]);
            }
        }

        if (object->unk50 && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldClass158860*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        output += columns;
        consumed += columns;
        index++;
    }

    object->unk2c = index;
    return consumed;
}

/**
 * @brief Set up a grid's particle pass: restart its index, copy the source's transposed matrix, refresh its colliders
 *        and force field (vf18 from the force, else zero), and load the pass constants (vf17, the frame delta in vf5,
 *        vf30 and the 255 colour limit in vf29). Vtable slot 0x0C of LibClass174120 and LibClass173F80.
 * @param object Grid.
 * @param source Transform the grid is attached to.
 */
extern "C" void func_002AD4E0(LibClass174120* object, LibTransform* source)
{
    object->unk2c = 0;
    *(unsigned __int128*)&object->unk60[0] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    *(unsigned __int128*)&object->unk60[1] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    *(unsigned __int128*)&object->unk60[2] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    *(unsigned __int128*)&object->unk60[3] = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->unkbc)
    {
        func_43CCE0(static_cast<LibColliderList*>(object->unkbc), source);
    }

    if (object->unkb8)
    {
        func_4349D0(object->unkb8, source);
        vu0_load_grid_force_vf18(static_cast<u8*>(object->unkb8) + 0x10);
    }
    else
    {
        vu0_clear_grid_force_vf18();
    }

    vu0_clear_grid_vf17();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

FieldClass158930::~FieldClass158930()
{
    if (!unkC9)
    {
        delete[] unkB0;
        delete[] unkB4;
    }
}

/** @brief Start with no storage. */
FieldClass158930::FieldClass158930()
{
    unkC8 = 0;
    unkC9 = 0;
    unkB8 = 0;
    unkBC = 0;
    unkB0 = 0;
    unkB4 = 0;
}

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void func_002AD760(FieldClass158860* object, const FieldClass158860* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->frame_header = other->frame_header;
    object->frame_records = other->frame_records;
}

/**
 * @brief Clear the index and copy four aligned values from the source.
 * @param object Receiver to update.
 * @param source Source of the four aligned values.
 */
void func_002AD830(FieldObject158860* object, const FieldVectorSource150* source)
{
    object->unk2C = 0;
    object->transform_rows[0] = source->unk150;
    object->transform_rows[1] = source->unk160;
    object->transform_rows[2] = source->unk170;
    object->transform_rows[3] = source->unk180;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002AD860(FieldClass158A90* object, const FieldClass158A90* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002AD8A0(FieldClass158B60* object, const FieldClass158B60* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002AD8E0(FieldClass158C30* object, const FieldClass158C30* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002AD920(FieldClass158D00* object, const FieldClass158D00* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Clear four trailing cell bytes and prepare the associated row.
 * @param object Grid owning the row.
 * @param cell Cell whose trailing bytes are cleared.
 * @param row First secondary element of the row.
 * @param index Value passed through to the row handler.
 * @param position_step Displacement subtracted per row element.
 * @param angle_pair Optional angle pair used by the row handler.
 * @param axis_radii Initial per-axis radii used with the angle pair.
 * @param angle_step Per-row change to the angle pair.
 * @param radius_step Change subtracted from the radii per row element.
 */
void field_prepare_cell_row(FieldClass158860* object, FieldClass1589F8* cell, FieldClass154E60* row, s32 index,
                            const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                            const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    cell->unk130 = 0;
    cell->unk132 = 0;
    cell->unk131 = 0;
    cell->unk133 = 0;
    object->position_secondary_row(cell, row, index, position_step, angle_pair, axis_radii, angle_step, radius_step);
}

/**
 * @brief Clear four trailing cell bytes and prepare the row using a vector.
 * @param object Grid owning the row.
 * @param cell Cell whose trailing bytes are cleared.
 * @param row First secondary element of the row.
 * @param index Value passed through to the row handler.
 * @param source Vector supplied to the row handler.
 */
void field_prepare_cell_row_from_vector(FieldClass158860* object, FieldClass1589F8* cell, FieldClass154E60* row, s32 index, const FieldVector4* source)
{
    cell->unk130 = 0;
    cell->unk132 = 0;
    cell->unk131 = 0;
    cell->unk133 = 0;
    field_fill_secondary_row(object, cell, row, index, source);
}

void func_002AD9C0(void* object)
{
}

/**
 * @brief Report the default enabled callback state.
 * @param object Object to query.
 * @return Always true.
 */
bool func_002AD9D0(FieldObject158860* object)
{
    return true;
}

/**
 * @brief Position a secondary row using optional linear and angular steps.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First secondary element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void FieldClass158860::position_secondary_row(FieldClass1589F8* cell, FieldClass154E60* row, s32 index,
                                              const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                              const FieldVector4* angle_step, const FieldVector4* radius_step)
{
    if (secondary_emitter != 0)
    {
        cell->unk3C = unk3C;
    }

    bool copy_secondary_vector = false;

    if (unk4D != 1 && unk4D != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const FieldClass1589F8* source_cell = cell;
            FieldVector4 position;
            FieldVector4 radii;
            FieldVector4 angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = unk10 - 1;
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
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = unk10 - 1;
            FieldVector4 position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of secondary elements from a cell (or an explicit vector).
 * @param object Grid owning the row.
 * @param cell Cell whose vectors are copied.
 * @param row First secondary element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's.
 */
void field_fill_secondary_row(FieldClass158860* object, FieldClass1589F8* cell, FieldClass154E60* row, s32 index, const FieldVector4* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3C = object->unk3C;
    }

    bool blend = false;

    if (object->unk4D != 1 && object->unk4D != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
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
void FieldClass158860::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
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
void FieldClass158860::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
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
        first_offset->w = unk3C;
    }
}

/**
 * @brief Clear an active cell bit.
 * @param object Bit set owning the storage.
 * @param index Unsigned cell index.
 */
static inline void field_clear_grid_cell_bit(FieldBitset154E80* object, u32 index)
{
    u32 word_index = index >> 6;
    u64 keep_mask = ~((u64)1 << (index & 63));
    object->unk08[word_index] &= keep_mask;
}

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
 */
void field_update_grid_frame_vectors(FieldClass158860* object, s32 capacity, FieldGridOutputRecord* output, s32 preserve_row_vector)
{
    s32 columns = object->unk10;
    s32 index = object->unk2C;
    s32 cells = object->unk0C;
    u64* words = object->unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (object->skip_frame_playback != 0)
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

                FieldGridFrameMotion* state = &object->unk14[index];

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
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

                FieldGridFrameMotion* state = &object->unk14[index];

                FieldGridFrameVector* previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                previous->components.frame_index = 0;
                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->unk30;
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

                FieldGridFrameMotion* state = &object->unk14[index];

                FieldGridFrameState* frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    field_clear_grid_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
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

                FieldGridFrameMotion* state = &object->unk14[index];

                FieldGridFrameState* frame = &state->frame;

                if (object->unk4C == 4 && boundary_limit < frame->boundary_count)
                {
                    field_clear_grid_cell_bit(object->unk1C, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;

                s32 frame_index = frame->frame_index;
                FieldGridFrameVector* previous = &object->unk20[index * (columns - 1)].unk30;

                if (preserve_row_vector == 0)
                {
                    previous->packed = state->value.packed;
                }

                previous->components.frame_index = frame_index;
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
                    frame->remaining_time += frame_seconds * object->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&object->unk14[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->frame_vector);
                output->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                output += columns;
            }
        }
    }
}

void func_002AE9A0(void* object)
{
}

s32 func_002AE9B0(void* object)
{
    return 0;
}

void func_002AE9C0(void* object)
{
}

s32 func_002AE9D0(void* object)
{
    return 0;
}
