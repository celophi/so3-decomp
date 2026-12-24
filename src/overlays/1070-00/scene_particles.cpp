#include "include_asm.h"
#include "overlays/1070-00/text_00294DA0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/particle_history.h"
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
#include "overlays/lib/grid_cells.h"
#include "overlays/lib/lights.h"
#include "overlays/1070-00/text_002A4F10.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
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

extern const char D_3357E0[];

/** Debug allocator taking the caller's source line and file name. */
void* operator new(u32 size, s32 line, const char* file);

/** The string "FldSsfHandler.cpp". */
extern const char D_335730[];

void* func_49EB30(void* object, u8 kind);

/** Debug array allocator taking the caller's source line and file name. */
void* operator new[](u32 size, s32 line, const char* file);

/** The string "progparticles.h". */
extern const char D_3358F0[];

/** The string "progparticles.h". */
extern const char D_3358E0[];

void* func_4997C0(void* object, FieldParticleDesc296870* desc);

void* func_100CA0(void* heap);

void func_452C90(void* object, s32 count, FieldScaleEntry296670* entries);

void func_4EA000(FieldQuad128* vector);

extern float D_001B66B4;

extern u8 g_fixed_frame_time_flag;

extern float D_001B66BC;

u8 func_43E360(void* object, void* context);

void func_424F20(void* object);

void func_425100(void* object);

extern void* D_001B6554;

extern u8 D_001B6560;

void func_115C20(s32 arg0, const char* file, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                            s32 arg6);

/** The string "progparticles.h". */
extern char D_3357D0[];

/**
 * @brief Advance an enabled countdown and report when it reaches zero.
 * @param delay Countdown to advance; a negative value disables it.
 * @return True when the countdown is active and has elapsed.
 */
static inline bool update_delay(float& delay)
{
    if (delay < 0.0f)
    {
        return false;
    }

    if (delay > 0.0f)
    {
        delay -= D_001B66B4;

        if (delay > 0.0f)
        {
            return false;
        }

        delay = 0.0f;
    }

    return true;
}

u8 func_00296620(void* object, void* context)
{
    float previous = D_001B66BC;
    u8 result;

    if (g_fixed_frame_time_flag)
    {
        D_001B66BC = 1.0f / 60.0f;
    }

    result = func_43E360(object, context);
    D_001B66BC = previous;
    return result;
}

/**
 * @brief Scale the size of every particle in the used groups by the object's largest scale axis.
 * @param output First particle.
 * @param capacity Number of particles to visit.
 * @param first First group index.
 * @param count Particles per group.
 * @param end Group index to stop at.
 * @param used Group bitset.
 */
void FieldEmitterScaleTrack::scale_particle_sizes(void* output, s32 capacity, s32 first, s32 count, s32 end, u64* used)
{
    if (!object)
    {
        return;
    }

    const FieldVec4A* axes = &object->scale;
    float scale;

    if (!(axes->x <= axes->y))
    {
        scale = axes->x;
    }
    else
    {
        scale = axes->y;
    }

    if (!(axes->z <= scale))
    {
        scale = axes->z;
    }

    FieldParticleOutput* particle = static_cast<FieldParticleOutput*>(output);
    u64 mask = (u64)1 << (first & 0x3F);
    s32 index = first / 64;
    u64 bits = used[index];
    used = &used[index + 1];
    s32 visited = 0;

    while (visited < capacity && first < end)
    {
        u64 bit = bits & mask;
        mask <<= 1;

        if (mask == 0)
        {
            bits = *used++;
            mask = 1;
        }

        if (!bit)
        {
            first++;
            continue;
        }

        for (s32 i = 0; i < count; i++)
        {
            particle->size.y *= scale;
            particle->size.z *= scale;
            particle++;
        }

        visited += count;
        first++;
    }
}

/** Add one particle, passing its vector by reference. */
static inline void add_particle(FieldClass1736B0* object, u8 value, const FieldVector1FAD90& data)
{
    func_00298B70(object, value, &data.raw);
}

