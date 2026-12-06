#ifndef SO3_OVERLAYS_LIB_SCENE_H
#define SO3_OVERLAYS_LIB_SCENE_H

#include "types.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/lod_controller.h"

#ifdef __cplusplus
class LibAnimation;
class LibCamera;
class LibCameraContext;
class LibClass1728E0;
class LibDisplayManager;
struct LibEntryMetadata;
class LibGridBase;
class LibLightList;
class LibObject1751A0;
class LibRenderer;
class LibScene;
class LibUpdateList;
struct ResidentResourceHeader;
#else
typedef struct LibAnimation LibAnimation;
typedef struct LibCamera LibCamera;
typedef struct LibCameraContext LibCameraContext;
typedef struct LibClass1728E0 LibClass1728E0;
typedef struct LibDisplayManager LibDisplayManager;
typedef struct LibEntryMetadata LibEntryMetadata;
typedef struct LibGridBase LibGridBase;
typedef struct LibLightList LibLightList;
typedef struct LibObject1751A0 LibObject1751A0;
typedef struct LibRenderer LibRenderer;
typedef struct LibScene LibScene;
typedef struct LibUpdateList LibUpdateList;
typedef struct ResidentResourceHeader ResidentResourceHeader;
#endif

#define LIB_ENTRY_MANAGER_SLOT_COUNT 16
#ifdef __cplusplus
/** Scene that owns the runtime resource-entry table. */
typedef LibScene LibEntryManager;
#endif

enum
{
    LIB_ENTRY_HAS_NAMES = 1,
    LIB_ENTRY_KIND_LIGHT = 2,
    LIB_ENTRY_KIND_CAMERA = 3,
    LIB_ENTRY_NAME_COMPARE_LENGTH = 16
};

/** Runtime handle and source metadata for one resource entry. */
typedef struct LibManagedEntry
{
    u8 unk00;
    u8 unk01[3];
    u32 unk04;
    void* handle;
    LibEntryMetadata* metadata;
} LibManagedEntry;

/** Resource flags and signed entry count used by table searches. */
typedef struct LibEntryTableHeader
{
    u32 flags;
    s32 count;
} LibEntryTableHeader;

/** One 16-byte value, copied as a quadword. */
typedef struct LibQuadword
{
    unsigned __int128 value;
} LibQuadword;

typedef struct WordGetterOwnertext_0046AE20
{
    u8 unk00[0x8];
    u32 unk08;
    u32 unk0c;
    u8 unk10[0x38];
    u32 unk48;
    u8 unk4c[0x4];
    u32 unk50;
    u8 unk54[0x5C];
    u32 unkb0;
    u32 unkb4;
    u32 unkb8;
    u32 unkbc;
} WordGetterOwnertext_0046AE20;

/** Four aligned floats; the C view of a Lib vector. */
typedef struct LibFloat4
{
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) LibFloat4;

/** Partial fixed-capacity list of key bytes with a parallel array of vectors. */
typedef struct LibKeyedVectorList
{
    u8 unk00[0xB0];
    u8* keys;
    LibFloat4* values;
    u8 unkB8[8];
    s32 capacity;
    s32 count;
} LibKeyedVectorList;

/**
 * @brief Create the runtime objects for a loaded scene's entries and hook them up to the display, lists and renderer.
 * @param scene Scene whose data is loaded.
 * @param display Display the scene draws to.
 * @param list Update list the objects join.
 * @param lights Light list (g_light_list) the scene's lights are appended to.
 * @param manager Display manager.
 * @param renderer Renderer.
 * @param flag Nonzero to build the model packets straight away; boot always passes one.
 * @return One, or zero when the data has no object block or an object couldn't be created.
 */
extern "C" s32 lib_scene_build_objects(LibScene* scene, LibCameraContext* display, LibUpdateList* list, LibLightList* lights,
                                        LibDisplayManager* manager, LibRenderer* renderer, u8 flag);

#ifdef __cplusplus

/**
 * @brief Add an object to the first retained set, reusing a free slot first.
 * @param object Object to retain.
 * @param kind Kind byte stored with it.
 */
extern "C" void func_00428D20(LibListObject* object, u8 kind);

/**
 * @brief Add an object to the second retained set, reusing a free slot first.
 * @param object Object to retain.
 * @param kind Kind byte stored with it.
 */
