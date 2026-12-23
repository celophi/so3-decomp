#include "include_asm.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/boot/title_menu.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/camera_context.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/menu_screen.h"
#include "main/main.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera.h"
#include "gs.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/skill_status.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "main/heap.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/1067-00/screen_drawer.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/menu_manager.h"

/** A stream cell's secondary element: the far end of its line and the cell's velocity. */
struct FieldStreamTrail
{
    u8 unk00[0x10];
    FieldVec4A position;
    u8 unk20[0x10];
    FieldVec4A velocity;
};


extern void* __vt__7LibLink;
extern u8 D_16CF78[];
extern u8 D_16D0B0[];
extern u8 D_174660[];
extern u8 D_174280[];

extern u8 D_173ED0[];
extern u8 D_335C88[];
extern u8 D_335C90[];
extern FieldContextRef* D_001B64B0;
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_43AC90(void* object);

void func_002B5200(void* object, u16 value);

void func_4F4740(void* object, u32 value, u32 flags);

extern void* g_quaternion_curve_track_pool;

void func_139C10(void* context, const void* table, ...);

void func_002BB300(void* context, u32 first, u32 second, void* object);

/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

/** Partial receiver with a value at 0x18 and result word at 0x1C. */
struct FieldLookupState18
{
    u8 unk00[0x18];
    void* value;
    u32 result;
};

/** Partial initialized object with its table pointer at offset 0x10. */
struct FieldStateTableAt10
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 unk09;
    u8 unk0a[2];
    u32 unk0c;
    void* table;
};

/** Partial receiver whose state flag is bit zero of the byte at offset 0x1C. */
struct FieldFlagByte1C
{
    u8 unk00[0x1C];
    u8 unk1c_0 : 1;
    u8 unk1c_1_7 : 7;
};

/** Partial receiver whose state flag is bit zero of the byte at offset 0x4B5. */
struct FieldFlagByte4B5
{
    u8 unk00[0x4B5];
    u8 unk4b5_0 : 1;
    u8 unk4b5_1_7 : 7;
};

void func_4EABF0(void);

/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
FieldResourceRequest* FieldResourceLoader::append_resource_request(s32 file_key, u8 kind)
{
    if (request_count >= request_capacity)
    {
        return 0;
    }

    FieldResourceRequest* record = requests + request_count;
    record->file_key = -1;
    record->buffer_base = 0;
    record->request_address = 0;
    record->is_loaded = 0;
    record->release_when_done = 1;
    record->borrows_buffer = 0;
    record->is_unaligned = 0;
    record->slot_index = 0;
    record->kind = 0;
    requests[request_count].file_key = file_key;
    requests[request_count].set_capacity(resident_get_resource_size(g_resource_archive, requests[request_count].file_key));
    requests[request_count].slot_index = request_count;
    requests[request_count].kind = kind;
    request_count++;
    return requests + (request_count - 1);
}

FieldDisplayModeRequest::~FieldDisplayModeRequest()
{
}

s32 func_002B5150(void* object)
{
    return 9;
}

void func_002B5160(void* object)
{
    func_121E80(D_001B6620, object);
}

/** Receiver fields passed to func_002B5200. */
struct FieldCallbackInput5180
{
    u8 unk00[0x14];
    void* state;
    u16 value;
};

/**
 * @brief Update the receiver's state and invoke its callback.
 * @param object Receiver providing the state and callback fields.
 */
void func_002B5180(FieldCallbackInput5180* object)
{
    func_002B5200(object->state, object->value);
    ((FieldCallbackDispatch58*)object)->slot10();
}

/**
 * @brief Apply a shared update when its optional state is present.
 * @param object Receiver retained by the callback signature.
 * @param value Value forwarded to the shared update.
 * @return One when the shared state exists, otherwise zero.
 */
s32 func_002B51C0(void* object, u32 value)
{
    if (g_quaternion_curve_track_pool == 0) {
        return 0;
    }

    func_4F4740(g_quaternion_curve_track_pool, value, 0);
    return 1;
}

extern FieldMenuRuntime* g_menu_runtime;

/**
 * @brief Enter or leave the display mode: mode 0 starts it and opens the menu runtime; mode 1 releases the display and
 * the screen text, reloads the field resources and points the runtime back at the script's character names.
 * @param object FieldMenuDisplay owner.
 * @param mode 0 to start, 1 to finish.
 */
