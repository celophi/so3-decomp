#ifndef SO3_OVERLAYS_1067_00_CHARACTER_RESOURCES_H
#define SO3_OVERLAYS_1067_00_CHARACTER_RESOURCES_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/script_field_commands.h"

#ifdef __cplusplus
class FieldClass152270;
class FieldClass1522C0;
struct FieldLateNodes;
class FieldSceneResourceRequest;
#else
typedef struct FieldClass152270 FieldClass152270;
typedef struct FieldClass1522C0 FieldClass1522C0;
typedef struct FieldLateNodes FieldLateNodes;
typedef struct FieldSceneResourceRequest FieldSceneResourceRequest;
#endif

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

/** Partial resource-list link; the complete node extent is unknown. */
typedef struct FieldResourceListNode
{
    u8 unk00[8];
    struct FieldResourceListNode* next;
} FieldResourceListNode;

/** Partial resource-list owner with an embedded sentinel. */
typedef struct FieldResourceList14
{
    u8 unk00[0x14];
    FieldResourceListNode unk14;
} FieldResourceList14;

/** Resource sizes, base file key, auxiliary file offset and file ranges for a field selection. */
typedef struct FieldResourceDescriptor
{
    u32 byte_count;
    u32 unk04;
    u32 unk08;
    s16 file_key;
    s16 first_range;
    s8 unk10;
    u8 auxiliary_file_offset;
    u8 range_count;
    s8 unk13;
} FieldResourceDescriptor;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
void field_release_scene_resource_requests(FieldLateNodes* object);

/**
 * @brief Destroy every listed object whose key matches.
 * @param list Resource list to walk.
 * @param key Key of the objects to destroy.
 */
void func_00201CF0(FieldResourceList14* list, s32 key);

/**
 * @brief Release the requests of every loader in the manager's list.
 * @param manager Loader manager.
 */
void func_0021F760(FieldClass1522C0* manager);

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 * @param manager Loader manager.
 */
void func_0021F860(FieldClass1522C0* manager);

/**
 * @brief Point a scene-resource loader at one file range of the current field's resource.
 * @param loader Loader to set up.
 * @param key Range index, also kept as the loader's key.
 * @return Always 1.
 */
s32 func_0021F530(FieldClass152270* loader, s32 key);

/**
 * @brief Find a node by key and invoke its release handler.
 * @param manager Node-list manager.
 * @param key Key to search.
 * @param unused Unused third argument.
 */
void func_0021F900(void* manager, u32 key, u32 unused);

/**
 * @brief Report the state byte of the callback registered for a key.
 * @param manager Callback manager.
 * @param key Callback key.
 * @param unused Unused.
 * @return The callback's state byte at offset 0x15, or 0xFE when no callback has the key.
 */
u8 func_0021F960(void* manager, u32 key, u32 unused);

/**
 * @brief Find the first record of a kind whose buffer address is nonzero.
 * @param loader Loader whose records are searched.
 * @param kind Record kind to find.
 * @return The record, or null when none qualifies.
 */
struct FieldSceneResourceRequest* func_0025F240(struct FieldSceneResourceLoader* loader, u8 kind);

extern FieldResourceDescriptor D_303CB0[];

/**
 * @brief Compute a scaled value from the resident word, with a minimum of 0x400.
 * @param object Holder of the field context; unused.
 * @return Scaled value, or 0x400 when the calculation is smaller.
 */
s32 func_002910D0(const ResidentContextRef* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
struct FieldLateNodePrefix
{
    u8 unk00[0x18];
};

struct FieldLateNode20 : FieldLateNodePrefix
{
    virtual void unk00();

    virtual void unk04();

    virtual void unk08();

    u8 unk1C[4];
};

struct FieldLateNodes
{
    u8 unk00[0x1C];
    FieldLateNode20* nodes;
    u8 unk20[4];
    s32 count;
};

/** 0x94-byte field list with its secondary list base at offset 0x14. */
class FieldClass1522C0 : public FieldListObject, public FieldClass1502A0
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    /** @brief Initialize the inherited node and list. */
    FieldClass1522C0()
    {
        unk90 = 0;
    }

    virtual ~FieldClass1522C0();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this node and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
    virtual void update();

    /**
     * @brief Find the loader registered for a key.
     * @param key Loader key.
     * @return The loader, or null when none has the key.
     */
    FieldClass152270* find_loader(u32 key);

    u8 unk8c[4];
    FieldClass1DD400* unk90;
};

/** Scene-loader record whose native array stride is 32 bytes. */
class FieldSceneResourceRequest : public FieldResourceRequest
{
public:
    FieldSceneResourceRequest();

    u8 unk1c[4];
};

/** Resource loader whose 0x3C word is initialized by its native constructor. */
class FieldClass152270 : public FieldHeapSceneResourceLoader
{
public:
    /** @brief Initialize the scene-resource loader. */
    FieldClass152270();

    /** @brief Release the scene-resource loader. */
    virtual ~FieldClass152270();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Allocate the scene-resource buffer or advance an existing read.
     * @param cancel_request Nonzero prevents a new read and is forwarded for an active read.
     */
    virtual void update_requests(s32 cancel_request);

    /** @brief Submit the scene-resource request. */
    virtual void start_current_read();

    /** @brief Advance the scene-resource request. */
    virtual void advance_requests();

    /** @brief Release the counted records and their scene-resource registration. */
    virtual void release_requests();

    u8 unk34[4];
    s32 unk38;
    void* unk3c;
};

/**
 * @brief Find the loader registered for a key.
 * @param key Loader key.
 * @return The loader, or null when none has the key.
 */
inline FieldClass152270* FieldClass1522C0::find_loader(u32 key)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

    for (;;)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        if (key == static_cast<FieldClass152270*>(node)->unk38)
        {
            return static_cast<FieldClass152270*>(node);
        }
    }

    return 0;
}

/** 0x64-byte loader created by the script command at 0x1F2B00. */
class FieldClass152220 : public FieldClass152270
{
public:
    /** @brief Initialize the byte-buffer loader. */
    FieldClass152220()
    {
        load_kind = 0;
    }

    virtual ~FieldClass152220();

    /**
     * @brief Advance resource-block decoding or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);

    u8* unk40;
    s32 unk44;
    ResidentDecodeStream unk48;
};

/** Scene-resource loader with vtable D_1521C0 in main data. */
class FieldClass1521C0 : public FieldClass152270
{
public:
    /** @brief Initialize the loader. */
    FieldClass1521C0()
    {
        load_kind = 3;
    }

    virtual ~FieldClass1521C0();

    /**
     * @brief Advance the loader or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);
};
#endif

#endif
