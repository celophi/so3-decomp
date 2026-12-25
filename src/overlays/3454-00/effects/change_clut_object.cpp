#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle3AF290Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);
};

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

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Load the model that holds the common effect textures. The model itself is kept invisible far below the ground.
 * @param self Object to load.
 * @param model_data Model file.
 * @param shape_data Shape file, or null.
 * @param binds_shape Passed on to the loader.
 * @return One, or zero when the model could not be loaded.
 */
s32 load_effect_textures(BattlePolygonObject* self, Battle3AF290Object* model_data, s32 shape_data, s32 binds_shape)
{
    FieldVec4A hidden_position;
    Battle3AF290Object3 color;

    if (load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, binds_shape) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&hidden_position);
    hidden_position.w = 1.0f;
    hidden_position.y = 10000.0f;
    self->position = hidden_position;
    ((Battle3AF290Object4*)self->sound_emitter)->func_slot20(&hidden_position);
    color.unk00 = 1.0f;
    color.unk04 = 1.0f;
    color.unk08 = 1.0f;
    color.unk0c = 0;
    battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&color);
    set_model_render_mode((Battle270480Object4*)self, 2);
    self->unk220 = (s32)model_data->unk780;
    self->unk224 = (s32)model_data->unk1dc80;
    return 1;
}

/**
 * @brief Get the texture shared by the ring and sphere effects.
 * @param object Table that owns the texture.
 * @return The texture.
 */
u32 get_effect_texture(void* object)
{
    u32* table = *(u32**)object;
    return table[0x220 / 4];
}

struct Battle3AF370Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Destroy the holder of the common effect textures and remove its model.
 * @param self Holder to destroy.
 * @param flags Positive to also free the memory.
 * @return The holder.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AF370(Battle3AF370Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk08 = (s32)D_16F230;
        s32 slot = self->unk04;

        if (slot >= 0)
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, 2, slot);
            self->unk00 = 0;
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3AF3F0Object2
{
    Battle3AF3F0Object* unk00;
    s32 unk04;
    s32 unk08;
};

class Battle3AF3F0Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
};

struct Battle3AF3F0Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Construct the holder of the common effect textures and load its model.
 * @param self Holder to construct.
 * @return The holder.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AF3F0(Battle3AF3F0Object2* self)
{
    Battle3AF3F0Object3 file_list;
    self->unk08 = (s32)D_16F230;
    self->unk04 = -1;
    Battle3AF3F0Object* textures = (Battle3AF3F0Object*)new (0) BattlePolygonObject;

    if (textures != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);

        if (textures->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&file_list, 0), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect_entry(g_battle->app->effects, textures, 1, 2);

            if (slot >= 0)
            {
                self->unk00 = textures;
                self->unk04 = slot;
            }
        }
    }

    return self;
}

struct Battle3AF510Object6
{
    u8 unk00[0x83C];
    u8 unk83c[240];
    float unk92c;
    u8 unk930[0x8];
    s32 unk938;
    u8 unk93c[0x8];
    u8 unk944;
    u8 unk945;
    u8 unk946[0x1];
    u8 unk947;
    u8 unk948;
    u8 unk949[0x7];
    float unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

/**
 * @brief Build a flat disc from triangles, with one color in the center and one at the edge.
 * @param self Disc model to build.
 * @return One, or zero when the draw buffer is not available.
 */
s32 build_disc_fan(Battle3AF510Object6* self)
{
    float radius;
    float step;
    s32 segment_count;
    u32 center_color;
    u32 edge_color;
    s32 i;
    LibDrawBuffer* buffer;
    s32 size = 0x1000;
    segment_count = self->unk95c;
    buffer = (LibDrawBuffer*)self->unk83c;

    if (segment_count > 0x10)
    {
        size += (segment_count - 0x10) << 8;
    }

    if (func_00455EB0(buffer, 1, size, 2, 8) == 0)
    {
        return 0;
    }

    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;
    u8* bytes = &settings.unk19;
    bytes[0] = self->unk944;
    bytes[1] = self->unk945;
    lib_draw_buffer_apply_settings(buffer, &settings);
    i = 0;
    radius = self->unk950;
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
    center_color = self->unk954;
    edge_color = self->unk958;
    float angle = step;

    for (; i < segment_count - 1; i++)
    {
        FieldVec4A sine_and_cosine;
        func_004CC2D0(angle, &sine_and_cosine);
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
    lib_draw_buffer_end(buffer, 1, self->unk92c, 0);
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

s32 BattleDiscModel::owner_slot08()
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
class BattleClass16F350 : public LibModel
{
public:
    BattleClass16F350()
    {
    unk798_0 = 1;
    images[0] = 0;
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;
    }

    virtual ~BattleClass16F350();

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
s32 BattleClass16F350::replace_texture(void* image, s32 index)
{
    return (s32)images[(s16)index];
}

struct Battle3AFB60Object2
{
    u8 unk00[0x820];
    Battle3AFB60Object* unk820[1];
};

struct Battle3AFB60Object
{
    u8 unk00[0x14];
    s32 unk14;
};

struct Battle3AFB60Object3
{
    s32 unk00;
};

/**
 * @brief Put the model's own image for a record in VRAM.
 * @param image Image header the record draws.
 * @param index Record's index.
 * @param palette Receives the image's palette.
 * @return VRAM address, or zero when the record has no image.
 */
s32 BattleClass16F350::place_texture(void* image, s16 index, void** palette)
{
    LibImageHeader* target = images[index];

    if (target != 0)
    {
        *palette = (u8*)target + ((Battle3AFB60Object*)target)->unk14;
        return g_texture_cache->acquire_clut(target, index, 1);
    }

    return 0;
}