void* func_00296870(void* object, FieldParticleDesc296870* desc)
{
    void* result = 0;

    switch (desc->unk1e)
    {
        case 0:
            switch (desc->unk1d)
            {
                case 3:
                case 5:
                case 6:
                    result = new (53, D_335730) FieldClass173230;

                    if (!result)
                    {
                        return 0;
                    }

                    break;
                case 4:
                    result = new (62, D_335730) FieldClass172FC0;

                    if (!result)
                    {
                        return 0;
                    }

                    break;
            }

            break;
        case 1:
            switch (desc->unk1d)
            {
                case 3:
                case 4:
                case 5:
                case 6:
                {
                    FieldClass172C80* particle = new (78, D_335730) FieldClass172C80;
                    result = particle;

                    if (!result)
                    {
                        return 0;
                    }

                    switch (desc->unk68)
                    {
                        case 0:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 1;
                            particle->unk30 = value;
                            break;
                        }
                        case 1:
                        {
                            float value = desc->unk98 * desc->unk98;
                            particle->unk4c = 2;
                            particle->unk30 = value;
                            break;
                        }
                        case 3:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 4;
                            particle->unk30 = value;
                            break;
                        }
                        case 4:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 5;
                            particle->unk30 = value;
                            break;
                        }
                        case 5:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 6;
                            particle->unk30 = value;
                            break;
                        }
                    }

                    break;
                }
            }

            break;
        case 2:
            switch (desc->unk1d)
            {
                case 3:
                case 4:
                case 5:
                case 6:
                {
                    FieldClass172940* particle = new (111, D_335730) FieldClass172940;
                    result = particle;

                    if (!result)
                    {
                        return 0;
                    }

                    switch (desc->unk68)
                    {
                        case 0:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 1;
                            particle->unk30 = value;
                            break;
                        }
                        case 1:
                        {
                            float value = desc->unk98 * desc->unk98;
                            particle->unk4c = 2;
                            particle->unk30 = value;
                            break;
                        }
                        case 2:
                            particle->unk4c = 3;
                            break;
                        case 3:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 4;
                            particle->unk30 = value;
                            break;
                        }
                        case 4:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 5;
                            particle->unk30 = value;
                            break;
                        }
                        case 5:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 6;
                            particle->unk30 = value;
                            break;
                        }
                    }

                    break;
                }
            }

            break;
        case 3:
            switch (desc->unk1d)
            {
                case 3:
                case 4:
                case 5:
                case 6:
                {
                    FieldClass172600* particle = new (147, D_335730) FieldClass172600;
                    result = particle;

                    if (!result)
                    {
                        return 0;
                    }

                    switch (desc->unk68)
                    {
                        case 0:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 1;
                            particle->unk30 = value;
                            break;
                        }
                        case 1:
                        {
                            float value = desc->unk98 * desc->unk98;
                            particle->unk4c = 2;
                            particle->unk30 = value;
                            break;
                        }
                        case 2:
                            particle->unk4c = 3;
                            break;
                        case 3:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 4;
                            particle->unk30 = value;
                            break;
                        }
                        case 4:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 5;
                            particle->unk30 = value;
                            break;
                        }
                        case 5:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 6;
                            particle->unk30 = value;
                            break;
                        }
                    }

                    break;
                }
            }

            break;
        case 4:
            switch (desc->unk1d)
            {
                case 3:
                case 4:
                case 5:
                case 6:
                {
                    FieldClass172390* particle = new (183, D_335730) FieldClass172390;
                    result = particle;

                    if (!result)
                    {
                        return 0;
                    }

                    switch (desc->unk68)
                    {
                        case 0:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 1;
                            particle->unk30 = value;
                            break;
                        }
                        case 1:
                        {
                            float value = desc->unk98 * desc->unk98;
                            particle->unk4c = 2;
                            particle->unk30 = value;
                            break;
                        }
                        case 2:
                            particle->unk4c = 3;
                            break;
                        case 3:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 4;
                            particle->unk30 = value;
                            break;
                        }
                        case 4:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 5;
                            particle->unk30 = value;
                            break;
                        }
                        case 5:
                        {
                            float value = desc->unk98;
                            particle->unk4c = 6;
                            particle->unk30 = value;
                            break;
                        }
                    }

                    break;
                }
            }

            break;
        case 5:
            switch (desc->unk1d)
            {
                case 3:
                case 4:
                case 5:
                case 6:
                {
                    FieldClass1722C0* particle = new (219, D_335730) FieldClass1722C0;
                    result = particle;

                    if (!result)
                    {
                        return 0;
                    }

                    {
                        float value = desc->unk98;
                        particle->unk4c = 1;
                        particle->unk30 = value;
                    }

                    if (desc->unk76)
                    {
                        particle->unkc8 = 1;
                    }

                    const FieldParticleRecord14* record = (const FieldParticleRecord14*)((const u8*)desc + desc->unk244);
                    s32 count = desc->unk240;
                    particle->unkc9 = 0;
                    particle->unkb0 = new (101, D_3358F0) u8[count];
                    particle->unkb4 = new (102, D_3358E0) FieldVector1FAD90[count];
                    particle->unkc0 = count;
                    particle->unkc4 = 0;

                    for (s32 i = 0; i < count; i++)
                    {
                        add_particle(particle, record->unk00, FieldVector1FAD90(record->unk04, record->unk08, record->unk0c, record->unk10));
                        record++;
                    }

                    break;
                }
            }

            break;
    }

    if (result)
    {
        return result;
    }

    return func_4997C0(object, desc);
}

void* func_00297A30(void* object, u8 kind)
{
    switch (kind)
    {
        case 0:
            return new (21, D_335730) FieldClass176230;
        case 0x24:
            return new (23, D_335730) FieldClass172170;
        case 0x25:
            return new (25, D_335730) FieldClass16F080;
        case 0x26:
            return new (27, D_335730) FieldClass172220;
        case 0x27:
            return new (29, D_335730) FieldClass16F1B0;
        case 0x2B:
            return new (31, D_335730) FieldClass172190;
        case 0x1B:
            return new (33, D_335730) FieldClass173580;
        case 0x2F:
            return new (35, D_335730) FieldClass179180;
    }

    return func_49EB30(object, kind);
}

FieldInitialWordPair::FieldInitialWordPair()
{
    delay = 5.0f;
    key = -1;
}

FieldClass179470::FieldClass179470()
{
    unk14 = 0;
    unk16 = 0;
    unk1a = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk30 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;
    unk1c = D_001B6554;
    unk1b = D_001B6560;
    unk0f |= 4;
}

FieldClass172190::~FieldClass172190()
{
}

void func_00297F40(FieldDelayState230* object)
{
    if (update_delay(object->delay))
    {
        func_424F20(object);
    }
}

FieldClass172220::~FieldClass172220()
{
}

void func_00298030(FieldDelayState240* object)
{
    if (update_delay(object->delay))
    {
        func_425100(object);
    }
}

FieldClass1722C0::~FieldClass1722C0()
{
}

