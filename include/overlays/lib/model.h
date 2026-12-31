#ifndef SO3_OVERLAYS_LIB_MODEL_H
#define SO3_OVERLAYS_LIB_MODEL_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/decode.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/render_buffer.h"

class FieldVec4B;
class LibShadowModel;
struct LibVectorEntry;
class LibWaterGrid;
class LibModel;
struct LibShadowLightList;

#define LIB_MODEL_TYPE 0x100
#define LIB_SHADOW_MODEL_COPY_TYPE 0x110
#define LIB_SHADOW_COPY_LIGHT_MODEL_TYPE 0x111
#define LIB_SHADOW_MODEL_TYPE 0x120
#define LIB_SHADOW_LIGHT_MODEL_TYPE 0x121

/** Whether a type id is one of the models', shadow models included: those share the high byte. */
#define LIB_IS_MODEL_TYPE(type_id) (((u32)(type_id) >> 8) == (LIB_MODEL_TYPE >> 8))

#define LIB_SHADOW_DEFAULT_GROUND_OFFSET 10.0f
#define LIB_SHADOW_DEFAULT_DRAW_BUCKET 4
#define LIB_BLENDED_DRAW_BUCKET 2

class LibTextureCache;
struct LibTextureUser;

#define LIB_MODEL_PACKET_SET_COUNT 2

#define LIB_LIST_KIND_LATE_MODEL 9

#define LIB_MODEL_PART_SIZE 0xF0

#define LIB_TEXTURE_CACHE_ENTRY_COUNT 256

#define LIB_TEXTURE_TAG_MLPS 0x4D6C5073
#define LIB_TEXTURE_PRIORITY_MAX 10
#define LIB_TEXTURE_PRIORITY_MIN -10
#define LIB_TEXTURE_PRIORITY_KEEP -5
#define LIB_TEXTURE_PRIORITY_RECENT -3
#define LIB_TEXTURE_FLAG_DOUBLE_WIDTH 0x2000

/** States of a LibTextureBlock. */
enum LibTextureBlockState
{
    /** Free VRAM in the texture area. */
    LIB_TEXTURE_BLOCK_FREE = 0,

    /** Holds a cached texture. */
    LIB_TEXTURE_BLOCK_USED = 1,

    /** Record not in the block list. */
    LIB_TEXTURE_BLOCK_UNUSED = 2,

    /** Record 0: the head of the block list. */
    LIB_TEXTURE_BLOCK_HEAD = 3
};

/** VU1 microprogram a model's draw packet starts. */
extern u8 D_238[];

/** VU1 microprogram entry a model's first part call starts. */
extern u8 D_6E0[];

/** VU1 microprogram entry an image model's later cell calls start. */
extern u8 D_818[];

#define LIB_TEXTURE_UPLOAD_PIXELS 1
#define LIB_TEXTURE_UPLOAD_PIXELS_COPIED 2
#define LIB_TEXTURE_UPLOAD_CLUT 4
#define LIB_TEXTURE_UPLOAD_CLUT_COPIED 8

/** Whether the renderer's extra pass is on; new color models start with sets_alpha_bit equal to it. */
extern u8 g_renderer_extra_enabled;

void func_004A4510(void* receiver);

/**
 * @brief Clear the 0x2E part markers of a model flagged for it, in every payload it draws, and reset its state.
 * @param object Model.
 */
void lib_model_clear_part_markers(void* object);

/**
 * @brief Write the 0x2E part markers of a model that doesn't have them yet, in every payload it draws, and flag it.
 * @param object Model.
 * @return One when the markers were written, zero when the model was skipped.
 */
s32 lib_model_set_part_markers(void* object);

/** Return the floating-point value 1.0f. */
float func_004A22B0(void* object);

/**
 * @brief Push the water at a position: add an amount to the velocities, spread bilinearly over the four cells around it.
 * @param entry Water grid.
 * @param position Position to push at.
 * @param amount Amount to add.
 */
void lib_water_grid_disturb(LibWaterGrid* entry, const LibVector4* position, float amount);

/** VU1 microprogram that uploads a model's textures. */
extern u8 D_678[];

/**
 * @brief Load a texture the cache missed.
 * @param cache Cache to add the texture to.
 * @param request Texture to load.
 * @param tag Request tag.
 * @param id Texture ID.
 * @param slot Slot whose last hit is recorded.
 * @param flags Loader flags (LIB_TEXTURE_FLAG_*).
 * @param user Object that owns the texture, or null.
 * @return VRAM word address of the texture, 0 when no spare block record is left, or 1 when no block is large
 *         enough.
 */
u32 func_004A7100(LibTextureCache* cache, LibImageInfo* request, u32 tag, s32 id, s32 slot, u16 flags,
                             LibTextureUser* user);

/** Resident hit-test flags; bit 0 is set when a hit-test node is removed. */
extern u8 g_hit_test_restart;

/**
 * @brief Pass the pointer at offset 0x634 and the remaining arguments to a helper.
 * @param receiver Object containing the pointer.
 * @param arg1 First value passed to the helper.
 * @param arg2 Second value passed to the helper.
 * @return What the helper returns.
 */
void* func_004D6230(void* receiver, u32 arg1, u32 arg2);