void set_display_mode(void* object, u16 mode)
{
    FieldMenuDisplay* owner = static_cast<FieldMenuDisplay*>(object);

    switch (mode)
    {
    case 0:
        owner->mode_done = owner->enter_menu_display();

        if (owner->mode_done)
        {
            owner->menu_display_ready = 1;
        }

        g_menu_runtime->owner->fit_display();
        break;
    case 1:
        if (owner->display)
        {
            delete owner->display;
            owner->display = 0;
        }

        if (g_screen_text)
        {
            delete g_screen_text;
            g_screen_text = 0;
        }

        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);
        rebuild_field_display(g_field_context_ref->context, 0, 0x7F000000);
        resident_exchange_allocation_heap(heap);
        owner->mode_done = 1;

        if (g_field_context_ref->context->script)
        {
            g_field_runtime->character_names = g_field_context_ref->context->script;
        }

        break;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B5340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", enter_menu_display__16FieldMenuDisplayFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B5A80);

/** @brief Delete the display. */
FieldMenuDisplay::~FieldMenuDisplay()
{
    if (display)
    {
        delete display;
        display = 0;
    }
}

void* func_002B5C80(void* object)
{
    FieldStateTableAt10* state = (FieldStateTableAt10*)object;
    state->table = D_173ED0;
    state->unk00 = 0;
    state->unk04 = 0;
    state->unk08 = 0;
    state->unk09 = 0;
    state->unk0c = 0;
    return object;
}

void func_002B5CB0(FieldFourValueState48* object, s32 first, s32 second, s32 third, s32 fourth)
{
    object->unk44 = 1;
    object->unk48 = first;
    object->unk4c = second;
    object->unk50 = third;
    object->unk54 = fourth;
}

void func_002B5CD0(void)
{
    func_4EABF0();
}

/** @brief Mark the window pending and submit its packet for DMA notification. */
void FieldStatusGauges::render()
{
    dma_pending = 1;

    if (FieldStatusGaugeBuilder::gs_packet != 0)
    {
        resident_packet_submit(FieldStatusGaugeBuilder::gs_packet, static_cast<LibDmaCallbacks*>(this));
    }
}

/**
 * @brief Update the transform while open; when its geometry is dirty, move it in front of its container.
 * @param first Nonzero to update.
 * @param second Nonzero marks the geometry dirty.
 * @param third Unused.
 */
void FieldStatusGauges::update_and_draw(bool first, bool second, bool third)
{
    if (closed)
    {
        return;
    }

    packet_built = 0;

    if (!first)
    {
        return;
    }

    if (second)
    {
        geometry_dirty = 1;
    }

    if (geometry_dirty)
    {
        draw_depth = 0xFFFFFE - (parent_container->unka0 << 4);
        draw_packet(0, draw_depth, 128.0f);
    }

    packet_built = 1;
}

/**
 * @brief Initialize the transform at the origin with its codes and depth.
 * @param code Transform code.
 * @param first First transform value.
 * @param second Second transform value.
 * @param x Unused first coordinate.
 * @param y Unused second coordinate.
 * @param z Third coordinate.
 * @return One.
 */
s32 FieldStatusGauges::init_at_origin(s32 code, u32 first, u32 second, float x, float y, float z)
{
    type_id = 0x6002;
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = 0.0f;
    translation.w = 1.0f;
    set_codes_and_z(code, first, z, second, 0);
    unkb4 = 0;
    unkb8 = 0;
    return 1;
}

/**
 * @brief Mark the receiver active, initialize it, and pass it to the owner.
 * @param object Receiver to initialize and process.
 */
void func_002B5E20(void* object)
{
    ((u8*)object)[0x11C] = 1;
    func_43AC90(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", __dt__17FieldStatusGaugesFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B5F00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B5FA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B69D0);

void func_002B6BC0(FieldFloatPair30* object, float first, float second)
{
    object->unk30 = first;
    object->unk34 = second;
}

/**
 * @brief Pick the party member whose gauges are drawn and take the screen bounds from the display.
 * @param id Character id; zero is rejected.
 * @param x Unused.
 * @param y Unused.
 * @return True when the character was accepted.
 */
bool FieldStatusGaugeBuilder::set_gauge_character(u16 id, float x, float y)
{
    if (id == 0)
    {
        return false;
    }

    character_id = id;
    party_records = g_menu_runtime->characters;
    LibDisplay* display = g_display;
    screen_left = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    screen_top = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    screen_right = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    screen_bottom = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B6C80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B6CE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B6CF0);

/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
void func_002B6D00(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
}

FieldFootstepDustParticles::~FieldFootstepDustParticles()
{
}

s32 func_002B6DE0(void* object)
{
    return 3;
}

void func_002B6DF0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_002B6E00(void* object)
{
    return 2500.0f;
}

s32 func_002B6E20(void* object)
{
    return 1;
}

/**
 * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
 *        again (retiring it once transparent), and move and grow it.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldFootstepDustParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldFootstepDustParticle* cell = reinterpret_cast<FieldFootstepDustParticle*>(cells + cursor * sizeof(FieldFootstepDustParticle));
        record->position.set(cell->position);
        record->colour.set(cell->color);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        // TODO: Nothing loads vf1 first, so the bounds grow by whatever vf1 last held; I think the game dropped the load.
        vu0_extend_bounds_vf1();
        float alpha;

        if (cell->fading)
        {
            alpha = cell->alpha - 50.0f * g_frame_seconds;

            if (alpha <= 0.0f)
            {
                alpha = 0.0f;
                live_cells->reset(cursor);
            }
        }
        else
        {
            float current = cell->alpha;
            float limit = cell->alpha_limit;
            alpha = 400.0f * g_frame_seconds + current;

            if (!(alpha < limit))
            {
                cell->fading = 1;
                alpha = limit;
            }
        }

        cell->alpha = alpha;
        record->colour.w = alpha;
        // TODO: The game adds through FieldVec4B's operator, so I think the cell's position really is a FieldVec4B.
        reinterpret_cast<FieldVec4B&>(cell->position) += cell->velocity * g_frame_seconds;
        float size = cell->size;
        size += 0.1f * g_frame_seconds;
        cell->size = size;
        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void func_002B7070(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", spawn_grey_cells__11FieldEffectFPC10FieldVec4APC10FieldVec4Ai);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", kick_up_dust__11FieldEffectFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B7560);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B7610);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B76E0);

/** @brief Destroy the object. */
FieldFootstepDustEffect::~FieldFootstepDustEffect()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B7820);

FieldFootstepDustController::~FieldFootstepDustController()
{
}

void func_002B79A0(void* receiver)
{
    FieldFlagByte1C* object = (FieldFlagByte1C*)receiver;
    object->unk1c_0 = 0;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedFootstepDustParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldFootstepDustParticle>(this, capacity, output, preserve_row_vector);
}

void func_002B8040(FieldPointerValueState2C* object, const u8* source, u32 value)
{
    object->unk2c = source;
    object->unk30 = value;

    if (*object->unk2c == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_002B8080(void* object)
{
    return 0;
}

void func_002B8090(void* object)
{
}

float func_002B80A0(void* object)
{
    return 100.0f;
}

void func_002B80B0(void* object)
{
}

void func_002B80C0(void* object)
{
}

void func_002B80D0(void* object)
{
}

void func_002B80E0(void* object)
{
}

void func_002B80F0(void* object)
{
}

void func_002B8100(void* object)
{
}

s32 func_002B8110(void* object)
{
    return 0;
}

void func_002B8120(void* object)
{
}

void func_002B8130(void* object)
{
}

void func_002B8140(void* object)
{
}

s32 func_002B8150(void* object)
{
    return 0;
}

void func_002B8160(void* object)
{
}

void func_002B8170(void* object)
{
}

void func_002B8180(void* object)
{
}

void func_002B8190(void* object)
{
}

void func_002B81A0(void* object)
{
}

s32 func_002B81B0(void* object)
{
    return 0;
}

void func_002B81C0(void* object)
{
}

s32 func_002B81D0(void* object)
{
    return 0;
}

void func_002B81E0(void* object)
{
}

float func_002B81F0(void* object)
{
    return 0.0f;
}

void func_002B8200(void* object)
{
}

void func_002B8210(void* object)
{
}

s32 func_002B8220(void* object)
{
    return 0;
}

void func_002B8230(void* object)
{
}

s32 func_002B8240(void* object)
{
    return 0;
}

void func_002B8250(void* object)
{
}

float func_002B8260(void* object)
{
    return 0.0f;
}

void func_002B8270(void* object)
{
}

FieldFootstepDustParticleArray::FieldFootstepDustParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

FieldEntry90* func_002B82E0(const FieldEntryArray90At14* object, s32 index)
{
    return &object->entries[index];
}

u8* func_002B8300(const FieldIndexedStorage20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

u32 func_002B8320(void* object)
{
    return *(u32*)((u8*)object + 0x1C);
}

u32 func_002B8330(void* object)
{
    return *(u32*)((u8*)object + 0xC);
}

u32 func_002B8340(void* object)
{
    return *(u32*)((u8*)object + 0x10);
}

s32 func_002B8350(void* object)
{
    return 32;
}

s32 func_002B8360(void* object)
{
    return *(u32*)((u8*)object + 0x14) != 0;
}

void func_002B8370(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B83B0);

void* func_002B8920(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_174280;
    return receiver;
}

FieldFootstepDustParticle::~FieldFootstepDustParticle()
{
}

FieldFootstepDustParticleArray::~FieldFootstepDustParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002B8AC0(void* object)
{
    return 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", __dt__21SkillStatusAttachmentFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", update_state__21SkillStatusAttachmentFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B8BF0);

/** Partial LibWidget panel with vtable D_159FE0 in main data. */
class SkillStatusPanel : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~SkillStatusPanel()
    {
    }

    /** @brief Draw the panel rectangle with a two-pixel border, building the packet once. */
    virtual void draw();

    LibStorageBlock0C storage;
};


INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", draw__16SkillStatusPanelFv);

/** Partial LibTextWidget text widget with vtable D_15A010 in main data. */
class SkillStatusText : public LibTextWidget
{
public:
    /** @brief Destroy the object. */
    virtual ~SkillStatusText();

    /** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
    virtual void draw();
};


/** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
void SkillStatusText::draw()
{
    if (unk100 == 0)
    {
        packet_ready = 0;
        return;
    }

    if (packet_ready == 0)
    {
        resident_heap_do_nothing();
        layout_text();
        draw_records(reinterpret_cast<LibDrawRecord*>(unk70), record_count);
        packet_ready = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B9080);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", __dt__15SkillStatusTextFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B9150);

/** @brief Destroy the object. */
FieldStreamParticles::~FieldStreamParticles()
{
}

s32 func_002B91D0(void* object)
{
    return 3;
}

void func_002B91E0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_002B91F0(void* object)
{
    return *(float*)((u8*)object + 0x2C);
}

s32 func_002B9200(void* object)
{
    return 1;
}

u8* func_002B9210(const FieldIndexedStorage20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

FieldEntry50* func_002B9230(const FieldEntryArray50At14* object, s32 index)
{
    return &object->entries[index];
}

/**
 * @brief Find a particle's colour.
 * @param particle Particle to read.
 * @return Its colour.
 */
static inline FieldVec4A* drift_colour(FieldStreamParticle* particle)
{
    return &particle->colour;
}

/**
 * @brief Move the live particles along their trails, copy each particle and its trail end into the output, grow the
 *        vf26/vf27 bounds, brighten them up to their limit, and once they have travelled far enough fade them out and
 *        retire the dark ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldStreamParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float step = g_frame_seconds * speed_scale;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldStreamParticle* particle = static_cast<FieldStreamParticle*>(row_at(cursor));
        FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(cell_at(cursor, 0));
        reinterpret_cast<FieldVec4B&>(particle->position) += reinterpret_cast<const FieldVec4B&>(cell->velocity) * step;
        FieldVec4A trail = particle->position;
        trail.x += direction_x * static_cast<float>(particle->size);
        trail.z += direction_z * static_cast<float>(particle->size);
        cell->position = trail;
        record->position.set(particle->position);
        vu0_load_vf1(&record->position);
        record->colour.set(*drift_colour(particle));
        field_copy_vector(&record->size, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        field_copy_vector(&record[1].position, reinterpret_cast<const FieldVec4B&>(cell->position));
        record[1].colour.set(*drift_colour(particle));
        field_copy_vector(&record[1].size, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));

        if (!particle->lit)
        {
            bool full = true;
            FieldVec4A* red = &particle->colour;
            float limit = red_scale * static_cast<float>(particle->brightness);
            float rise = 240.0f * g_frame_seconds;
            red->x += rise;

            if (!(red->x < limit))
            {
                red->x = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.y += rise;
            limit = green_scale * static_cast<float>(particle->brightness);

            FieldVec4A* green = &particle->colour;

            if (!(green->y < limit))
            {
                green->y = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.z += rise;
            limit = blue_scale * static_cast<float>(particle->brightness);

            FieldVec4A* blue = &particle->colour;

            if (!(blue->z < limit))
            {
                blue->z = limit;
            }
            else
            {
                full = false;
            }

            if (full)
            {
                particle->lit = 1;
            }
        }

        if (boosted)
        {
            float size = 3200.0f * g_frame_seconds + static_cast<float>(particle->size);

            if (size <= 3000.0f)
            {
                particle->size = size;
            }
        }

        if (!(particle->size <= 6.0f) && !boosted)
        {
            float size = particle->size - 1600.0f * g_frame_seconds;

            if (size < 6.0f)
            {
                size = 6.0f;
            }

            particle->size = size;
        }

        float travelled = particle->distance + step * particle->speed;
        particle->distance = travelled;

        if (!(travelled < length))
        {
            particle->lit = 1;
            bool dark = true;
            float fall = 240.0f * g_frame_seconds;
            FieldVec4A* red = &particle->colour;
            particle->colour.x -= fall;

            if (particle->colour.x <= 0.0f)
            {
                red->x = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* green = &particle->colour;
            particle->colour.y -= fall;

            if (particle->colour.y <= 0.0f)
            {
                green->y = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* blue = &particle->colour;
            particle->colour.z -= fall;

            if (particle->colour.z <= 0.0f)
            {
                blue->z = 0.0f;
            }
            else
            {
                dark = false;
            }

            if (dark)
            {
                live_cells->reset(cursor);
            }
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}

/**
 * @brief Copy a colour through a pointer to it.
 * @param destination Colour receiving the copy.
 * @param source Colour to copy.
 */
static inline void set_drift_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Set a particle's colour to black with the given alpha.
 * @param particle Particle to update.
 * @param alpha Alpha component.
 */
static inline void set_drift_alpha(FieldStreamParticle* particle, float alpha)
{
    set_drift_colour(&particle->colour, &FieldVec4A(0.0f, 0.0f, 0.0f, alpha));
}

/**
 * @brief Set a particle's brightness.
 * @param particle Particle to update.
 * @param brightness New brightness.
 */
static inline void set_drift_brightness(FieldStreamParticle* particle, float brightness)
{
    particle->brightness = brightness;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_distance(const FieldVec4B& v)
{
    return drift_length(v);
}


/**
 * @brief Start a batch of cells on random points of the ring at the tube's entry, one per unit of the grid's speed
 *        scale.
 *
 * Stops early when the grid has no free cell.
 */
void FieldStreamEffect::spawn_particles_on_arc()
{
    FieldStreamParticle* particle = 0;
    s32 index = 0;
    s32 count = static_cast<FieldStreamParticles*>(particle_grid)->speed_scale;

    for (s32 i = 0; i < count;)
    {
        FieldVec4B position;
        copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
        float along;
        float angle = random_angle();
        along = 0.5f * -length;
        float radius = this->radius * lib_cosine_degree9(angle);
        position.x = direction_x * along + direction_z * radius;
        position.y = this->radius * lib_sine_degree9(angle);
        position.z = direction_z * along - direction_x * radius;
        position += centre;
        s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                                reinterpret_cast<LibCommonGridCell**>(&particle), &index);

        if (slot == -1)
        {
            return;
        }

        FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(particle_grid->cell_at(slot, 0));
        cell->position = reinterpret_cast<const FieldVec4A&>(position);
        float scale = random_hundredths(80, 120);
        along = scale * speed;
        position.x = direction_x * along;
        position.y = 0.0f;
        position.z = direction_z * along;
        cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
        particle->speed = drift_distance(position);
        set_drift_brightness(particle, resident_random_range(196, 255));
        FieldStreamParticle* claimed = particle;
        claimed->distance = 0.0f;
        claimed->size = 6.0f;
        claimed->lit = 0;
        set_drift_alpha(claimed, 128.0f);
        i++;
    }
}

enum
{
    FIELD_STREAM_BOOSTED = 1 << 0,
    FIELD_STREAM_FILLED = 1 << 1
};

/**
 * @brief Update the base; fill the whole tube with cells once, then start new cells at its entry on a timer, and
 *        boost or calm the grid as the script's grid effect flag changes.
 */
void FieldStreamEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        if (!(flags & FIELD_STREAM_FILLED))
        {
            flags |= FIELD_STREAM_FILLED;
            FieldVec4B position;
            position.w = 1.0f;
            FieldStreamParticle* particle = 0;
            s32 index = 0;
            float step = spawn_interval * (this->speed * g_frame_seconds);

            for (float offset = 0.0f; offset < length; offset += step)
            {
                copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                float angle = random_angle();
                float along = 0.5f * -length + offset;
                float radius = this->radius * lib_cosine_degree9(angle);
                position.x = direction_x * along + direction_z * radius;
                position.y = this->radius * lib_sine_degree9(angle);
                position.z = direction_z * along - direction_x * radius;
                position += centre;
                s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                             reinterpret_cast<LibCommonGridCell**>(&particle), &index);

                if (slot == -1)
                {
                    break;
                }

                FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(particle_grid->cell_at(slot, 0));
                cell->position = reinterpret_cast<const FieldVec4A&>(position);
                float scale = random_hundredths(80, 120);
                along = scale * speed;
                position.x = direction_x * along;
                position.y = 0.0f;
                position.z = direction_z * along;
                cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
                particle->speed = drift_distance(position);
                set_drift_brightness(particle, resident_random_range(196, 255));
                FieldStreamParticle* claimed = particle;
                claimed->distance = 0.0f;
                claimed->size = 6.0f;
                claimed->lit = 0;
                set_drift_alpha(claimed, 128.0f);
            }
        }

        float ticks = g_frame_ticks;
        spawn_timer -= ticks;

        if (spawn_timer <= 0.0f)
        {
            spawn_timer = spawn_interval;
            spawn_particles_on_arc();
        }

        FieldDisplayScript* context = g_field_context_ref->context->script;
        FieldStreamParticles* grid = static_cast<FieldStreamParticles*>(particle_grid);

        if (!(flags & FIELD_STREAM_BOOSTED) && context->variables[SCRIPT_VAR_GRID_EFFECT])
        {
            flags |= FIELD_STREAM_BOOSTED;
            grid->boosted = 1;
        }

        if ((flags & FIELD_STREAM_BOOSTED) && !context->variables[SCRIPT_VAR_GRID_EFFECT])
        {
            flags &= ~FIELD_STREAM_BOOSTED;
            grid->boosted = 0;
        }

        float scale = grid->speed_scale;

        if (flags & FIELD_STREAM_BOOSTED)
        {
            if (scale < 12.0f)
            {
                scale += 0.25f;
            }
        }
        else if (!(scale <= 1.0f))
        {
            scale -= 0.1f;

            if (scale < 1.0f)
            {
                scale = 1.0f;
            }
        }

        grid->speed_scale = scale;
    }
}

/**
 * @brief Set up the object's placement, count, angle and colour.
 * @param x Value stored at 0x80.
 * @param y Value stored at 0x84.
 * @param count Count stored as a float at 0x90.
 * @param z Value stored at 0x88.
 * @param position Position copied to 0x30.
 * @param angle Angle in radians; its negated cosine and sine are stored too.
 * @param color Packed colour, one byte per channel.
 */
void FieldStreamEffect::setup_placement(float x, float y, u32 count, float z, const FieldVec4A* position, float angle, u32 color)
{
    length = x;
    radius = y;
    spawn_interval = count;
    speed = z;
    centre = *position;
    this->angle = angle;
    this->color = color;
    direction_z = -lib_cosine_degree9(angle);
    direction_x = lib_sine_degree9(angle);
}

/**
 * @brief Set the image model to primitive kind 2 without blending, and turn its fog off.
 * @param target The image model.
 */
void FieldStreamEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(2, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002B9F20);

/** @brief Destroy the object. */
FieldStreamEffect::~FieldStreamEffect()
{
}

void func_002B9FF0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BA000);

s32 func_002BA1F0(void* object)
{
    return 0;
}

void func_002BA200(void* object)
{
}

float func_002BA210(void* object)
{
    return 100.0f;
}

void func_002BA220(void* object)
{
}

void func_002BA230(void* object)
{
}

void func_002BA240(void* object)
{
}

void func_002BA250(void* object)
{
}

void func_002BA260(void* object)
{
}

void func_002BA270(void* object)
{
}

s32 func_002BA280(void* object)
{
    return 0;
}

void func_002BA290(void* object)
{
}

void func_002BA2A0(void* object)
{
}

void func_002BA2B0(void* object)
{
}

s32 func_002BA2C0(void* object)
{
    return 0;
}

void func_002BA2D0(void* object)
{
}

void func_002BA2E0(void* object)
{
}

void func_002BA2F0(void* object)
{
}

void func_002BA300(void* object)
{
}

void func_002BA310(void* object)
{
}

s32 func_002BA320(void* object)
{
    return 0;
}

void func_002BA330(void* object)
{
}

s32 func_002BA340(void* object)
{
    return 0;
}

void func_002BA350(void* object)
{
}

float func_002BA360(void* object)
{
    return 0.0f;
}

void func_002BA370(void* object)
{
}

void func_002BA380(void* object)
{
}

s32 func_002BA390(void* object)
{
    return 0;
}

void func_002BA3A0(void* object)
{
}

s32 func_002BA3B0(void* object)
{
    return 0;
}

void func_002BA3C0(void* object)
{
}

float func_002BA3D0(void* object)
{
    return 0.0f;
}

void func_002BA3E0(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldStreamParticleArray::FieldStreamParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

u32 func_002BA450(void* object)
{
    return *(u32*)((u8*)object + 0x1C);
}

u32 func_002BA460(void* object)
{
    return *(u32*)((u8*)object + 0xC);
}

u32 func_002BA470(void* object)
{
    return *(u32*)((u8*)object + 0x10);
}

s32 func_002BA480(void* object)
{
    return 1;
}

s32 func_002BA490(void* object)
{
    return *(u32*)((u8*)object + 0x14) != 0;
}

void func_002BA4A0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BA4E0);

void* func_002BAA50(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_174660;
    return receiver;
}

/** @brief Destroy the object. */
FieldStreamParticle::~FieldStreamParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldStreamParticleArray::~FieldStreamParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002BABF0(void* object)
{
    return 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BAC00);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002BAC90(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s16 func_002BACC0(void* object)
{
    return *(s16*)((u8*)object + 0x14);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BACD0);

/**
 * @brief Pass the shared context field and constants to the receiver helper.
 * @param object Receiver passed as the helper's final argument.
 */
void func_002BAE90(void* object)
{
    func_002BB300(D_001B64B0->context->unke4, 1, 3, object);
}

void func_002BAEC0(void* object, void* context)
{
    FieldLookupState18* state = (FieldLookupState18*)object;
    func_139C10(context, D_335C88, state->value, &state->result);
}

struct FieldLookupState24
{
    u8 unk00[0x18];
    void* first;
    void* second;
    void* third;
};

/**
 * @brief Look up a field using three values stored on the receiver.
 * @param object Receiver holding the lookup values at offsets 0x18 through 0x20.
 * @param context Context passed to the lookup helper.
 */
void func_002BAEF0(FieldLookupState24* object, void* context)
{
    func_139C10(context, D_335C90, object->first, object->second, object->third);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BAF30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BAFB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB090);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB0E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB270);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB300);

void func_002BB490(void)
{
    func_4EABF0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB4B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB500);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BB6A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BDA30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BE640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BE6B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BE790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BE8F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BEDA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BEE40);

