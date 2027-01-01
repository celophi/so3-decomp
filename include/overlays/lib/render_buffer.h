#ifndef SO3_OVERLAYS_LIB_RENDER_BUFFER_H
#define SO3_OVERLAYS_LIB_RENDER_BUFFER_H

#include "types.h"
#include "main/decode.h"
#include "sdk/main/libkernl_00121940.h"
#include "gs.h"
#include "ee.h"
#include "main/main.h"
#include "main/dma_queue.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_header.h"

class FieldRuntime;
class LibDrawBuffer;
struct LibDrawSettings;
struct LibImageResource;
class LibListSentinel;
struct LibRenderDataRecord;
class LibResourceBuffer;
struct LibResourceChunkHeader;

#define LIB_IMAGE_CHUNK_MAGIC 0x00534946

#define LIB_DRAW_QWORD_SIZE 16
#define LIB_DRAW_INFO_VU_QWORDS 7
#define LIB_DRAW_STATE_VU_QWORDS 14
#define LIB_VERTEX_STEP_COUNT 4
#define LIB_DRAW_BATCH_HAS_STATE 0x1
#define LIB_DRAW_BATCH_EMITTER_SOURCE 0x4
#define LIB_DRAW_BATCH_RESEND_STATE 0x8
#define LIB_DRAW_ALPHA_SUBTRACT 0x42
#define LIB_DRAW_REGISTER_WRITES 4
#define LIB_DRAW_AD_REGISTERS 0xEEEEEEEE

/** GIF register list and tag for each primitive's vertices: ST, RGBAQ and XYZF2. */
#define LIB_DRAW_VERTEX_REGISTERS (GIF_REGISTER_ST | (GIF_REGISTER_RGBAQ << 4) | (GIF_REGISTER_XYZF2 << 8))
#define LIB_DRAW_PRIMITIVE_TAG (GIF_TAG_NREG(3) | GIF_TAG_PRE | GIF_TAG_EOP)

#define LIB_DRAW_TEXTURE_PACKET_SIZE 48

#define LIB_DRAW_BATCH_VERTEX_COUNT 40
#define LIB_DRAW_BATCH_PRIMITIVE_COUNT 32
#define LIB_DRAW_BATCH_STRIDE 0xC00

#define LIB_DRAW_COMMAND_HEADER_WORDS 16
#define LIB_DRAW_BUFFER_TEXTURE_COUNT 8

/** Values of LibRenderDataRecord::storage_kind. */
enum
{
    RENDER_DATA_INLINE = 0,
    RENDER_DATA_SHARED = 1,
    RENDER_DATA_OFFSET = 4,
    RENDER_DATA_RESOLVED = 5
};

/**
 * @brief Point a resource's second cursor at its first record, 0x70 bytes into its storage.
 * @param resource Resource to rewind.
 */
void func_004D5BB0(LibResourceBuffer* resource);

/**
 * @brief Point a resource's record cursor at its first part record.
 * @param resource Resource to rewind.
 */
void func_004D5C10(LibResourceBuffer* resource);

/**
 * @brief Return a resource's own payload, after the chunk header.
 * @param resource Resource to read.
 * @return Payload pointer, or null without storage.
 */
u8* func_004D5B50(LibResourceBuffer* resource);

