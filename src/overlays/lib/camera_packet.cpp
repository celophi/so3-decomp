#include "angle.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"
#include "overlays/lib/camera_packet.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/camera_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"

extern "C" u8 D_0050CD80[];

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
inline void LibCameraContext::apply_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.unk17 = unk3C77;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.unk10 = unk3C70;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

/**
 * @brief Return the shared bounding sphere every object of this class uses.
 * @return Bounding sphere.
 */
const LibVector4* LibClass178FC0::get_bounding_sphere()
{
    return reinterpret_cast<const LibVector4*>(D_0050CD80);
}

/** @brief Initialize an identity orientation and unit scale, and mark the transform dirty. */
LibOrientedTransform::LibOrientedTransform()
{
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    scale.w = 1.0f;
    transform_dirty = 1;
    unk51 = 1;
    clear_vector(&orientation);
    orientation.w = 1.0f;
}

/**
 * @brief Clear the packet-in-flight flag and finish the packet.
 * @param value Notification value.
 */
void LibClass178FC0::on_packet_complete(u32 value)
{
    dma_pending = 0;
    lib_finish_packet(this);
}

/** @brief Mark the packet in flight and submit the packet buffer, notifying this object when it's sent. */
void LibClass178FC0::render()
{
    dma_pending = 1;
    resident_packet_submit(unk114, static_cast<LibDmaCallbacks*>(this));
}

/** @brief Update the listed nodes. */
void LibClass178FC0::update()
{
    update_nodes();
}

/**
 * @brief Allocate the packet buffer.
 * @param size Size in quadwords.
 * @return One on success, zero when the allocation failed.
 */
s32 LibClass178FC0::func_004E10B0(s32 size)
{
    unk114 = new (0) LibPacketBuffer(size);

    if (unk114 == 0)
    {
        return 0;
    }

    return 1;
}

/** Node of LibClass178FC0's list; slot 0x28 writes into the owner's packet. */
class LibPacketListNode : public LibListObject
{
public:
    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    /**
     * @brief Add the node's data to a packet.
     * @param packet Packet being built.
     */
    virtual void write_packet(LibPacketBuffer* packet);
};

/**
 * @brief Build the packet for a camera: load its screen matrix, reset the packet, set register 0x4F and let every
 *        listed node add its data.
 * @param matrix Camera.
 * @param context Context kept for the nodes.
 */
void LibClass178FC0::build_packet(const void* matrix, void* context)
{
    camera = static_cast<const LibCamera*>(matrix);
    this->context = context;
    func_004D9AB0(D_001B65FC, 0);
    func_004D99B0(D_001B65FC);
    const LibMatrix44Value& view = camera->view_matrix;
    LibMatrix44Value screen;
    screen = func_004CF7C0(camera->projection_matrix, view);
    vu0_start_microprogram_1f0_vf5_vf8(&screen);
    LibListSentinel* node = &sentinel;
    const LibCameraPacket5C0* packet = &camera->unk5c0;
    resident_packet_rewind(unk114);
    resident_packet_add_register(unk114, 0x4F, packet->unk120);

    for (;;)
    {
        node = node->next;

        if (at_list_end(&sentinel, node))
        {
            break;
        }

        static_cast<LibPacketListNode*>(node)->write_packet(unk114);
    }

    unk63 = 1;
}

/** @brief Delete the packet buffer. */
LibClass178FC0::~LibClass178FC0()
{
    delete unk114;
}

/** @brief Forget the packet buffer without deleting it. */
void LibClass178FC0::func_004E13D0()
{
    unk114 = 0;
}

/** @brief Start with type ID 0x200 and no packet buffer. */
LibClass178FC0::LibClass178FC0()
{
    type_id = 0x200;
    unk114 = 0;
}

// TODO: The camera's destructor inlines its base's, which text_0046AE20 and other modules keep out of line, so the
// base destructor is only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}