// TODO: My guess for why LibColorModel's constructor calls this constructor; it may really be LibMatrix44Value.
/** Matrix in a model's draw packet; its constructor is only defined after LibColorModel's. */
class LibModelPacketMatrix
{
public:
    inline LibModelPacketMatrix();

    LibVector4 rows[4];
} __attribute__((aligned(16)));

/** Partial VU1 draw packet a color model keeps at 0x220 and writes through its physical address. */
struct LibModelPacket
{
    u32 unk00[3];
    u32 unpack;
    LibVectorEntry unk10;
    LibModelPacketMatrix unk20;
    LibModelPacketMatrix unk60;
    LibModelPacketMatrix unka0;
    LibVectorEntry unke0;
    s32 unkf0;
    u8 unkf4[0x2C];
    u64 frame_alpha;
    u64 frame_alpha_address;
    u64 test;
    u64 test_address;
    LibVectorEntry unk140;
    LibVectorEntry unk150[3];
    LibModelPacketMatrix unk180;
    LibVectorEntry unk1c0;
    LibVectorEntry unk1d0[2];
    LibVectorEntry unk1f0[2];
    LibVectorEntry unk210[2];
    LibVectorEntry unk230[2];
    u8 unk250[0x10];
    LibVectorEntry unk260;
    LibVectorEntry unk270;
    LibVectorEntry unk280;
    u8 unk290[0x20];
    LibVectorEntry unk2b0;
    LibModelPacketMatrix unk2c0;
    u32 mscal;
    u32 unk304[3];
};

/** Partial header at the start of a mesh resource's payload. */
struct LibMeshHeader
{
    u8 unk00[4];
    u32 unk04;
    u32 unk08;
    float sphere_center[3];
    float sphere_radius;
    float box_min[3];
    float box_max[3];
    s32 part_count;
    u32 unk38;
    u8 unk3c;
    u8 unk3d;
    u8 lit;
    u8 unk3f;
    s32 unk40;
    u32 texture_scrolls_offset;
    u32 image_sequences_offset;
    u32 palette_blends_offset;
    u32 resident_mask;
    u16 unk54;
    u8 vertex_step_count;
};

/** Partial transform with color factors and GS state, with vtable D_174310 in main data. */
class LibColorModel : public LibBlendTransform
{
public:
    /** @brief Initialize the color state. */
    LibColorModel();

    /** @brief Destroy the model. */
    virtual ~LibColorModel();

    /** @brief Detach and queue the model. */
    virtual void destroy();

    /** @brief Advance the model. */
    virtual void update();

    /**
     * @brief Fade the model near the camera. Below one it blends with the value as alpha, otherwise opaque.
     * @param value Distance in front of the camera over the fade range, clamped to one.
     * @param mode Two from Lib's caller.
     * @return Whether the value is negative.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /** @brief Unlink this copy from its original's copies and queue it for release. */
    virtual void release_clone();

    /**
     * @brief Link a copy to this model as the last of its clones.
     * @param copy Copy to link.
     */
    void add_clone(LibColorModel* copy);

    /**
     * @brief Store the blend mode and flag the color state for an update.
     * @param mode Blend mode.
     */
    virtual void set_blend_mode(u8 mode)
    {
        blend_mode = mode;
        color_dirty = 1;
    }

    // The older Field build (1070-00) was linked against a library without these three.
#ifndef SO3_FIELD_1070
    /** @brief Store the component product of the base color factor and the modulation. */
    virtual void update_combined_color_factor();

    /**
     * @brief Store the color modulation, then recompute the combined color factor.
     * @param key Caller's key; unused here.
     * @param modulation Color modulation to store.
     */
    virtual void set_color_modulation(s32 key, const LibVector4* modulation)
    {
        copy_vector(&color_modulation, modulation);
        update_combined_color_factor();
    }

    /**
     * @brief Read the color modulation.
     * @return Color modulation.
     */
    virtual const LibVector4* get_color_modulation() const
    {
        return &color_modulation;
    }
#endif

    /**
     * @brief Turn fogging on or off.
     * @param enabled Nonzero for fog.
     */
    virtual void set_fog_enabled(u8 enabled);

    /**
     * @brief Copy another model's color state, blend mode and offset transform.
     * @param source Model to copy.
     */
    virtual void copy_color_state(const LibColorModel* source);

    LibModelPacket draw_packet;
    u8 unk530[0x30];
    LibVector4 base_color_factor;
    LibVector4 color_modulation;
    LibVector4 combined_color_factor;
    u32 light_mask;
    LibColorModel* original;
    LibColorModel* next_clone;
    u8 dest_alpha_test;
    u8 header_dirty : 1;
    u8 sets_alpha_bit : 1;
    u8 fog_enabled : 1;
    u8 color_dirty : 1;
    u8 unk59d_4_7 : 4;
    u8 unk59e[2];
};

/** Partial bit array whose words are owned or borrowed, with vtable D_177A10 in main data; its data comes before the vptr. */
class LibResourceBitset
{
public:
    u32 bit_count;
    u32 word_count;
    u32* words;
    u8 words_are_borrowed;
    u8 unk0d[3];

    /** @brief Start with no words. */
    LibResourceBitset() : words(0), words_are_borrowed(0)
    {
    }

