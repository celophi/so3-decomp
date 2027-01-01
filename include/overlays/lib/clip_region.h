#ifndef SO3_OVERLAYS_LIB_CLIP_REGION_H
#define SO3_OVERLAYS_LIB_CLIP_REGION_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/main.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/update_list.h"

class LibDisplay;
class LibDisplayManager;
struct LibImageAnimation;
struct LibImageFormat;
class LibOrientedTransform;
class LibPositionTransform;
class LibStorageBlock0C;
class LibTransformOwner;

/** Hardware address register of DMA channel 1 (VIF1). Proposed for ee.h next to D1_QWC. */
#define D1_MADR ((volatile u32*)0x10009010)

/**
 * @brief Prepare an image animation's packet at a cursor.
 * @param animation Animation to prepare.
 * @param cursor Packet cursor.
 * @param output Receives the drawing format, or null to store it in the animation.
 * @return Nonzero when there is something to draw.
 */
s32 func_00453150(LibImageAnimation* animation, u64** cursor, LibImageFormat* output);

#ifdef SO3_FIELD_1070
void lib_write_animation_quad(LibImageAnimation* animation, u64** cursor, const LibVector4* origin, u32 depth, float scale);
#else
void lib_write_animation_quad(LibImageAnimation* animation, u64** cursor, const LibVector4* origin, u32 depth, float scale,
                              const LibVector4* tint);
#endif

/**
 * @brief Allocate aligned drawing storage for an empty block.
 * @param storage Storage block to initialize.
 * @param word_count Number of 64-bit drawing words requested.
 * @return One on success, or zero if storage exists or allocation fails.
 */
s32 lib_allocate_drawing_storage(LibStorageBlock0C* storage, s32 word_count);

extern u32 g_active_layer_mask;
extern u8 g_layer_mask_changed;

/**
 * @brief Finish an object's packet once its DMA completes.
 * @param object Object whose packet completed.
 */
void lib_finish_packet(LibTransformOwner* object);

extern ResidentDmaQueue* g_vif1_dma_queue;

/** Lib's copy of the GS packet buffer, with vtable D_171E70 in main data; its data comes before the vptr. */
class LibPacketBuffer : public ResidentPacket
{
public:
    /**
     * @brief Allocate the packet's storage.
     * @param quadwords Storage size in quadwords.
     */
    LibPacketBuffer(s32 quadwords)
    {
        unk04 = 0;
        is_blended = 0;
        resident_packet_allocate(this, quadwords);
    }

    /** @brief Start with no storage; the owner points it at a buffer of its own. */
    LibPacketBuffer()
    {
        unk14 = 0;
        unk04 = 0;
        unk00 = 0;
        unk08 = 0;
        is_blended = 0;
    }

    /** @brief Free the packet storage unless it is borrowed. */
    virtual ~LibPacketBuffer();
};

/** 0x14-byte object kept in an owner's intrusive list, with vtable D_171EA0 in main data. */
class LibListObject : public LibListSentinel
{
public:
    /** @brief Clear the object flags and its owner after initializing the links. */
    LibListObject() : is_listed(0), object_kind(0), owner(0)
    {
    }

    /** @brief Detach from the owner, then destroy the intrusive links. */
    virtual ~LibListObject()
    {
        lib_object_detach_owner(this);
    }

    /** @brief Detach from the owner. */
    void detach_owner()
    {
        lib_object_detach_owner(this);
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Three in the base implementation.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor; null is ignored. */
    virtual void destroy();

    /** @brief Advance this registered object's state; the owning list's update pass calls it. */
    virtual void update();

    /** @brief Virtual slot 4; the base implementation does nothing. */
    virtual void render();

    s16 list_kind;
    u8 is_listed;
    u8 object_kind;
    LibUpdateList* owner;
};

/** Position transform, with vtable D_171EC0 in main data. */
class LibPositionTransform : public LibListObject
{
public:
    /** @brief Start at the origin. */
    LibPositionTransform();

    virtual ~LibPositionTransform()
    {
    }

    /**
     * @brief Set the position and a w component of one.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the position.
     * @param value Source vector.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the position.
     * @param value Source vector.
     */
    virtual void copy_translation(const LibVector4* value);

    u8 unk14[0xC];
    LibVector4 translation;
};
/** Position, rotation and scale transform, with vtable D_171EF0 in main data. */
class LibOrientedTransform : public LibPositionTransform
{
public:
    /** @brief Initialize the transform. */
    LibOrientedTransform();

    virtual ~LibOrientedTransform()
    {
    }

    /**
     * @brief Set the position and a w component of one, and mark the transform dirty.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the position and mark the transform dirty.
     * @param value Source vector.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the position and mark the transform dirty.
     * @param value Source vector.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Convert three rotation components into the rotation vector and mark the transform dirty.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Convert a rotation into the rotation vector and mark the transform dirty.
     * @param value Source rotation.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Convert a rotation into the rotation vector and mark the transform dirty.
     * @param value Source rotation.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation vector and mark the transform dirty.
     * @param value Source vector.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation vector and mark the transform dirty.
     * @param value Source vector.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Set all four rotation components and mark the transform dirty.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @param w Fourth component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Set the scale's xyz components and mark the transform dirty.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Source vector.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Source vector.
     */
    virtual void copy_scale(const LibVector4* value);

