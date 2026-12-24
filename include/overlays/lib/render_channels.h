#ifndef SO3_OVERLAYS_LIB_RENDER_CHANNELS_H
#define SO3_OVERLAYS_LIB_RENDER_CHANNELS_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/model.h"
#include "overlays/lib/render_channel.h"

struct LibScreenRect;

#ifdef SO3_FIELD_1070
void* operator new(u32 size, s32 line, const char* file);

extern const char D_335970[];
#endif

#define LIB_VU1_PROGRAM_COUNT 11
#define LIB_TEXTURE_CACHE_MAX_CLUTS 64

/** Partial object with a busy flag that something else clears; the rest is unknown. */
typedef struct LibBusyObject
{
    /**
     * @brief Queue the busy object on a channel.
     * @param channel Channel number.
     * @return Queue status.
     */
    s32 func_004D9A80(u8 channel);

    u8 unk00[0x50];
    volatile u8 busy;
    u8 channel;
} LibBusyObject;

/** Data of each VU1 microprogram, for LibMicrocodeLoader::select_program. */
extern const void* const lib_vu1_programs[LIB_VU1_PROGRAM_COUNT];

/** DMA chain that uploads Lib's resident VU1 microcode. */
extern u8 lib_vu1_upload_chain[];
extern ResidentDmaQueue* D_001B6608;

/**
 * @brief Stop the channel 8 queue and start a 0x291-quadword transfer from the scratchpad.
 * @param address Main memory address.
 * @param scratchpad Scratchpad address.
 */
void func_004D9030(void* address, void* scratchpad);

/**
 * @brief LibScreenText::begin, for modules that only have their own view of the printer.
 * @param object Screen text printer.
 * @param x Left margin in screen pixels.
 * @param y Top line in screen pixels.
 */
void lib_screen_text_begin(void* object, u16 x, u16 y);

/**
 * @brief Compare two strings for equality up to a signed character limit.
 * @param first First string.
 * @param second Second string.
 * @param count Maximum characters to compare; nonpositive limits compare none.
 * @return Zero when the compared characters match, otherwise one.
 */
s32 lib_compare_bounded_strings(const char* first, const char* second, s32 count);

/**
 * @brief Upload an image to a VRAM slot.
 * @param image Decoded image.
 * @param slot VRAM slot.
 * @return Negative on failure.
 */
s32 func_004D8D20(u8* image, s32 slot);

/**
 * @brief Reserve VRAM for a 16 by 16 CT32 image and queue its upload.
 * @param colors Pixels to upload.
 * @param slot VRAM slot to reuse, or -1 for a new one.
 * @return The slot, or -1 when the packet can't be allocated.
 */
s16 func_004D8C20(const void* colors, s32 slot);

/** @brief Fill all of VRAM with zeros, one 256x256 32-bit upload at a time. */
void lib_clear_vram(void);

/**
 * @brief Wait until the object's busy flag clears.
 * @param object Object to wait on.
 */
void lib_busy_object_wait(LibBusyObject* object);

/**
 * @brief Queue the object again when its DMA channel changes.
 * @param object Transfer object implementing the DMA callbacks.
 * @param channel Requested DMA channel.
 */
void lib_busy_object_set_channel(LibBusyObject* object, u8 channel);

/** Area new colour fades cover. */
extern LibScreenRect D_0050CD40;

/** DMA queue of the VIF0 channel. */
extern ResidentDmaQueue* D_001B660C;

void func_004D90B0(void* address, void* scratchpad);

/**
 * One piece of the texture area. The records form a list in address order through previous_block and
 * next_block, starting and ending at record 0. A used record's index is also its texture's cache index.
 */
struct LibTextureBlock
{
    u32 id;
    u32 address;
    u32 size;
    u8 previous_block;
    u8 next_block;
    u8 state;
    u8 stamp;
};

/** Partial value half of a cache entry. */
struct LibTextureEntry
{
    u32 tag;
    LibTextureUser* user;
    u64 tex0;
};

