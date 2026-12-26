#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

struct Battle3AF290Object3
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

struct Battle3AF290Object
{
    u8 unk00[0x780];
    u8 unk780[120064];
    u8 unk1dc80[1];
};

/**
 * @brief Load the model that holds the common effect textures. The model itself is kept invisible far below the ground.
 * @param model_data Model file.
 * @param shape_data Shape file, or null.
 * @param binds_shape Passed on to the loader.
 * @return One, or zero when the model could not be loaded.
 */
s32 BattlePolygonObject::load_effect_textures(Battle3AF290Object* model_data, s32 shape_data, s32 binds_shape)
{
    FieldVec4A hidden_position;
    Battle3AF290Object3 color;

    if (load_model_effect((Battle3B3C00Object2*)this, model_data, shape_data, binds_shape) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&hidden_position);
    hidden_position.w = 1.0f;
    hidden_position.y = 10000.0f;
    position = hidden_position;
    sound_emitter->set_translation_vector((const LibVector4*)&hidden_position);
    color.unk00 = 1.0f;
    color.unk04 = 1.0f;
    color.unk08 = 1.0f;
    color.unk0c = 0;
    battle_effect_body_set_color((Battle270810Object6*)this, (const FieldVec4A*)&color);
    set_model_render_mode(2);
    texture = (s32)model_data->unk780;
    unk224 = (s32)model_data->unk1dc80;
    return 1;
}

/**
 * @brief Get the texture shared by the ring and sphere effects.
 * @return The texture.
 */
u32 BattleEffectTextures::get_texture()
{
    return model->texture;
}

/** @brief Take the model out of the effects. */
BattleEffectTextures::~BattleEffectTextures()
{
    s32 slot = model_slot;

    if (slot >= 0)
    {
        g_battle->app->effects->remove(2, slot);
        model = 0;
    }
}

/** @brief Load the model and keep it with the effects. */
BattleEffectTextures::BattleEffectTextures()
{
    BattleIndexedData file_list;
    model_slot = -1;
    BattlePolygonObject* textures = new (0) BattlePolygonObject;

    if (textures != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);

        if (textures->load((void*)battle_get_indexed_entry(&file_list, 0), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add_without_leak_check(textures, 1, 2);

            if (slot >= 0)
            {
                model = textures;
                model_slot = slot;
            }
        }
    }
}

/**
 * @brief Build a flat disc from triangles, with one color in the center and one at the edge.
 * @param self Disc model to build.
 * @return One, or zero when the draw buffer is not available.
 */
s32 build_disc_fan(BattleDiscModel* self)
{
    float radius;
    float step;
    s32 segment_count;
    u32 center_color;
    u32 edge_color;
    s32 i;
    LibDrawBuffer* buffer;
    s32 size = 0x1000;
    segment_count = self->segment_count;
    buffer = (LibDrawBuffer*)&self->draw_buffer;

    if (segment_count > 0x10)
    {
        size += (segment_count - 0x10) << 8;
    }

    if ((u8)buffer->allocate_storage(1, size, 2, 8) == 0)
    {
        return 0;
    }

    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->blend_mode;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;
    u8* bytes = &settings.unk19;
    bytes[0] = self->unk944;
    bytes[1] = self->unk945;
    lib_draw_buffer_apply_settings(buffer, &settings);
    i = 0;
    radius = self->radius;
    FieldVec4A center;
    FieldVec4A edge_point;
    clear_vector((LibVector4*)&edge_point);
    clear_vector((LibVector4*)&center);
    edge_point.x = radius;
    edge_point.w = 1.0f;
    center.w = 1.0f;
    step = 6.2831855f / segment_count;
    FieldVec4A next_edge_point = edge_point;
    FieldVec4A first_edge_point = edge_point;
    center_color = self->center_color;
    edge_color = self->edge_color;
    float angle = step;

    for (; i < segment_count - 1; i++)
    {
        FieldVec4A sine_and_cosine;
        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_and_cosine);
        next_edge_point.x = radius * sine_and_cosine.z;
        next_edge_point.y = radius * sine_and_cosine.w;
        lib_draw_buffer_begin_primitive(buffer, 3);
        angle += step;
        add_vertex(buffer, center, *(const FieldVec4A*)0x50CAD0, 0, center_color);
        add_vertex(buffer, edge_point, *(const FieldVec4A*)0x50CAD0, 0, edge_color);
        add_vertex(buffer, next_edge_point, *(const FieldVec4A*)0x50CAD0, 0, edge_color);
        edge_point = next_edge_point;
    }

    next_edge_point = first_edge_point;
    lib_draw_buffer_begin_primitive(buffer, 3);
    add_vertex(buffer, center, *(const FieldVec4A*)0x50CAD0, 0, center_color);
    add_vertex(buffer, edge_point, *(const FieldVec4A*)0x50CAD0, 0, edge_color);
    add_vertex(buffer, next_edge_point, *(const FieldVec4A*)0x50CAD0, 0, edge_color);
    lib_draw_buffer_end(buffer, 1, self->bounds_radius, 0);
    return 1;
}

struct Battle3AF9B0ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3AF9B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual u8 func_slot10C();

    u8 unk04[0x58C];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
    u8 unk59d;
    Battle3AF9B0ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[1];
};

bool BattleDiscModel::owner_slot08()
{
    Battle3AF9B0Object* self = (Battle3AF9B0Object*)this;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        return 0;
    }

    return (self->func_slot10C() & 0xFF) != 0;
}

/** Model with its own textures, one image per record, with vtable D_16F350 in main data. */
class BattleReplacedTextureModel : public LibModel
{
public:
    BattleReplacedTextureModel()
    {
    unk798_0 = 1;
    images[0] = 0;
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;
    }

    virtual ~BattleReplacedTextureModel();

    virtual void set_default_draw_bucket();

    virtual s32 place_texture(void* image, s16 index, void** palette);

    virtual s32 replace_texture(void* image, s32 index);

    LibImageHeader* images[4];
};

/**
 * @brief Get the image that stands in for a texture record.
 * @param image Image header the record draws.
 * @param index Record's index.
 * @return The model's own image for the record.
 */
s32 BattleReplacedTextureModel::replace_texture(void* image, s32 index)
{
    return (s32)images[(s16)index];
}

/**
 * @brief Put the model's own image for a record in VRAM.
 * @param image Image header the record draws.
 * @param index Record's index.
 * @param palette Receives the image's palette.
 * @return VRAM address, or zero when the record has no image.
 */
s32 BattleReplacedTextureModel::place_texture(void* image, s16 index, void** palette)
{
    LibImageHeader* target = images[index];

    if (target != 0)
    {
        *palette = (u8*)target + target->palette_offset;
        return g_texture_cache->acquire_clut(target, index, 1);
    }

    return 0;
}
