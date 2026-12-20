#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/item_allocation.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/input.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "ee.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"

/** Widget that plays a frame animation, with vtable D_171DA0 in main data. */
class LibClass171DA0 : public LibWidget
{
public:
    /** @brief Destroy the widget and its drawing storage. */
    virtual ~LibClass171DA0();

    /** @brief Restart the animation when asked, otherwise step it unless it's paused. */
    virtual void update_widget();

    virtual void draw();

    /**
     * @brief Place the image widget, allocate its drawing storage and queue an image to start.
     * @param unkb4 Value for unkb4.
     * @param resource Image resource to start.
     * @param frame Frame to start from.
     * @param paused Nonzero to start paused.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @return Nonzero once the storage is allocated.
     */
    s32 func_003EED40(u32 unkb4, void* resource, s32 frame, u8 paused, float x, float y);

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibImageAnimation animation;
    u32 unkb4;
    void* pending_resource;
    s32 pending_frame;
    u8 paused;
    u8 restart;
};

/** @brief Destroy the widget and its drawing storage. */
LibClass171DA0::~LibClass171DA0()
{
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Three.
 */
s32 LibListObject::get_default_list_kind()
{
    return 3;
}

/** @brief Default update handler that performs no work. */
void LibListObject::update()
{
}

/** @brief Leave the base intrusive object unchanged. */
void LibListObject::render()
{
}

/** @brief Draw the animation's current frame into the widget's packet, when it has one. */
void LibClass171DA0::draw()
{
    packet_ready = 0;
    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    u64* cursor = start;
    packet = start;
    animation.unk00 = unkb4;

    if (func_00453150(&animation, &cursor, 0))
    {
        animation.set_position(rect.x, rect.y);
        animation.alpha = draw_alpha;
        packet_tag = cursor;
        cursor += 2;
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;

        lib_write_animation_quad(&animation, &cursor, &transform.translation, transform.depth + depth_offset, owner->alpha, 0);
        *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
        packet_ready = 1;
        needs_redraw = 1;
    }
}

/** @brief Restart the animation when asked, otherwise step it unless it's paused. */
void LibClass171DA0::update_widget()
{
    if (pending_resource)
    {
        if (restart)
        {
            animation.resource = pending_resource;
            animation.start(pending_frame);
            restart = 0;
        }
        else if (!paused)
        {
            animation.step();
        }
    }
}

/**
 * @brief Place the image widget, allocate its drawing storage and queue an image to start.
 * @param unkb4 Value for unkb4.
 * @param resource Image resource to start.
 * @param frame Frame to start from.
 * @param paused Nonzero to start paused.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return Nonzero once the storage is allocated.
 */
s32 LibClass171DA0::func_003EED40(u32 unkb4, void* resource, s32 frame, u8 paused, float x, float y)
{
    rect.x = x;
    rect.y = y;

    if (!lib_allocate_drawing_storage(&unk40, 0x3A))
    {
        return 0;
    }

    this->unkb4 = unkb4;
    pending_resource = resource;
    pending_frame = frame;
    this->paused = paused;
    restart = 1;
    depth_offset = 6;
    active = 1;
    return 1;
}

/** @brief Use the region's own draw bucket. */
void LibClipRegion::set_default_draw_bucket()
{
    draw_bucket = default_bucket;
}

// TODO: Returns the address of a local, as the original does: a sphere at the origin with radius 1e30.
/**
 * @brief Return a bounding sphere that covers everything.
 * @return Sphere at the origin with a huge radius.
 */
const LibVector4* LibClipRegion::get_bounding_sphere()
{
    s32 stack[4];
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    s32* result = stack;
    stack[2] = 0;
    return reinterpret_cast<const LibVector4*>(result);
}

/**
 * @brief Return the default output-handler result.
 * @param output Unused output object.
 * @return Zero.
 */
s32 LibTransformOwner::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Test whether the supplied value is negative.
 * @param value Value to test.
 * @param mode Unused mode.
 * @return One if negative, otherwise zero.
 */
s32 LibTransformOwner::set_fade_alpha(float value, float mode)
{
    s32 result = 1;

    if (!(value < 0.0f))
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Return no replacement transform receiver.
 * @return Null.
 */
LibTransformOwner* LibTransformOwner::clone()
{
    return 0;
}

/** @brief Leave the base transform receiver unchanged. */
void LibTransformOwner::release_clone()
{
}

/** @brief Copy the position and mark the transform dirty. */
void LibOrientedTransform::copy_translation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/** @brief Copy the position and mark the transform dirty. */
void LibOrientedTransform::set_translation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/** @brief Set the position and a w component of one, and mark the transform dirty. */
void LibOrientedTransform::set_translation(float x, float y, float z)
{
    transform_dirty = 1;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

/**
 * @brief Set all four components of the primary transform vector and mark it dirty.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
void LibOrientedTransform::set_orientation_components(float x, float y, float z, float w)
{
    transform_dirty = 1;
    orientation.x = x;
    orientation.y = y;
    orientation.z = z;
    orientation.w = w;
}

/**
 * @brief Copy the primary transform vector and mark it dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::copy_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Copy the primary transform vector and mark it dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/** @brief Convert a rotation into the rotation vector and mark the transform dirty. */
void LibOrientedTransform::convert_rotation(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/** @brief Convert a rotation into the rotation vector and mark the transform dirty. */
void LibOrientedTransform::set_rotation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/** @brief Convert three rotation components into the rotation vector and mark the transform dirty. */
void LibOrientedTransform::set_rotation(float x, float y, float z)
{
    transform_dirty = 1;
    LibVector4 value;
    value.x = x;
    value.y = y;
    value.z = z;
    value.w = 1.0f;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value.x);
}

/**
 * @brief Copy the secondary transform vector and mark it dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::copy_scale(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Copy the secondary transform vector and mark it dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_scale_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Set the secondary transform vector's xyz components and mark it dirty.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibOrientedTransform::set_scale(float x, float y, float z)
{
    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}

/**
 * @brief Send the region's packet on DMA channel 1 (VIF1).
 * @param channel DMA channel; unused.
 */
void LibClipRegion::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = packet_quadwords;
    *D1_MADR = packet_address;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the region's packet.
 * @param channel DMA channel; unused.
 */
void LibClipRegion::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue this object's DMA submission on the VIF1 queue. */
void LibClipRegion::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Rebuild the packet: set the scissor to the display's, or to the region's rectangle when it has no
 *        display, then record the packet's size and address.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClipRegion::build_packet(const void* matrix, void* context)
{
    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = 0;
    u32* vif = reinterpret_cast<u32*>(cursor + 1);
    vif[0] = 0x06008000;
    u32* direct = vif + 1;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor + 2);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    cursor += 4;

    if (display)
    {
        *cursor++ = display->func_004DBCA0(3);
    }
    else
    {
        *cursor++ = (left | (right << 16)) | ((u64)top << 32) | ((u64)bottom << 48);
    }

    *cursor++ = GS_REGISTER_SCISSOR_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    packet_quadwords = resident_packet_end_unmask_path3(packet);
    *direct = VIF_DIRECTHL(packet_quadwords - 2);
    packet_address = resident_packet_get_address(packet);
    packet_built = 1;
}

/** @brief Delete the packet and destroy the region. */
LibClipRegion::~LibClipRegion()
{
    delete packet;
}

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

/** @brief Start as an unattached kind-2 object with a 16-quadword packet and no camera. */
LibClipRegion::LibClipRegion()
{
    build_pass = 0;
    type_id = 0x1300;
    draw_flags = 0x400;
    packet = new (0) LibPacketBuffer(16);
    FlushCache(0);
    display = 0;
    default_bucket = 0;
}

/** @brief Delete the object through its virtual destructor; null is ignored. */
void LibListObject::destroy()
{
    delete this;
}

/** @brief Store the position components and set the homogeneous component to one. */
void LibPositionTransform::set_translation(float x, float y, float z)
{
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

/** @brief Copy the position. */
void LibPositionTransform::copy_translation(const LibVector4* value)
{
    copy_vector(&translation, value);
}

/** @brief Copy the position. */
void LibPositionTransform::set_translation_vector(const LibVector4* value)
{
    copy_vector(&translation, value);
}