s32 func_002BEEE0(void* object)
{
    return 2;
}

void func_002BEEF0(void* object)
{
    ((u8*)object)[0x60] = 10;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BEF00);

void func_002BEF10(void* object)
{
}

void func_002BEF20(void* object)
{
}

void func_002BEF30(void* object)
{
}

void func_002BEF40(void* receiver, u32 enabled)
{
    FieldFlagByte4B5* object = (FieldFlagByte4B5*)receiver;
    object->unk4b5_0 = enabled;
}

/**
 * @brief Add an offset's first three components to a vector, keeping its fourth.
 * @param vector Vector to move.
 * @param offset Offset to add.
 */
static inline void box_frame_move(FieldVec4A* vector, const LibVector4* offset)
{
    float x = vector->x;
    vector->x = x + offset->x;
    float y = vector->y;
    vector->y = y + offset->y;
    float z = vector->z;
    vector->z = z + offset->z;
    // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
    float w = vector->w;
    vector->w = w;
}

/** Bounds side of a box test, with a pointer to its two corners. */
struct FieldBoxFrameBounds
{
    u8 unk00[0x18];
    FieldVec4A* corners;
};


/** Shape side of a box test, as far as fill_from_shape reads it. */
struct FieldBoxFrameShape
{
    u8 unk00[4];
    LibTransform* transform;
};


