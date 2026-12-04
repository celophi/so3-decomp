#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/shadow_caster.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/occluder_vu0.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libkernl_00121940.h"
#include "ee.h"
#include "sdk/main/libmc_0012BB10.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "main/sound_set.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/resource_queue.h"

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

/** LibClass173380 that LibClass173380::build_packet creates, with vtable D_173270 in main data. */
class LibClass173270 : public LibClass173380
{
public:
    /** @brief Start with no light and no lifetime. */
    LibClass173270()
    {
        lifetime = 0;
        light_index = -1;
        set_type_id(0x121);
    }

    /** @brief Destroy the model. */
    virtual ~LibClass173270();

    /** @brief Detach from the owner and destroy as a plain transform owner, keeping the child objects. */
    virtual void destroy();

    /** @brief Queue the model's DMA as LibModel does. */
    virtual void render();

    /**
     * @brief Mark the transfer done without finishing the packet.
     * @param channel DMA channel number.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Choose the caster light the shadow is drawn for.
     * @param index Light number in the caster's shadow light list.
     */
    void set_light_index(s8 index)
    {
        light_index = index;
    }

    /**
     * @brief Count the lifetime down.
     * @return Whether it ran out.
     */
    bool expire()
    {
        if (--lifetime == 0)
        {
            return true;
        }

        return false;
    }

    s8 light_index;
    s32 lifetime;
};

/** @brief Destroy the model. */
LibClass173270::~LibClass173270()
{
}

/** @brief Detach from the owner and destroy as a plain transform owner, keeping the child objects. */
void LibClass173270::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

/**
 * @brief Give no centre for the oriented-box visibility test.
 * @param output Unused.
 * @return Zero.
 */
s32 LibClass173380::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Slot 0x44 of the second vtable; its purpose is unknown.
 * @return 128.
 */
s32 LibClass173380::func_slot44()
{
    return 128;
}

extern "C" {

/**
 * @brief Recompute the RGBA factor from the stored base and modulation factors.
 * @param object Rendering state whose combined factor is updated.
 */
void lib_update_color_factor(LibTextBufferState* object)
{
    vu0_multiply_xyzw(&object->combined_color_factor, &object->base_color_factor, &object->color_modulation);
}
}

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

/**
 * @brief Store the blend mode.
 * @param mode Blend mode to store.
 */
void LibBlendTransform::set_blend_mode(u8 mode)
{
    blend_mode = mode;
}

/**
 * @brief Mark the transfer done without finishing the packet.
 * @param channel DMA channel number.
 */
void LibClass173270::complete_dma(u32 channel)
{
    dma_pending = 0;
    unk62 = 1;
}

/** @brief Queue the model's DMA as LibModel does. */
void LibClass173270::render()
{
    LibModel::render();
}

extern "C" {

/**
 * @brief Store unk820.
 * @param model Model to update.
 * @param value 16-byte aligned value to store.
 */
void func_0042ABE0(LibClass173380* model, const LibVector4* value)
{
    copy_vector(&model->unk820, value);
}
}

/**
 * @brief Return LibModel's bounding sphere with the radius scaled by unk848.
 * @return Bounding sphere (centre in xyz, radius in w).
 */
const LibVector4* LibClass173380::get_bounding_sphere()
{
    LibVector4 sphere;
    copy_vector(&sphere, LibModel::get_bounding_sphere());
    sphere.w *= unk848;
    copy_vector(&bounding_sphere, &sphere);
    return &bounding_sphere;
}

/** @brief Finish the packet, or mark the transfer done when unk838 is set. */
void LibClass173380::func_slot4C()
{
    if (!unk838)
    {
        lib_finish_packet(this);
    }
    else
    {
        dma_pending = 0;
        unk62 = 1;
    }
}

/**
 * @brief Build this model from another one of the same kind and copy its settings.
 * @param links Display list the model draws through, or null.
 * @param source Model to copy.
 * @return Nonzero on success.
 */
s32 LibClass173380::build_from(LibUpdateList* links, LibClass173380* source)
{
    if (!LibModel::build_from(links, source))
    {
        return 0;
    }

    LibModel* shared = source->unk830;
    unk830 = shared;
    shared->unk790++;
    unk836 = source->unk836;
    unk837 = source->unk837;
    unk835 = source->unk835;
    unk834 = source->unk834;
    unk848 = source->unk848;
    copy_vector(&unk820, &source->unk820);
    unk854 = source->unk854;
    unk858 = source->unk858;
    unk838 = source->unk838;
    unk83a = source->unk83a;
    unk839 = source->unk839;
    unk83c = source->unk83c;
    unk84c = source->unk84c;
    unk850 = source->unk850;
    unk844 = source->unk844;
    unk85c = source->unk85c;
    unk83e = source->unk83e;
    built_from_source = 1;
    return 1;
}

// TODO: The game enters this list loop with a jump to its test instead of a guard, which I've only got with loop
// rotation off, so I think the original turned it off around here.
#pragma push
#pragma opt_rotateloops off

/** @brief Update the objects in the model's own list, then the model. */
void LibClass173380::update()
{
    LibListSentinel* node = objects.sentinel.next;

    while (&objects.sentinel != node)
    {
        static_cast<LibListObject*>(node)->update();
        node = node->next;
    }

    LibModel::update();
}
#pragma pop

/** @brief Destroy the child objects, then destroy the model through its base. */
void LibClass173380::destroy()
{
    for (s32 i = 0; i < 3; i++)
    {
        if (children[i])
        {
            children[i]->destroy();
            children[i] = 0;
        }
    }

    LibModelBase::destroy();
}

/** @brief Use the draw bucket stored at unk83c. */
void LibClass173380::set_default_draw_bucket()
{
    draw_bucket = unk83c;
}

extern "C" void func_0042B000(LibModel* model);