/** Partial 0x2910-byte VRAM texture cache (g_texture_cache). It may sit at the start of scratchpad memory. */
class LibTextureCache
{
public:
    LibTextureCache();

    /**
     * @brief Allocate the texture and CLUT areas in VRAM and reset the cache.
     * @param size Size of the texture area in bytes.
     * @param count Number of CLUTs to hold; rounded up to a power of two, at least 8. At most 64.
     */
    LibTextureCache(s32 size, s32 count);

    /** @brief Empty the cache: one free block over the whole texture area, no textures and no CLUTs. */
    void reset();

    /**
     * @brief Release a texture's block back to the free area.
     * @param index Cache index of the texture.
     */
    void release_block(u32 index);

    /**
     * @brief Release every block no lookup has stamped since the stamps were cleared; with none stamped, empty the cache.
     */
    void release_unstamped();

    /**
     * @brief Detach the user from every cached copy of a texture.
     * @param tag Texture tag.
     * @param id Texture ID.
     */
    void detach_user(u32 tag, u32 id);

    /**
     * @brief Release the most recently used cached copy of a texture.
     * @param tag Texture tag.
     * @param id Texture ID.
     */
    void release_texture(u32 tag, u32 id);

    /**
     * @brief Build the CLUT half of TEX0 for the CLUT a slot last found.
     * @param slot Slot whose CLUT to use.
     * @param entry CLUT entry offset (CSA).
     * @param load_mode 0 to always load the CLUT, 1 to load it and keep CBP 0, 2 not to load it; anything else
     *        loads it and keeps CBP 1.
     * @return CBP, CPSM, CSA and CLD in TEX0's layout.
     */
    u64 get_clut_tex0(s16 slot, s16 entry, s32 load_mode);

    /**
     * @brief Release every used block that overlaps the last bytes of the texture area.
     * @param size Size of the area to clear at the end.
     */
    void release_area_end(u32 size);

    /**
     * @brief Clear the stamp of every block holding a texture ID, and the cache's own stamp.
     * @param id Texture ID.
     */
    void expire_texture(u32 id);

    /** @brief Clear the cache's stamp, the stamp of every block stamped 1, and the CLUT use flags. */
    void clear_stamps();

    /**
     * @brief Check that both VRAM areas were allocated.
     * @return Whether the texture and CLUT slots are valid.
     */
    bool is_allocated() const
    {
        return !(texture_slot == -1 || clut_slot == -1);
    }

    /**
     * @brief Allocate the cache through the resident allocator, or place it at the scratchpad.
     * @param size Object size in bytes.
     * @param heap Heap selector, or EE_SCRATCHPAD.
     * @return The allocated storage.
     */
    static void* operator new(u32 size, s32 heap)
    {
        if (heap == EE_SCRATCHPAD)
        {
            return (void*)EE_SCRATCHPAD;
        }

#ifdef SO3_FIELD_1070
        return ::operator new(size, 102, D_335970);
#else
        return ::operator new(size, heap);
#endif
    }

    /**
     * @brief Release the storage when construction fails, unless it is the scratchpad.
     * @param object Storage to release.
     * @param heap Heap selector passed to operator new.
     */
    static void operator delete(void* object, s32 heap)
    {
        if (object != (void*)EE_SCRATCHPAD)
        {
            ::operator delete(object);
        }
    }

    /**
     * @brief Release the storage unless it is the scratchpad.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        if (object != (void*)EE_SCRATCHPAD)
        {
            ::operator delete(object);
        }
    }

    /**
     * @brief Look up a cached texture, loading it on a miss.
     * @param request Texture to load on a miss, or null to only look.
     * @param tag Request tag.
     * @param id Texture ID.
     * @param slot Slot whose last hit is recorded.
     * @param unk5 Passed to the loader on a miss.
     * @param want_address Nonzero to return the texture's VRAM address.
     * @param user Object whose priority a hit on a user-owned texture lowers.
     * @return VRAM word address of the texture, or 0.
     */
    u32 find_texture(LibImageInfo* request, u32 tag, s32 id, s32 slot, u16 unk5, s32 want_address,
                     LibTextureUser* user);