/** ALPHA_1 value for each blend mode. */
extern const u64 g_blend_mode_alphas[];

    /**
     * @brief Start a primitive of some vertices, flushing the buffer first when they wouldn't fit in 40.
     * @param buffer Draw buffer.
     * @param count Vertices in the primitive.
     */
    void lib_draw_buffer_begin_primitive(LibDrawBuffer* buffer, s32 count);

    /**
     * @brief Add an image's texture to the draw buffer's next texture slot.
     * @param buffer Draw buffer.
     * @param resource Resource whose chunk list holds the image.
     * @return The slot, or -1 when the resource has no image chunk or every slot is taken.
     */
    s32 lib_draw_buffer_add_texture(LibDrawBuffer* buffer, const LibImageResource* resource);

    /**
     * @brief Start a new packet in the draw buffer's current command buffer, then stop the DMA queue it goes out on.
     * @param buffer Draw buffer.
     * @param unk3C Stored in the setup packet at 0x3C.
     * @param unk3D Stored in the setup packet at 0x3D.
     */
    void lib_draw_buffer_begin(LibDrawBuffer* buffer, u8 unk3C, u8 unk3D);

    /**
     * @brief Copy out any pending vertices, then write the draw state the next primitives use.
     *
     * Sets the texture, blend, primitive tags and the settings' other parameters, and marks the state for the next batch.
     * @param buffer Draw buffer.
     * @param settings Settings to apply.
     */
    void lib_draw_buffer_apply_settings(LibDrawBuffer* buffer, LibDrawSettings* settings);

    /**
     * @brief Close the scratchpad batch and copy it into the command buffer.
     *
     * Writes each block's DMA tag and VIF codes, pads the streams to whole quadwords, then waits for the previous copy
     * and starts this one. A batch that wouldn't fit in the command buffer is dropped and its vertices stay pending.
     * @param buffer Draw buffer.
     */
    void lib_draw_buffer_flush_batch(LibDrawBuffer* buffer);

    /**
     * @brief Copy out any pending vertices, then lay out the next scratchpad batch and switch to the other half.
     * @param buffer Draw buffer.
     */
    void lib_draw_buffer_start_batch(LibDrawBuffer* buffer);

/** Partially known payload header with an offset to its data. */
struct LibResourcePayloadHeader
{
    u8 unk00[8];
    u32 data_offset;
};

/** Rendering-resource base with its virtual pointer after two state bytes. */
class LibRenderResource
{
public:
    u8 unk00;
    u8 unk01;

    /** @brief Clear the resource state bytes. */
    LibRenderResource()
    {
        unk00 = 0;
        unk01 = 0;
    }

    virtual ~LibRenderResource()
    {
    }

    /**
     * @brief Return the resource's first data block.
     * @return Data pointer, or null.
     */
    virtual void* get_data() = 0;

    /**
     * @brief Resolve a stored byte offset relative to the resource payload.
     * @param offset Pointer to the stored byte offset.
     * @return Resolved pointer, or null.
     */
    virtual void* resolve_offset(const u32* offset) = 0;

    /**
     * @brief Find an indexed entry across the resource's children; the base has none.
     * @param index Entry index.
     * @return Null.
     */
    virtual void* find_child_data(s32 index)
    {
        return 0;
    }

    /** @brief Let go of the textures of every image the resource holds. */
    void release_textures();
};

/** Resource storage with borrowed-data and manager-registration state. */
class LibResourceBuffer : public LibRenderResource
{
public:
    /** @brief Initialize the resource pointers and state flags. */
    LibResourceBuffer()
    {
        data = 0;
        payload_override = 0;
        children = 0;
        external_data = 0;
        unk1d = 0;
        registered = 0;
    }

    /** @brief Unregister the resource and release owned data. */
    virtual ~LibResourceBuffer();

    /** @brief Unregister the resource from the resource manager if it is registered. */
    void unregister();

    /**
     * @brief Read the data referenced by the resource payload header.
     * @return Data pointer, or null when storage or the stored data offset is zero.
     */
    virtual void* get_data();

    /**
     * @brief Resolve a stored byte offset relative to the resource payload.
     *
     * Borrowed storage has a 16-byte prefix. Owned storage is aligned to
     * 128 bytes before skipping that prefix. Nonzero offsets require storage.
     * @param offset Pointer to the stored byte offset.
     * @return Resolved pointer, or null when the stored offset is zero.
     */
    virtual void* resolve_offset(const u32* offset);

    /**
     * @brief Find an indexed entry across the linked child resources.
     *
     * Skip children whose entry count is zero or negative.
     * @param index Entry index across the children; negative values reach the first nonempty child.
     * @return Entry pointer, or null when no child supplies the index.
     */
    virtual void* find_child_data(s32 index);

    /**
     * @brief Return the record at a resource's second cursor and move that cursor to the next one.
     * @return The record, or null at the end.
     */
    void* func_004D5A90();

    /**
     * @brief Return the record at a resource's cursor and move the cursor to the next one.
     * @return The record, or null at the end.
     */
    void* func_004D5AC0();