    /**
     * @brief Use words the bitset doesn't own, releasing its own first.
     * @param count Number of bits.
     * @param source Borrowed words.
     */
    void borrow_words(u32 count, u32* source)
    {
        if (!words_are_borrowed)
        {
            delete[] words;
        }

        bit_count = count;
        word_count = (count + 31) / 32;
        words = source;
        words_are_borrowed = 1;
    }

    /**
     * @brief Read one word.
     * @param index Word index.
     * @return The word.
     */
    u32 get_word(s32 index) const
    {
        return words[index];
    }

    /**
     * @brief Set the bits of one word that are set in a value.
     * @param index Word index.
     * @param value Bits to set.
     */
    void set_word_bits(s32 index, u32 value)
    {
        words[index] |= value;
    }

    /** @brief Release the word buffer when it is owned by this object. */
    virtual ~LibResourceBitset()
    {
        if (!words_are_borrowed)
        {
            delete[] words;
        }
    }
};

class LibUpdateList;

/** Partial 0x90-byte list member of every LibModelBase, with vtable D_177A20 in main data. */
class LibModelEntryList : public LibListReceiver, public LibListObject, public DmaSubmission
{
public:
    /** @brief Initialize the list. */
    LibModelEntryList();

    /** @brief Destroy the list. */
    virtual ~LibModelEntryList();

    /** @brief Queue the list for deferred destruction. */
    virtual void destroy();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Eleven.
     */
    virtual s32 get_default_list_kind();

    /** @brief Advance the list's state; the owning list's update pass calls it. */
    virtual void update();

    /**
     * @brief Start the queued DMA transfer; the list does nothing.
     * @param channel DMA channel number.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Complete the queued DMA transfer; the list does nothing.
     * @param channel DMA channel number.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Test whether any entry in the list is listed.
     * @return Nonzero when one is.
     */
    u8 has_listed_entry();

    /**
     * @brief Hand the list's payload to a model, in one packet set or both.
     * @param model Model to give the payload to.
     * @return Nonzero on success.
     */
    s32 apply_payload(class LibModel* model);

    /**
     * @brief Make the model draw one packet set's payload.
     * @param set Packet set to select; only set zero when the list has a single payload.
     * @return The previously selected set, or -1 when the set isn't available.
     */
    s32 select_payload_set(s32 set);

    /** @brief Once the list is empty, detach it, clear the model's payload and free the payload buffers. */
    void release_model();

    /**
     * @brief Allocate a packet set's payload buffer for the model's payload, then build the payload in it.
     * @param set Packet set; set one is skipped when the list has a single payload.
     */
    void allocate_payload(s32 set);

    /**
     * @brief Build a payload set's DMA chain from the model's parts.
     * @param count Child slots per part.
     */
    void func_004AA420(s32 count);

    /**
     * @brief Build a packet set's payload in its buffer.
     * @param set Packet set.
     */
    void func_004AAFF0(s32 set);

    /**
     * @brief Bind a child list to a model and add it to a display list.
     * @param model Model the list's payloads are drawn by.
     * @param links Display list the list is added to.
     */
    void func_004AB360(LibModel* model, LibUpdateList* links);

    /**
     * @brief Test whether the list has the payloads it needs.
     * @return Whether it has.
     */
    bool has_payload() const
    {
        if (single_payload)
        {
            return payload_buffers[0] != 0;
        }

        return payload_buffers[0] != 0 && payload_buffers[1] != 0;
    }

    /**
     * @brief Test whether any entry in the list has type flag 0x40.
     * @return 1 when one has.
     */
    s32 has_flag40_entry();

    /** @brief Make the list build both of its payload sets again. */
    void mark_payloads_dirty();

    LibResourceBitset unk2c;
    LibResourceBitset unk40;
    class LibModel* model;
    void* unk58;
    void* unk5c;
    void* unk60;
    u8 unk64[4];
    void* unk68;
    void* unk6c;
    void* unk70;
    void* payload_buffers[LIB_MODEL_PACKET_SET_COUNT];
    void* payloads[LIB_MODEL_PACKET_SET_COUNT];
    s16 unk84;
    s16 unk86;
    u8 unk88;
    u8 unk89;
    u8 payload_set;
    u8 unk8b;
    u8 stale_payload_sets;
    u8 single_payload : 1;
    u8 payloads_dirty : 1;
    u8 unk8d_2 : 1;
    u8 unk8d_3 : 1;
    u8 unk8d_4_7 : 4;
    u8 unk8e[2];
};

/**
 * What an entry fills for one bit: a vector and a 16-byte value per vertex, from the entry's record for that
 * bit.
 */
struct LibEntryOutput
{
    s32 count;
    LibVector4* vectors;
    LibVectorEntry* values;
    u32* uvs;
    u32* colors;
    u8 unk14[4];
    void* records[1];
};

/** What a LibModelEntry changes on its model. */
enum LibModelEntryKind
{
    LIB_MODEL_ENTRY_MATRIX = 1,
    LIB_MODEL_ENTRY_MORPH = 2,
    LIB_MODEL_ENTRY_UV_OFFSET = 5,
    LIB_MODEL_ENTRY_COLOR = 6,
    LIB_MODEL_ENTRY_WATER = 7
};

/** Partial entry of a LibModelEntryList list, with vtable D_1779F0 in main data. */
class LibModelEntry : public LibListSentinel
{
public:
    /** @brief Start unattached, with no data. */
    LibModelEntry();