/** @brief Build LibModel's packets, then this model's own unless it was built from another one. */
void LibClass173380::build_packets()
{
    LibModel::build_packets();

    if (!built_from_source)
    {
        func_0042B000(this);
    }
}

/**
 * @brief Return the part a mesh record draws with: its slot in the model's part table, or the record's own copy.
 * @param model Model.
 * @param record Mesh part record.
 * @return The part.
 */
static inline LibModelPart* lib_model_record_part(LibModel* model, LibMeshPartRecord* record)
{
    LibModelPart* part = &record->part;

    if (record->part.slot != 0)
    {
        part = &static_cast<LibModelPart*>(model->parts)[record->part.slot - 1];
    }

    return part;
}

extern "C" {

/**
 * @brief Make the model's flagged parts draw textured triangle strips with three registers, blended and fogged as
 *        the model is.
 * @param model Model.
 */
void func_0042AEC0(LibModel* model)
{
    func_004D5C10(model->resource);
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));
    s32 count = mesh->part_count;
    u32 primitive = (model->fog_enabled ? GS_PRIM_FGE : 0) | 0x4C;

    for (s32 i = 0; i < count; i++)
    {
        LibMeshPartRecord* record = static_cast<LibMeshPartRecord*>(func_004D5AC0(model->resource));

        if (record->unk14 & 1)
        {
            LibModelPart* part = lib_model_record_part(model, record);
            part->first_tag_high = (primitive << 15) | (u32)((GIF_TAG_NREG(3) | GIF_TAG_PRE) >> 32);
            part->first_registers = 0x412;
        }
    }

    FlushCache(0);
}

/**
 * @brief Make the model's flagged parts draw textured triangle strips with four registers.
 * @param model Model.
 */
void func_0042B000(LibModel* model)
{
    func_004D5C10(model->resource);
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));
    s32 count = mesh->part_count;

    for (s32 i = 0; i < count; i++)
    {
        LibMeshPartRecord* record = static_cast<LibMeshPartRecord*>(func_004D5AC0(model->resource));

        if (record->unk14 & 1)
        {
            LibModelPart* part = lib_model_record_part(model, record);
            part->first_tag_high = (u32)((GIF_TAG_NREG(4) | GIF_TAG_PRIM(0x14) | GIF_TAG_PRE) >> 32);
            part->first_registers = 0x42EE;
        }
    }

    FlushCache(0);
}

extern "C" u8 D_6F0[];

/**
 * @brief Write a packet that draws the display in 64-pixel sprite strips.
 * @param cursor Packet position.
 * @param strips Strip count.
 * @param left Left edge, in GS units.
 * @param top Top edge, in GS units.
 * @param area Display area.
 * @return Packet position after it.
 */
static inline u64* lib_shadow_strips(u64* cursor, s32 strips, s32 left, s32 top, LibDisplayArea* area)
{
    cursor[0] = DMA_TAG(strips + 2, DMA_TAG_ID_CNT, 0);
    cursor += 2;
    *(unsigned __int128*)cursor = 0;
    reinterpret_cast<u32*>(cursor)[3] = (strips + 1) | 0x51000000;
    cursor += 2;
    cursor[0] = (s64)(s32)(strips | GIF_TAG_EOP) | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
    cursor[1] = GIF_REGISTER_XYZ2 << 4 | GIF_REGISTER_XYZ2;
    cursor += 2;

    for (s32 i = 0; i < strips; i++)
    {
        cursor[0] = (s64)top << 16 | (s64)(left + (i << 10));
        cursor[1] = ((s64)top + (s64)area->height * 16) << 16 | (s64)(left + ((i + 1) << 10));
        cursor += 2;
    }

    return cursor;
}

/**
 * @brief Pack a sprite vertex's Y coordinate for an XYZ2 word.
 * @param bottom Distance below the top, in GS units.
 * @param top Top edge, in GS units.
 * @return The Y coordinate shifted into bits 16 to 31.
 */
static inline s64 lib_shadow_y(s32 bottom, s32 top)
{
    return ((s64)bottom + (s64)top) << 16;
}

/**
 * @brief Build the rest of the shadow model's packet: the shadow texture setup, then (when the packet has to be
 *        rebuilt) the darkening strips, the parts and the restore block, or else just the frame and colour.
 * @param model Shadow model.
 * @param matrix Camera.
 */