    /**
     * @brief Look up an image's texture and record a hit for a slot, raising a user-owned texture's priority.
     * @param image Image header whose name and ID identify the texture.
     * @param slot Slot whose last hit is recorded.
     * @param user Object that would own the texture; unused.
     * @return Zero on a hit or for an 'MlPs' image, one when the texture still has to be loaded.
     */
    s32 func_004A6D20(const struct LibImageHeader* image, s32 slot, LibTextureUser* user);

    /**
     * @brief Find an image's CLUT and record a hit for a slot; on a miss, claim the next free CLUT for it.
     * @param image Image header whose name and ID identify the CLUT.
     * @param slot Slot whose CLUT is recorded.
     * @param want_address Nonzero to return the CLUT's VRAM address on a hit.
     * @return The CLUT's VRAM word address (always on a miss), or 0 on a hit without want_address or when every
     *         CLUT is in use.
     */
    u32 acquire_clut(const struct LibImageHeader* image, s32 slot, u8 want_address);

    /**
     * @brief Move an entry to the front of the most-recently-used list.
     * @param index Entry to move; it must not already be at the front.
     */
    void move_to_front(u32 index)
    {
        next[previous[index]] = next[index];
        previous[next[index]] = previous[index];
        next[index] = next[0];
        previous[index] = 0;
        previous[next[0]] = index;
        next[0] = index;
    }

    s16 texture_slot;
    s16 clut_slot;
    u32 unk04;
    LibTextureBlock blocks[LIB_TEXTURE_CACHE_ENTRY_COUNT];
    LibTextureEntry entries[LIB_TEXTURE_CACHE_ENTRY_COUNT];
    u8 next[LIB_TEXTURE_CACHE_ENTRY_COUNT];
    u8 previous[LIB_TEXTURE_CACHE_ENTRY_COUNT];
    s32 texture_size;
    u32 unk220c;
    u32 next_clut;
    u8 unk2214[4];
    LibTextureClut cluts[LIB_TEXTURE_CACHE_MAX_CLUTS];
    u8 unk2618[8];
    u8 clut_used[LIB_TEXTURE_CACHE_MAX_CLUTS];

    u32 texture_address;
    u32 clut_address;
    u8 unk2668[4];
    s32 clut_count;
    s16 slot_entries[LIB_TEXTURE_CACHE_ENTRY_COUNT];
    s16 clut_slot_entries[LIB_TEXTURE_CACHE_MAX_CLUTS];
    u8 stamp;
#ifdef SO3_FIELD_1070
    u8 unk28f1[0xF];
#else
    u8 unk28f1[0x1F];
#endif
};

/** Fixed prefix followed by entry_count image-sequence entries. */
struct LibImageSequenceHeader
{
    u16 entry_count;
    u16 playback_mode;
    u32 duration;
};

/** Image-sequence channel backed by linked FIS chunks. */
class LibImageSequenceChannel : public LibRenderChannel
{
public:
    /** @brief Initialize an empty image-sequence channel. */
    LibImageSequenceChannel();

    /** @brief Release the image-pointer table and destroy the channel base. */
    virtual ~LibImageSequenceChannel();

    /**
     * @brief Select the image for the stored frame position.
     *
     * The sequence duration must be nonzero and covered by its frame durations.
     */
    virtual void update();

    /**
     * @brief Report the stored sequence's image count.
     * @return Image count, or zero when no sequence header is stored.
     */
    virtual s32 get_entry_count();

    /**
     * @brief Read an indexed image pointer.
     * @param index Caller-validated image index.
     * @return Image pointer at index.
     */
    virtual void* get_entry(s32 index);