    /** @brief Leave the list, then free the data unless it's borrowed. */
    virtual ~LibModelEntry();

    /**
     * @brief Use data the entry doesn't own.
     * @param value Borrowed data.
     */
    virtual void set_borrowed_data(void* value);

    /**
     * @brief Fill the output's vertices from the entry's record for a bit.
     * @param output Output to fill.
     * @param index Bit index.
     */
    virtual void func_slot10(LibEntryOutput* output, s32 index) = 0;

    /**
     * @brief Return the entry's type code.
     * @return Zero for the base entry.
     */
    virtual s32 func_slot14();

    /**
     * @brief Return the next record when the entry has one for a bit; the base entry has none.
     * @param index Bit index.
     * @param size Receives the record's size.
     * @return Record, or null.
     */
    virtual u8* read_record(u32 index, u32* size);

    virtual s32 func_slot1C(LibTransform* root) = 0;

    /**
     * @brief Add the entry to a model's child list, binding the list to the model first.
     * @param model Model whose children list to join.
     * @param links Display list passed on to the list's binding.
     */
    void attach(class LibModel* model, LibUpdateList* links);

    /**
     * @brief Set a render channel entry's flag, marking its list dirty when the value changes.
     * @param value New flag.
     */
    void func_004BD380(u8 value);

    u8 data_is_borrowed;
    u8 listed;
    u8 unk0e;
    u8 kind;
    LibModelEntryList* list;
    void* data;
    u8 unk18;
    u8 unk19;
    u8 unk1a[2];
    LibResourceBitset bits;
};

/** LibModelEntry entry of type 3, with vtable D_1734B0 in main data. */
class LibClass1734B0 : public LibModelEntry
{
public:
    /** @brief Start unattached, with no data. */
    LibClass1734B0();

    /**
     * @brief Return the entry's type code.
     * @return Three.
     */
    virtual s32 func_slot14();
};

/** Header of the data a LibClass177A80 borrows: a matrix count and the offset of its records. */
struct LibClass177A80Header
{
    u32 unk00;
    s32 matrix_count;
    u32 records_offset;
    u8 has_second_set;
    u8 unk0d[3];
};

class LibTransform;

/** LibClass1734B0 entry of type 99 with matrix arrays and a DMA interface, with vtables D_177A80 and D_177AA0 in main data. */
class LibClass177A80 : public LibClass1734B0, public DmaSubmission
{
public:
    /** @brief Start with no arrays. */
    LibClass177A80();

    /** @brief Free the matrix and index arrays. */
    virtual ~LibClass177A80();

    /**
     * @brief Use borrowed data and build the matrix arrays from it.
     * @param value Borrowed data.
     */
    virtual void set_borrowed_data(void* value);

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Return the entry's type code.
     * @return 99.
     */
    virtual s32 func_slot14();

    /**
     * @brief Return the record at the cursor and move past it; each record starts with its size as a halfword.
     * @param index Bit index; unused.
     * @param size Receives the record's size.
     * @return Record.
     */
    virtual u8* read_record(u32 index, u32* size);

    virtual s32 func_slot1C(LibTransform* root);

    /**
     * @brief Nothing to send.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Nothing to finish.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Build the bone matrices into the next of the two uncached matrix buffers.
     * @param root Model transform the bones are relative to.
     */
    void func_004ABAC0(LibTransform* root);

    LibClass177A80Header* header;
    u8* unk38;
    u32* unk3c;
    LibMatrix44Value* matrices;
    u8* records;
    u8* cursor;
    LibMatrix44Value* second_matrices;
    u8 matrix_set;
};

/** Leading grid size of the data a LibWaterGrid borrows; the cell words follow at 0x20. */
struct LibWaterGridHeader
{
    s32 columns;
    s32 rows;
    float left;
    float top;
    float cell_size;
    float speed;
    float drop_strength;
    u8 random_drops;
    u8 unmasked;
    u8 unk1e[2];
};

/** Shape a morph target blends toward, with the weight range it may use. */
struct LibMorphShape
{
    s32 id;
    u32 bit_count;
    u32 unk08;
    s32 records_offset;
    u32 unk10;
    float weight;
    float min_weight;
    float max_weight;
    u32 words[1];
};

/** LibClass1734B0 entry with vtable D_1789C0 in main data; only its constructor and destructor are known. */
class LibClass1789C0 : public LibClass1734B0
{
public:
    /** @brief Start as an unattached entry of kind 2 with unk54 set to three. */
    LibClass1789C0();

    virtual ~LibClass1789C0();

    /**
     * @brief Use a morph shape resource without owning it, and apply its weight.
     * @param value Resource data.
     */
    virtual void set_borrowed_data(void* value);

    /**
     * @brief Return the entry's type code.
     * @return 67.
     */
    virtual s32 func_slot14();

    /**
     * @brief Run the morph microprogram on each vertex of the current record, writing the outputs' vectors and
     *        values in place, then step to the next record.
     * @param output Output to update.
     * @param index Bit index; unused.
     */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Note whether every bit is set, count the idle frames down and rewind the records.
     * @param root Model transform; unused.
     * @return Zero on the step the countdown ends, otherwise one.
     */
    virtual s32 func_slot1C(LibTransform* root);

