#include "include_asm.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/resource_channel.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/** Resource blob header; the blob's byte size is its second word. */
struct FieldResourceBlob155560
{
    u32 unk00;
    u32 size;
};

/** @brief Free the resource copy, then destroy the inherited storage. */
FieldBlobShapeChannel::~FieldBlobShapeChannel()
{
    if (unk14)
    {
        ::operator delete(unk14);
        unk14 = 0;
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
    u8* data = static_cast<FieldBlobShapeChannel*>(other)->unk10;

    unk10 = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(((u32)data + 0x7F) & ~0x7F);

    unk14 = static_cast<u8*>(memalign(0x80, blob->size));

    if (unk14)
    {
        memcpy_guess(reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F), blob, blob->size);
        func_0045B210(this, reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F));
    }
}

/**
 * @brief Copy a resource blob into new aligned storage and bind it to the channel.
 * @param data Resource blob, aligned up to 0x80 bytes before use.
 * @return The bind result, or zero when the storage cannot be allocated.
 */
s32 FieldBlobShapeChannel::bind_blob(u8* data)
{
    unk10 = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(((u32)data + 0x7F) & ~0x7F);

    unk14 = static_cast<u8*>(memalign(0x80, blob->size));

    if (!unk14)
    {
        return 0;
    }

    memcpy_guess(reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F), blob, blob->size);
    return func_0045B210(this, reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F));
}
