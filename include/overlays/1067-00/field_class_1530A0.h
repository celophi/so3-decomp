#ifndef SO3_OVERLAYS_1067_00_FIELD_CLASS_1530A0_H
#define SO3_OVERLAYS_1067_00_FIELD_CLASS_1530A0_H

#include "types.h"
#include "overlays/1067-00/text_001DD3C0.h"

#ifdef __cplusplus
/** Partial FieldListObject subclass with vtable D_1530A0 in main data; the 0x30-byte object comes from the Lib heap. */
class FieldClass1530A0 : public FieldListObject
{
public:
    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Byte count.
     * @return Object storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Initialize the object.
     * @param kind Value stored at offset 0x24.
     * @param flags Low six bits stored as separate flag bits at offset 0x2D.
     */
    FieldClass1530A0(s32 kind, s32 flags);

    virtual ~FieldClass1530A0();

    u8 unk14[4];
    FieldClass1DD400* unk18;
    u8 unk1c[0x14];
};
#endif

#endif