    struct LibMorphShape* shape;
    u8* records;
    u8* cursor;
    u8 unk3c[4];
    float clamped_weight;
    u8 unk44[0xC];
    float weight;
    s32 idle_frames;
    u8 unk58[8];
};

struct LibVector4;

/**
 * Water surface entry (type 35): a grid of heights and velocities that ripple out, with a mask and a normal per cell;
 * vtable D_174C20 in main data.
 */
class LibWaterGrid : public LibClass1734B0
{
public:
    /** @brief Start with no arrays. */
    LibWaterGrid();

    /** @brief Free the cell arrays. */
    virtual ~LibWaterGrid();

    /**
     * @brief Use borrowed data, allocate the cell arrays for its grid and clear them.
     * @param value Borrowed data.
     */
    virtual void set_borrowed_data(void* value);

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Return the entry's type code.
     * @return 35.
     */
    virtual s32 func_slot14();

    /**
     * @brief Return the record at the cursor and move past it; the size is given in halfwords and rounded up to 16
     *        bytes.
     * @param index Bit index; unused.
     * @param size Size in halfwords; receives the size in bytes.
     * @return Record.
     */
    virtual u8* read_record(u32 index, u32* size);

    virtual s32 func_slot1C(LibTransform* root);

    /** @brief Zero both cell arrays over the grid, including its border. */
    void clear_cells();

    /**
     * @brief Find the grid cell under a position and the position's fractions inside it.
     * @param position Position to look up.
     * @param cell Receives the cell index.
     * @param x Receives the horizontal fraction.
     * @param y Receives the vertical fraction.
     * @return Nonzero when the position is on the grid.
     */
    s32 find_cell(const LibVector4* position, s32* cell, float* x, float* y);

    LibWaterGridHeader* header;
    u32* records;
    u8* cursor;
    LibTransform* root;
    float* heights;
    float* velocities;
    u32* mask;
    LibVectorEntry* normals;
};

/** LibModelEntry entry with vtable D_00174C90 in main data that the textured entries 174C70/174CB0/174D10 extend. */
class LibClass174C90 : public LibModelEntry
{
public:
    /** @brief Start unattached, with unk0e set. */
    LibClass174C90();

    virtual ~LibClass174C90()
    {
    }

    /**
     * @brief Return the entry's type code.
     * @return Ten.
     */
    virtual s32 func_slot14();
};

/** Partial model base that draws a mesh resource, with vtable D_178D10 in main data. */
class LibModelBase : public LibColorModel
{
public:
    /** @brief Start with no resource. */
    LibModelBase() : owns_resource(0), unk5a1(1), resource(0), skin(0)
    {
    }

    /** @brief Release the resource when owned, then destroy the model. */
    virtual ~LibModelBase();

    /**
     * @brief Borrow mesh data into the model's resource, give it the render channels and take its resident mask.
     * @param data Mesh data.
     * @return Always one.
     */
    s32 borrow_mesh(void* data);

    /** @brief Delete the resource when the model owns it, then forget it. */
    void release_resource();

    /** @brief Unregister the resource when owned, then destroy the model through its base. */
    virtual void destroy()
    {
        if (owns_resource != 0 && resource != 0)
        {
            resource->unregister();
        }

        LibColorModel::destroy();
    }

    /** @brief Advance the model. */
    virtual void update();

    /**
     * @brief Turn fogging on or off, in the resource's primitives too.
     * @param enabled Nonzero for fog.
     */
    virtual void set_fog_enabled(u8 enabled);

    /**
     * @brief Draw the resource with a payload override.
     * @param payload Payload to draw instead of the resource's own.
     * @param set Packet set the payload goes in.
     */
    virtual void load_payload(void* payload, u8 set);

    /**
     * @brief Switch to a payload override.
     * @param payload Payload to draw instead of the resource's own.
     * @param set Packet set the payload goes in.
     */
    virtual void select_payload(void* payload, u8 set);

    /** @brief Go back to the resource's own payload. */
    virtual void clear_payload();

    /**
     * @brief Draw a resource, and take the resident flag bits its mesh asks for.
     * @param mesh Resource to draw.
     * @return One.
     */
    bool set_resource(LibResourceBuffer* mesh);

    /**
     * @brief Draw a draw buffer: own it as the resource and hand it the model's render channels.
     * @param buffer Draw buffer to attach.
     * @return One.
     */
    s32 attach_draw_buffer(LibDrawBuffer* buffer);

    /**
     * @brief Test whether the model's draw packet has been built; the base has none.
     * @return Nonzero when it has.
     */
    virtual s32 has_packet();

    /**
     * @brief Return the list of the model's render channels; the base has none.
     * @return List, or null.
     */
    virtual LibListReceiver* get_render_channels();

    /**
     * @brief Set bit 0 of the model's object kind, unless its mesh has flag 0x1 or 0x2, it's a clone, or it follows
     *        or faces the camera or has draw flag 0x20.
     */
    void set_kind_flag();

    /**
     * @brief Return the size of a model's mesh payload: the size its header gives, or the chunk's payload size.
     * @return Size in bytes, or zero without a resource.
     */
    u32 payload_size();

    u8 owns_resource;
    u8 unk5a1;
    u8 unk5a2[2];
    LibModelEntryList children;
    LibResourceBuffer* resource;
    LibClass177A80* skin;
    u8 unk63c[4];
};