void func_00298120(FieldScaleOwnerD0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_452C90(object, count, entries);
    func_00296670(&object->unkd0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_00298180(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002AA770(object, count, group_size);
    func_100CA0(previous);
}

FieldClass172390::~FieldClass172390()
{
}

void func_00298280(FieldScaleOwnerC0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_002AC070(object, count, entries);
    func_00296670(&object->unkc0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_002982E0(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002A97A0(object, count, group_size);
    func_100CA0(previous);
}

FieldClass172600::~FieldClass172600()
{
}

void func_002983E0(FieldScaleOwnerB0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_002AC920(object, count, entries);
    func_00296670(&object->unkb0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_00298440(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002A9F70(object, count, group_size);
    func_100CA0(previous);
}

FieldClass172940::~FieldClass172940()
{
}

void func_00298540(FieldScaleOwnerB0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_002AC070(object, count, entries);
    func_00296670(&object->unkb0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_002985A0(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002A97A0(object, count, group_size);
    func_100CA0(previous);
}

FieldClass172C80::~FieldClass172C80()
{
}

void func_002986A0(FieldScaleOwnerB0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_002AB800(object, count, entries);
    func_00296670(&object->unkb0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_00298700(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002A8FF0(object, count, group_size);
    func_100CA0(previous);
}

FieldClass172FC0::~FieldClass172FC0()
{
}

void func_00298800(FieldScaleOwnerB0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_002AAF90(object, count, entries);
    func_00296670(&object->unkb0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_00298860(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002A88E0(object, count, group_size);
    func_100CA0(previous);
}

s32 func_002988D0(FieldBytePointerA0* object)
{
    return *object->unka0 != 1;
}

FieldClass173230::~FieldClass173230()
{
}

void func_00298980(FieldScaleOwnerB0* object, s32 count, FieldScaleEntry296670* entries)
{
    func_002AAF90(object, count, entries);
    func_00296670(&object->unkb0, entries, count, object->unk2c, object->unk10, object->unk0c, object->unk1c->unk08);
}

void func_002989E0(void* object, s32 count, s32 group_size)
{
    void* previous = func_100CA0(0);
    func_002A88E0(object, count, group_size);
    func_100CA0(previous);
}

s32 func_00298A50(FieldBytePointerA0* object)
{
    return *object->unka0 != 1;
}

FieldClass173580::~FieldClass173580()
{
}

s32 func_00298AD0(void* object)
{
    return 35;
}

FieldClass1735A0::~FieldClass1735A0()
{
}

void func_00298B40(LibReceiver4A71F0* object)
{
    object->func_slot1c(17);
}

void func_00298B70(FieldClass1736B0* object, u8 value, const unsigned __int128* data)
{
    if (object->unkc4 >= object->unkc0)
    {
        func_115C20(0xC8, D_3357D0, 0x47, object->unkc0, 0, 0, 0);
        return;
    }

    object->unkb0[object->unkc4] = value;

    if (data)
    {
        object->unkb4[object->unkc4].raw = *data;
    }

    object->unkc4++;
}

void func_00298C00(void* object)
{
}

s32 func_00298C10(void* object)
{
    return 1;
}

void func_00298C20(FieldClass1736B0* object, u32 value)
{
    object->unkb8 = value;
}

u32 func_00298C30(FieldClass1736B0* object)
{
    return object->unkb8;
}

void func_00298C40(FieldClass1736B0* object, u32 value)
{
    object->unkbc = value;
}

u32 func_00298C50(FieldClass1736B0* object)
{
    return object->unkbc;
}

void func_00298C60(FieldClass1736B0* object, u8* value)
{
    object->unkb0 = value;
}

u8* func_00298C70(FieldClass1736B0* object)
{
    return object->unkb0;
}

void func_00298C80(FieldClass1736B0* object, FieldVector1FAD90* value)
{
    object->unkb4 = value;
}

FieldVector1FAD90* func_00298C90(FieldClass1736B0* object)
{
    return object->unkb4;
}

s32 func_00298CA0(void* object)
{
    return 0;
}

s32 func_00298CB0(void* object)
{
    return 0;
}

void func_00298CC0(FieldHistoryReceiver298CC0* object, s32 capacity, FieldHistoryOutput30* output, u32 stamp)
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            s32 history_index = index * (samples - 1) - 1;
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource170* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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

FieldEntryTail29B830* func_0029B830(FieldEntryOwner29B830* object, s32 index)
{
    return &object->unk14[index];
}

void func_0029B860(FieldState29B860* object, float value)
{
    object->unk28 = value;
}

void func_0029B870(FieldState29B860* object, float value)
{
    object->unk30 = value;
}

float func_0029B880(FieldState29B860* object)
{
    return object->unk30;
}

void func_0029B890(FieldState29B860* object, u8 value)
{
    object->unk4d = value;
}

u8 func_0029B8A0(FieldState29B860* object)
{
    return object->unk4d;
}

void func_0029B8B0(FieldState29B860* object, float value)
{
    object->unk34 = value;
}

void func_0029B8C0(FieldState29B860* object, u8 value)
{
    object->unk56 = value;
}

u8 func_0029B8D0(FieldState29B860* object)
{
    return object->unk56;
}

void func_0029B8E0(FieldState29B860* object, float value)
{
    object->unk44 = value;
}

float func_0029B8F0(FieldState29B860* object)
{
    return object->unk44;
}

float func_0029B900(FieldState29B860* object)
{
    return object->unk28;
}

void func_0029B910(FieldState29B860* object, u32 value)
{
    object->unk48 = value;
}

u32 func_0029B920(FieldState29B860* object)
{
    return object->unk48;
}

void func_0029B930(FieldState29B860* object, u8 value)
{
    object->unk4f = value;
}

void func_0029B940(FieldState29B860* object, u8 value)
{
    object->unk4e = value;
}

void func_0029B950(FieldState29B860* object, u32 value)
{
    object->unk50 = value;
}

u32 func_0029B960(FieldState29B860* object)
{
    return object->unk50;
}

void func_0029B970(FieldState29B860* object, u8 value)
{
    object->unk55 = value;
}

void func_0029B980(FieldState29B860* object, float value)
{
    object->unk3c = value;
}

void func_0029B990(FieldState29B860* object, u8 value)
{
    object->unk54 = value;
}

void func_0029B9A0(FieldState29B860* object, float value)
{
    object->unk40 = value;
}

void func_0029B9B0(FieldState29B860* object, const u8* data, u32 value)
{
    object->unka0 = data;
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

void func_0029B9F0(FieldState29B860* object, s32 value)
{
    object->unka0 = 0;
    object->unka4 = 0;

    if (value != 0)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

void func_0029BA20(FieldState29B860* object, float value)
{
    object->unk38 = value;
}

void func_0029BA30(FieldState29B860* object, const FieldCopySource29BA30* source)
{
    object->unk2c = 0;
    object->unk60 = source->unk150;
    object->unk70 = source->unk160;
    object->unk80 = source->unk170;
    object->unk90 = source->unk180;
}

void func_0029BA60(void* object)
{
}

void func_0029BA70(FieldHistoryReceiver29BA70* object, s32 capacity, FieldHistoryOutput30* output, u32 stamp)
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            s32 history_index = index * (samples - 1) - 1;
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource120* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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

s32 func_0029E540(void* object)
{
    return 1;
}

FieldEntryTail0029E550* func_0029E550(FieldEntryOwner0029E550* object, s32 index)
{
    return &object->unk14[index];
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and color.
 * @param row First element of the row.
 * @param index Nonzero to put the particle size in each stepped element's control vector.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
void position_secondary_row(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index,
                            const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->secondary_emission_timer = object->secondary_emission_interval;
    }

    bool copy_color = false;

    if (object->trail_color_mode != FIELD_TRAIL_COLOR_KEEP && object->trail_color_mode != FIELD_TRAIL_COLOR_ALPHA_FADING)
    {
        copy_color = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->columns - 1;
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
                    row->frame_vector.floats[0] = object->particle_size;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->columns - 1;
            RowFillVector position;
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
                    row->frame_vector.floats[0] = object->particle_size;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->columns - 1;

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
void FieldGridEmitter120::fill_secondary_row(FieldGridCell120* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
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

void func_0029EA90(FieldState29EA90* object, float value)
{
    object->unk28 = value;
}

void func_0029EAA0(FieldState29EA90* object, float value)
{
    object->unk30 = value;
}

float func_0029EAB0(FieldState29EA90* object)
{
    return object->unk30;
}

void func_0029EAC0(FieldState29EA90* object, u8 value)
{
    object->unk4d = value;
}

u8 func_0029EAD0(FieldState29EA90* object)
{
    return object->unk4d;
}

void func_0029EAE0(FieldState29EA90* object, float value)
{
    object->unk34 = value;
}

void func_0029EAF0(FieldState29EA90* object, u8 value)
{
    object->unk56 = value;
}

u8 func_0029EB00(FieldState29EA90* object)
{
    return object->unk56;
}

void func_0029EB10(FieldState29EA90* object, float value)
{
    object->unk44 = value;
}

float func_0029EB20(FieldState29EA90* object)
{
    return object->unk44;
}

float func_0029EB30(FieldState29EA90* object)
{
    return object->unk28;
}

void func_0029EB40(FieldState29EA90* object, u32 value)
{
    object->unk48 = value;
}

u32 func_0029EB50(FieldState29EA90* object)
{
    return object->unk48;
}

void func_0029EB60(FieldState29EA90* object, u8 value)
{
    object->unk4f = value;
}

void func_0029EB70(FieldState29EA90* object, u8 value)
{
    object->unk4e = value;
}

void func_0029EB80(FieldState29EA90* object, u32 value)
{
    object->unk50 = value;
}

u32 func_0029EB90(FieldState29EA90* object)
{
    return object->unk50;
}

void func_0029EBA0(FieldState29EA90* object, u8 value)
{
    object->unk55 = value;
}

void func_0029EBB0(FieldState29EA90* object, float value)
{
    object->unk3c = value;
}

void func_0029EBC0(FieldState29EA90* object, u8 value)
{
    object->unk54 = value;
}

void func_0029EBD0(FieldState29EA90* object, float value)
{
    object->unk40 = value;
}

void func_0029EBE0(FieldState29EA90* object, const u8* data, u32 value)
{
    object->unka0 = data;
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

void func_0029EC20(FieldState29EA90* object, s32 value)
{
    object->unka0 = 0;
    object->unka4 = 0;

    if (value != 0)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

void func_0029EC50(FieldState29EA90* object, float value)
{
    object->unk38 = value;
}

void func_0029EC60(void* object)
{
}

s32 func_0029EC70(void* object)
{
    return 0;
}

void func_0029EC80(void* object)
{
}

s32 func_0029EC90(void* object)
{
    return 0;
}

void func_0029ECA0(FieldState29EA90* object, const FieldCopySource29ECA0* source)
{
    object->unk2c = 0;
    object->unk60 = source->unk150;
    object->unk70 = source->unk160;
    object->unk80 = source->unk170;
    object->unk90 = source->unk180;
}

void func_0029ECD0(void* object)
{
}

void func_0029ECE0(FieldHistoryReceiver29ECE0* object, s32 capacity, FieldHistoryOutput30* output, u32 stamp)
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            s32 history_index = index * (samples - 1) - 1;
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySourceB0* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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

s32 func_002A1850(void* object)
{
    return 1;
}

FieldEntryTail002A1860* func_002A1860(FieldEntryOwner002A1860* object, s32 index)
{
    return &object->unk14[index];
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
void FieldGridEmitterB0::position_secondary_row(FieldGridCellB0* cell, FieldGridSubElement* row, s32 index,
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
            const FieldGridCellB0* source_cell = cell;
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
void FieldGridEmitterB0::fill_secondary_row(FieldGridCellB0* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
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

void func_002A1DA0(FieldState2A1DA0* object, float value)
{
    object->unk28 = value;
}

void func_002A1DB0(FieldState2A1DA0* object, float value)
{
    object->unk30 = value;
}

float func_002A1DC0(FieldState2A1DA0* object)
{
    return object->unk30;
}

void func_002A1DD0(FieldState2A1DA0* object, u8 value)
{
    object->unk4d = value;
}

u8 func_002A1DE0(FieldState2A1DA0* object)
{
    return object->unk4d;
}

void func_002A1DF0(FieldState2A1DA0* object, float value)
{
    object->unk34 = value;
}

void func_002A1E00(FieldState2A1DA0* object, u8 value)
{
    object->unk56 = value;
}

u8 func_002A1E10(FieldState2A1DA0* object)
{
    return object->unk56;
}

void func_002A1E20(FieldState2A1DA0* object, float value)
{
    object->unk44 = value;
}

float func_002A1E30(FieldState2A1DA0* object)
{
    return object->unk44;
}

float func_002A1E40(FieldState2A1DA0* object)
{
    return object->unk28;
}

void func_002A1E50(FieldState2A1DA0* object, u32 value)
{
    object->unk48 = value;
}

u32 func_002A1E60(FieldState2A1DA0* object)
{
    return object->unk48;
}

void func_002A1E70(FieldState2A1DA0* object, u8 value)
{
    object->unk4f = value;
}

void func_002A1E80(FieldState2A1DA0* object, u8 value)
{
    object->unk4e = value;
}

void func_002A1E90(FieldState2A1DA0* object, u32 value)
{
    object->unk50 = value;
}

u32 func_002A1EA0(FieldState2A1DA0* object)
{
    return object->unk50;
}

void func_002A1EB0(FieldState2A1DA0* object, u8 value)
{
    object->unk55 = value;
}

void func_002A1EC0(FieldState2A1DA0* object, float value)
{
    object->unk3c = value;
}

void func_002A1ED0(FieldState2A1DA0* object, u8 value)
{
    object->unk54 = value;
}

void func_002A1EE0(FieldState2A1DA0* object, float value)
{
    object->unk40 = value;
}

void func_002A1EF0(FieldState2A1DA0* object, const u8* data, u32 value)
{
    object->unka0 = data;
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

void func_002A1F30(FieldState2A1DA0* object, s32 value)
{
    object->unka0 = 0;
    object->unka4 = 0;

    if (value != 0)
    {
        object->unk57 = 1;
    }
    else
    {
        object->unk57 = 0;
    }
}

void func_002A1F60(FieldState2A1DA0* object, float value)
{
    object->unk38 = value;
}

void func_002A1F70(void* object)
{
}

s32 func_002A1F80(void* object)
{
    return 0;
}

void func_002A1F90(void* object)
{
}

s32 func_002A1FA0(void* object)
{
    return 0;
}

void func_002A1FB0(FieldState2A1DA0* object, const FieldCopySource2A1FB0* source)
{
    object->unk2c = 0;
    object->unk60 = source->unk150;
    object->unk70 = source->unk160;
    object->unk80 = source->unk170;
    object->unk90 = source->unk180;
}

void func_002A1FE0(void* object)
{
}

void func_002A1FF0(FieldHistoryReceiver2A1FF0* object, s32 capacity, FieldHistoryOutput30* output, u32 stamp)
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                current_position->raw = *(const unsigned __int128*)previous->position.data();
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            current_position->raw = *(const unsigned __int128*)source->position.data();
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_position = &current->position;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = *current_position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128* current_position = &current->position;
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = *current_position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->value[3] = previous->attributes.data()[3];
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->value[3] = source->attributes.data()[3];
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            s32 history_index = index * (samples - 1) - 1;
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                float value = out->attributes.value[3];
                                value -= object->decrement * sample;
                                value = ee_max(value, 0.0f);
                                out->attributes.value[3] = value;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            out->attributes.value[3] = ee_max(out->attributes.value[3] - object->decrement, 0.0f);
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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
                            FieldHistorySource90* source = &object->source[index - 1];
                            FieldQuad128 position;
                            position = source->position;
                            func_4EA000(&position);
                            position.value[0] *= object->scale;
                            position.value[1] *= object->scale;
                            position.value[2] *= object->scale;

                            for (s32 sample = samples - 1; sample >= 2; sample--)
                            {
                                FieldHistoryOutput30* out = &output[sample];
                                FieldHistoryRecord40* current = &object->history[history_index--];
                                FieldHistoryRecord40* previous = current - 1;
                                FieldQuad128* current_attributes = &current->attributes;
                                out->position = position;
                                vu0_load_vf1(&out->position);
                                current_attributes->raw = *(const unsigned __int128*)previous->attributes.data();
                                out->attributes = *current_attributes;
                                FieldQuad128* current_control = &current->control;
                                current_control->raw = *(const unsigned __int128*)previous->control.data();
                                out->control = *current_control;
                                ee_prefetch(previous - 1);
                                vu0_extend_bounds_vf1();
                            }

                            FieldHistoryOutput30* out = &output[1];
                            FieldHistoryRecord40* current = &object->history[history_index];
                            FieldQuad128* current_attributes = &current->attributes;
                            out->position = position;
                            vu0_load_vf1(&out->position);
                            current_attributes->raw = *(const unsigned __int128*)source->attributes.data();
                            out->attributes = *current_attributes;
                            FieldQuad128* current_control = &current->control;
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

s32 func_002A4AC0(void* object)
{
    return 1;
}

FieldEntryTail002A4AD0* func_002A4AD0(FieldEntryOwner002A4AD0* object, s32 index)
{
    return &object->unk14[index];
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
void FieldGridEmitter90::position_secondary_row(FieldGridCell90* cell, FieldGridSubElement* row, s32 index,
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
            const FieldGridCell90* source_cell = cell;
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

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void FieldGrid60::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (236, D_3357E0) FieldGridCell60[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (243, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (261, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (278, D_3357E0) FieldGridSubElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }
    else
    {
        delete[] row_storage;
        row_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (row_storage != 0)
    {
        rows = (FieldGridSubElementData*)(row_storage + 1);
    }

    cell_count = new_cell_count;
    columns = new_columns;
    active->clear();
}

FieldGridCell60::FieldGridCell60()
{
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

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void FieldGrid90::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (236, D_3357E0) FieldGridCell90[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (243, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (261, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (278, D_3357E0) FieldGridSubElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }
    else
    {
        delete[] row_storage;
        row_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (row_storage != 0)
    {
        rows = (FieldGridSubElementData*)(row_storage + 1);
    }

    cell_count = new_cell_count;
    columns = new_columns;
    active->clear();
}

FieldGridCell90::FieldGridCell90()
{
}

FieldGridCell90::~FieldGridCell90()
{
}

FieldGrid90::~FieldGrid90()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void FieldGridB0::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (236, D_3357E0) FieldGridCellB0[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (243, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (261, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (278, D_3357E0) FieldGridSubElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }
    else
    {
        delete[] row_storage;
        row_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (row_storage != 0)
    {
        rows = (FieldGridSubElementData*)(row_storage + 1);
    }

    cell_count = new_cell_count;
    columns = new_columns;
    active->clear();
}

FieldGridCellB0::FieldGridCellB0()
{
}

FieldGridCellB0::~FieldGridCellB0()
{
}

FieldGridB0::~FieldGridB0()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void FieldGrid120::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (236, D_3357E0) FieldGridCell120[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (243, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (261, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (278, D_3357E0) FieldGridSubElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }
    else
    {
        delete[] row_storage;
        row_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (row_storage != 0)
    {
        rows = (FieldGridSubElementData*)(row_storage + 1);
    }

    cell_count = new_cell_count;
    columns = new_columns;
    active->clear();
}

FieldGridCell120::FieldGridCell120()
{
}

FieldGridCell120::~FieldGridCell120()
{
}

FieldGrid120::~FieldGrid120()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void FieldGrid170::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (236, D_3357E0) FieldGridCell170[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (243, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (261, D_3357E0) FieldGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (278, D_3357E0) FieldGridSubElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }
    else
    {
        delete[] row_storage;
        row_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (row_storage != 0)
    {
        rows = (FieldGridSubElementData*)(row_storage + 1);
    }

    cell_count = new_cell_count;
    columns = new_columns;
    active->clear();
}

FieldGridCell170::FieldGridCell170()
{
}

FieldGridCell170::~FieldGridCell170()
{
}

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

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
 */
void update_grid_frame_vectors(GridOwner00481B90* object, s32 capacity, GridOutputRecord* output, bool preserve_row_vector)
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

                state = grid_cell_motion_00481B90(&object->cells[index]);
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

                state = grid_cell_motion_00481B90(&object->cells[index]);
                previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

        if (object->frame_header == 0)
        {
            func_115C20(2387, D_3357E0, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->emission_value;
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

                state = grid_cell_motion_00481B90(&object->cells[index]);
                frame = &state->frame;

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->active, index);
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

                state = grid_cell_motion_00481B90(&object->cells[index]);
                frame = &state->frame;

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->active, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
 */
void update_grid_frame_vectors(GridOwner00488110* object, s32 capacity, GridOutputRecord* output, bool preserve_row_vector)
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

                state = grid_cell_motion_00488110(&object->cells[index]);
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

                state = grid_cell_motion_00488110(&object->cells[index]);
                previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

        if (object->frame_header == 0)
        {
            func_115C20(2387, D_3357E0, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->emission_value;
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

                state = grid_cell_motion_00488110(&object->cells[index]);
                frame = &state->frame;

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->active, index);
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

                state = grid_cell_motion_00488110(&object->cells[index]);
                frame = &state->frame;

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->active, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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
 * @param other Grid to copy.
 */
void FieldGridEmitterB0::copy_settings(const FieldGridEmitterB0* other)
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

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
 */
void update_grid_frame_vectors(LibGridB0FrameView* object, s32 capacity, LibGridOutputRecord* output, bool preserve_row_vector)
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

                LibGridFrameVector* previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

        if (object->frame_header == 0)
        {
            func_115C20(2387, D_3357E0, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->emission_value;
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

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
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

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    lib_clear_grid_cell_bit(object->active, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;

                s32 frame_index = frame->frame_index;
                LibGridFrameVector* previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param object Grid owning the cells and frame resource.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
 */
void update_grid_frame_vectors(GridOwner00494BB0* object, s32 capacity, GridOutputRecord* output, bool preserve_row_vector)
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

                state = grid_cell_motion_00494BB0(&object->cells[index]);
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

                state = grid_cell_motion_00494BB0(&object->cells[index]);
                previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

        if (object->frame_header == 0)
        {
            func_115C20(2387, D_3357E0, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        s32 frame_count = object->frame_header->frame_count;
        s32 loop_mode = object->frame_header->loop_mode;
        s32 boundary_limit = (s32)object->emission_value;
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

                state = grid_cell_motion_00494BB0(&object->cells[index]);
                frame = &state->frame;

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->active, index);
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

                state = grid_cell_motion_00494BB0(&object->cells[index]);
                frame = &state->frame;

                if (object->emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    grid_clear_cell_bit(object->active, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;
                frame_index = frame->frame_index;
                previous = &object->rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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

/** Opcodes of a scripted grid's particle script; each step carries a vector operand. */
enum FieldParticleScriptOp
{
    PARTICLE_OP_SET_VELOCITY = 1,
    PARTICLE_OP_SET_ACCELERATION = 2,
    PARTICLE_OP_SET_ANGLE_VELOCITY = 3,
    PARTICLE_OP_SET_ANGLE_ACCELERATION = 4,
    PARTICLE_OP_SET_RADIUS_VELOCITY = 5,
    PARTICLE_OP_SET_RADIUS_ACCELERATION = 6,
    PARTICLE_OP_SCALE_ACCELERATION = 7,
    PARTICLE_OP_SCALE_ANGLE_ACCELERATION = 8,
    PARTICLE_OP_SCALE_RADIUS_ACCELERATION = 9,
    PARTICLE_OP_SET_FLAG = 10,
    PARTICLE_OP_CLEAR_FLAG = 11,
    PARTICLE_OP_SET_COLOR_VELOCITY = 12,
    PARTICLE_OP_SET_COLOR_ACCELERATION = 13,
    PARTICLE_OP_SCALE_COLOR_ACCELERATION = 14,
    PARTICLE_OP_COLOR_MODE_NONE = 15,
    PARTICLE_OP_COLOR_MODE_JITTER = 16,
    PARTICLE_OP_COLOR_MODE_SPIN = 17,
    PARTICLE_OP_COLOR_MODE_SPIN_OFFSET = 18,
    PARTICLE_OP_END = 19,
    PARTICLE_OP_WAIT_AGE = 20,
    PARTICLE_OP_WAIT_DISTANCE = 21,
    PARTICLE_OP_WAIT_FADED = 22,
    PARTICLE_OP_WAIT_DARK = 23,
    PARTICLE_OP_WAIT_COUNT = 24,
    PARTICLE_OP_WAIT_HIT = 25,
    PARTICLE_OP_WAIT_GROUND = 26,
    PARTICLE_OP_WAIT_HEIGHT = 27,
    PARTICLE_OP_WAIT_COLLISION = 28,
    PARTICLE_OP_EMIT = 29,
    PARTICLE_OP_SET_FRAME_RATE = 30,
    PARTICLE_OP_SET_FRAME_RATE_YZ = 31,
    PARTICLE_OP_JITTER_VELOCITY = 32,
    PARTICLE_OP_JITTER_ACCELERATION = 33,
    PARTICLE_OP_JITTER_ANGLE_VELOCITY = 34,
    PARTICLE_OP_JITTER_ANGLE_ACCELERATION = 35,
    PARTICLE_OP_JITTER_RADIUS_VELOCITY = 36,
    PARTICLE_OP_JITTER_RADIUS_ACCELERATION = 37,
    PARTICLE_OP_JITTER_COLOR_VELOCITY = 38,
    PARTICLE_OP_JITTER_COLOR_ACCELERATION = 39,
    PARTICLE_OP_JITTER_FRAME_RATE = 40,
    PARTICLE_OP_JITTER_FRAME_RATE_YZ = 41
};

/** What a scripted particle waits for before its script runs on (set by the PARTICLE_OP_WAIT_* steps). */
enum FieldParticleWait
{
    PARTICLE_WAIT_NONE = 0,
    PARTICLE_WAIT_AGE = 1,
    PARTICLE_WAIT_DISTANCE = 2,
    PARTICLE_WAIT_FADED = 3,
    PARTICLE_WAIT_DARK = 4,
    PARTICLE_WAIT_COUNT = 5,
    PARTICLE_WAIT_HIT = 6,
    PARTICLE_WAIT_GROUND = 7,
    PARTICLE_WAIT_HEIGHT = 8,
    PARTICLE_WAIT_COLLISION = 9
};

/**
 * @brief Run each live particle's script and step it (force field, colliders, swirl, color jitter, trails) into
 *        draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 step_scripted_particles(LibScriptedParticles* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    LibVector4 scratch;
    LibVector4 corrected;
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
    bool trail = object->trail_spacing != 0.0f ? true : false;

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
        LibGridCell170* element = &object->cells[index];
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

            if (wait == PARTICLE_WAIT_NONE)
            {
                s32 pc = cell->script_pc;

                while (state == 0)
                {
                    LibVectorEntry* arg = &object->script_operands[pc];

                    switch (object->script_opcodes[pc])
                    {
                    case PARTICLE_OP_SET_VELOCITY:
                        cell->velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SET_ACCELERATION:
                        cell->acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SET_ANGLE_VELOCITY:
                        cell->angle_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SET_ANGLE_ACCELERATION:
                        cell->angle_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SET_RADIUS_VELOCITY:
                        cell->radius_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SET_RADIUS_ACCELERATION:
                        cell->radius_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SCALE_ACCELERATION:
                        cell->acceleration.floats[0] = arg->x * cell->velocity.floats[0];
                        cell->acceleration.floats[1] = arg->y * cell->velocity.floats[1];
                        cell->acceleration.floats[2] = arg->z * cell->velocity.floats[2];
                        break;
                    case PARTICLE_OP_SCALE_ANGLE_ACCELERATION:
                        cell->angle_acceleration.floats[0] = arg->x * cell->angle_velocity.floats[0];
                        cell->angle_acceleration.floats[1] = arg->y * cell->angle_velocity.floats[1];
                        cell->angle_acceleration.floats[2] = arg->z * cell->angle_velocity.floats[2];
                        break;
                    case PARTICLE_OP_SCALE_RADIUS_ACCELERATION:
                        cell->radius_acceleration.floats[0] = arg->x * cell->radius_velocity.floats[0];
                        cell->radius_acceleration.floats[1] = arg->y * cell->radius_velocity.floats[1];
                        cell->radius_acceleration.floats[2] = arg->z * cell->radius_velocity.floats[2];
                        break;
                    case PARTICLE_OP_SET_FLAG:
                        cell->flags |= 2;
                        break;
                    case PARTICLE_OP_CLEAR_FLAG:
                        cell->flags &= ~2;
                        break;
                    case PARTICLE_OP_SET_COLOR_VELOCITY:
                        cell->color_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SET_COLOR_ACCELERATION:
                        cell->color_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_SCALE_COLOR_ACCELERATION:
                        cell->color_acceleration.floats[0] = arg->x * cell->color_velocity.floats[0];
                        cell->color_acceleration.floats[1] = arg->y * cell->color_velocity.floats[1];
                        cell->color_acceleration.floats[2] = arg->z * cell->color_velocity.floats[2];
                        cell->color_acceleration.floats[3] = arg->w * cell->color_velocity.floats[3];
                        break;
                    case PARTICLE_OP_COLOR_MODE_NONE:
                        cell->color_mode = 0;
                        break;
                    case PARTICLE_OP_COLOR_MODE_JITTER:
                        cell->color_mode = 1;
                        cell->unkf0.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_COLOR_MODE_SPIN:
                        cell->color_mode = 2;
                        cell->unkf0.packed = *(unsigned __int128*)arg;
                        break;
                    case PARTICLE_OP_COLOR_MODE_SPIN_OFFSET:
                    {
                        cell->color_mode = 2;
                        cell->unk100.packed = *(unsigned __int128*)arg;
                        lib_grid_clear_vector(&cell->unk110);
                        lib_grid_clear_vector(&cell->unk120);
                        break;
                    }
                    case PARTICLE_OP_END:
                        state = 2;
                        break;
                    case PARTICLE_OP_WAIT_AGE:
                        state = 1;
                        cell->wait_mode = PARTICLE_WAIT_AGE;
                        cell->wait_value = arg->w;
                        break;
                    case PARTICLE_OP_WAIT_DISTANCE:
                        cell->wait_mode = PARTICLE_WAIT_DISTANCE;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case PARTICLE_OP_WAIT_FADED:
                        state = 1;
                        cell->wait_mode = PARTICLE_WAIT_FADED;
                        break;
                    case PARTICLE_OP_WAIT_DARK:
                        state = 1;
                        cell->wait_mode = PARTICLE_WAIT_DARK;
                        break;
                    case PARTICLE_OP_WAIT_COUNT:
                        cell->wait_mode = PARTICLE_WAIT_COUNT;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case PARTICLE_OP_WAIT_HIT:
                        state = 1;
                        cell->wait_mode = PARTICLE_WAIT_HIT;
                        break;
                    case PARTICLE_OP_WAIT_GROUND:
                        state = 1;
                        cell->wait_mode = PARTICLE_WAIT_GROUND;
                        break;
                    case PARTICLE_OP_WAIT_HEIGHT:
                        cell->wait_mode = PARTICLE_WAIT_HEIGHT;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case PARTICLE_OP_WAIT_COLLISION:
                        cell->wait_mode = PARTICLE_WAIT_COLLISION;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case PARTICLE_OP_EMIT:
                        if (object->primary_emitter)
                        {
                            object->primary_emission_count = (s32)arg->w;
                            reinterpret_cast<FieldGridEmitter170*>(object)->emit_primary_entries((LibVector4*)position, (LibVector4*)velocity,
                                          (LibVector4*)acceleration, (LibVector4*)color);
                        }

                        break;
                    case PARTICLE_OP_SET_FRAME_RATE:
                        static_cast<LibGridFrameMotion*>(element)->rate.floats[0] = arg->w;
                        break;
                    case PARTICLE_OP_SET_FRAME_RATE_YZ:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(element);
                        motion->rate.floats[1] = arg->x;
                        motion->rate.floats[2] = arg->y;
                        break;
                    }
                    case PARTICLE_OP_JITTER_VELOCITY:
                    {
                        LibGridVector4* target = &cell->velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case PARTICLE_OP_JITTER_ACCELERATION:
                    {
                        LibGridVector4* target = &cell->acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case PARTICLE_OP_JITTER_ANGLE_VELOCITY:
                    {
                        LibGridVector4* target = &cell->angle_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case PARTICLE_OP_JITTER_ANGLE_ACCELERATION:
                    {
                        LibGridVector4* target = &cell->angle_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case PARTICLE_OP_JITTER_RADIUS_VELOCITY:
                    {
                        LibGridVector4* target = &cell->radius_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case PARTICLE_OP_JITTER_RADIUS_ACCELERATION:
                    {
                        LibGridVector4* target = &cell->radius_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case PARTICLE_OP_JITTER_COLOR_VELOCITY:
                    {
                        LibGridVector4* target = &cell->color_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->floats[3] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case PARTICLE_OP_JITTER_COLOR_ACCELERATION:
                    {
                        LibGridVector4* target = &cell->color_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->floats[3] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case PARTICLE_OP_JITTER_FRAME_RATE:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(element);
                        LibGridVector4* target = &motion->rate;
                        target->floats[0] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case PARTICLE_OP_JITTER_FRAME_RATE_YZ:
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
                        object->active->clear_bit(index);
                    }
                    else
                    {
                        pc++;

                        if (pc >= static_cast<s32>(object->script_capacity))
                        {
                            func_115C20(516, D_3357D0, 0x4A, object->script_capacity, 0, 0, 0);
                        }
                    }
                }

                cell->script_pc = pc;
            }
            else
            {
                state = 0;

                if (!(reinterpret_cast<float*>(travel)[3] < limit))
                {
                    wait = PARTICLE_WAIT_NONE;
                }

                switch (wait)
                {
                case PARTICLE_WAIT_AGE:
                {
                    float value = cell->wait_value;

                    if (!(reinterpret_cast<float*>(travel)[3] < value))
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    break;
                }
                case PARTICLE_WAIT_DISTANCE:
                {
                    LibVector4 length;
                    vu0_particle_load_travel(travel);
                    vu0_particle_squared_travel();
                    vu0_particle_store_squared_travel(&length);

                    if (!(length.x < cell->wait_value))
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    break;
                }
                case PARTICLE_WAIT_FADED:
                    if (reinterpret_cast<float*>(color)[3] < 1.0f)
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    break;
                case PARTICLE_WAIT_DARK:
                    if (reinterpret_cast<float*>(color)[0] < 1.0f && reinterpret_cast<float*>(color)[1] < 1.0f &&
                        reinterpret_cast<float*>(color)[2] < 1.0f)
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    break;
                case PARTICLE_WAIT_COUNT:
                    if (reinterpret_cast<s32*>(position)[3] > (s32)cell->wait_value)
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    break;
                case PARTICLE_WAIT_HIT:
                    stop_on_hit = 1;
                    break;
                case PARTICLE_WAIT_GROUND:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, object->transform_rows, &local);

                    if (g_particle_step_ground->height(&local, 0) <= local.y)
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case PARTICLE_WAIT_HEIGHT:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, object->transform_rows, &local);

                    if (!(local.y < cell->wait_value))
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case PARTICLE_WAIT_COLLISION:
                    if (g_grid_collider &&
                        g_grid_collider->collide(object->transform_rows, reinterpret_cast<const LibVector4*>(position), lib_grid_particle_color(cell), travel, limit))
                    {
                        wait = PARTICLE_WAIT_NONE;
                    }

                    break;
                }

                if (wait != PARTICLE_WAIT_NONE)
                {
                    break;
                }

                cell->wait_mode = PARTICLE_WAIT_NONE;
            }
        }

        if (object->swirl)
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
                lib_sine3((FieldVec4A*)&rotation, angles->floats[0], angles->floats[1], angles->floats[2]);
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

        if (object->lights && static_cast<LibLightPointerList*>(object->lights)->has_positional)
        {
            static_cast<LibLightPointerList*>(object->lights)->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_script_force(&scratch);
        }

        vu0_particle_step_scripted(color_acceleration);
        vu0_particle_store_position(output);

        if (object->colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(static_cast<LibColliderList*>(object->colliders), (LibVector4*)position, (LibVector4*)output,
                              (LibVector4*)velocity, &scratch, &corrected))
            {
                if (stop_on_hit)
                {
                    cell->wait_mode = PARTICLE_WAIT_NONE;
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
            vu0_particle_trail_start(object->trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&output[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<FieldGridEmitter170*>(object)->emit_secondary_entries((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        output += columns;
        consumed += columns;
        index++;
    }

    object->index = index;
    return consumed;
}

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

/**
 * @brief Clear an active cell bit.
 * @param object Bit set owning the storage.
 * @param index Unsigned cell index.
 */
static inline void field_clear_grid_cell_bit(FieldGridBitset* object, u32 index)
{
    u32 word_index = index >> 6;
    u64 keep_mask = ~((u64)1 << (index & 63));
    object->bits[word_index] &= keep_mask;
}

/**
 * @brief Advance active cells' frame vectors and playback state into an output batch.
 * @param capacity Output-entry budget, counted in steps of the grid column count.
 * @param output Output records, with each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
 */
void FieldGridEmitter170::update_grid_frame_vectors(s32 capacity, FieldGridOutputRecord* output, bool preserve_row_vector)
{
    s32 columns = this->columns;
    s32 index = cursor;
    s32 cells = cell_count;
    u64* words = this->active->bits;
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

                FieldGridFrameMotion* state = &this->cells[index];

                FieldGridFrameVector* previous = &rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
                {
                    previous->packed = state->value.packed;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                previous->components.frame_index = 0;
                index++;
                ee_prefetch(&this->cells[index]);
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

        if (frame_header == 0)
        {
            func_115C20(2387, D_3357E0, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        s32 boundary_limit = (s32)emission_value;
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

                if (emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    field_clear_grid_cell_bit(this->active, index);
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
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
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

                FieldGridFrameMotion* state = &this->cells[index];

                FieldGridFrameState* frame = &state->frame;

                if (emission_kind == FIELD_PARTICLE_END_FRAME_LOOPS && boundary_limit < frame->boundary_count)
                {
                    field_clear_grid_cell_bit(this->active, index);
                    index++;
                    continue;
                }

                frame->remaining_time -= g_frame_seconds;

                s32 frame_index = frame->frame_index;
                FieldGridFrameVector* previous = &rows[index * (columns - 1)].frame_vector;

                if (!preserve_row_vector)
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
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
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

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldGridEmitter120::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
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
void FieldGridEmitter120::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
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

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldGridEmitterB0::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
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
void FieldGridEmitterB0::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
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

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldGridEmitter90::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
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
void FieldGridEmitter90::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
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
