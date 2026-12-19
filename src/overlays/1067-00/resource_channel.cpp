#include "include_asm.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/resource_channel.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/decode.h"

/** Resource blob header; the blob's byte size is its second word. */
struct FieldResourceBlob155560
{
    u32 unk00;
    u32 size;
};

/** @brief Free the resource copy, then destroy the inherited storage. */
FieldBlobShapeChannel::~FieldBlobShapeChannel()
{
    if (blob_copy)
    {
        ::operator delete(blob_copy);
        blob_copy = 0;
    }
}

/** @brief Do nothing. */
void FieldBlobShapeChannel::update_channel()
{
}

/**
 * @brief Copy another channel's resource blob into new aligned storage and bind it.
 * @param other Source channel.
 */
void FieldBlobShapeChannel::copy_channel(FieldShapeChannel* other)
{
    u8* data = static_cast<FieldBlobShapeChannel*>(other)->source_blob;

    source_blob = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(RESIDENT_ALIGN_RESOURCE(data));

    blob_copy = static_cast<u8*>(memalign(RESIDENT_RESOURCE_ALIGNMENT, blob->size));

    if (blob_copy)
    {
        memcpy_guess(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)), blob, blob->size);
        func_0045B210(this, reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)));
    }
}

/**
 * @brief Copy a resource blob into new aligned storage and bind it to the channel.
 * @param data Resource blob, aligned up to 0x80 bytes before use.
 * @return The bind result, or zero when the storage cannot be allocated.
 */
s32 FieldBlobShapeChannel::bind_blob(u8* data)
{
    source_blob = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(RESIDENT_ALIGN_RESOURCE(data));

    blob_copy = static_cast<u8*>(memalign(RESIDENT_RESOURCE_ALIGNMENT, blob->size));

    if (!blob_copy)
    {
        return 0;
    }

    memcpy_guess(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)), blob, blob->size);
    return func_0045B210(this, reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)));
}