    /**
     * @brief Borrow data for a resource and register it with the image registry.
     * @param data Data the resource doesn't own.
     */
    void borrow_data(void* data);

    void* data;
    void* record_cursor;
    void* unk10;
    void* payload_override;
    LibListSentinel* children;
    u8 external_data;
    u8 unk1d;
    u8 registered;
    u8 unk1f;
};

/** Header shared by the linked image and sequence chunks. */
struct LibResourceChunkHeader
{
    u32 magic;
    u32 payload_size;
    u32 previous_offset;
    u32 next_offset;
};

/** Resource record prefix whose data word can hold an offset or resolved pointer. */
struct LibRenderDataRecord
{
    u32 next_offset;
    s16 storage_kind;
    s16 index;
    u32 key08;
    u32 key0c;
    u8 unk10[0x10];
    void* resolved_data;
    u32 unk24;

    union
    {
        void* data;
        u32 data_offset;
    };

    u32 unk2c;
};

/** Partial header of an image's data; a shared record finds its image by the two keys. */
struct LibImageDataHeader
{
    u8 unk00[4];
    u32 first_key;
    u32 second_key;
};

/** A FIS image chunk: the chunk header, then the image header. */
struct LibImageResource
{
    LibResourceChunkHeader chunk;
    LibImageHeader header;
};

/**
 * @brief Return the size block of an image.
 * @param resource Image chunk.
 * @return Its size block.
 */
static inline const LibImageInfo* lib_image_info(const LibImageResource* resource)
{
    const LibImageHeader* header = &resource->header;
    return (const LibImageInfo*)((const u8*)header + header->image_offset);
}

/**
 * @brief Step to the next chunk in a resource's chunk list.
 * @param chunk Current chunk.
 * @return The next chunk, or null at the end of the list.
 */
static inline LibResourceChunkHeader* lib_next_chunk(LibResourceChunkHeader* chunk)
{
    return chunk->next_offset == 0 ? 0 :
        reinterpret_cast<LibResourceChunkHeader*>(reinterpret_cast<u8*>(chunk) + chunk->next_offset);
}

/**
 * @brief Step to the next chunk in a read-only chunk list.
 * @param chunk Current chunk.
 * @return The next chunk, or null at the end of the list.
 */
static inline const LibResourceChunkHeader* lib_next_chunk(const LibResourceChunkHeader* chunk)
{
    return chunk->next_offset == 0 ? 0 :
        reinterpret_cast<const LibResourceChunkHeader*>(reinterpret_cast<const u8*>(chunk) + chunk->next_offset);
}

/**
 * @brief Locate the payload after the resource's chunk header. Owned storage is aligned before the header.
 * @param buffer Resource whose backing storage is inspected.
 * @return Payload pointer, or null when no backing storage is present.
 */
static inline u8* lib_resource_payload(LibResourceBuffer* buffer)
{
    return buffer->data == 0 ? 0 :
        buffer->external_data ? static_cast<u8*>(buffer->data) + sizeof(LibResourceChunkHeader) :
        reinterpret_cast<u8*>(RESIDENT_ALIGN_RESOURCE(buffer->data)) + sizeof(LibResourceChunkHeader);
}

/**
 * @brief Return the payload a model draws: the override when one is set, otherwise the resource's own.
 * @param buffer Resource to read.
 * @return Payload pointer, or null when there's neither.
 */
static inline u8* lib_resource_active_payload(LibResourceBuffer* buffer)
{
    if (buffer->payload_override != 0)
    {
        return static_cast<u8*>(buffer->payload_override);
    }

    if (buffer->data == 0)
    {
        return 0;
    }

    return buffer->external_data ? static_cast<u8*>(buffer->data) + sizeof(LibResourceChunkHeader) :
                                   reinterpret_cast<u8*>(RESIDENT_ALIGN_RESOURCE(buffer->data)) + sizeof(LibResourceChunkHeader);
}

