#include "include_asm.h"
#include "types.h"


#include "overlays/1067-00/text_0024C4B0.h"

extern "C" {
void func_0024CC40(void* object, s32 value);

/** Partial receiver with status bytes at offsets 0x331-0x334. */
typedef struct FieldStatus331
{
    u8 pad00[0x331];
    u8 state;
    u8 previous;
    u8 value;
    u8 unk334_0 : 1;
    u8 unk334_1_7 : 7;
} FieldStatus331;


/** @brief Destroy the object. */
FieldClass153570::~FieldClass153570()
{
}

/** @brief Do nothing. */
void FieldClass153570::func_0020BDA0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0020BD00__16FieldClass153570FP16FieldClass154D20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024C6A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024C6E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024CA20);

/** @brief Set up the embedded single-shape data. */
FieldClass153570::FieldClass153570()
{
    unkC8 = 3;
    unkCB = 0;
    unkCC = 0;
    unkCE = -1;
    reinterpret_cast<FieldVec4B&>(unkD0) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
    unk80.unk00 = &unk90;
    unk90.prefix.unk00 = 2;
    unk90.prefix.flags = 0x80;
    unk90.prefix.shape_count = 1;
    unk90.prefix.unk04 = 3;
    unk90.prefix.unk0c = &unke0;
    unkC0 = 0;
    unkC4 = 0;
    unkC9 = unkC8;
    unkCA = 0x20;
    unkCE = 0;
}

/**
 * @brief Flush the release queue for deletion.
 * @param object Queue to flush.
 */
void func_0024CC10(void* object)
{
    func_0024CC40(object, 1);
}

/**
 * @brief Report the object's kind.
 * @param object Unused.
 * @return Always 8.
 */
s32 func_0024CC30(FieldObject153590* object)
{
    return 8;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024CC40);

/**
 * @brief Test whether the release ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool release_full(const FieldClass153590* rings)
{
    return rings->release_read == rings->release_write;
}

/**
 * @brief Test whether the delete ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool delete_full(const FieldClass153590* rings)
{
    return rings->delete_read == rings->delete_write;
}

/**
 * @brief Queue an object to be released.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 func_0024CE10(void* queue, void* object)
{
    FieldClass153590* rings = static_cast<FieldClass153590*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (release_full(rings))
    {
        return 0;
    }

    rings->releases[rings->release_write++] = object;

    if (rings->release_write >= 0x80)
    {
        rings->release_write = 0;
    }

    return 1;
}

/**
 * @brief Queue an object to be deleted.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 func_0024CE80(void* queue, void* object)
{
    FieldClass153590* rings = static_cast<FieldClass153590*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (delete_full(rings))
    {
        return 0;
    }

    rings->deletes[rings->delete_write++] = static_cast<FieldListObject*>(object);

    if (rings->delete_write >= 0x80)
    {
        rings->delete_write = 0;
    }

    rings->delete_count++;
    return 1;
}

/** @brief Delete and release everything still queued, then destroy the queue. */
FieldClass153590::~FieldClass153590()
{
    func_0024CC40(this, 0);
}

/** @brief Start both rings empty. */
FieldClass153590::FieldClass153590()
{
    delete_write = 1;
    delete_read = 0;
    release_write = 1;
    release_read = 0;
    delete_count = 0;
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0024D000(void* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_001DD7B0__16FieldClass1535B0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_00226C10__16FieldClass1535B0FUi);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_00204E40__16FieldClass1535B0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024D1C0__16FieldClass1535B0FPCc);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024D2A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_00204370__16FieldClass1535B0FUci);

/**
 * @brief Switch the status to state 3 with a new value, keeping the old state.
 * @param object Status to update.
 * @param value New value.
 */
void func_0024D440(FieldStatus331* object, u8 value)
{
    object->previous = object->state;
    object->state = 3;
    object->unk334_0 = 0;
    object->value = value;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_001DE3B0__16FieldClass1535B0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_00205140__16FieldClass1535B0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024D730);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024D8B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_00204EC0__16FieldClass1535B0FPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024DA50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024C4B0", func_0024DC50);

}
