#ifndef SO3_OVERLAYS_1067_00_TEXT_002D5260_H
#define SO3_OVERLAYS_1067_00_TEXT_002D5260_H

#include "types.h"
#include "overlays/lib/ui_object.h"
#include "overlays/1067-00/text_002D3BD0.h"

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/panel.h"

class LibContainer;

/** Resource owner with MAIN vtable at 0x15B200. */
class FieldClass15B200
{
public:
    LibContainer* unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16[2];
    LibWidgetColors4C5590 edge_colors;
    u8 unk28;
    u8 unk29[3];
    float unk2c;
    LibWidget* unk30;

    /**
     * @brief Initialize the resource owner.
     * @param parent Associated owner.
     * @param flag Initial resource flag.
     */
    FieldClass15B200(LibContainer* parent, u8 flag);

    virtual ~FieldClass15B200();
};

/**
 * @brief Store two floats and mark the attached state updated when present.
 * @param object Owner of the optional state.
 * @param first First float to store.
 * @param second Second float to store.
 */
extern "C" void func_002D5260(FieldClass15B200* object, float first, float second);

/**
 * @brief Store the owner's bounds and flags, then create its colored child panel.
 * @param object Resource owner; nothing is created when it has no parent.
 * @param first Byte stored at offset 0x14.
 * @param second Byte stored at offset 0x15.
 * @param colors Four packed panel colors.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One once the panel is set up, or zero without a parent.
 */
extern "C" s32 func_002D5290(FieldClass15B200* object, u8 first, u8 second, const LibWidgetColors4C5590* colors,
                             float x, float y, float width, float height);

class FieldClass15B670;

/**
 * @brief Configure the container transform and panel, then attach the panel and store the supplied value.
 * @param object Container to initialize.
 * @param value Word to store after panel setup succeeds.
 * @param mode Signed byte passed to the container transform setup.
 * @param transform Third transform setup argument.
 * @param x Container horizontal position.
 * @param y Container vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One on panel setup success, otherwise zero.
 */
extern "C" s32 func_002D7820(FieldClass15B670* object, u32 value, s8 mode, s32 transform,
                  float x, float y, float width, float height);

class FieldScalarTransition2D6AF0;

/**
 * @brief Advance the flagged scalar transition and dispatch its updated value.
 * @param object Scalar transition state.
 * @return One when a transition flag is set, otherwise zero.
 */
extern "C" s32 func_002D6AF0(FieldScalarTransition2D6AF0* object);

class FieldClass15B300;
class ItemCreationOptionResourceDisplay;
class FieldClass178A90;
class FieldClass15B770;

#else
typedef struct FieldClass15B300 FieldClass15B300;
typedef struct FieldClass15B670 FieldClass15B670;
typedef struct ItemCreationOptionResourceDisplay ItemCreationOptionResourceDisplay;
typedef struct FieldClass178A90 FieldClass178A90;
typedef struct FieldClass15B770 FieldClass15B770;
#endif

/** Packed source fields in a 0x18-byte table entry, with the image file they came from. */
typedef struct FieldPackedEntry2D79D0
{
#ifdef __cplusplus
    /** @brief Start empty. */
    FieldPackedEntry2D79D0()
    {
        image_buffer = 0;
        unk14 = 0;
    }
#endif

    u64 unk00;
    u64 unk08;
    void* image_buffer;
    void* unk14;
} FieldPackedEntry2D79D0;

/** Unpacked eight-byte record written by func_002D79D0. */
typedef struct FieldPackedValues2D79D0
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
} FieldPackedValues2D79D0;

/** Start of an image file in a batch entry's buffer: a 16-byte block, then the image header. */
typedef struct FieldImageFile15B770
{
    u8 unk00[0x10];
    LibImageHeader header;
} FieldImageFile15B770;

#ifdef __cplusplus
/** Optional hook of a batch entry; build_packet calls it once the entry's uploads are in the batch. */
class FieldBatchHook15B770
{
public:
    virtual ~FieldBatchHook15B770();

    /**
     * @brief Add to the batch after the entry's uploads.
     * @param batch Batch being built.
     */
    virtual void build(FieldClass15B770* batch);
};

/** Packet batch that hands its prepared packets to the packet queue, with its completion callback at 0x90. */
class FieldClass15B770 : public LibClass172000, public FieldClass1DD400
{
public:
    /** @brief Start with an empty table at the screen depth, stamping the textures it loads. */
    inline FieldClass15B770();

    /** @brief Release the textures of the loaded images. */
    virtual ~FieldClass15B770();

    /**
     * @brief Report this object's default list kind.
     * @return Always 5.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the prepared packets, with the completion callback on the last one. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Mark the batch drawn and finish its packet.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    /**
     * @brief Unpack one table entry once the batch has been drawn.
     * @param index Entry index to read.
     * @param output Eight-byte destination for the unpacked fields.
     * @return One when data is available, otherwise zero.
     */
    s32 func_002D79D0(s32 index, FieldPackedValues2D79D0* output);

