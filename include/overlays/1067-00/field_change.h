#ifndef SO3_OVERLAYS_1067_00_FIELD_CHANGE_H
#define SO3_OVERLAYS_1067_00_FIELD_CHANGE_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/release_rings.h"
#include "overlays/1067-00/resource_loader_list.h"

#ifdef __cplusplus
class FieldClass1530A0;
struct FieldList27B5F0;
struct FieldObject1530A0;
#else
typedef struct FieldClass1530A0 FieldClass1530A0;
typedef struct FieldList27B5F0 FieldList27B5F0;
typedef struct FieldObject1530A0 FieldObject1530A0;
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Request removal of registered loaders with the selected load kind.
 * @param list Loader list.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
void field_request_loader_removal(FieldResourceLoaderList* list, s16 load_kind);
}

#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Detach this object and add it to the resident object queue.
 * @param object Object to detach and queue.
 */
void func_0023A6E0(FieldObject1530A0* object);

/**
 * @brief Test whether any listed node has a non-negative word at offset 0x24.
 * @param object Owner of the list.
 * @return One when such a node exists, otherwise zero.
 */
s32 func_0027B5F0(const struct FieldList27B5F0* object);

/**
 * @brief Return whether either of two nested state words is nonzero.
 * @param object Holder of the field context.
 * @return One if either word is nonzero, or zero if the nested state is absent or both words are zero.
 */
s32 func_00291080(const ResidentContextRef* object);
#ifdef __cplusplus
}
#endif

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

/**
 * @brief Test whether either ring holds an entry.
 * @param rings Queue to test.
 * @return True when the delete or the release ring is not empty.
 */
static inline bool rings_have_entries(const FieldClass153590* rings)
{
    s32 next = rings->delete_read + 1;

    if (next >= 128)
    {
        next = 0;
    }

    if (rings->delete_write != next)
    {
        return true;
    }

    next = rings->release_read + 1;

    if (next >= 128)
    {
        next = 0;
    }

    if (rings->release_write != next)
    {
        return true;
    }

    return false;
}

#endif