/** Primitive command buffers with block storage and eight texture slots. */
/** Packet at the start of each draw buffer's commands, written through the uncached segment. */
struct LibDrawSetupPacket
{
    u32 size;
    u32 unk04;
    u32 texture_offset;
    u32 unk0c;
    u32 unk10;
    u32 unk14;
    float unk18;
    u8 unk1c[0x18];
    u32 batch_count;
    u32 command_size;
    u8 unk3C;
    u8 unk3D;
    u8 lit;
    u8 unk3f;
    u32 texture_count;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    s16 unk54;
    u8 vertex_step_count;
    u8 unk57[9];
};

/** Per-texture record in a draw buffer's packet, staged in the scratchpad and copied out by DMA. */
struct LibDrawTexturePacket
{
    u32 next_offset;
    s16 unk04;
    s16 index;
    u32 unk08;
    u32 unk0c;
    u8 unk10[0x10];
    u32 unk20;
    u8 unk24[4];
    const LibImageHeader* texture;
    u8 unk2c[4];
};

/** Start of each scratchpad block: the DMA tag that copies it out, then the VIF codes that unpack it. */
struct LibDrawBlockHeader
{
    u64 dma_tag;
    u64 unk08;

    union
    {
        u32 vif_codes[4];
        unsigned __int128 vif_qword;
    };
};

/** Batch description the microprogram reads: where each stream starts, in VU memory and in the commands. */
struct LibDrawBatchInfo
{
    u32 vif_code;
    s16 size;
    s16 unk4c_address;
    s16 primitive_count;
    s16 primitive_address;
    u8 unk0c[8];
    u16 flags;
    s16 vertex_count;
    s16 position_offset;
    s16 unk4c_offset;
    s16 texcoord_offset;
    s16 color_offset;
    s16 primitive_offset;
    s16 unk22;
    u32 unk24;
    u32 unk28;
    s16 vertex_steps[4];
    u32 unk34;
    u64 unk38;
};

/** First block of a batch: its DMA tag, then the batch description. */
struct LibDrawChainBlock
{
    u64 dma_tag;
    u64 unk08;
    LibDrawBatchInfo info;
};

/**
 * Draw state the batch microprogram reads: GS register writes in A+D form, with its own
 * parameters in the words the GS ignores.
 */
struct LibDrawState
{
    u32 vif_codes[4];
    GsGifTag register_tag;
    u32 alpha;
    u32 lighting;
    u32 alpha_address;
    u32 blend;
    u64 tex0;

    union
    {
        u64 tex0_address;
        u32 tex0_address_words[2];
    };

    u64 unk40;
    u64 unk48;

    float ambient_scale;
    float diffuse_scale;
    float half_vector_scale;
    u8 unk5c[4];
    GsGifTag primitive_tag;
    GsGifTag fan_tag;
    u32 double_sided;
    u8 unk84[4];
    u32 texture_index;
    u32 palette;
    u8 unk90[4];
    float bump_depth;
    u8 unk98[0x14];
    u32 bump_pending;
    u8 unkb0[0x40];
};

/** Draw state block: its DMA tag, then the state. */
struct LibDrawStateBlock
{
    u64 dma_tag;
    u64 unk08;
    LibDrawState state;
};

/** Per-primitive vertex counts. */
struct LibDrawPrimitiveBlock
{
    LibDrawBlockHeader header;
    u8 sizes[LIB_DRAW_BATCH_PRIMITIVE_COUNT];
};

/** One vector per vertex. */
struct LibDrawVectorBlock
{
    LibDrawBlockHeader header;
    unsigned __int128 vectors[LIB_DRAW_BATCH_VERTEX_COUNT];
};

/** One word per vertex. */
struct LibDrawWordBlock
{
    LibDrawBlockHeader header;

    union
    {
        u32 words[LIB_DRAW_BATCH_VERTEX_COUNT];
        unsigned __int128 qwords[LIB_DRAW_BATCH_VERTEX_COUNT / 4];
    };
};

/** Values of LibDrawSettings::blend_mode: how the drawn colour joins the one on screen. */
enum LibBlendModes
{
    LIB_BLEND_NONE = 0,
    LIB_BLEND_ADD = 1,
    LIB_BLEND_ALPHA = 2,
    LIB_BLEND_SUBTRACT = 3
};