    LibVector4 orientation;
    LibVector4 scale;
    u8 transform_dirty;
    u8 matrix_changed;
};

/** Texture and CLUT layout an image animation passes on to its draws, in GS TEX0 units. */
struct LibImageFormat
{
    u16 texture_base;
    u16 clut_base;
    u8 buffer_width;
    u8 pixel_format;
    u8 width_log2;
    u8 height_log2;
};

/** Partial 0x90-byte transform owner with vtable D_178A90 in main data. */
class LibTransformOwner : public LibOrientedTransform
{
public:
    /** @brief Initialize the owner's state bytes and tracking words. */
    inline LibTransformOwner();

    /** @brief Remove this object's mask from the resident flags, then destroy the transform. */
#ifdef SO3_FIELD_1070
    virtual ~LibTransformOwner();
#else
    virtual ~LibTransformOwner()
    {
        u32 mask = ~unk8c;
        u32 previous = g_active_layer_mask;
        unk8c &= mask;
        g_active_layer_mask &= mask;

        if (previous != g_active_layer_mask)
        {
            g_layer_mask_changed = 1;
        }
    }
#endif

    /** @brief Virtual slot 4; the owner's implementation does nothing. */
    virtual void render();

    /** @brief Detach and queue the owner. */
    virtual void destroy();

    /** @brief Draw in the main list (bucket zero). */
    virtual void set_default_draw_bucket();

    /**
     * @brief Give the centre for Lib's oriented-box visibility test; this owner has none.
     * @param output Receives the centre in local space.
     * @return Nonzero when a centre was written; zero here, so the test is skipped.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Fade the owner as it nears the camera; Lib calls this for owners with draw flag 0x800. This owner doesn't fade.
     * @param value Distance in front of the camera over the fade range, clamped to one.
     * @param mode Two from Lib's caller; unused here.
     * @return Whether the value is negative.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Return the bounding sphere Lib culls against (centre in xyz, radius in w); this owner has Lib's shared default.
     * @return Bounding sphere.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix handler; does nothing.
     * @param matrix Matrix supplied by the caller.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Mark the matrix state ready. */
    virtual void update_transform_matrix();

    /**
     * @brief Read the stored transformation matrix.
     * @return Matrix pointer.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the source transformation state.
     * @param source Transform source.
     */
    virtual void copy_transform_state(const LibTransformOwner* source);

    /**
     * @brief Make a copy of this object that stays linked to it; this owner can't be copied.
     * @return The copy, or null.
     */
    virtual LibTransformOwner* clone();

    /** @brief Unlink a copy from its original and queue it for release; this owner never has copies, so it does nothing. */
    virtual void release_clone();

#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) calls every later slot one further on; nothing it calls shows this slot's use.
    virtual void func_slot74();
#endif

    /**
     * @brief Read the draw flags (LIB_DRAW_*).
     * @return Flags.
     */
    inline u16 get_draw_flags() const;

    /**
     * @brief Set the draw flags (LIB_DRAW_*).
     * @param value New flags.
     */
    inline void set_draw_flags(u16 value);

    /**
     * @brief Set the object's type ID.
     * @param value Type ID.
     */
    inline void set_type_id(u16 value);

    /**
     * @brief Clear the intrusive owner and invoke the base transform release.
     */
    void func_0044D090();

    u8 draw_bucket;
    u8 matrix_ready;
    u8 packet_done;
    u8 packet_built;
    u8 dma_pending;
    u8 build_pass;
    u8 needs_clipping;
    u8 in_fog;
#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) has one more byte here; nothing it uses reads it.
    u8 unk68;
#endif
    u8 layer;
    u8 unk69;
    u16 draw_flags;
    u16 type_id;
#ifndef SO3_FIELD_1070
    u8 unk6e[2];
#endif
    LibVector4 unk70;
    LibDisplayManager* display_manager;
    float depth;
    u32 unk88;
    u32 unk8c;
};
/** Partial 0xC0-byte transform that clips drawing to a screen rectangle, with vtable D_171DD0 in main data. */
class LibClipRegion : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Initialize the region. */
    LibClipRegion();

    /** @brief Delete the packet and destroy the region. */
    virtual ~LibClipRegion();

    /**
     * @brief Send the region's packet on DMA channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the region's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /** @brief Queue this object's DMA submission on the VIF1 queue. */
    virtual void render();

    /** @brief Use the region's own draw bucket. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return a bounding sphere that covers everything.
     * @return Sphere at the origin with a huge radius.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Rebuild the packet: set the scissor to the display's, or to the region's rectangle when it has no
     *        display, then record the packet's size and address.
     * @param matrix View matrix; unused.
     * @param context Packet building context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Add the texture state packet to the region's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
     */
    void func_003F1250();

    LibDisplay* display;
    LibPacketBuffer* packet;
    u32 packet_quadwords;
    u32 packet_address;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u8 default_bucket;
    u8 unkb5[0xB];
};

#endif