/** 0xB0-byte box frame: a matrix, then the corner difference and sum moved by the shape's offset. */
struct FieldBoxFrame
{
    /**
     * @brief Fill a box frame from a shape's transform and a pair of corners.
     * @param shape Shape whose transform matrix goes through the VU0 microprogram at 0x2D0.
     * @param bounds Bounds with the two corners.
     * @param unused Not used.
     */
    void fill_from_shape(FieldBoxFrameShape* shape, FieldBoxFrameBounds* bounds, const FieldVec4A* unused);

    LibMatrix44Value matrix;
    FieldVec4A extent;
    FieldVec4A centre;
    u8 unk60[0x50];
};


/**
 * @brief Fill a box frame from a shape's transform and a pair of corners.
 * @param shape Shape whose transform matrix goes through the VU0 microprogram at 0x2D0.
 * @param bounds Bounds with the two corners.
 * @param unused Not used.
 */
void FieldBoxFrame::fill_from_shape(FieldBoxFrameShape* shape, FieldBoxFrameBounds* bounds, const FieldVec4A* unused)
{
    LibTransform* transform = shape->transform;
    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    const FieldVec4A* high = &bounds->corners[1];
    const FieldVec4A* low = &bounds->corners[0];
    extent.x = high->x - low->x;
    extent.y = high->y - low->y;
    extent.z = high->z - low->z;
    extent.w = high->w;
    centre.x = high->x + low->x;
    centre.y = high->y + low->y;
    centre.z = high->z + low->z;
    centre.w = high->w;
    box_frame_move(&extent, transform->get_offset_translation());
    box_frame_move(&centre, transform->get_offset_translation());
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(5)
/**
 * @brief Report whether a face touches at least two of a corner's three faces (its touch list ends at 0xFF).
 * @param corner Corner index.
 * @param face Face index.
 * @return One when at least two matches are found, otherwise zero.
 */
s32 FieldBoxTest::face_touches_corner(s32 corner, s32 face)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++)
    {
        s8 value = face_touches[face][i];

        if (value == 0xFF)
        {
            break;
        }

        if (value == g_box_corner_faces[corner][0])
        {
            count++;
        }

        if (value == g_box_corner_faces[corner][1])
        {
            count++;
        }

        if (value == g_box_corner_faces[corner][2])
        {
            count++;
        }

        if (count >= 2)
        {
            return 1;
        }
    }

    return 0;
}
#pragma pop

/**
 * @brief Report whether an edge's two faces together touch the other edge's faces at least four times.
 * @param edge Edge whose faces' touch lists are searched.
 * @param other Edge whose faces are looked for.
 * @return True when at least four matches are found.
 */