void func_0042B110(LibClass173380* model, const void* matrix)
{
    LibVramAllocator* allocator;
    LibCameraContext* display;
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(model->payload);
    u64* tail;

    if (model->uses_payload_override)
    {
        model->unk710 = reinterpret_cast<u32>(&model->packet_chains[model->packet_set]);
        tail = reinterpret_cast<u64*>((reinterpret_cast<u32>(model->override_packets[model->packet_set]) + 0x40) | EE_UNCACHED_ACCELERATED);
    }
    else
    {
        model->unk710 = reinterpret_cast<u32>(model->chain);
        tail = reinterpret_cast<u64*>((reinterpret_cast<u32>(model->packet) + 0x40) | EE_UNCACHED_ACCELERATED);
    }

    u64* cursor = reinterpret_cast<u64*>((reinterpret_cast<u32>(model->base_packet) + 0x40) | EE_UNCACHED_ACCELERATED);
    s32 parts = mesh->part_count;
    display = D_001B6520;
    LibDisplayArea* area = &display->display_area;
    s32 program = 10;
    u32 first_call = reinterpret_cast<u32>(D_6E0) >> 3;
    u32 next_call = reinterpret_cast<u32>(D_6F0) >> 3;
    u32 part_call = reinterpret_cast<u32>(D_6E0 + 0x10) >> 3;

    if (g_microcode_loader->select_program(program))
    {
        *cursor = g_microcode_loader->get_program_tag(program);
        cursor += 2;
    }

    u64 frame = func_004DBCA0(D_001B6520, 0);
    cursor[0] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
    s32 base = (frame & 0x1FF) * GS_VRAM_PAGE_BYTES / 256;
    cursor += 2;
    *(unsigned __int128*)cursor = 0;
    reinterpret_cast<u32*>(cursor)[3] = 0x51000005;
    cursor += 2;
    cursor[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
    cursor[1] = GIF_REGISTER_AD;
    cursor += 2;
    u64 tex0 = (s64)(s32)(base | GS_TEX0_TBW(area->width / 64) | 0x29B00000) | GS_TEX0_TH(10) | GS_TEX0_TCC | (u64)1 << 35;
    cursor[0] = tex0 | ((u64)((g_vram_allocator->allocations[30] >> 5) & 0x3FFF) << 37 | GS_TEX0_CLD(1));
    cursor[1] = GS_REGISTER_TEX0_1;
    cursor += 2;
    cursor[0] = 1;
    cursor[1] = GS_REGISTER_TEX1_1;
    cursor += 2;
    cursor[0] = frame | (u64)0xFFFFFF << 32;
    cursor[1] = GS_REGISTER_FRAME_1;
    cursor += 2;
    cursor[0] = func_004DBCA0(D_001B6520, 1) | (u64)1 << 32;
    cursor[1] = GS_REGISTER_ZBUF_1;
    cursor += 2;

    if (model->unk791)
    {
        cursor[0] = DMA_TAG_ID_RET;
        tail[0] = DMA_TAG(4, DMA_TAG_ID_CNT, 0);
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x51000002;
        tail += 2;
        tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
        tail[1] = GIF_REGISTER_AD;
        tail += 2;
        tail[0] = 0;
        tail[1] = GS_REGISTER_TEXFLUSH;
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x06000000;
        tail += 2;
        tail[0] = DMA_TAG_ID_RET;
        model->unk791--;
        return;
    }

    if (model->unk638)
    {
        cursor[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
        s32 count = reinterpret_cast<LibModelMatrixSource*>(model->unk638)->unk34[1];
        s32 size = count * 4;
        cursor += 2;
        *(unsigned __int128*)cursor = 0;
        reinterpret_cast<u32*>(cursor)[3] = VIF_UNPACK(VIF_UNPACK_V4_32, size, 0x290);
        cursor += 2;
        LibModelMatrixSource* matrices = reinterpret_cast<LibModelMatrixSource*>(model->unk638);
        u32 address = matrices->unk4c + ((matrices->unk34[1] * matrices->unk50) << 6) + 0x40;
        cursor[0] = DMA_TAG(size, DMA_TAG_ID_REF, address);
        cursor += 2;
    }

    cursor[0] = DMA_TAG_ID_RET;
    float opacity = 0.5f * model->combined_color_factor.w;
    opacity = ee_min(opacity, 1.0f);
    opacity = ee_max(opacity, 0.0f);
    u32 alpha = (u32)(128.0f * opacity) << 24;
    u32 color = model->unk85c;

    if (model->fog_enabled && model->unk67)
    {
        const LibCamera* camera = static_cast<const LibCamera*>(matrix);
        float offset;
        float reciprocal_scale;
        camera->get_fog_coefficients(&offset, &reciprocal_scale);
        LibVector4* position = &model->unk70;
        u32 fog = camera->fog_color;
        float amount = (1.0f / 255.0f) * (offset + reciprocal_scale / position->z);
        amount = ee_min(amount, 1.0f);
        amount = ee_max(amount, 0.0f);
        u32 red = (u32)((float)(model->unk85c & 0xFF) * amount + (float)(fog & 0xFF) * (1.0f - amount));
        u32 green = (u32)((float)((model->unk85c >> 8) & 0xFF) * amount + (float)((fog >> 8) & 0xFF) * (1.0f - amount));
        u32 blue = (u32)((float)((model->unk85c >> 16) & 0xFF) * amount + (float)((fog >> 16) & 0xFF) * (1.0f - amount));
        color = blue << 16 | (red | green << 8);
    }

    color |= alpha;

    if (model->unk793 || (model->uses_payload_override && model->packet_set == 1 && model->unk795))
    {
        s32 strips = area->width / 64;
        s32 left = (0x800 - area->width / 2) * 16;
        s32 top = (0x800 - area->height / 2) * 16;

        if (model->unk59c)
        {
            tail[0] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
            tail += 2;
            *(unsigned __int128*)tail = 0;
            reinterpret_cast<u32*>(tail)[3] = 0x51000005;
            tail += 2;
            tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
            tail[1] = GIF_REGISTER_AD;
            tail += 2;
            tail[0] = GS_PRIM_SPRITE;
            tail[1] = GS_REGISTER_PRIM;
            tail += 2;
            tail[0] = 0x20000000;
            tail[1] = GS_REGISTER_RGBAQ;
            tail += 2;
            tail[0] = 0x34000;
            tail[1] = GS_REGISTER_TEST_1;
            tail += 2;
            tail[0] = 0;
            tail[1] = GS_REGISTER_FBA_1;
            tail += 2;

            if (model->unk839 || model->unk83a)
            {
                tail = lib_shadow_strips(tail, strips, left, top, area);
            }
        }

        tail[0] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x51000005;
        tail += 2;
        tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
        tail[1] = GIF_REGISTER_AD;
        tail += 2;
        tail[0] = GS_PRIM_SPRITE;
        tail[1] = GS_REGISTER_PRIM;
        tail += 2;
        tail[0] = 0x70000000;
        tail[1] = GS_REGISTER_RGBAQ;
        tail += 2;

        if (model->unk59c)
        {
            tail[0] = 0x3C000;
            tail[1] = GS_REGISTER_TEST_1;
        }
        else
        {
            tail[0] = 0x30000;
            tail[1] = GS_REGISTER_TEST_1;
        }

        tail += 2;
        tail[0] = 0;
        tail[1] = GS_REGISTER_FBA_1;
        tail += 2;

        if (model->unk839 || model->unk83a)
        {
            tail = lib_shadow_strips(tail, strips, left, top, area);
        }

        tail[0] = DMA_TAG(0x31, DMA_TAG_ID_REF, &model->draw_packet);
        tail += 2;
        tail[0] = DMA_TAG(8, DMA_TAG_ID_CNT, 0);
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x51000005;
        tail += 2;
        tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
        tail[1] = GIF_REGISTER_AD;
        tail += 2;
        tail[0] = 0x70000;
        tail[1] = GS_REGISTER_TEST_1;
        tail += 2;
        tail[0] = (u64)0x3F800000 << 32 | GS_RGBA_NEUTRAL;
        tail[1] = GS_REGISTER_RGBAQ;
        tail += 2;
        tail[0] = 0;
        tail[1] = GS_REGISTER_TEXFLUSH;
        tail += 2;
        u32 offset = model->unk638 ? 0x98 : 0xE0;

        if (model->unk796 != 2 && (model->unk796 != 0 || model->unk797_5 || (mesh->unk54 & 1)))
        {
            tail[0] = (u64)0xF << 32 | 0xFFFFFFF5;
            tail[1] = GS_REGISTER_CLAMP_1;
            tail += 2;
        }
        else
        {
            tail[0] = (u64)0xF << 32 | 0xFFFFFFF0;
            tail[1] = GS_REGISTER_CLAMP_1;
            tail += 2;
        }

        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = offset | 0x02000000;
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x06008000;
        tail += 2;
        func_004D5C10(model->resource);
        u32 part = 0;
        s32 pending = 0;

        for (s32 i = 0; i < parts; i++)
        {
            LibMeshPartRecord* record = static_cast<LibMeshPartRecord*>(func_004D5AC0(model->resource));
            s32 qwc = record->unk04 / 16;
            tail[0] = DMA_TAG(qwc, DMA_TAG_ID_REF, record);
            tail += 2;
            u16 flags = record->unk14;
            tail[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
            tail += 2;
            *(unsigned __int128*)tail = 0;
            reinterpret_cast<u32*>(tail)[3] = 0x11000000;
            tail += 2;

            if (!(flags & 1))
            {
                if (pending)
                {
                    pending = 0;
                    tail[0] = DMA_TAG(0xF, DMA_TAG_ID_REF, part);
                    tail += 2;
                }

                tail[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
                tail += 2;
                *(unsigned __int128*)tail = 0;
                reinterpret_cast<u32*>(tail)[3] = next_call | 0x14000000;
                tail += 2;
            }
            else
            {
                part = reinterpret_cast<u32>(&record->part);
                u32 slot = reinterpret_cast<LibModelPart*>(part | 0x20000000)->slot;

                if (slot)
                {
                    part = reinterpret_cast<u32>(&static_cast<LibModelPart*>(model->parts)[slot - 1]);
                    tail[0] = DMA_TAG(0xF, DMA_TAG_ID_REF, part);
                    tail += 2;
                }

                pending = 1;
                tail[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
                tail += 2;

                if (i == 0)
                {
                    *(unsigned __int128*)tail = 0;
                    reinterpret_cast<u32*>(tail)[3] = first_call | 0x15000000;
                    tail += 2;
                }
                else
                {
                    *(unsigned __int128*)tail = 0;
                    reinterpret_cast<u32*>(tail)[3] = part_call | 0x14000000;
                    tail += 2;
                }
            }
        }

        tail[0] = DMA_TAG(9, DMA_TAG_ID_CNT, 0);
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x11000000;
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x51000007;
        tail += 2;
        tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 6;
        tail[1] = GIF_REGISTER_AD;
        tail += 2;
        model->unk860[model->packet_set] = tail;
        tail[0] = frame;
        tail[1] = GS_REGISTER_FRAME_1;
        tail += 2;
        tail[0] = GS_ALPHA_NORMAL;
        tail[1] = GS_REGISTER_ALPHA_1;
        tail += 2;
        tail[0] = GS_REGISTER_COLCLAMP;
        tail[1] = GS_REGISTER_PRIM;
        tail += 2;
        model->unk870[model->packet_set] = tail;
        tail[0] = (u64)color;
        tail[1] = GS_REGISTER_RGBAQ;
        tail += 2;
        tail[0] = 0x3C000;
        tail[1] = GS_REGISTER_TEST_1;
        tail += 2;
        tail[0] = model->unk59d_1;
        tail[1] = GS_REGISTER_FBA_1;
        tail += 2;

        if (!model->unk838)
        {
            tail = lib_shadow_strips(tail, strips, left, top, area);

            if (model->unk83e)
            {
                tail[0] = DMA_TAG(7, DMA_TAG_ID_CNT, 0);
                tail += 2;
                *(unsigned __int128*)tail = 0;
                reinterpret_cast<u32*>(tail)[3] = 0x51000006;
                tail += 2;
                tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 5;
                tail[1] = GIF_REGISTER_AD;
                tail += 2;
                tail[0] = frame | (u64)0xFFFFFF << 32;
                tail[1] = GS_REGISTER_FRAME_1;
                tail += 2;
                tail[0] = 0x30000;
                tail[1] = GS_REGISTER_TEST_1;
                tail += 2;
                allocator = g_vram_allocator;
                u64 tex2 = (u64)((allocator->allocations[30] >> 5) & 0x3FFF) << 37 | 0x2C00000;
                tex2 |= (u64)0x2000000 << 32;
                tail[0] = tex2;
                tail[1] = GS_REGISTER_TEX2_1;
                tail += 2;
                s32 count = strips * 2;
                tail[0] = 0x116;
                tail[1] = GS_REGISTER_PRIM;
                tail += 2;
                tail[0] = GS_RGBA_NEUTRAL;
                tail[1] = GS_REGISTER_RGBAQ;
                tail += 2;
                tail[0] = DMA_TAG(count + 2, DMA_TAG_ID_CNT, 0);
                tail += 2;
                *(unsigned __int128*)tail = 0;
                reinterpret_cast<u32*>(tail)[3] = (count + 1) | 0x51000000;
                tail += 2;
                tail[0] = (s64)(s32)(strips | GIF_TAG_EOP) | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
                tail[1] = 0x5353;
                tail += 2;

                for (s32 i = 0; i < strips; i++)
                {
                    s32 x = i << 10;
                    s32 right = (i + 1) << 10;
                    s32 height = area->height;
                    s32 bottom = height * 16;
                    tail[0] = x;
                    tail[1] = (s64)top << 16 | (s64)(x + left);
                    tail += 2;
                    tail[0] = (s64)(s32)(right | height << 20);
                    tail[1] = (s64)(right + left) | lib_shadow_y(bottom, top);
                    tail += 2;
                }

                tail[0] = DMA_TAG(4, DMA_TAG_ID_CNT, 0);
                tail += 2;
                *(unsigned __int128*)tail = 0;
                reinterpret_cast<u32*>(tail)[3] = 0x51000003;
                tail += 2;
                tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 2;
                tail[1] = GIF_REGISTER_AD;
                tail += 2;
                model->unk868[model->packet_set] = tail;
                tail[0] = frame;
                tail[1] = GS_REGISTER_FRAME_1;
                tail += 2;
                tail[0] = GS_ALPHA_NORMAL;
                tail[1] = GS_REGISTER_ALPHA_1;
                tail += 2;
            }
        }

        tail[0] = DMA_TAG(8, DMA_TAG_ID_CNT, 0);
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x11000000;
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x06000000;
        tail += 2;
        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x51000005;
        tail += 2;
        tail[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
        tail[1] = GIF_REGISTER_AD;
        tail += 2;
        tail[0] = 0x61;
        tail[1] = GS_REGISTER_TEX1_1;
        tail += 2;
        tail[0] = 0x5000D;
        tail[1] = GS_REGISTER_TEST_1;
        tail += 2;
        tail[0] = func_004DBCA0(D_001B6520, 1);
        tail[1] = GS_REGISTER_ZBUF_1;
        tail += 2;
        tail[0] = 0;
        tail[1] = GS_REGISTER_FBA_1;
        tail += 2;
        tail[0] = DMA_TAG_ID_RET;

        if (model->packet_set == 1)
        {
            model->unk795 = 0;
        }
        else if (model->unk793)
        {
            model->unk793--;
        }
    }
    else
    {
        if (model->unk860[model->packet_set])
        {
            model->unk860[model->packet_set][0] = frame;
            model->unk860[model->packet_set][1] = GS_REGISTER_FRAME_1;
        }

        if (model->unk868[model->packet_set])
        {
            model->unk868[model->packet_set][0] = frame;
            model->unk868[model->packet_set][1] = GS_REGISTER_FRAME_1;
        }

        if (model->unk870[model->packet_set])
        {
            model->unk870[model->packet_set][0] = (u64)color;
            model->unk870[model->packet_set][1] = GS_REGISTER_RGBAQ;
        }
    }
}

// TODO: These list loops are entered with a jump to their test like update()'s, and the two child offsets only land
// in the game's registers with loop invariants left in place, so I think the original had both turned off here.
#pragma push
#pragma opt_rotateloops off
#pragma opt_loop_invariants off

/**
 * @brief Render the children slot by slot (each attached model's child in that slot, then this model's own), then
 *        the attached models, then this model.
 */
void LibClass173380::render()
{
    if (unk838)
    {
        LibModel::render();
    }
    else
    {
        s32 i = 2;

        do
        {
            if (children[i])
            {
                LibListSentinel* node = objects.sentinel.next;

                while (&objects.sentinel != node)
                {
                    LibTransformOwner* child = static_cast<LibClass173380*>(node)->children[i];

                    if (child && child->unk63)
                    {
                        child->render();
                    }

                    node = node->next;
                }

                if (children[i]->unk63)
                {
                    children[i]->render();
                }
            }
        } while (--i >= 0);

        LibListSentinel* node = objects.sentinel.next;

        while (&objects.sentinel != node)
        {
            LibTransformOwner* object = static_cast<LibTransformOwner*>(node);

            if (object->unk63)
            {
                object->render();
            }

            node = node->next;
        }

        if (unk83d)
        {
            LibModel::complete_dma(0);
        }
        else
        {
            LibModel::render();
        }
    }
}
#pragma pop

}

/**
 * @brief Extra quadwords to reserve in the draw packet.
 * @return 256.
 */
s32 LibClass173380::get_extra_packet_size()
{
    return 256;
}

extern "C" {

/** Ground the shadows fall on, or null for none. */
extern "C" LibShadowGround* D_001B651C;

/**
 * @brief Build the shadow model's packet for one of the caster's lights: the light's shadow matrix times the model's
 *        transform, the screen scale, and the caster's texture.
 * @param model Shadow model.
 * @param index Light number in the caster's shadow light list.
 * @param matrix Camera.
 * @param context Packet building context; unused.
 */
void func_0042CC80(LibClass173380* model, s32 index, const void* matrix, void* context);

/**
 * @brief Set the shadow model up for one of the caster's lights: the shadow plane (a plane under the caster when the
 *        light is steep, otherwise the ground), the shadow's fade, then the packet.
 * @param model Shadow model.
 * @param index Light number in the caster's shadow light list.
 * @param matrix Camera.
 * @param context Packet building context.
 * @param weight Light weight.
 */
void func_0042C5C0(LibClass173380* model, s32 index, const void* matrix, void* context, float weight)
{
    LibModel* caster = model->unk830;
    LibShadowLightList* lights = &caster->shadow_lights;

    if (index >= caster->shadow_lights.count)
    {
        return;
    }

    if (model->unk834 > 0 && D_001B651C)
    {
        FieldVec4B origin;
        FieldVec4B projected;
        FieldVec4B direction;
        FieldVec4B eye;
        FieldVec4B right;
        FieldVec4B forward;
        LibMatrix44Value view;
        FieldVec4B zero;
        LibMatrix44Value shadow;
        float height = 0.0f;
        origin.x = caster->transform.m[0][3];
        origin.y = caster->transform.m[1][3];
        origin.z = caster->transform.m[2][3];
        origin.w = 1.0f;
        LibLight* light = lights->lights[index];
        const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->position);

        if (model->resource)
        {
            height = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource))->sphere_radius;
        }

        if (light->kind & 3)
        {
            direction = origin - *position;
            lib_normalize_vector3(&direction.x);
        }
        else
        {
            direction.set(*reinterpret_cast<const FieldVec4B*>(&light->direction));
        }

        if (direction.y < model->unk84c)
        {
            // TODO: Only the parent update is wanted here; keeping the unused matrix keeps the game's branch shape.
            const LibMatrix44Value* parent = lib_get_parent_matrix(model);
            float distance = (model->unk850 * model->unk70.z) / static_cast<const LibCamera*>(matrix)->projection_distance;
            *reinterpret_cast<unsigned __int128*>(&zero) = 0;
            eye.x = origin.x + direction.x * distance;
            eye.y = origin.y + direction.y * distance;
            eye.z = origin.z + direction.z * distance;
            lib_matrix_look_at(&view, &zero, &direction, 0.0f);
            right.x = 1.0f;
            right.y = 0.0f;
            right.z = 0.0f;
            right.w = 1.0f;
            forward.x = 0.0f;
            forward.y = 1.0f;
            forward.z = 0.0f;
            forward.w = 1.0f;
            vu0_dot_matrix_rows(&view, &right, &right);
            vu0_dot_matrix_rows(&view, &forward, &forward);
            right.x += eye.x;
            right.y += eye.y;
            right.z += eye.z;
            forward.x += eye.x;
            forward.y += eye.y;
            forward.z += eye.z;
            func_004CC7A0(&model->unk820.x, &eye.x, &right.x, &forward.x);
        }
        else
        {
            origin.y -= height;
            model->unk820.x = 0.0f;
            model->unk820.y = -1.0f;
            model->unk820.z = 0.0f;
            model->unk820.w = D_001B651C->get_height(&origin, model);

            if (light->kind & 3)
            {
                lib_build_projective_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&model->unk820);
            }
            else
            {
                lib_build_directional_shadow_matrix(&shadow, (const FieldVec4A*)&direction, (const FieldVec4A*)&model->unk820);
            }

            vu0_dot_matrix_rows(&shadow, &origin, &projected);
            // TODO: The game divides by w here and never uses the result.
            float inverse = 1.0f / projected.w;
            vu0_divide_by_w(&projected, &projected);
            float ground = D_001B651C->get_height(&projected, model);

            if (ground < model->unk820.w)
            {
                ground = model->unk820.w;
            }

            model->unk820.w = ground + model->unk844;
        }
    }

    if (model->unk836 || model->unk837)
    {
        LibVector4 color;
        *reinterpret_cast<unsigned __int128*>(&color) = *reinterpret_cast<const unsigned __int128*>(&model->base_color_factor);
        float alpha = 1.0f;

        if (model->unk836)
        {
            alpha = 0.01f * (model->unk854 * (lights->weights[index] * weight));

            if (alpha <= 0.0f)
            {
                return;
            }
        }

        if (model->unk837)
        {
            FieldVec4B position;
            position.x = matrix_row(&model->transform, 0)->w;
            position.y = matrix_row(&model->transform, 1)->w;
            position.z = matrix_row(&model->transform, 2)->w;
            position.w = 1.0f;
            // TODO: The game multiplies by the squared length here, not one over the length; harmless for a unit normal.
            float fade = model->unk820.w + (model->unk820.x * position.x + model->unk820.y * position.y + model->unk820.z * position.z);
            fade = 0.001f * (model->unk858 * (-fade * ee_rsqrt_in_place(model->unk820.x * model->unk820.x + model->unk820.y * model->unk820.y + model->unk820.z * model->unk820.z, 1.0f)));

            if (!(fade <= 1.0f))
            {
                alpha /= fade;
            }
        }

        if (alpha <= 0.001f)
        {
            return;
        }

        color.w = ee_min(alpha, 1.0f);
        *reinterpret_cast<unsigned __int128*>(&model->base_color_factor) = *reinterpret_cast<const unsigned __int128*>(&color);
        model->update_combined_color_factor();
    }

    func_0042CC80(model, index, matrix, context);
    model->unk83d = 0;
    model->unk66 = 1;
}

/** Partial view of the shadow model's draw packet. */
typedef struct LibShadowPacketHeader
{
    u8 unk00[0x60];
    unsigned __int128 shadow[4];
    unsigned __int128 transform[4];
    u8 unke0[0x1C];
    s32 projective;
    u8 unk100[0x50];
    unsigned __int128 light_position;
    u8 unk160[0x100];
    unsigned __int128 light_direction;
    unsigned __int128 scale;
    unsigned __int128 offset;
    u64 tex0_1;
    s32 tex0_1_register;
    u8 unk29c[4];
    u64 tex0_2;
    s32 tex0_2_register;
} LibShadowPacketHeader;

/**
 * @brief Build the rest of the shadow model's packet.
 * @param model Shadow model.
 * @param matrix Camera.
 */
void func_0042B110(LibClass173380* model, const void* matrix);

/**
 * @brief Build the shadow model's packet for one of the caster's lights: the light's shadow matrix times the model's
 *        transform, the screen scale, and the caster's texture.
 * @param model Shadow model.
 * @param index Light number in the caster's shadow light list.
 * @param matrix Camera.
 * @param context Packet building context; unused.
 */
void func_0042CC80(LibClass173380* model, s32 index, const void* matrix, void* context)
{
    LibShadowPacketHeader* header = (LibShadowPacketHeader*)((u32)&model->draw_packet | EE_UNCACHED_ACCELERATED);
    LibModel* caster = model->unk830;
    LibShadowLightList* lights = &caster->shadow_lights;

    if (index >= caster->shadow_lights.count)
    {
        return;
    }

    if (model->source != 0)
    {
        void* payload_override = model->resource->payload_override;
        model->select_payload(payload_override, model->source->get_packet_set());
    }

    LibVector4 scale;
    scale.x = 0.0009765625f;
    scale.y = 0.0009765625f;
    float half = 0.5f;
    LibDisplayArea& area = D_001B6520->display_area;
    header->scale = *(unsigned __int128*)&scale;
    LibCameraContext* display = D_001B6520;
    scale.x *= 2047.5f - half * area.width;
    half = display->unk3E4C ? half : 0.0f;
    scale.y *= 2047.5f - 0.5f * area.height + half;
    header->offset = *(unsigned __int128*)&scale;
    LibLight* light = lights->lights[index];
    LibMatrix44Value shadow;

    if (!(light->kind & 3))
    {
        LibVector4 direction;
        header->projective = 0;
        direction.x = light->transform.m[0][1];
        direction.y = light->transform.m[1][1];
        direction.z = light->transform.m[2][1];
        direction.w = 1.0f;
        header->light_direction = *(unsigned __int128*)&direction;
        const FieldVec4A* light_direction = (const FieldVec4A*)&light->direction;
        lib_build_directional_shadow_matrix(&shadow, light_direction, (const FieldVec4A*)&model->unk820);
    }
    else
    {
        LibVector4 position;
        header->projective = 1;
        position.x = light->transform.m[0][3];
        position.y = light->transform.m[1][3];
        position.z = light->transform.m[2][3];
        position.w = 1.0f;
        header->light_position = *(unsigned __int128*)&position;
        const FieldVec4A* light_position = (const FieldVec4A*)&light->position;
        lib_build_projective_shadow_matrix(&shadow, light_position, (const FieldVec4A*)&model->unk820);
    }

    vu0_multiply_matrix(&shadow, &shadow, &model->transform);
    header->shadow[0] = *(unsigned __int128*)&shadow.m[0];
    header->shadow[1] = *(unsigned __int128*)&shadow.m[1];
    header->shadow[2] = *(unsigned __int128*)&shadow.m[2];
    header->shadow[3] = *(unsigned __int128*)&shadow.m[3];
    const unsigned __int128* from = reinterpret_cast<const unsigned __int128*>(&model->transform);

    if (model->unk5a1)
    {
        model->unk5a1 = 0;
    }
    else
    {
        unsigned __int128* to = header->transform;

        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));

    // TODO: Like LibModel::build_packet, the game keeps a jump at the end of this arm for a flag that's never read;
    // the flag is a guess.
    bool rebuilt = false;

    if (model->packet == 0)
    {
        model->build_packets();
        model->unk791 = 1;

        if (model->packet == 0)
        {
            model->unk63 = 0;
            return;
        }

        rebuilt = true;
    }
    else
    {
        s32 parts = mesh->part_count;

        if (model->unk77c != parts)
        {
            model->build_packets();

            if (model->packet == 0)
            {
                model->unk63 = 0;
                return;
            }
        }
    }

    model->payload = reinterpret_cast<u8*>(mesh);

    if (model->unk59d_0)
    {
        func_004A7AC0(model, static_cast<const LibCamera*>(matrix));
    }

    u64 tex0 = ((u64)((g_vram_allocator->allocations[30] >> 5) & 0x3FFF) << 37) | 0x2C00000;
    header->tex0_1 = tex0;
    header->tex0_1_register = GS_REGISTER_TEX2_1;
    header->tex0_2 = tex0 | ((u64)1 << 56);
    header->tex0_2_register = GS_REGISTER_TEX2_1;
    func_0042B110(model, matrix);
    ee_sync();
    model->unk63 = 1;
}

/** Most lights a shadow model draws shadows for. */
extern "C" u8 D_001B61BC;

/** Frames a shadow model's extra child lives without being chosen again. */
extern "C" s32 D_001B61B8;

/**
 * @brief Pick the caster's strongest lights (up to unk835), keep one child shadow model per extra light, and build
 *        the shadows of this model, its children and the models in its own list.
 * @param matrix Camera.
 * @param context Packet building context.
 */
void LibClass173380::build_packet(const void* matrix, void* context)
{
    if (resource == 0)
    {
        return;
    }

    if (unk830 == 0)
    {
        return;
    }

    if (!unk830->unk63)
    {
        func_004A59D0(unk830, context);
    }

    LibModel* caster = unk830;
    s32 count = caster->shadow_lights.count;
    LibShadowLightList* lights = &caster->shadow_lights;

    if (count == 0)
    {
        return;
    }

    s32 limit = unk835;

    if (D_001B61BC < limit)
    {
        limit = D_001B61BC;
    }

    s32 visible = 0;
    float total = unk840;
    s8 order[4];

    for (s32 i = 0; i < count; i++)
    {
        if (!lights->unk04[i])
        {
            continue;
        }

        if (lights->lights[i]->unk291)
        {
            FieldVec4B position;
            position.x = transform.m[0][3];
            position.y = transform.m[1][3];
            position.z = transform.m[2][3];
            position.w = 1.0f;

            if (!(lights->lights[i]->position.y <= position.y))
            {
                continue;
            }
        }

        float weight = lights->weights[i];

        if (!(weight <= 0.0f))
        {
            order[visible++] = i;
        }

        if (weight < 0.0f)
        {
            total += weight;
            total = ee_max(0.0f, total);
        }
    }

    if (visible == 0)
    {
        return;
    }

    if (total == 0.0f)
    {
        return;
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (children[i])
        {
            static_cast<LibClass173270*>(children[i])->light_index = -1;

            if (static_cast<LibClass173270*>(children[i])->expire())
            {
                LibClass173380* child = static_cast<LibClass173380*>(children[i]);

                if (child->unk830)
                {
                    if (child->unk830->unk790)
                    {
                        child->unk830->unk790--;
                    }

                    child->unk830 = 0;
                }

                children[i]->destroy();
                children[i] = 0;
            }
        }
    }

    if (1 < visible)
    {
        for (s32 i = 0; i < visible; i++)
        {
            for (s32 j = i + 1; j < visible; j++)
            {
                if (lights->weights[order[i]] < lights->weights[order[j]])
                {
                    s8 swap = order[i];
                    order[i] = order[j];
                    order[j] = swap;
                }
            }
        }

        if (limit < visible)
        {
            visible = limit;
        }

        for (s32 i = 1; i < visible; i++)
        {
            if (children[i - 1] == 0)
            {
                LibClass173270* child = new (0) LibClass173270;

                if (child)
                {
                    if (child->build_from(0, this))
                    {
                        children[i - 1] = child;
                        child->owner = owner;
                    }
                    else
                    {
                        child->destroy();
                    }
                }
            }

            if (children[i - 1])
            {
                static_cast<LibClass173270*>(children[i - 1])->lifetime = D_001B61B8;
                static_cast<LibClass173270*>(children[i - 1])->set_light_index(order[i]);
            }
        }
    }

    unk83b = order[0];

    if (unk838)
    {
        return;
    }

    bool drawn = false;

    for (LibListSentinel* node = objects.sentinel.next; !at_list_end(&objects.sentinel, node); node = node->next)
    {
        LibClass173380* object = static_cast<LibClass173380*>(node);
        object->unk63 = 0;
        object->build_packet(matrix, context);
    }

    for (s32 i = 2; i >= 0; i--)
    {
        if (children[i] == 0)
        {
            continue;
        }

        s32 index = static_cast<LibClass173270*>(children[i])->light_index;
        children[i]->unk63 = 0;

        if (index >= 0)
        {
            for (LibListSentinel* node = objects.sentinel.next; !at_list_end(&objects.sentinel, node); node = node->next)
            {
                LibClass173380* object = static_cast<LibClass173380*>(node);

                if (object->children[i])
                {
                    object->children[i]->unk63 = 0;

                    if (static_cast<LibClass173380*>(object->children[i])->unk830->shadow_lights.count)
                    {
                        s32 object_index = static_cast<LibClass173270*>(object->children[i])->light_index;

                        if (object_index >= 0)
                        {
                            object->children[i]->unk62 = 0;
                            object->children[i]->update_transform_matrix();
                            func_0042C5C0(static_cast<LibClass173380*>(object->children[i]), object_index, matrix, context, total);

                            if (object->children[i]->unk63)
                            {
                                drawn = true;
                            }
                        }
                    }
                }
            }

            children[i]->unk62 = 0;
            children[i]->update_transform_matrix();
            func_0042C5C0(static_cast<LibClass173380*>(children[i]), index, matrix, context, total);

            if (children[i]->unk63)
            {
                drawn = true;
            }
        }
        else
        {
            for (LibListSentinel* node = objects.sentinel.next; !at_list_end(&objects.sentinel, node); node = node->next)
            {
                LibClass173380* object = static_cast<LibClass173380*>(node);

                if (object->children[i])
                {
                    object->children[i]->unk63 = 0;
                }
            }
        }
    }

    for (LibListSentinel* node = objects.sentinel.next; !at_list_end(&objects.sentinel, node); node = node->next)
    {
        LibClass173380* object = static_cast<LibClass173380*>(node);
        object->unk63 = 0;
        object->unk62 = 0;
        object->update_transform_matrix();
        func_0042C5C0(object, object->unk83b, matrix, context, total);

        if (!drawn && object->unk63)
        {
            drawn = true;
        }
    }

    func_0042C5C0(this, order[0], matrix, context, total);

    if (drawn && !unk63)
    {
        unk63 = 1;
        unk83d = 1;
    }
}
}

/** @brief Construct the model with its default settings. */
LibClass173380::LibClass173380()
{
    set_type_id(0x120);
    unk83d = 0;
    unk830 = 0;
    unk844 = 10.0f;
    unk820.x = 0.0f;
    unk820.y = 1.0f;
    unk820.z = 0.0f;
    unk820.w = -3.0f;
    unk835 = 4;
    built_from_source = 0;
    unk836 = 0;
    unk837 = 1;
    unk854 = 100.0f;
    unk858 = 50.0f;
    unk83b = 0;
    unk848 = 2.0f;
    children[0] = 0;
    children[1] = 0;
    children[2] = 0;
    unk860[0] = 0;
    unk860[1] = 0;
    unk868[0] = 0;
    unk868[1] = 0;
    unk870[0] = 0;
    unk870[1] = 0;
    unk85c = 0;
    unk838 = 0;
    unk83a = 1;
    unk840 = 1.0f;
    unk67 = 0;
    unk84c = 0.2f;
    unk850 = 480.0f;
    unk83c = 4;
    unk83e = 0;
    unk839 = 0;
}

extern "C" {

/** @brief Upload the palette image at D_004EC600. */
void lib_upload_default_palette(void)
{
    func_004D8C20(D_004EC600, 30);
}
}
