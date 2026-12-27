#include "include_asm.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/grid_effect.h"

/** Model drawn in bucket 4, with vtables D_158EF0 and D_158FA4 in main data. */
class FieldFootprintModel : public LibModel
{
public:
    virtual ~FieldFootprintModel();

    /** @brief Draw in bucket 4. */
    virtual void set_default_draw_bucket();
};

extern const char g_cbaseimage_cpp_name[];

/** @brief Draw in bucket 4. */
void FieldFootprintModel::set_default_draw_bucket()
{
    draw_bucket = 4;
}

/**
 * @brief Report the transform kind.
 * @return Fourteen.
 */
s32 FieldPacketDrawerTransform::get_default_list_kind()
{
    return 14;
}

/** @brief Leave the default update state unchanged. */
void FieldPacketDrawerTransform::render()
{
}

/** @brief Queue the receiver for release. */
void FieldPacketDrawerTransform::destroy()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Run the default transform update hook.
 * @param first First state value.
 * @param second Second state value.
 * @param third Third state value.
 */
void FieldPacketDrawerTransform::update_and_draw(bool first, bool second, bool third)
{
}

/**
 * @brief Run the default DMA completion hook.
 * @param value Notification value.
 */
void FieldPacketDrawerTransform::on_packet_complete(u32 value)
{
}

// TODO: The destructor below inlines this one but other units keep it out of line, so it's only inline here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Destroy the transform and notification bases. */
FieldPacketDrawerTransform::~FieldPacketDrawerTransform()
{
}

/** @brief Construct the transform with its words cleared. */
FieldPacketDrawerTransform::FieldPacketDrawerTransform()
{
    unkb0 = unkb4 = unkb8 = 0;
    unkb4 = 0;
    unkb8 = 0;
}

/**
 * @brief Allocate the packet storage.
 * @param size Packet size in quadwords.
 * @return One when the packet was allocated, otherwise zero.
 */
s32 FieldPacketBuilder::allocate_packet(s32 size)
{
    if (size < 0)
    {
        return 0;
    }

    // TODO: This build allocates Lib's packet class here, but the member is still declared as the field's copy of it.
    gs_packet = new (35, g_cbaseimage_cpp_name) LibPacketBuffer(size);

    if (!gs_packet)
    {
        debug_report_error(37, g_cbaseimage_cpp_name, 0xEA90, 0, 0, 0, 0);
        return 0;
    }

    return 1;
}

/** @brief Release the packet. */
FieldPacketBuilder::~FieldPacketBuilder()
{
    if (gs_packet != 0)
    {
        delete gs_packet;
        gs_packet = 0;
    }
}

/** @brief Start with no packet. */
FieldPacketBuilder::FieldPacketBuilder()
{
    draw_depth = 0;
    screen_left = 0;
    screen_top = 0;
    screen_right = 0;
    screen_bottom = 0;
    unk18 = 0;
    unk16 = 0;
    unk14 = 0;
    parent_container = 0;
    gs_packet = 0;
}

/**
 * @brief Default packet draw hook.
 * @param first Draw flag.
 * @param depth Drawing depth.
 * @param value Additional drawing value.
 */
void FieldPacketBuilder::draw_packet(u32 first, u32 depth, float value)
{
}