    /**
     * @brief Store two pointers in the first empty slot.
     * @param first First pointer to store.
     * @param second Second pointer to store.
     * @return Slot index, or -1 when the table is full.
     */
    s32 func_002D7A50(void* first, void* second);

    /**
     * @brief Release the texture of the entry's image and empty the entry.
     * @param index Entry index; negative values are ignored.
     */
    inline void release_entry(s32 index);

    /**
     * @brief Upload an image block through the packet ring and add its DMA chain to the batch.
     * @param source Transfer packet in front of the data.
     * @param address VRAM address for the data.
     * @param size Data size in bytes.
     */
    inline void add_upload(const LibImagePalette* source, u32 address, s32 size);

    u8 unk94[0xC];
    u8 packet_buffer[0x1000];
    u64* packet_cursor;
    u8 unk10a4[4];
    FieldPackedEntry2D79D0 entries[32];
    u32 packet_addresses[64];
    s32 packet_count;
    u8 drawn : 1;
    u8 unk14ac_1 : 1;
    u8 unk14ac_2 : 1;
    u8 unk14ac_3_7 : 5;
    u8 unk14ad[3];
};
#endif

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Replace non-null resource pointers and a nonzero index, then mark the display for refresh.
 * @param object Resource display to update.
 * @param allocation Allocation pointer, or null to retain the current pointer.
 * @param record Resource record, or null to retain the current record.
 * @param index Nonzero value whose low byte replaces the current resource index.
 */
void func_002D5CF0(ItemCreationOptionResourceDisplay* object, void* allocation, FieldResourceRecord* record, u32 index);

/**
 * @brief Mark the receiver updated and run its imported update routine.
 * @param object Receiver to update.
 */
void func_002D63F0(ItemCreationOptionResourceDisplay* object);

/**
 * @brief Clear the known fields in this receiver's state.
 * @param object Receiver to reset.
 */
void func_002D6410(ItemCreationOptionResourceDisplay* object);

/**
 * @brief Set the resource record and its displayed position.
 * @param object Resource display to update.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param record Resource record to display.
 * @return One on success, or zero when allocation fails.
 */
s32 func_002D6440(ItemCreationOptionResourceDisplay* object, float x, float y, FieldResourceRecord* record);

/**
 * @brief Return the default float value.
 * @param object Receiver to query.
 * @return Always zero.
 */
float func_002D8000(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D7FE0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D7FF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D8010(void* object);

#ifdef __cplusplus
}

/** Field resource widget using resident table 0x15B240. */
struct ItemCreationOptionResourceDisplay : public ItemCreationClass175110
{
    /** @brief Initialize the resource widget and clear its trailing state. */
    ItemCreationOptionResourceDisplay()
    {
        unk124 = 0;
        unk120 = 0;
        unk11c = 0;
        unk118 = 0;
        func_002D6410();
    }

    /**
     * @brief Replace non-null resource pointers and a nonzero resource index, then request an update.
     * @param allocation Allocation pointer, or null to keep the current pointer.
     * @param record Resource record, or null to keep the current record.
     * @param index Nonzero full word whose low byte replaces the resource index.
     */
    void func_002D5CF0(void* allocation, FieldResourceRecord* record, u32 index);

    /** @brief Clear the resource pointers, indices and trailing update flags. */
    void func_002D6410();

    /**
     * @brief Allocate the resource drawing storage and set its record and position.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     * @param record Resource record to display.
     * @return One on success, or zero if drawing-storage allocation fails.
     */
    s32 func_002D6440(float x, float y, FieldResourceRecord* record);

    virtual ~ItemCreationOptionResourceDisplay();

    /** @brief Refresh the resource widget. */
    virtual void func_00413D20();

    /** @brief Draw the resource widget. */
    virtual void draw();

    void* unkcc;
    u8 unkd0;
    u8 unkd1[0x37];
    FieldResourceRecord* unk108;
    u16 unk10c;
    u16 unk10e;
    u8 unk110;
    u8 unk111;
    u8 unk112;
    u8 unk113;
    u8 unk114;
    u8 unk115[3];
    u32 unk118;
    u32 unk11c;
    u32 unk120;
    u32 unk124;
};

/** Partial LibTransform with vtable D_15B270 in main data. */
class FieldClass15B270 : public LibTransform
{
public:
    /** @brief Initialize the transform and its two extra matrices. */
    FieldClass15B270();

    virtual ~FieldClass15B270();

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /** @brief Update the object transformation and its additional matrices. */
    virtual void update_transform_matrix();

    LibMatrix44Value unk210;
    LibMatrix44Value unk250;
    u8 unk290_0 : 1;
    u8 unk290_1 : 1;
    u8 unk290_2_7 : 6;
};

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param object Transform to update.
 * @param angles Angles in radians about x, y and z.
 */
extern "C" void func_002D68F0(FieldClass15B270* object, const float* angles);
#endif

#endif