extern "C" void func_00428A50(LibListObject* object, u8 kind);

extern LibClass173080 D_507C40;

/**
 * @brief Lay out the builder's rays: random angles kept apart (the spacing halves after ten failed tries) and two
 *        random lengths per segment, tracking the longest.
 * @param builder Builder whose rays to allocate and fill.
 */
extern "C" void func_00421D80(LibClass1728E0* builder);

/**
 * @brief Set the links up from the nodes' current transforms: each node starts at its transform's position at rest
 *        with its orientation copied, each link's rest length becomes the current distance, the nodes are grouped
 *        along their links, and the group buffer is reallocated for the group count.
 * @param owner Link system.
 */
extern "C" void func_00428670(LibClass173050* owner);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Store two pointers in the receiver at offsets 0x14 and 0x18.
 * @param object Receiver to update.
 * @param first Pointer stored at offset 0x14.
 * @param second Pointer stored at offset 0x18.
 */
void func_004214C0(void* object, void* first, void* second);

/**
 * @brief Release the scene's entries (detach and free what they created).
 * @param scene Scene.
 */
void lib_scene_release_entries(LibEntryManager* scene);

/**
 * @brief Replace the scene's data with already decoded data it doesn't own.
 * @param scene Scene.
 * @param data Decoded scene resource.
 */
void lib_scene_use_data(LibEntryManager* scene, u8* data);

/**
 * @brief Replace the scene's data by decoding a scene resource into a buffer the scene owns.
 * @param scene Scene.
 * @param source Compressed scene resource.
 */
void lib_scene_load_data(LibEntryManager* scene, struct ResidentResourceHeader* source);

/**
 * @brief Find a camera entry matching its name and state filters.
 * @param object Manager supplying the entry table.
 * @param name Entry name; null or empty accepts any name.
 * @return Matching entry handle, or null.
 */
void* lib_find_camera_entry(LibEntryManager* object, const char* name);

/**
 * @brief Find a light entry whose metadata passes the state and name filters.
 * @param manager Runtime entry table and source resource header.
 * @param name Name to compare, or null or empty to accept any name.
 * @return The first matching light handle, or null.
 */
void* lib_find_light_entry(LibEntryManager* manager, const char* name);

/**
 * @brief Add bits to the object's flags.
 * @param object Receiver.
 * @param flags Flag bits to add.
 */
void lib_object_add_flags(void* object, u16 flags);

/**
 * @brief Read the signed child-entry count for an indexed resource entry.
 * @param manager Runtime resource-entry manager.
 * @param index Entry index.
 * @return Signed child-entry count stored in the entry's metadata.
 */
s32 lib_get_entry_child_count(LibEntryManager* manager, s32 index);

/**
 * @brief Read one child entry index from an entry's data.
 * @param manager Runtime entry table and source resource header.
 * @param entry_index Index of the parent entry.
 * @param child Position in the parent's child list.
 * @return Entry index of the child.
 */
s32 lib_get_entry_child_index(LibEntryManager* manager, s32 entry_index, s32 child);

/**
 * @brief Get the handle of one child of an entry.
 * @param manager Runtime entry table and source resource header.
 * @param entry_index Index of the parent entry.
 * @param child Position in the parent's child list.
 * @return Handle of the child entry.
 */
void* lib_get_entry_child(LibEntryManager* manager, s32 entry_index, s32 child);

/**
 * @brief Copy an entry's name into a buffer.
 * @param manager Runtime entry table and source resource header.
 * @param index Entry index.
 * @param name Buffer of at least seventeen bytes; emptied first.
 * @return name, or null when the resource has no names.
 */
char* lib_copy_entry_name(LibEntryManager* manager, s32 index, char* name);

/**
 * @brief Copy the name of the entry that owns a handle into a buffer.
 * @param manager Runtime entry table and source resource header.
 * @param handle Entry handle to look for.
 * @param name Buffer of at least seventeen bytes; emptied first.
 * @return name, or null when the resource has no names or no entry owns the handle.
 */
char* lib_copy_handle_entry_name(const LibEntryManager* manager, void* handle, char* name);

/**
 * @brief Set resource state for eligible renderable entries.
 * @param manager Runtime resource-entry manager.
 */
void func_004724A0(LibEntryManager* manager);