bool FieldBoxTest::edge_touches_edge(s32 edge, s32 other)
{
    s8 count = 0;
    s8 first = g_box_edge_faces[other][0];
    s8 second = g_box_edge_faces[other][1];

    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < 6; j++)
        {
            s8 value = face_touches[g_box_edge_faces[edge][i]][j];

            if (value == 0xFF)
            {
                break;
            }

            if (first == value)
            {
                count++;
            }
            else if (second == value)
            {
                count++;
            }
        }
    }

    return count >= 4;
}

/**
 * @brief Mark each corner whose three adjoining faces are all done; other corner flags are left as they are.
 */
void FieldBoxTest::mark_done_corners()
{
    if (faces_done[0])
    {
        if (faces_done[1])
        {
            if (faces_done[3])
            {
                corners_done[0] = 1;
            }

            if (faces_done[4])
            {
                corners_done[1] = 1;
            }
        }

        if (faces_done[2])
        {
            if (faces_done[3])
            {
                corners_done[4] = 1;
            }

            if (faces_done[4])
            {
                corners_done[5] = 1;
            }
        }
    }

    if (faces_done[5])
    {
        if (faces_done[1])
        {
            if (faces_done[3])
            {
                corners_done[2] = 1;
            }

            if (faces_done[4])
            {
                corners_done[3] = 1;
            }
        }

        if (faces_done[2])
        {
            if (faces_done[3])
            {
                corners_done[6] = 1;
            }

            if (faces_done[4])
            {
                corners_done[7] = 1;
            }
        }
    }
}

/**
 * @brief Draw a random offset in hundredths around zero.
 *
 * The difference stays unsigned when it is converted, so draws below 50 wrap to huge values instead of negative ones.
 * @return 0.01 times the random value modulo 100, minus 50.
 */
static inline float random_centered_hundredth()
{
    return 0.01f * (float)(field_random_spread(100) - 50);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(5)
/**
 * @brief Wake a body with a small random angular push scaled by its mass, then refresh its transform and world centre.
 * @param object Body to wake.
 */
void wake_body(void* object)
{
    FieldRigidBody* body = static_cast<FieldRigidBody*>(object);

    body->set_asleep(0);
    FieldVec4B push(random_centered_hundredth(), random_centered_hundredth(), random_centered_hundredth(), 1.0f);
    push *= body->mass / 20000.0f;
    reinterpret_cast<FieldVec4B&>(body->angular_momentum) += push;
    body->contact_flags |= FIELD_CONTACT_NUDGE;
    body->transform->update_transform_matrix();
    lib_transform_vector(body->transform_matrix, &body->local_centre, &body->world_centre);
}
#pragma pop

/**
 * @brief Report whether a list walk is back at the list's sentinel.
 * @param node Current node.
 * @param sentinel List sentinel.
 * @return True at the sentinel.
 */
static inline bool field_list_at_end(const LibListSentinel* node, const LibListSentinel* sentinel)
{
    if (sentinel == node)
    {
        return true;
    }

    return false;
}

static const float FLOAT_MAX = 3.4028235e38f;

/**
 * @brief Transform each of the body's shapes by its matrix and work out the box around all of them: the corners of
 *        each box shape, or the box around each sphere shape.
 * @param min Receives the minimum corner.
 * @param max Receives the maximum corner.
 */
void FieldRigidBody::compute_bounds(FieldVec4A* min, FieldVec4A* max)
{
    FieldVec4A extent;
    const FieldVec4A& lowest = FieldVec4A(FLOAT_MAX);
    *min = lowest;
    const FieldVec4A& highest = FieldVec4A(-FLOAT_MAX);
    *max = highest;
    vu0_load_bounds_vf1_vf2(min, max);
    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (field_list_at_end(node, &shapes.sentinel))
        {
            break;
        }

        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);

        if (shape->shape_type == LIB_SHAPE_KIND_BOX)
        {
            FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);
            box->apply_transform(transform_matrix);

            for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
            {
                vu0_extend_bounds_vf1_vf2(&box->world_corners[i]);
            }
        }
        else
        {
            FieldBoundingSphere* sphere = static_cast<FieldBoundingSphere*>(shape);
            sphere->apply_transform(transform_matrix);
            extent.x = sphere->radius;
            extent.y = sphere->radius;
            extent.z = sphere->radius;
            vu0_extend_bounds_vf1_vf2_box(&sphere->world_center, &extent);
        }
    }

    vu0_store_bounds_vf1_vf2(min, max);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002BF7B0);

/**
 * @brief Run the base handler, free the contact table, drop the transform and shapes, and mark the body unloaded.
 * @param value Release mode; the release ring passes zero.
 */
void FieldRigidBody::unload(s32 value)
{
    FieldActor::unload(value);
    delete contacts;
    contacts = 0;
    transform = 0;
    shape_root = 0;
    shapes.release_nodes();
    is_unloaded = 1;
}

/**
 * @brief Push a body: add a direction to its linear momentum, scaled by an amount times its mass over 60.
 * @param actor Body to push.
 * @param direction Direction of the push.
 * @param amount Push strength.
 */
void add_scaled_direction(FieldRigidBody* actor, const FieldVec4A* direction, float amount)
{
    float step = 0.016666668f * (amount * actor->mass);
    float x = direction->x * step;
    float y = direction->y * step;
    float z = direction->z * step;

    // TODO: The cast only makes the position load number first; the w copy is in the target too.
    actor->linear_momentum.x = static_cast<float>(actor->linear_momentum.x) + x;
    actor->linear_momentum.y += y;
    actor->linear_momentum.z += z;
    actor->linear_momentum.w = actor->linear_momentum.w;
}

/**
 * @brief Test whether a list walk is back at the sentinel.
 * @param sentinel List sentinel.
 * @param node Current node.
 * @return True at the sentinel.
 */
static inline bool list_at_end(const LibListSentinel* sentinel, const LibListSentinel* node)
{
    if (sentinel == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Restore the initial position and rotation, stop the body, rebuild the world inverse inertia and mark every
 *        shape for transforming again.
 * @param flag Unused.
 */
void FieldRigidBody::reset_to_initial_pose(s32 flag)
{
    LibMatrix44Value rotation_matrix;
    LibMatrix44Value transposed;

    position = initial_position;
    rotation = initial_rotation;
    push_transform();
    stop_motion();
    vu0_start_microprogram_720_vf5(&rotation);
    matrix_row_vector(rotation_matrix, 3).x = 0.0f;
    matrix_row_vector(rotation_matrix, 3).y = 0.0f;
    matrix_row_vector(rotation_matrix, 3).z = 0.0f;
    matrix_row_vector(rotation_matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation_matrix);
    ee_transpose_matrix(&transposed, &rotation_matrix);
    vu0_multiply_matrix_output_first(&transposed, &transposed, &inverse_inertia);
    vu0_multiply_matrix_output_first(&world_inverse_inertia, &transposed, &rotation_matrix);

    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&shapes.sentinel, node))
        {
            break;
        }

        reinterpret_cast<FieldBoundingShape*>(node)->clear_transformed_flag();
    }
}

/**
 * @brief Intersect a ray with a sphere.
 * @param object Unused.
 * @param center Sphere centre.
 * @param direction Ray direction.
 * @param origin Ray origin.
 * @param radius Sphere radius.
 * @param hits Receives the two intersection points.
 * @return One when the ray meets the sphere, otherwise zero.
 */
s32 func_002BFBE0(void* object, const FieldVec4A* center, const FieldVec4A* direction, const FieldVec4A* origin,
                             float radius, FieldVec4A* hits)
{
    FieldVec4A terms;
    FieldVec4A distances;
    float root;

    vu0_ray_sphere_terms(origin, center, direction, &terms);
    root = terms.y * terms.y - 2.0f * terms.x * (terms.z - radius * radius);

    if (root < 0.0f)
    {
        return 0;
    }

    root = ee_sqrt_in_place(root);
    distances.x = (-terms.y + root) / terms.x;
    distances.y = (-terms.y - root) / terms.x;
    vu0_ray_sphere_points(&distances, &hits[0], &hits[1]);
    return 1;
}

