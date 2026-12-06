#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_00272360.h"

struct FieldReset2DCA70
{
    u8 unused_00[0x40];
    s32 value_40;
    u8 unused_44[4];
    s16 value_48;
    u8 unused_4a[2];
    s16 value_4c;
    s16 value_4e;
    s16 value_50;
};

struct FieldReset2DCA90
{
    u8 unused_00[0x18];
    s32 value_18;
    u8 unused_1c[4];
    s16 value_20;
    u8 unused_22[2];
    s16 value_24;
    s16 value_26;
    s16 value_28;
};

struct FieldFloatState2DCCF0
{
    u8 unused_00[0x90];
    float value_90;
    s32 value_94;
    float value_98;
    s32 value_9c;
    void* value_a0;
    s32 value_a4;
};

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DBC50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DBDC0);

void* func_002DBFF0(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DC000);

/** Partial FieldListObject subclass with vtable D_15B8E0 in main data. */
class FieldClass15B8E0 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass15B8E0();
};

FieldClass15B8E0::~FieldClass15B8E0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DC470);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DC4C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DC630);

void func_002DCA40(FieldListObject* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

void func_002DCA70(FieldReset2DCA70* object)
{
    object->value_48 = 0;
    object->value_4c = -1;
    object->value_40 = 0;
    object->value_4e = -1;
    object->value_50 = -1;
}

void func_002DCA90(FieldReset2DCA90* object)
{
    object->value_20 = 0;
    object->value_24 = -1;
    object->value_18 = 0;
    object->value_26 = -1;
    object->value_28 = -1;
}

/**
 * @brief Reset a float curve track taken from its pool.
 * @param track Track to reset.
 */
static inline void reset_pooled_track(FieldClass177C70& track)
{
    track.func_001DFAE0();
}

/**
 * @brief Reset a vector curve track taken from its pool.
 * @param track Track to reset.
 */
static inline void reset_pooled_track(FieldClass159130& track)
{
    track.func_002B8C50();
}

// TODO: The pool allocators only match at level 4, like lib's copies; they probably came from a level 4 file.
#pragma push
#pragma optimization_level 4

/**
 * @brief Take a free float curve track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
extern "C" FieldClass177C70* func_002DCAB0(FieldTrackPool<FieldClass177C70>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free vector curve track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
extern "C" FieldClass159130* func_002DCBD0(FieldTrackPool<FieldClass159130>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

#pragma pop

void func_002DCCF0(FieldFloatState2DCCF0* object, void* value_a0, s32 value_a4, float value_90, float value_98)
{
    object->value_90 = value_90;
    object->value_98 = value_98 / value_90;
    object->value_9c = 0;
    object->value_94 = 0;
    object->value_a4 = value_a4;
    object->value_a0 = value_a0;
}

/** @brief Release the owned vector array and component allocation. */
void FieldClass15B900::func_002DCD20()
{
    delete unk8c;
    unk8c = 0;
    ::operator delete(unkA0);
    unkA0 = 0;
}

/**
 * @brief Build interpolation storage, then append the listed vectors.
 * @param key Running sort value updated for each node.
 */
void FieldClass15B900::func_002DD7B0(float* key)
{
    if (unk8c)
    {
        delete unk8c;
        unk8c = 0;
    }

    if (unkA0)
    {
        unk8c = new(0) FieldClass1514F8;
        s32 capacity;
        FieldClass1514F8* array = unk8c;

        if (!array)
        {
            return;
        }

        capacity = unkA4 + 2;
        array->unk00 = 0;
        delete[] array->unk04;
        array->unk04 = 0;
        array->unk04 = new(0) FieldVec4B[capacity];
        func_00272950(unk8c, 0.0f, 0.0f);
        FieldFloatPair8* pair = unkA0;

        for (s32 i = 0; i < unkA4; i++, pair++)
        {
            func_00272950(unk8c, pair->unk00, pair->unk04);
        }

        func_00272950(unk8c, 1.0f, 1.0f);
        func_002723E0(unk8c);
    }

    FieldClass15B950::func_002DD7B0(key);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DCEF0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DD200);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DD440);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DD5F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DD7B0__16FieldClass15B950FPf);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DD870__16FieldClass15B950FPCfi);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DD990);

/** @brief Clear the listed nodes and release the owned track. */
void FieldClass15B950::func_002DDA70()
{
    func_001DD730();

    if (unk78)
    {
        unk78->func_001DF230();
        unk78 = 0;
    }
}

/** @brief Release the owned track, then destroy the list. */
FieldClass15B950::~FieldClass15B950()
{
    func_002DDA70();
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DBC50", func_002DDB50);