/**
 * @brief Locate an entry's data after its optional sixteen-byte name.
 * @param manager Manager supplying the resource format flag.
 * @param metadata Source entry metadata.
 * @return Metadata-relative entry data, skipping the name when present.
 */
void* lib_get_entry_data(LibEntryManager* manager, LibEntryMetadata* metadata);

/**
 * @brief Update eligible renderable entries that pass the metadata flag filter.
 * @param manager Runtime resource-entry manager.
 */
void lib_update_renderable_entries(LibEntryManager* manager);

/**
 * @brief Turn fogging on or off for the scene's models and its emitters' image models.
 * @param manager Scene.
 * @param enabled Nonzero for fog.
 * @param check Nonzero to skip entries with metadata flag 0x4.
 */
void func_004728A0(LibEntryManager* manager, u8 enabled, s32 check);

/**
 * @brief Find the next renderable entry after the entry that owns a handle.
 * @param manager Runtime entry table and source resource header.
 * @param handle Handle of the current entry, as returned by lib_find_renderable_entry.
 * @return The next entry of kind 1 or 8 that passes the state filter, or null.
 */
void* lib_find_next_renderable_entry(const LibEntryManager* manager, void* handle);

/**
 * @brief Find the index of the entry that owns a handle.
 * @param manager Runtime entry table and source resource header.
 * @param handle Entry handle to look for.
 * @return Index of the first entry with metadata whose handle matches, or -1.
 */
s32 lib_find_entry_index(const LibEntryManager* manager, void* handle);

/**
 * @brief Find a renderable entry of kind 1 or 8 whose metadata passes the state and name filters.
 * @param manager Runtime entry table and source resource header.
 * @param name Name to compare, or null or empty to accept any name.
 * @return The first matching renderable handle, or null.
 */
void* lib_find_renderable_entry(LibEntryManager* manager, const char* name);

/**
 * @brief Find a transform entry (metadata state 1 or 3) by name.
 * @param manager Runtime entry table and source resource header.
 * @param name Name to compare, or null or empty to accept any name.
 * @return The first matching transform handle, or null.
 */
void* lib_find_transform_entry(LibEntryManager* manager, const char* name);

/**
 * @brief Hide or show every loaded, active entry of a scene, except kind 0x17.
 * @param scene Scene whose entries change.
 * @param hidden Nonzero to hide, zero to show.
 */
void func_00472A00(LibEntryManager* scene, bool hidden);

/**
 * @brief Copy one 16-byte value and return the copy.
 * @param destination Destination value.
 * @param source Source value.
 * @return The copied value.
 */
LibQuadword func_004790D0(LibQuadword* destination, const LibQuadword* source);

/** Return the word at receiver offset 0x8. */
u32 func_00478F70(const void* object);

/** Store a byte at 0x59C and set bit 0 of the byte at 0x59D. */
void func_00479160(void* object, u8 value);

/**
 * @brief Increment the byte at receiver offset 0x790.
 * @param object Receiver containing the counter byte.
 */
void func_00479180(void* object);

/**
 * @brief Append a handle when the collection has fewer than sixty-four entries.
 * @param collection Destination collection.
 * @param object Handle to append.
 */
void lib_append_entry_handle(LibEntryHandleCollection* collection, void* object);

/**
 * @brief Copy a vector into the receiver's field at offset 0x850.
 * @param object Receiver to update.
 * @param value Source vector.
 */
void func_004C94D0(void* object, const unsigned __int128* value);
#ifdef __cplusplus

/**
 * @brief Clear the populated entries bound to a target, when the animation has entries.
 * @param object Animation object.
 * @param target Bound target to remove.
 */
void func_004B3D80(LibAnimation* object, const void* target);

}
#endif

extern "C" {

    void func_00479EF0(LibKeyedVectorList* list, u8 key, const LibFloat4* value);

    void func_00479F50(LibKeyedVectorList* list, u8 key, const LibFloat4* value);

    void func_0046B480(LibObject1751A0* holder, LibGridBase* reference);
}

/**
 * Scene built from a scene resource: the runtime table of its entries and the objects made for them, with vtable
 * D_175320 in main data.
 */
class LibScene : public LibListObject
{
public:
    /** @brief Start with no data, entries or slot objects. */
    LibScene();