/**
 * @brief Find the closest points between two segments.
 * @param object Unused.
 * @param points The two segments' end points: a0, a1, b0 and b1.
 * @param closest Receives the point on the first segment, then the point on the second.
 */
void func_002BFCD0(void* object, const FieldVec4A* const* points, FieldVec4A* closest)
{
    const FieldVec4A* a0 = points[0];
    const FieldVec4A* a1 = points[1];
    const FieldVec4A* b0 = points[2];
    const FieldVec4A* b1 = points[3];
    FieldVec4A determinant;

    vu0_segment_closest_setup(a0, a1, b0, b1, &determinant);

    if (determinant.x != 0.0f)
    {
        vu0_segment_closest_parameter();
    }
    else
    {
        vu0_segment_closest_parallel();
    }

    vu0_segment_closest_points(&closest[0], &closest[1]);
}

/**
 * @brief Intersect a line with a plane.
 * @param plane 16-byte aligned plane: normal in x, y and z, distance in w.
 * @param origin 16-byte aligned point on the line.
 * @param direction 16-byte aligned line direction.
 * @param output 16-byte aligned destination; receives the intersection with w = 1.
 */
void intersect_line_plane(const void* plane, const void* origin, const void* direction, void* output)
{
    vu0_intersect_plane(plane, origin, direction, output);
}

/**
 * @brief Compute the plane through a triangle.
 * @param triangle Three 16-byte aligned points.
 * @param plane 16-byte aligned destination: unit normal in x, y and z, distance in w.
 */
void triangle_plane(const FieldVec4A* triangle, FieldVec4A* plane)
{
    vu0_triangle_plane(&triangle[0], &triangle[1], &triangle[2], plane);
}

/**
 * @brief Compute the ground plane under a point from the ground heights at three nearby points.
 * @param owner Requesting object; unused.
 * @param position Point to sample around.
 * @param plane Receives the ground plane.
 */
void ground_plane_at(void* owner, const FieldVec4A* position, FieldVec4A* plane)
{
    FieldVec4A triangle[3];
    float height;

    triangle[0] = *position;
    triangle[1] = *position;
    triangle[2] = *position;
    triangle[0].z += 3.0f;
    triangle[0].x -= 1.5f;
    triangle[1].x -= 3.0f;
    triangle[1].z -= 1.5f;

    if (g_field_context_ref->context->loader->ground_height_within_step(&triangle[0], &height))
    {
        triangle[0].y = height;
    }

    if (g_field_context_ref->context->loader->ground_height_within_step(&triangle[1], &height))
    {
        triangle[1].y = height;
    }

    if (g_field_context_ref->context->loader->ground_height_within_step(&triangle[2], &height))
    {
        triangle[2].y = height;
    }

    triangle_plane(triangle, plane);
}

/**
 * @brief Find a free contact record, unless an active one is within 2.5 of the point.
 * @param point Point to test, or null to skip the distance check.
 * @return First inactive record, or null when a contact is too close or none is free.
 */