/** Partial part record in the model's part table: the upper tag words of its GIF tags, written uncached. */
struct LibModelPart
{
    u8 unk00[0x20];
    u32 unk20;
    u8 unk24[0x38];
    u32 slot;
    u8 unk60[4];
    u32 first_tag_high;
    u32 first_registers;
    u8 unk6c[8];
    u32 second_tag_high;
    u8 unk78[0xC];
    u32 unk84;
    u8 unk88[8];
    u32 unk90;
    u8 unk94[8];
    u32 unk9c;
    u8 unka0[0x24];
    u32 third_tag_high;
    u8 unkc8[0xC];
    u32 fourth_tag_high;
    u8 unkd8[0x18];
};

/** Partial part record in a mesh resource; the model's copy of its part starts at 0x40. */
struct LibMeshPartRecord
{
    u8 unk00[4];
    s16 unk04;
    u8 unk06[0xE];
    u16 flags;
    u8 unk16[0x16];
    u16 vertex_steps[4];
    u8 unk34[0xC];
    LibModelPart part;
};

/** Partial 0x80-byte texture upload block in a model's upload table. */
struct LibTextureUpload
{
    u32 unk00[3];
    u32 unpack;
    u64 gif_tag;
    u64 gif_registers;
    GsRegisterValue bitbltbuf;
    GsRegisterValue trxpos;
    GsRegisterValue trxreg;
    GsRegisterValue trxdir;
    u32 mscal;
    u8 unk64[0x1C];
};

/** Values a model writes into one of its part records. */
struct LibModelPartSetting
{
    u32 first_value;
    u32 second_value;
    u8 flags;
    u8 unk09[3];
};

/** Chain of DMA tags that calls a model's packets. */
struct LibModelPacketChain
{
    u64 tags[3][2];
};

/** Lights that cast a model's shadows. */
struct LibShadowLightList
{
    s32 count;
    u8 unk04[4];
    LibLight* lights[4];
    u8 unk18[0x10];
    float weights[4];
};

class LibCamera;
class ResidentImageObject;

/** Partial 0x820-byte Lib model with vtable D_177820 in main data. */
class LibModel : public LibModelBase, public DmaSubmission
{
public:
    /** @brief Construct an empty model. */
    LibModel();

    /** @brief Release the packets and channels, then destroy the model. */
    virtual ~LibModel();

    /** @brief Advance the model. */
    virtual void update();

    /** @brief Queue the model's packet chain. */
    virtual void render();

    /** @brief Pick the draw bucket from the draw flags, blend mode and mesh. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Give the centre for Lib's oriented-box visibility test, from the mesh, when the model is unscaled.
     * @param output Receives the centre in local space.
     * @return Nonzero when a centre was written.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Return the bounding sphere from the mesh, with the radius scaled by the model.
     * @return Bounding sphere (centre in xyz, radius in w).
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Build the draw packet for a matrix.
     * @param matrix Matrix supplied by the caller.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Make a copy of the model built from this one and linked to it.
     * @return The copy, or null when it couldn't be built.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Turn fogging on or off, in the model's part packets too.
     * @param enabled Nonzero for fog.
     */
    virtual void set_fog_enabled(u8 enabled);

    /**
     * @brief Build the packet set for a payload override, then draw it.
     * @param payload Payload to draw instead of the resource's own.
     * @param set Packet set the payload goes in.
     */
    virtual void load_payload(void* payload, u8 set);

    /**
     * @brief Switch to a payload override, or back to the resource's own with a set of two or more.
     * @param payload Payload to draw instead of the resource's own.
     * @param set Packet set to draw.
     */
    virtual void select_payload(void* payload, u8 set);

    /** @brief Go back to the resource's own payload and release the override packets. */
    virtual void clear_payload();

    /**
     * @brief Test whether the model's draw packet has been built.
     * @return Nonzero when it has.
     */
    virtual s32 has_packet()
    {
        return packet != 0;
    }

    /**
     * @brief Return the list of the model's render channels.
     * @return List.
     */
    virtual LibListReceiver* get_render_channels()
    {
        return &render_channels;
    }

    /**
     * @brief Size of the extra packet block chained in before the draw packet; this model has none.
     * @return Size in quadwords.
     */
    virtual s32 get_before_packet_size()
    {
        return 0;
    }

    /**
     * @brief Size of the extra packet block chained in after the draw packet; this model has none.
     * @return Size in quadwords.
     */
    virtual s32 get_after_packet_size()
    {
        return 0;
    }

    /**
     * @brief Fill the block before the draw packet.
     * @param block Block address (uncached).
     * @param address Address of the model's draw packet.
     * @return End of what was written.
     */
    virtual s32 build_before_packet(s32 block, s32 address)
    {
        return block;
    }

    /**
     * @brief Fill the block after the draw packet.
     * @param block Block address (uncached).
     * @param address Address of the model's draw packet.
     * @return End of what was written.
     */
    virtual s32 build_after_packet(s32 block, s32 address)
    {
        return block;
    }

    /**
     * @brief Put one of the model's textures in VRAM when the model supplies its own textures; this model doesn't.
     * @param image Image header the record draws.
     * @param index Record's index.
     * @param palette Palette packet, which the model may replace.
     * @return VRAM address, or zero to skip the texture.
     */
    virtual s32 place_texture(void* image, s16 index, void** palette)
    {
        return 0;
    }