    /** @brief Release the entries unless the scene keeps them, queue unborrowed data for release, then destroy the list object. */
    virtual ~LibScene();

    /**
     * @brief Create an object of one kind for an entry.
     * @param kind Object kind.
     * @return The new object, or null.
     */
    virtual void* func_00471480(u8 kind);

    /**
     * @brief Create a camera.
     * @param context Resident context the camera starts from.
     * @return The new camera, or null when allocation fails.
     */
    virtual LibCamera* func_00471440(void* context);

    /** @brief Virtual slot 0x24. */
    virtual void* func_0046DE90(void* unk1, void* unk2, void* record);

    /** @brief Virtual slot 0x28. */
    virtual void* func_0046C540(void* record);

    /**
     * @brief Create an object of kind 0x11; the base scene ignores the shape and data.
     * @param shape Emitter shape.
     * @param data Shape data.
     * @return The new object, or null.
     */
    virtual void* func_0046BA00(u8 shape, void* data);

    /** @brief Virtual slot 0x30. */
    virtual void* func_0046C180(void* unk1, void* unk2, void* record);

    u8* data;
    LibManagedEntry* entries;
    u32 unk1c;
    LibEntryTableHeader* header;
    LibRenderer* renderer;
    LibUpdateList* update_list;
    LibLightList* light_list;
    LibDisplayManager* display_manager;
    LibAnimation* unk34[LIB_ENTRY_MANAGER_SLOT_COUNT];
    char (*link_names)[LIB_ENTRY_NAME_COMPARE_LENGTH];
    s32 link_count;
    LibEntryManager* linked;
    LibListReceiver unk80;
    s32 cached_entry_index;
    u32 unk98;
    u8 data_borrowed;
    u8 unk9D;
    u8 unk9E;
    u8 unk9f[LIB_ENTRY_MANAGER_SLOT_COUNT];
};
#ifdef __cplusplus

/** Partial packet builder base with vtable D_1728C0 in main data; its two builder slots are pure. */
class LibClass1728C0 : public LibListSentinel
{
public:
    LibClass1728C0()
    {
    }

    virtual ~LibClass1728C0()
    {
    }

    /**
     * @brief Write the object's GIF data at a cursor.
     * @param cursor Where to write.
     * @param x Centre x, in screen pixels.
     * @param y Centre y, in screen pixels.
     * @param color Packed RGB color the object's own color is modulated by.
     * @param scale Size scale.
     * @param angle Rotation in radians.
     * @param alpha Opacity scale.
     * @param scale_x Horizontal stretch.
     * @param scale_y Vertical stretch.
     * @return The cursor after the data.
     */
    virtual void* func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha,
                                float scale_x, float scale_y) = 0;

    /**
     * @brief Return the size of the object's packet.
     * @return Size, in quadwords.
     */
    virtual s32 func_00424860() = 0;

    float axis_offset;
};

/** 0x40-byte link from one LibClass173070 node to another. */
struct LibClass173070Link
{
    LibVector4 unk00;
    LibVector4 unk10;
    u8 flags;
    u8 blocked;
    u8 unk22[2];
    float unk24;
    float rest_length;
    float stiffness;
    float unk30;
    float unk34;
    LibClass173070* target;
    u8 unk3c[4];

    LibClass173070Link() {}
};
/** Partial Lib class with vtable D_175320 in main data; its destructor is func_004792A0. */
class LibClass175320
{
public:
    /** @brief Destroy the object. */
    virtual ~LibClass175320();
};

/**
 * @brief Set a light list's ambient colour, clamping negative channels to zero.
 * @param lights Light list.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 */
static inline void lib_light_list_set_ambient(LibLightList* lights, float red, float green, float blue)
{
    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->unk310.x = red;
    lights->unk310.y = green;
    lights->unk310.z = blue;
}

/**
 * Update list that is also a list object, with vtables D_0014FCB0 and D_0014FCE8 in main data (main's
 * ResidentUpdateList), made by lib_initialize.
 */
class LibResidentUpdateList : public LibUpdateList, public LibListObject
{
public:
    /** @brief Start with unk8c clear. */
    LibResidentUpdateList() : unk8c(0)
    {
    }

    virtual ~LibResidentUpdateList();

    u32 unk8c;
};
#endif

#endif