FieldContact* FieldRigidBody::find_free_contact(const FieldVec4A* point)
{
    FieldContact* records = contacts->records;

    if (point)
    {
        for (s32 i = 0; i < 8; i++)
        {
            if (records[i].active)
            {
                FieldVec4A delta = *point;
                float x = delta.x;
                delta.x = x - records[i].position.x;
                delta.y -= records[i].position.y;
                delta.z -= records[i].position.z;
                // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
                delta.w = delta.w;

                if (field_vector_length(delta) < 2.5f)
                {
                    return 0;
                }
            }
        }
    }

    for (s32 i = 0; i < 8; i++)
    {
        if (!records[i].active)
        {
            return &records[i];
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", func_002C0130);

/**
 * @brief Project a vector onto a plane and scale it to length -amount * scale against the vector; a vector along
 * the normal leaves the normalized (x, y, z, 1) scaled by the same factor instead.
 * @param object Unused.
 * @param vector Vector to project.
 * @param normal Plane normal.
 * @param scale Scale factor.
 * @param output Receives the scaled projection.
 * @param amount Length before scaling.
 */
void func_002C0500(void* object, const FieldVec4A* vector, const FieldVec4A* normal, float scale,
                              FieldVec4A* output, float amount)
{
    FieldVec4A length_squared;
    float length;
    float factor;

    vu0_plane_tangent(vector, normal, output, &length_squared);
    length = length_squared.x;

    if (length > 0.0f)
    {
        factor = ee_sqrt(length);
        factor = -amount * scale / factor;
        output->x *= factor;
        output->y *= factor;
        output->z *= factor;
    }
    else
    {
        output->w = 1.0f;
        lib_normalize4(&output->x);
        float unit_factor = -amount * scale;
        output->x *= unit_factor;
        output->y *= unit_factor;
        output->z *= unit_factor;
    }
}

void plane_friction(void* object, const FieldVec4A* vector, const FieldVec4A* normal, float force_magnitude, FieldVec4A* output, float friction_factor);

/** @brief Length of a vector's first three components. */
static inline float length3(const void* vector)
{
    FieldVec4A result;
    vu0_length_xyz(&result, vector);
    return result.x;
}

/**
 * @brief Apply a force to the body at an offset from its centre, against a surface normal: four Runge-Kutta steps
 * of the momentum change at the offset point, each limited against the normal, then the weighted sums added to the
 * linear and angular momentum and the velocities rederived.
 * @param force Force to apply.
 * @param offset Offset from the body's centre.
 * @param normal Surface normal.
 * @param friction_factor Friction against the surface, scaling the momentum change kept along it.
 */
void FieldRigidBody::apply_force(const FieldVec4B* force, const FieldVec4B* offset, const FieldVec4B* normal, float friction_factor)
{
    float magnitude = length3(force);
    float inverse_mass = 1.0f / mass;
    FieldVec4B weights(inverse_mass, inverse_mass, inverse_mass, inverse_mass);
    FieldVec4B half(0.5f, 0.5f, 0.5f, 0.5f);
    FieldVec4A change1;
    FieldVec4A torque1;
    FieldVec4A change2;
    FieldVec4A torque2;
    FieldVec4A change3;
    FieldVec4A torque3;
    FieldVec4A change4;
    FieldVec4A torque4;

    vu0_load_rigid_step(force, offset, &weights, &linear_momentum, &angular_momentum, &half);
    vu0_rigid_point_velocity(&angular_velocity, &change1);
    plane_friction(this, &change1, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change1, friction_factor);
    vu0_rigid_first_torque(&change1, &torque1);
    vu0_rigid_half_angular(&torque2);
    lib_transform_vector(&world_inverse_inertia, &torque2, &torque2);
    vu0_rigid_half_velocity(&torque2, &change1, &change2);
    plane_friction(this, &change2, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change2, friction_factor);
    vu0_rigid_torque(&change2, &torque2);
    vu0_rigid_half_angular(&torque3);
    lib_transform_vector(&world_inverse_inertia, &torque3, &torque3);
    vu0_rigid_half_velocity(&torque3, &change2, &change3);
    plane_friction(this, &change3, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change3, friction_factor);
    vu0_rigid_torque(&change3, &torque3);
    vu0_rigid_full_angular(&torque4);
    lib_transform_vector(&world_inverse_inertia, &torque4, &torque4);
    vu0_rigid_full_velocity(&torque4, &change3, &change4);
    plane_friction(this, &change4, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change4, friction_factor);
    vu0_rigid_torque(&change4, &torque4);
    field_copy_vector(&weights, FieldVec4B(1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f));
    vu0_load_rigid_steps_weighted(&change1, &change2, &change3, &change4, &impulse, &linear_momentum, &weights);
    vu0_apply_rigid_steps(&impulse, &linear_momentum);
    vu0_load_rigid_steps(&torque1, &torque2, &torque3, &torque4, &angular_impulse, &angular_momentum);
    vu0_apply_rigid_steps(&angular_impulse, &angular_momentum);
    lib_transform_vector(&world_inverse_inertia, &angular_momentum, &angular_velocity);
    float inverse = 1.0f / mass;
    linear_velocity.x = linear_momentum.x * inverse;
    linear_velocity.y = linear_momentum.y * inverse;
    linear_velocity.z = linear_momentum.z * inverse;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", move_contacts__14FieldRigidBodyFPC10FieldVec4BPv);

/**
 * @brief Set bit 0 of the state word kept in the w slot of the contact table's header vector.
 * @param table Contact table.
 */
static inline void mark_contact_state(FieldContactTable* table)
{
    reinterpret_cast<s32*>(&table->average_correction)[3] |= 1;
}

/**
 * @brief Record a contact's offset and kind in a free contact record.
 * @param contact Free contact record.
 * @param point Contact point.
 * @param offset Offset to the other surface.
 * @param kind Contact kind.
 * @param other Body on the other side, or null.
 */
static inline void fill_contact(FieldContact* contact, const FieldVec4A* point, const FieldVec4A* offset, u8 kind,
                                FieldRigidBody* other)
{
    contact->position = *point;
    reinterpret_cast<FieldVec4A&>(contact->correction) = *offset;
    contact->kind = kind;
    contact->other_body = other;
    contact->active = 1;
}

/**
 * @brief Test whether a direction points against a normal.
 * @param direction Aligned direction.
 * @param normal Aligned normal.
 * @return Whether their dot product is negative.
 */
static inline bool vector_points_against(const void* direction, const FieldVec4A* normal)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, direction, normal);

    if (dot.x < 0.0f)
    {
        return true;
    }

    return false;
}

/**
 * @brief Read the state word kept in the w slot of the contact table's header vector.
 * @param table Contact table.
 * @return The state: 2 after a step averaged the contact corrections, bit 0 once a body contact was recorded.
 */
static inline s32 contact_state(const FieldContactTable* table)
{
    return reinterpret_cast<const s32*>(&table->average_correction)[3];
}

/**
 * @brief Test bits of the contact table's state word.
 * @param table Contact table.
 * @param mask Bits to test.
 * @return Whether any of the bits is set.
 */
static inline bool contact_state_test(const FieldContactTable* table, s32 mask)
{
    if (contact_state(table) & mask)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether the body is held by its flags or its contacts.
 * @param body Body to test.
 * @param direction Direction of the push, or null to accept any contact normal.
 * @return Whether the body is held: its held flag, contact state 2, or an average correction the push points against.
 */
static inline bool body_is_held(FieldRigidBody* body, const void* direction)
{
    if (body->held)
    {
        return true;
    }

    s32 state = contact_state(body->contacts);

    if (state & 2)
    {
        return true;
    }

    if (!direction)
    {
        return contact_state_test(body->contacts, 1);
    }

    if (!(state & 1))
    {
        return false;
    }

    if (body->contacts->average_correction.x == 0.0f && body->contacts->average_correction.y == 0.0f && body->contacts->average_correction.z == 0.0f)
    {
        return false;
    }

    return vector_points_against(direction, &body->contacts->average_correction);
}

/**
 * @brief Scale a vector's first three components into another vector.
 * @param out Receives the scaled components.
 * @param vector Vector to scale.
 * @param scale Scale.
 */
static inline void scale_xyz(FieldVec4A* out, const FieldVec4A* vector, float scale)
{
    out->x = vector->x * scale;
    out->y = vector->y * scale;
    out->z = vector->z * scale;
}

/** @brief Squared length of a vector's first three components. */
static inline float length_squared3(const void* vector)
{
    FieldVec4A result;
    vu0_length_squared_xyz(vector, &result);
    return result.x;
}

static const float FIELD_FRICTION = 0.9f;

#pragma push
#pragma optimization_level 4
#pragma inline_depth(5)
/**
 * @brief Resolve a contact between a body and a target: push both apart along the normal, then record the contact
 * on whichever of them is free to move.
 * @param contact Free contact slot.
 * @param other Body the contact is against, or null for the field.
 * @param point Contact point.
 * @param normal Contact normal.
 * @param offset Offset to the other surface.
 * @return Always one.
 */
s32 FieldRigidBody::resolve_contact(FieldContact* contact, FieldRigidBody* other, const FieldVec4A* point, const FieldVec4A* normal, const FieldVec4A* offset)
{
    FieldVec4A velocity;
    FieldVec4A other_velocity;
    FieldVec4A arm;
    FieldVec4A other_arm;
    FieldVec4A dot;
    float friction;

    vu0_contact_arm_vf6(point, &world_centre, &angular_velocity, &linear_velocity, &arm, &velocity);

    if (!other)
    {
        friction = FIELD_FRICTION;
        vu0_contact_still_vf7(&other_velocity);
    }
    else
    {
        friction = other->friction;
        vu0_contact_arm_vf7(&other->world_centre, &other->angular_velocity, &other->linear_velocity, &other_arm, &other_velocity);
    }

    vu0_contact_approach(normal, &dot);
    FieldVec4A impulse(0.0f, 0.0f, 0.0f, 0.0f);
    float approach = dot.x;
    float scale;
    FieldVec4A turn;
    FieldVec4A other_turn;
    FieldVec4A push;
    FieldVec4A against;

    if (approach < 0.0f)
    {
        float length_squared = length_squared3(normal);
        scale = length_squared / mass;
        vu0_cross_xyz(&turn, &arm, normal);
        turn.w = 1.0f;
        lib_transform_vector(&world_inverse_inertia, &turn, &turn);
        vu0_cross_xyz(&turn, &turn, &arm);
        turn.w = 1.0f;
        scale += dot3(normal, &turn);

        if (other)
        {
            scale += length_squared / other->mass;
            vu0_cross_xyz(&other_turn, &other_arm, normal);
            other_turn.w = 1.0f;
            lib_transform_vector(&other->world_inverse_inertia, &other_turn, &other_turn);
            vu0_cross_xyz(&other_turn, &other_turn, &other_arm);
            other_turn.w = 1.0f;
            scale += dot3(normal, &other_turn);
        }

        if (scale != 0.0f)
        {
            scale = -1.3f * approach / scale;
            impulse.x = normal->x * scale;
            impulse.y = normal->y * scale;
            impulse.z = normal->z * scale;
            apply_force(reinterpret_cast<const FieldVec4B*>(&impulse),
                          reinterpret_cast<const FieldVec4B*>(&arm), reinterpret_cast<const FieldVec4B*>(normal),
                          this->friction * friction);
        }
    }
    else
    {
        scale = 0.0f;
    }

    if (other)
    {
        scale_xyz(&push, offset, -1.0f);
        u8 held = 0;
        held |= body_is_held(this, offset) ? 1 : 0;
        held |= body_is_held(other, &push) ? 2 : 0;

        if (scale != 0.0f && !other->held)
        {
            if (!(held & 2) || ((held & 2) && !(scale <= 75000.0f)))
            {
                impulse.x *= -1.0f;
                impulse.y *= -1.0f;
                impulse.z *= -1.0f;
                scale_xyz(&against, normal, -1.0f);
                against.w = 1.0f;
                other->apply_force(reinterpret_cast<const FieldVec4B*>(&impulse),
                              reinterpret_cast<const FieldVec4B*>(&other_arm),
                              reinterpret_cast<const FieldVec4B*>(&against), this->friction * friction);
                other->set_asleep(0);
            }
        }

        switch (held)
        {
        case 0:
        {
            float speed = length3(&velocity);
            float other_speed = length3(&other_velocity);
            push.x = offset->x * (speed / (speed + other_speed));
            push.y = offset->y * (speed / (speed + other_speed));
            push.z = offset->z * (speed / (speed + other_speed));
            move_contacts(reinterpret_cast<const FieldVec4B*>(&push), this);
            fill_contact(contact, point, &push, FIELD_CONTACT_BODY, other);
            mark_contact_state(contacts);
            contact = other->find_free_contact(point);

            if (!contact)
            {
                break;
            }

            float share = -other_speed / (speed + other_speed);
            push.x = offset->x * share;
            push.y = offset->y * share;
            push.z = offset->z * share;
            other->move_contacts(reinterpret_cast<const FieldVec4B*>(&push), this);
            fill_contact(contact, point, &push, FIELD_CONTACT_BODY, this);
            mark_contact_state(other->contacts);
            break;
        }
        case 1:
            contact = other->find_free_contact(point);

            if (!contact)
            {
                break;
            }

            other->move_contacts(reinterpret_cast<const FieldVec4B*>(&push), this);
            fill_contact(contact, point, &push, FIELD_CONTACT_BODY, 0);
            mark_contact_state(other->contacts);
            break;
        case 2:
        case 3:
            move_contacts(reinterpret_cast<const FieldVec4B*>(offset), this);
            fill_contact(contact, point, offset, FIELD_CONTACT_BODY, 0);
            mark_contact_state(contacts);
            break;
        }
    }
    else
    {
        fill_contact(contact, point, offset, FIELD_CONTACT_FIELD, 0);
    }

    arm.x = point->x + offset->x;
    arm.y = point->y + offset->y;
    arm.z = point->z + offset->z;
    arm.w = point->w;
    on_impact(&arm, &impulse);
    return 1;
}
#pragma pop

/**
 * @brief Subtract the first three components of two vectors, keeping the first vector's w.
 * @param out Receives the difference.
 * @param a Vector to subtract from.
 * @param b Vector to subtract.
 */
static inline void vector_subtract(FieldVec4A* out, const FieldVec4A* a, const FieldVec4A* b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w;
}

/**
 * @brief Offset a sphere sample point by the sphere's centre.
 * @param out Receives the world point.
 * @param offset Sample offset; its w is kept.
 * @param center Sphere centre.
 */
static inline void sphere_point(FieldVec4A* out, const FieldVec4B& offset, const FieldVec4A& center)
{
    FieldVec4B sum(offset);
    sum.x += center.x;
    sum.y += center.y;
    sum.z += center.z;
    *out = reinterpret_cast<FieldVec4A&>(sum);
}

/**
 * @brief Push each dome point of a sphere shape that sank below the ground back out along the ground's normal.
 * @param shape Shape to handle.
 */
void FieldRigidBody::push_sphere_out_of_ground(FieldBoundingShape* shape)
{
    FieldBoundingSphere* sphere = static_cast<FieldBoundingSphere*>(shape);
    const FieldVec4A* center = &sphere->world_center;

    for (s32 i = 0; i < 25; i++)
    {
        FieldContact* contact;
        FieldVec4A point;
        float height;

        sphere_point(&point, sphere->dome_points[i], *center);
        contact = find_free_contact(&point);

        if (contact &&
            g_field_context_ref->context->loader->ground_height_within_step(&point, &height) &&
            height <= point.y)
        {
            FieldVec4A plane;
            FieldVec4A hit;
            FieldVec4A offset;
            const FieldVec4A& ground = FieldVec4A(point.x, height, point.z, 1.0f);
            ground_plane_at(this, &ground, &plane);
            intersect_line_plane(&plane, center, &FieldVec4A(-plane.x, -plane.y, -plane.z, 1.0f), &hit);
            point.x = hit.x - center->x;
            point.y = hit.y - center->y;
            point.z = hit.z - center->z;
            point.w = 1.0f;
            lib_normalize4(&point.x);
            vu0_add_scaled_xyz(&point, &point, center, sphere->radius);
            vector_subtract(&hit, &hit, &point);
            offset = plane;
            offset.w = 1.0f;
            lib_normalize4(&offset.x);
            float length = field_vector_length(hit);
            offset.w = 1.0f;
            offset.x *= length;
            offset.y *= length;
            offset.z *= length;

            if (resolve_contact(contact, 0, &point, &plane, &offset))
            {
                contact->kind = FIELD_CONTACT_GROUND;
            }
        }
    }
}

/**
 * @brief Push each corner of a kind-0 shape that sank below the ground back out along the ground's normal.
 * @param shape Shape to handle.
 */
void FieldRigidBody::push_box_out_of_ground(FieldBoundingShape* shape)
{
    FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        FieldContact* contact;
        const FieldVec4A* point = &box->world_corners[i];
        contact = find_free_contact(point);
        float height;

        if (contact &&
            g_field_context_ref->context->loader->ground_height_within_step(point, &height) &&
            height <= point->y)
        {
            FieldVec4A plane;
            FieldVec4A offset;
            FieldVec4A ground(point->x, height, point->z, 1.0f);
            ground_plane_at(this, &ground, &plane);
            offset = plane;
            offset.w = 1.0f;
            lib_normalize4(&offset.x);
            float depth = point->y - height;
            offset.x *= depth;
            offset.y *= depth;
            offset.z *= depth;
            offset.w = 1.0f;

            if (resolve_contact(contact, 0, point, &plane, &offset))
            {
                contact->kind = FIELD_CONTACT_GROUND;
            }
        }
    }
}

/**
 * @brief Transform every attached shape by the body's matrix, then run its kind's handler.
 */
void FieldRigidBody::transform_shapes()
{
    if (shapes_frozen)
    {
        return;
    }

    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (&shapes.sentinel == node)
        {
            break;
        }

        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);
        shape->apply_transform(transform_matrix);

        switch (shape->shape_type)
        {
        case LIB_SHAPE_KIND_BOX:
            push_box_out_of_ground(shape);
            break;
        case LIB_SHAPE_KIND_SPHERE:
            push_sphere_out_of_ground(shape);
            break;
        }
    }
}