    /**
     * @brief Swap a texture record while drawing when the model supplies its own textures; this model doesn't.
     * @param image Image header the record draws.
     * @param index Record's index.
     * @return Replacement record, or zero to keep the original.
     */
    virtual s32 replace_texture(void* image, s32 index)
    {
        return 0;
    }

    /**
     * @brief Start the VIF1 chain DMA of the model's packet.
     * @param channel DMA channel number.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the model's transfer.
     * @param channel DMA channel number.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Return which of the model's packet sets is in use.
     * @return Packet set index.
     */
    virtual u8 get_packet_set()
    {
        return packet_set;
    }

    /**
     * @brief Build this model from another model.
     * @param links Display list the model draws through, or null.
     * @param source Model to copy.
     * @return Nonzero on success.
     */
    virtual s32 build_from(LibUpdateList* links, LibModel* source);

    /** @brief Allocate and fill the model's packets from its mesh. */
    virtual void build_packets();

    /** @brief Update each render channel when the mesh asks for it. */
    void update_render_channels();

    /**
     * @brief Create the image sequence, texture scroll and palette blend channels the mesh lists, and mark the
     *        textures the scroll and blend channels draw into.
     */
    void create_render_channels();

    /** @brief Write the pending part settings into the part records' GIF tags, then free them. */
    void apply_part_settings();

    /**
     * @brief Test whether any part of the mesh blends with an ALPHA setting weighted by destination alpha.
     * @return Nonzero when one does.
     */
    s32 has_destination_alpha_blend();

    /**
     * @brief Virtual slot 0xF0: write the model's DMA chain: the microprogram, the texture and palette uploads its
     *        records mark dirty, the render channels' packets, the before/after blocks, and the part calls.
     * @param count Image object func_004A76D0 found for the mesh, or zero.
     * @param matrix Camera the model is drawn with.
     */
    virtual void func_slotF0(s32 count, const void* matrix);

    /**
     * @brief Make the model's flagged parts draw textured triangle strips with three registers, blended and fogged as
     *        the model is.
     */
    void use_blended_strips();

    /**
     * @brief Find the model's render-data record for an index and report its image's two keys.
     * @param index Record index.
     * @param first_key Receives the image's first key.
     * @param second_key Receives the image's second key.
     */
    void func_004D5E10(s32 index, u32* first_key, u32* second_key);

    /**
     * @brief Make the model's flagged parts draw textured triangle strips with four registers.
     */
    void use_plain_strips();

    /**
     * @brief Bind a resident image object's texture to the model: claim a shared image slot or load the image and its
     *        palette into the texture cache, then point the draw packet at slot 0x1F's texture.
     * @param source Resident image object holding the image record or shared image number.
     * @return One when the texture cache has no room yet, otherwise zero.
     */
    s32 func_004A3140(ResidentImageObject* source);

    /**
     * @brief Fill the model's part table: each mesh part record, the part it draws and its view depth, with opaque parts
     *        first and blended ones (or every part while the model blends) at the end; on the first pass the blended
     *        ones are sorted by depth. While the model blends, switch the blended parts to its ALPHA setting and keep
     *        their old values for apply_part_settings.
     * @param matrix Camera the model is drawn with.
     * @param first Nonzero for the pass of a mesh without unk3c.
     * @return Zero when a table couldn't be allocated.
     */
    s32 func_004A4710(const void* matrix, s32 first);

    /**
     * @brief Run the model's per-packet step that build_packet skips after unk797_2 was set.
     * @param context Opaque caller context.
     */
    void func_004A59D0(void* context);

    /**
     * @brief Write the packet data for a mesh with unk38 set or with a count from func_004A76D0.
     * @param count Value func_004A76D0 returned for the mesh, or zero.
     */
    void func_004A62D0(s32 count);

    /**
     * @brief Count what a mesh with unk54 set adds to the packet.
     * @return The count build_packet passes on to func_004A62D0.
     */
    s32 func_004A76D0();

    /**
     * @brief Refresh the model's packet header from its flags and the camera's TEST register.
     * @param camera Camera.
     */
    void refresh_packet_header(const LibCamera* camera);

    /**
     * @brief Fill the model's part table from its mesh.
     */
    void func_004A7C20();

    /**
     * @brief Copy the mesh's parts into the model's part table.
     */
    void reload_parts();

    /** @brief Rebuild the packets over the next frames, recopy the texture upload headers and reload the parts. */
    void invalidate()
    {
        if (rebuild_frames < 4)
        {
            rebuild_frames++;
        }

        override_rebuild = 1;

        for (s32 i = 0; i < 0x20; i++)
        {
            texture_upload_state[i] = 0;
        }

        parts_dirty = 1;
    }

    /**
     * @brief Extra quadwords to reserve in the model's draw packet; this model needs none.
     * @return Quadword count.
     */
    virtual s32 get_extra_packet_size()
    {
        return 0;
    }

