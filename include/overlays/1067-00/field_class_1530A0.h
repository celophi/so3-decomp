#ifndef SO3_OVERLAYS_1067_00_FIELD_CLASS_1530A0_H
#define SO3_OVERLAYS_1067_00_FIELD_CLASS_1530A0_H

#include "types.h"
#include "overlays/1067-00/text_001DD3C0.h"

#ifdef __cplusplus
class FieldContextResourceLoader;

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
     * @brief Initialize the object and start the context loader for the resource.
     * @param kind Resource index, or negative for none.
     * @param flags Low six bits stored as separate flag bits at offset 0x2D.
     */
    FieldClass1530A0(s32 kind, s32 flags);

    virtual ~FieldClass1530A0();

    /**
     * @brief Wait for the queued deletes and releases, the start delay and the sound list; then hand over to the
     * loader of the resource (or wait until no scene loader is running), clear the other loaders, wait for the
     * screen transition when asked, notify the owner and delete this object.
     */
    virtual void update();

    u8 unk14[4];
    FieldClass1DD400* unk18;
    FieldContextResourceLoader* loader;
    void* unk20;
    s32 kind;
    s32 unk28;
    u8 policy;
    u8 unk2d_0 : 1;
    u8 unk2d_1 : 1;
    u8 unk2d_2 : 1;
    u8 unk2d_3 : 1;
    u8 unk2d_4 : 1;
    u8 unk2d_5 : 1;
    u8 unk2d_6_7 : 2;
};
#endif

#endif