/**
 * @brief Record a contact between two spheres of a body along the line through their centres.
 * @param first First sphere.
 * @param second Second sphere.
 * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
 */
s32 FieldRigidBody::record_sphere_pair_contact(FieldBoundingSphere* first, FieldBoundingSphere* second, void* unused3, void* unused4)
{
    const FieldVec4A* first_centre = &first->world_center;
    const FieldVec4A* second_centre = &second->world_center;
    FieldVec4A normal;
    normal.x = first_centre->x - second_centre->x;
    normal.y = first_centre->y - second_centre->y;
    normal.z = first_centre->z - second_centre->z;
    normal.w = 1.0f;
    lib_normalize4(&normal.x);
    FieldVec4A point;
    vu0_add_scaled_xyz(&point, &normal, first_centre, -first->radius);
    FieldContact* contact = find_free_contact(&point);

    if (!contact)
    {
        return 0;
    }

    FieldVec4A offset;
    vu0_add_scaled_xyz(&offset, &normal, second_centre, second->radius);
    offset.x = offset.x - point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
    offset.w = offset.w;

    if (record_sphere_contact(contact, &point, &normal, &offset))
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", record_box_sphere_contact__14FieldRigidBodyFP18FieldBoundingShapeP19FieldBoundingSphereP20FieldShapeDescriptorPv);

/**
 * @brief Record a contact against a target between two spheres of a body along the line through their centres.
 * @param first First sphere.
 * @param second Second sphere.
 * @param unused3 Not used.
 * @param unused4 Not used.
 * @param target Target passed on with the contact.
 * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
 */
u8 FieldRigidBody::record_target_sphere_contact(FieldBoundingSphere* first, FieldBoundingSphere* second, void* unused3, void* unused4, FieldRigidBody* target)
{
    const FieldVec4A* first_centre = &first->world_center;
    const FieldVec4A* second_centre = &second->world_center;
    FieldVec4A normal;
    normal.x = first_centre->x - second_centre->x;
    normal.y = first_centre->y - second_centre->y;
    normal.z = first_centre->z - second_centre->z;
    normal.w = 1.0f;
    lib_normalize4(&normal.x);
    FieldVec4A point;
    vu0_add_scaled_xyz(&point, &normal, first_centre, -first->radius);
    FieldContact* contact = find_free_contact(&point);

    if (!contact)
    {
        return 0;
    }

    FieldVec4A offset;
    vu0_add_scaled_xyz(&offset, &normal, second_centre, second->radius);
    offset.x = offset.x - point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
    offset.w = offset.w;

    if (resolve_contact(contact, target, &point, &normal, &offset))
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", record_target_sphere_box_contacts__14FieldRigidBodyFP19FieldBoundingSphereP16FieldBoundingBoxPvP20FieldShapeDescriptorP14FieldRigidBody);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", record_target_box_sphere_contacts__14FieldRigidBodyFP16FieldBoundingBoxP19FieldBoundingSphereP20FieldShapeDescriptorPvP14FieldRigidBody);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002B4F20", collide_boxes__14FieldRigidBodyFP16FieldBoundingBoxP16FieldBoundingBoxP20FieldShapeDescriptorP20FieldShapeDescriptorP14FieldRigidBody);