    u8 unk644[0xC];
    u64 chain[5][2];
    LibModelPacketChain packet_chains[LIB_MODEL_PACKET_SET_COUNT];
    void* base_packet;
    void* packet;
    void* override_packets[LIB_MODEL_PACKET_SET_COUNT];
    u32 unk710;
    void* before_packet;
    void* after_packet;
    LibTextureUpload* texture_uploads;
    void* unk720;
    void* parts;
    u8 texture_upload_state[0x20];
    u8 unk748[0x20];
    void* unk768;
    void* unk76c;
    LibModelPartSetting* unk770;
    s32 unk774;
    s32 unk778;
    u32 unk77c;
    u32 unk780;
    u8 unk784[4];
    u16 before_packet_size;
    u16 after_packet_size;
    u8* payload;
    u8 shadow_count;
    u8 unk791;
    u8 draw_bucket_choice;
    u8 rebuild_frames;
    u8 packet_set;
    u8 override_rebuild;
    u8 unk796;
    u8 unk797_0 : 1;
    u8 parts_dirty : 1;
    u8 unk797_2 : 1;
    u8 uses_payload_override : 1;
    u8 unk797_4 : 1;
    u8 unk797_5 : 1;
    u8 unk797_6 : 1;
    u8 unk797_7 : 1;
    u8 unk798_0 : 1;
    u8 box_cull_enabled : 1;
    u8 unk798_2 : 1;
    u8 unk798_3_7 : 5;
    u8 unk799[3];
    LibListReceiver render_channels;
    LibVector4 bounding_sphere;
    float uv_scale_x;
    float uv_scale_y;
    float uv_offsets[6];
    LibShadowLightList shadow_lights;
    LibModel* source;
    u8 unk81c[4];
};

struct LibVector4;

/**
 * Shadow a model casts (type LIB_SHADOW_MODEL_TYPE): the caster's mesh flattened onto a shadow plane under each of its
 * strongest lights, with three owned child objects and its own update list; vtable D_173380 in main data.
 */
class LibShadowModel : public LibModel
{
public:
    /** @brief Construct the model with its default settings. */
    LibShadowModel();

    /** @brief Destroy the child objects, then the model. */
    virtual ~LibShadowModel()
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (children[i])
            {
                children[i]->destroy();
                children[i] = 0;
            }
        }
    }

    /** @brief Destroy the child objects, then destroy the model through its base. */
    virtual void destroy();

    /** @brief Update the objects in the model's own list, then the model. */
    virtual void update();

    virtual void render();

    /** @brief Use the default draw bucket. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Give no centre for the oriented-box visibility test.
     * @param output Unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Return LibModel's bounding sphere with the radius scaled by sphere_radius_scale.
     * @return Bounding sphere (centre in xyz, radius in w).
     */
    virtual const LibVector4* get_bounding_sphere();

    virtual void build_packet(const void* matrix, void* context);

    /** @brief Build LibModel's packets, then this model's own unless it was built from another one. */
    virtual void build_packets();

    /**
     * @brief Extra quadwords to reserve in the draw packet.
     * @return 256.
     */
    virtual s32 get_extra_packet_size();

    /**
     * @brief Slot 0x44 of the second vtable; its purpose is unknown.
     * @return 128.
     */
    virtual s32 func_slot44();

    /**
     * @brief Build this model from another one of the same kind and copy its settings.
     * @param links Display list the model draws through, or null.
     * @param source Model to copy.
     * @return Nonzero on success.
     */
    virtual s32 build_from(LibUpdateList* links, LibShadowModel* source);

    /** @brief Finish the packet, or for an LOD child just mark the transfer done. */
    virtual void func_slot4C();

    /**
     * @brief Set the shadow plane.
     * @param value 16-byte aligned plane (normal in xyz, offset in w).
     */
    void set_shadow_plane(const LibVector4* value);

    /**
     * @brief Set the shadow model up for one of the caster's lights: the shadow plane (a plane under the caster when the
     *        light is steep, otherwise the ground), the shadow's fade, then the packet.
     * @param index Light number in the caster's shadow light list.
     * @param matrix Camera.
     * @param context Packet building context.
     * @param weight Light weight.
     */
    void build_light_shadow(s32 index, const void* matrix, void* context, float weight);

    /**
     * @brief Build the shadow model's packet for one of the caster's lights: the light's shadow matrix times the model's
     *        transform, the screen scale, and the caster's texture.
     * @param index Light number in the caster's shadow light list.
     * @param matrix Camera.
     * @param context Packet building context; unused.
     */
    void build_light_packet(s32 index, const void* matrix, void* context);

    LibVector4 shadow_plane;
    LibModel* caster;
    u8 plane_mode;
    u8 max_lights;
    u8 fades_with_weight;
    u8 fades_with_distance;
    u8 is_lod_child;
    u8 unk839;
    u8 unk83a;
    s8 strongest_light;
    u8 default_draw_bucket;
    u8 shown_for_children;
    u8 writes_shadow_alpha;
    u8 built_from_source;
    float opacity;
    float ground_offset;
    float sphere_radius_scale;
    float steep_light_limit;
    float plane_distance;
    float strength;
    float distance_fade;
    u32 color;
    u64* unk860[2];
    u64* unk868[2];
    u64* unk870[2];
    LibTransformOwner* children[3];
    LibUpdateList objects;
};

/** Partial object that owns a cached texture. */
struct LibTextureUser
{
    u8 unk00[0x2C];
    s32 priority;
};

/** One CLUT record of a texture cache. */
struct LibTextureClut
{
    u32 id;
    u32 tag;
    u64 tex0;
};

#endif
