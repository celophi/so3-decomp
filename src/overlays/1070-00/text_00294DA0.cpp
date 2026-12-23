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

/** Partial request guard containing its blocking byte. */
struct FieldRequestGuard6610
{
    u8 unk00[0xF17B];
    u8 unkf17b;
};

/** Observed context prefix containing its control byte at offset 7. */
struct FieldByteState07
{
    u8 unk00[7];
    u8 unk07;
};

/** Bit view of the context control byte at offset 0xDD. */
struct FieldFlagsDD
{
    u8 bits0_5 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

// These resident interfaces use the build addresses expected by this overlay.
struct RequestQueue;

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

extern RequestQueue* g_request_queue;
extern FieldContextRef* D_001B64B0;
extern const char D_335660[];
extern const char D_335680[];
extern const char D_3356F0[];
extern const char D_3356D0[];
extern const char D_335690[];
extern const char D_3356B0[];

void func_13DAA0(s32 value);

extern FieldRequestGuard6610* D_001B6610;

s32 func_102D90(RequestQueue* queue);

void func_103FD0(void* queue, s32 handle, u32 address, u32 flags, u32 byte_count, u32 argument);

void func_104320(RequestQueue*, s32, u32, u32, s32, FieldRequestObserver294DA0*, u32, s32, u64);

u32 func_103AF0(RequestQueue*, s32, u32, u32, u32, s32);

void func_139128(const char*, ...);

void func_4EA000(FieldQuad128* vector);

extern float D_001B66B4;
extern u8 g_fixed_frame_time_flag;
extern float D_001B66BC;

u8 func_43E360(void* object, void* context);

void func_428520(void* object);

void func_426AD0(void* object);

void func_424F20(void* object);

void func_425100(void* object);

extern void* D_001B6554;
extern u8 D_001B6560;

void* func_10E3B0();

void* func_101570(void* value);

FieldByteState07* func_101720(void* value, s32 index);

void func_115C20(s32 arg0, const char* file, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                            s32 arg6);

/** The string "progparticles.h". */
extern char D_3357D0[];

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00294DA0", func_00294DA0__FP23FieldRequestState294DA0);

void func_00294FE0(FieldFlagState34* object)
{
    if ((*(const u8*)&object->unk34 & 1) != 0)
    {
        object->unk34.bits.bit0 = 0;

        if (object->unk15 == 1)
        {
            while (object->unk32 < object->unk31)
            {
                object->unk32++;

                if (!object->unk1c[object->unk32].unk16_0)
                {
                    break;
                }
            }

            if (object->unk32 >= object->unk31)
            {
                object->unk15 = 5;
            }
            else
            {
                object->unk15 = 0;
            }
        }
    }
}

/** Release the allocation prefix of a nonnull entry buffer. */
static inline void release_buffer(void* buffer)
{
    if (buffer)
    {
        func_100CB0((u8*)buffer - 0x10);
    }
}

FieldClass16C970::~FieldClass16C970()
{
    if (unk1c)
    {
        func_slot48();
        release_buffer(unk1c);
        unk1c = 0;
    }

    if (unk2c != -1)
    {
        func_002BAF30(D_001B64B0->context->unke4, unk2c);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00294DA0", func_slot1c__16FieldClass16C970Fi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00294DA0", func_slot20__16FieldClass16C970Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00294DA0", func_slot24__16FieldClass16C970Fv);

void func_00295A10(FieldEntryArray295A10* object)
{
    s32 i;

    for (i = 0; i < object->unk24; i++)
    {
        func_0021A970(&object->unk1c[i]);
    }
}

void func_00295A80(FieldFlagState34* object)
{
    object->unk34.bits.bit0 = 1;
}

s32 func_00295AA0(FieldRetryState295AA0* object, u32 value, s32 mode)
{
    FieldReceiver21AB20* receiver = static_cast<FieldReceiver21AB20*>(object->unk10);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        s32 result;

        if (mode)
        {
            lib_settle_c_heap();
            result = (s32)lib_allocate_highest(value, 0x40);
        }
        else
        {
            result = (s32)lib_memalign(0x80, value);
        }

        if (result)
        {
            return result;
        }

        if (receiver->unk0c == 1 || !func_0021AB20(receiver, object))
        {
            break;
        }
    }

    return 0;
}

void FieldClass172110::func_slot10()
{
    delete this;
}

s32 FieldClass172110::func_slot0c()
{
    return 4;
}

FieldClass172110::~FieldClass172110()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00294DA0", func_slot0c__16FieldClass172110FPv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00294DA0", func_slot14__16FieldClass172110Fv);

void func_00296190(FieldValueFlagState18* object, s32 value)
{
    object->unk18 = value;
    object->unk25_0 = 0;
    ((FieldFlagsDD*)&D_001B64B0->context->unkdd)->bit6 = 1;
}

FieldClass172110::FieldClass172110()
{
    unk24 = 0;
    unk20 = 60.0f;
    unk25_1 = 0;
    unk25_0 = 0;
    FieldByteState07* state = func_101720(func_101570(func_10E3B0()), 4);
    s32 flags = state->unk07;
    flags &= ~4;
    state->unk07 = flags;
}

void FieldClass172140::func_slot10()
{
    delete this;
}

s32 FieldClass172140::func_slot0c()
{
    return 4;
}

void FieldClass172140::func_00296310(float first, float second, float third)
{
    unk20 = second;
    unk24 = first;
    unk28 = unk20 - unk24;
    unk2c = third;
    unk30 = 0.0f;
    unk34 = 1.0f;
    unk38_0 = 1;
    unk38_1 = 0;
}

void FieldClass172140::func_slot14()
{
    if (unk38_0 && !unk38_1)
    {
        unk30 += D_001B66B4;

        if (!(unk30 < unk2c))
        {
            unk34 = unk20;
            unk38_1 = 1;
        }
        else
        {
            unk34 = unk24 + unk28 * func_002166F0(&curve, unk30 / unk2c);
        }
    }
}

FieldClass172170::~FieldClass172170()
{
}

FieldClass173568::~FieldClass173568()
{
    if (unk0c)
    {
        func_100CB0(unk0c - 0x10);
    }
}

s32 func_00296570(void* object)
{
    return 5;
}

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

void func_00296580(FieldDelayState50* object)
{
    float previous = object->delay;

    if (update_delay(object->delay))
    {
        if (previous > 0.0f)
        {
            func_428520(object);
        }

        func_426AD0(object);
    }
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