/** Kinds of lighting the VU1 model programs do, also stored in each mesh part's material. */
enum LibLightingKinds
{
    LIB_LIGHTING_NONE = 0,
    LIB_LIGHTING_DIFFUSE = 1,
    LIB_LIGHTING_DIFFUSE_POWER = 2,
    LIB_LIGHTING_SPECULAR = 3
};

/** Extra steps of the VU1 model programs; the bump step draws a part again with its texture shifted along the light. */
enum LibVertexSteps
{
    LIB_VERTEX_STEP_BUMP = 0x20
};

/** Material of the primitives a draw buffer takes next; the VU1 model programs and the particle emitters read it. */
struct LibDrawSettings
{
    u16 prim;
    u8 blend_mode;
    u8 texture_index;
    u8 palette;
    u8 double_sided;
    u8 lighting;
    u8 light_power_log2;
    float ambient_scale;
    float diffuse_scale;
    float half_vector_scale;
    float bump_depth;
    u8 emitter_source;
    u8 vertex_steps[LIB_VERTEX_STEP_COUNT];
};

class LibDrawBuffer : public LibResourceBuffer
{
public:
    /** @brief Initialize empty command storage and texture bookkeeping. */
    LibDrawBuffer();

    /** @brief Release command buffers, block sizes and packet storage. */
    virtual ~LibDrawBuffer();

    /**
     * @brief Allocate command buffers, block sizes and packet storage.
     *
     * Earlier allocations remain stored when a later allocation fails.
     * @param buffer_count Command-buffer count, at most two.
     * @param word_capacity Word count before the 32-word allocation overhead.
     * @param block_capacity Number of entries in the block-size array.
     * @param staging_blocks Packet-block count, capped at block_capacity before adding two extra blocks.
     * @return True when all allocations succeed; false on the first failure.
     */
    bool allocate_storage(s32 buffer_count, s32 word_capacity, s32 block_capacity, s32 staging_blocks);

    /**
     * @brief Point the setup packet at the buffer's texture packets, then stage one packet per texture in the scratchpad
     *        (each linked to the next) and copy them into the block packets with DMA channel 8.
     */
    void func_00454E90();

    u32* command_buffers[2];
    u32* command_begin;
    u32* command_cursor;
    LibDrawChainBlock* chain_block;
    LibDrawStateBlock* state_block;
    LibDrawPrimitiveBlock* primitive_block;
    u8* primitive_sizes;
    LibDrawVectorBlock* position_block;
    FieldVec4A* positions;
    LibDrawVectorBlock* normal_block;
    FieldVec4A* normals;
    LibDrawWordBlock* texcoord_block;
    u32* texcoords;
    LibDrawWordBlock* color_block;
    u32* colors;
    u32* block_sizes;
    u8* block_packets;
    LibDrawSetupPacket* setup_packet;
    u32 batch_count;
    s32 word_capacity;
    s32 block_capacity;
    s32 block_count;
    s32 texture_count;
    s16 vertex_count;
    s16 primitive_count;
    u16 texture_codes[LIB_DRAW_BUFFER_TEXTURE_COUNT];
    u8 texture_width_log2[LIB_DRAW_BUFFER_TEXTURE_COUNT];
    u8 texture_height_log2[LIB_DRAW_BUFFER_TEXTURE_COUNT];
    const LibImageHeader* textures[LIB_DRAW_BUFFER_TEXTURE_COUNT];
    u8 command_buffer_index;
    u8 command_buffer_count;
    u8 scratchpad_index;
    u8 vertex_steps[LIB_VERTEX_STEP_COUNT];
    u8 state_pending;
    u8 lit;
    u8 unkcd;
    u8 emitter_source;
    u8 resends_state;
};

/** Resource header prefix containing section offsets, counts, and total size. */
struct LibResourceHeader
{
    u8 unk00[0x10];
    s32 offsets[4];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 size;
};

/** One 0x50-byte resource slot in the runtime table. */
struct LibManagedResourceSlot
{
    void* allocation;
    LibResourceHeader* data;
    u8* sections[4];
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 loaded;
    s32 unit_count;
    s32 loaded_units;
    s32 start;
    s32 end;
    s32 unk48;
    u16 identifier;
    u8 flag;
    u8 active;
};
struct LibResourceGap;