    /**
     * @brief Bind a resource record and build its image-pointer table.
     *
     * Offsets are relative to the first image chunk in the chain.
     * Rebinding does not release an older entry table.
     * @param record Resource record containing inline or resolved image chunks.
     * @param use_inline True to select inline chunks even when a data pointer is set.
     * @return True when a sequence is found and its pointer table is allocated.
     */
    bool bind_record(LibRenderDataRecord* record, bool use_inline);

    /**
     * @brief Bind the selected record from the source resource.
     * @return True when no record is bound or binding succeeds; false for a missing resource or failed binding.
     */
    bool load_resource();

    s32 frame;
    LibRenderDataRecord* target;
    void** entries;
    const LibImageSequenceHeader* sequence;
    LibResourceBuffer* resource;
};
/**
 * DMA submission that sends a VIF0 tag chain, picked by its channel byte from the global table or, from 0x80 up, from
 * its own; the queue helpers above use it through LibBusyObject. Vtable D_178E70 in main data.
 */
class LibVif0Channel : public DmaSubmission
{
public:
    /** @brief Start idle with no channel and seed VU0's random register. */
    LibVif0Channel();

    /**
     * @brief Mark the transfer done.
     * @param dma_channel DMA channel; unused.
     */
    virtual void complete_dma(u32 dma_channel);

    /**
     * @brief Start the channel's VIF0 tag chain.
     * @param dma_channel DMA channel; unused.
     */
    virtual void submit_dma(u32 dma_channel);

    u8 unk04[0x4C];
    volatile u8 busy;
    u8 channel;
    u8 unk52[2];
    u32 unk54;
    u32 tags[18];
};

/** Rectangle in screen pixels. Lib's colour fades cover it. */
struct LibScreenRect
{
    /** @brief Clear the rectangle. */
    inline LibScreenRect();

    /**
     * @brief Set the rectangle.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Width.
     * @param height Height.
     */
    LibScreenRect(s32 x, s32 y, s32 width, s32 height) : x(x), y(y), width(width), height(height)
    {
    }

    s32 x;
    s32 y;
    s32 width;
    s32 height;
};

/**
 * @brief Set the area and depth that new colour fades use.
 * @param rect Area in screen pixels.
 * @param depth Depth the fades draw at.
 */
void lib_set_color_fade_area(const LibScreenRect* rect, s32 depth);

/**
 * @brief Set the area and depth that new colour fades use.
 * @param rect Area in screen pixels.
 * @param depth Depth the fades draw at.
 */
static inline void lib_set_color_fade_area(const LibScreenRect& rect, s32 depth)
{
    lib_set_color_fade_area(&rect, depth);
}

/** Partial 0x28-byte screen text printer g_screen_text (vtable D_178E90); its data comes before the vptr. */
class LibScreenText
{
public:
    /** @brief Start without a font, with a 0x2000-quadword text packet. */
    LibScreenText() : shared_font(0), font_image(0), packet(new (0) LibPacketBuffer(0x2000))
    {
        unk18 = 0;
        depth = 0xFFFF;
    }

#ifdef SO3_FIELD_1070
    /**
     * @brief Start without a font.
     * @param quadwords Size of the text packet in quadwords.
     */
    inline LibScreenText(s32 quadwords);
#endif

    /**
     * @brief Set the default colours and cell size for the display's scale, put the cursor at a screen position
     *        and start the text packet with the font's drawing state.
     * @param x Left margin in screen pixels.
     * @param y Top line in screen pixels.
     */
    void begin(u16 x, u16 y);

    /**
     * @brief Load and decode the font unless one is attached, upload it to its VRAM slot and restart the text at
     *        the top-left corner.
     */
    void load_font();

    s16 left;
    s16 cursor_y;
    s16 cursor_x;
    s16 cell_width;
    s16 cell_height;
    u8 unk0a[2];
    u32 depth;
    u32 color;
    u32 shadow_color;
    u8 unk18;
    u8 shared_font;
    u8 unk1a[2];
    u8* font_image;
    LibPacketBuffer* packet;

    /** @brief Destroy the printer. */
    virtual ~LibScreenText();
};

#endif