/**
 * The display runtime reached through g_field_runtime: sixteen resource slots, the display list and the numbers that
 * formatted messages print. Resident vtable at 0x174F50.
 */
class FieldRuntime : public LibListObject
{
public:
    /**
     * @brief Initialize the runtime for a screen size.
     * @param width Screen width.
     * @param height Screen height.
     * @param reserved_width Width of an area kept out of the resource space, or zero.
     * @param reserved_height Height of that area, or zero.
     * @param scale Scale factor.
     */
    FieldRuntime(float width, float height, u16 reserved_width, u16 reserved_height, float scale);

    /** @brief Release the runtime's retained objects and storage. */
    virtual ~FieldRuntime();

    /**
     * @brief Return the list kind the runtime is queued under.
     * @return Three.
     */
    virtual s32 get_default_list_kind();

    /** @brief Hand the runtime to the release queues once, so it's deleted after the frame. */
    virtual void destroy();

    /** @brief Update the runtime once per frame. */
    virtual void update();

    /**
     * @brief Copy both pads' held, pressed and repeated buttons into the runtime, or clear them while time is stopped.
     */
    void read_pads();

    /**
     * @brief Turn a button glyph code into the glyph of the pad button the player has mapped to it.
     * @param code Glyph code.
     * @return Glyph index.
     */
    s32 func_00464EF0(s32 code);

    /**
     * @brief Find one of the field runtime's display chunks.
     * @param index Chunk index.
     * @return Chunk, or null when the list is shorter.
     */
    LibResourceChunkHeader* func_004650B0(s32 index);

    /**
     * @brief Look a key up in a resource slot's sorted index by halving steps.
     * @param slot_index Resource slot index.
     * @param key Key to find.
     * @return The key's data in the slot's second section, or the placeholder text when it isn't there.
     */
    void* func_00465340(u32 slot_index, s32 key);

    /**
     * @brief List the free space after each loaded resource slot and find a free slot.
     * @param gaps Sixteen entries, one per slot; each receives the gap between its slot's end and the next loaded
     *             slot's start (or the end of the resource area) and is marked available when the gap is not empty.
     * @return The first inactive slot, or null when every slot is active.
     */
    LibManagedResourceSlot* func_004659B0(LibResourceGap* gaps);

    /**
     * @brief Remove a transform receiver from the runtime display queue and detach it from its update list.
     * @param object Transform receiver.
     * @return One when it was queued, otherwise zero.
     */
    s32 remove_display_object(LibTransformOwner* object);

    LibManagedResourceSlot resource_slots[16];
    struct TextBank
    {
        s32 resource_slot;
        u32 base_key;
    } text_banks[2];
    float unk524;
    float unk528;
    s32 unk52c;
    s32 unk530;
    float screen_scale_x;
    float screen_scale_y;
    float screen_offset_x;
    float screen_offset_y;

    s32 unk544;
    u32 unk548;
    s32 resource_area_end;
    s32 unk550;
    struct ButtonMap
    {
        u16 buttons[8];
    }* button_map;
    void* display_chunks;
    void* display_first;
    void* display_last;
    s32 display_count;
    s32 message_arguments[32];
    struct FieldCharacterNames* character_names;
    float rate;
    struct Input
    {
        u16 held;
        u16 pressed;
        u16 repeated;
    } inputs[2];
    u16 unk5fc;
    u8 visible;
    u8 updates_enabled;
    u8 draws_enabled;
    u8 release_queued;
    u8 unk602[2];
};

/**
 * @brief Count a keyed text's sound cues (its 0x401E control codes) and copy their four-byte arguments.
 * @param runtime Field runtime holding the text's resource slot.
 * @param slot Resource slot index.
 * @param key Key of the text in the slot's index.
 * @param arguments Receives four bytes per cue, or null.
 * @return Number of sound cues.
 */
s32 lib_count_sound_cues(FieldRuntime* runtime, u32 slot, s32 key, u8* arguments);

#endif
