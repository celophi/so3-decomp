#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle270480Object4;
struct Battle3C6240Object2;
struct Battle3C6240Object3;
struct Battle3C64F0Object2;
struct Battle3C6770Object7;
struct Battle3C6D60Object11;
class Battle3C6D60Object12;
class Battle3C6D60Object13;
struct Battle3C6D60Object16;
struct Battle3C6D60Object17;
class Battle3C6D60Object18;
struct Battle3C6D60Object19;
struct Battle3C6D60Object20;
struct Battle3C6D60Object6;
struct Battle3C6D60Object7;
class Battle3C6D60Object8;
struct Battle3C6D60Object9;

extern u8 D_1700C0[];
extern u8 D_1700F0[];
extern u8 D_170110[];
extern u8 D_3E4C00[];
extern u8 D_3E4C08[];
extern u8 D_3E4C18[];
extern u8 D_3E4C50[];

u8 func_0045BD20(void* object0, void* object1, void* object2);

class Battle3C6240Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual s32 func_slot108(s32 value0, s32 value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x4];
    s32 unk924;
    u8 unk928[0x10];
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    s8 unk946;
    u8 unk947[0xA9];
    s32 unk9f0;
    s32 unk9f4;
    s32 unk9f8;
    float unk9fc;
    float unka00;
    u8 unka04[0x50];
    u8 unka54;
    u8 unka55[0x4];
    s8 unka59;
};

struct Battle3C6240Object4
{
    u8 unk00[0x1C];
    Battle3C6240Object3* unk1c;
    s32 unk20;
    u8 unk24[0xC];
    u8 unk30[16];
    FieldVec4A unk40;
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    s32 unk5c;
    float unk60;
    u8 unk64[0x8C];
    Battle3C6240Object* unkf0;
    u8 unkf4[0xC];
    u8 unk100;
    u8 unk101;
};

struct Battle3C6240Object6
{
    u8 unk00[0x4];
    Battle3C6240Object2* unk04;
};

struct Battle3C6240Object2
{
    u8 unk00[0x290];
    s32 unk290;
    s32 unk294;
};

struct Battle3C6240Object3
{
    s32 unk00[1];
};

struct Battle3C6240Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Create the ring model from the settings and make room for the sounds.
 * @param self Wave ring emitter.
 * @return One if the model was created.
 */
s32 start_wave_rings(Battle3C6240Object4* self)
{
    Battle3C6240Object5 resources;
    Battle3C6240Object6 image_file;
    Battle3C6240Object* model = (Battle3C6240Object*)operator new(0xA60, 0);

    if (model != 0)
    {
        model = (Battle3C6240Object*)func_003A1AD0((BattleEffectBody*)model);
    }

    if (model != 0)
    {
        model->unka54 = self->unk100;
        bool is_added = 0;

        if (allocate_waves((Battle3A16D0Object3*)model, self->unk101) != 0)
        {
            model->func_slot20(self->unk30);
            model->unk910 = self->unk40;
            model->unk938 = 2;
            model->unk828 = 0;
            model->unk82c = 0;
            model->unk924 = (s32)g_battle->app->clut_changer->unk00->unk220;
            set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);
            ((LibChunkData*)&image_file)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry((BattleIndexedData*)&resources, 3));
            Battle3C6240Object2* image_entry = image_file.unk04;
            model->unk93c = image_entry->unk290;
            model->unk940 = image_entry->unk294;
            model->unk946 = 6;
            model->unka59 = 1;
            float end_width = self->unk60;
            s32 outer_color = self->unk5c;
            s32 inner_color = self->unk58;
            model->unk9f0 = self->unk50;
            model->unk9f4 = inner_color;
            model->unk9f8 = outer_color;
            model->unk9fc = end_width;
            model->unka00 = 1.0f;

            if (model->func_slot108(outer_color, inner_color) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    model->unk820 = 2;
                    model->unk824 = slot;
                    self->unkf0 = model;
                }
            }
        }

        if (!is_added)
        {
            model->func_slot10();
            model = 0;
            FlushCache(0);
        }
    }

    if (model == 0)
    {
        return 0;
    }

    s32 ring_count = self->unk101;
    self->unk1c = (Battle3C6240Object3*)operator new[](ring_count * 4, 0);

    if (self->unk1c != 0)
    {
        s32 index = 0;

        while (index < ring_count)
        {
            self->unk1c->unk00[index] = -1;
            index++;
        }

        self->unk20 = ring_count;
    }

    return 1;
}

struct Battle3C64F0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3C64F0Object2* unk1c;
    s32 unk20;
};

struct Battle3C64F0Object2
{
    s32 unk00[1];
};

/**
 * @brief Stop the sounds of a wave ring emitter and destroy it.
 * @param self Wave ring emitter.
 * @param delete_flag Positive to free the memory too.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C64F0(Battle3C64F0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1700C0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE60;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE50;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE40;
                    }
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C6640Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0xCA];
    s32 unkf0;
    u8 unkf4[0x4];
    s32 unkf8;
    s32 unkfc;
    s8 unk100;
    s8 unk101;
};

/**
 * @brief Start a wave ring emitter with three rings and no model.
 * @param self Wave ring emitter.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6640(Battle3C6640Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk25 = 0;
    self->unk00 = (s32)D_1700C0;
    self->unkf0 = 0;
    self->unkf8 = 0;
    self->unkfc = 0;
    self->unk100 = 0x10;
    self->unk101 = 3;
    return self;
}

/**
 * @brief Begin to fade the laser out.
 * @param self Laser.
 */
void func_003C66D0(BattleGeneralLaser* self)
{
    set_model_render_mode((Battle270480Object4*)self, 2);
    self->state = 2;
}

/** @brief Look up the nodes of the beam and of its two ends in the model. */
void BattleGeneralLaser::on_model_created()
{
    void* nodes = model;
    beam_node = (void*)func_00473940(nodes, (const char*)D_3E4C00);
    front_node = lib_find_named_entry((LibEntryManager*)nodes, (char*)D_3E4C08);
    rear_node = lib_find_named_entry((LibEntryManager*)nodes, (char*)D_3E4C18);
}

struct Battle3C6770Settings
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[8];
};
struct Battle3C6770Object9
{
    FieldVec4A unk00;
};
class Battle3C6770Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* value0);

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

    virtual s32 func_slot108(Battle3C6770Settings* value0, Battle3C6770Settings* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x120];
    float unk950;
    float unk954;
    u32 unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s8 unk96c;
    u8 unk96d[0x3];
    Battle3C6770Settings unk970;
    Battle3C6770Settings unk9b0;
};
struct Battle3C6770Object6
{
    u8 unk00[0x78];
    Battle3C6770Object7* unk78[1];
};
struct Battle3C6770Object7
{
    float height() const
    {
    return unk698;
    }

    const FieldVec4A& position() const
    {
    return unk60;
    }

    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

/**
 * @brief Create the model.
 * @return The model, or null without memory.
 */
static inline Battle3C6770Object* create_model()
{
    void* memory = (void*)func_00100AC0(0xAC0, 0);

    if (memory != 0)
    {
        memory = (void*)(s32)func_003977D0((Battle3977D0Object*)memory);
    }

    return (Battle3C6770Object*)memory;
}

/**
 * @brief Fill in the settings of a sheet.
 * @param settings Settings to fill in.
 * @param size First vector.
 * @param extent Extent; half of it is stored.
 * @param x First value.
 * @param y Second value; half of it is stored.
 */
static inline void set_sheet(Battle3C6770Settings* settings, const FieldVec4A* size, const FieldVec4A* extent, float x, float y)
{
    settings->unk00 = *size;
    vu0_scale_xyz(&settings->unk10, extent, 0.5f);
    settings->unk30 = x;
    settings->unk34 = y;
    settings->unk34 *= 0.5f;
}

/**
 * @brief Check whether a point is within a distance on the ground, less the radius of an object.
 * @param point The point.
 * @param center Point to measure from.
 * @param limit The distance.
 * @param object The object.
 * @return Whether it is.
 */
static inline bool is_near(const FieldVec4A* point, const FieldVec4A* center, float limit, const Battle3C6770Object7* object)
{
    FieldVec4A offset = *point;
    offset.x -= center->x;
    offset.z -= center->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    float radius = object->unk520;
    distance -= radius;

    if (distance <= limit)
        return true;
    return false;
}

/**
 * @brief Show a shock wave in the color of the element where the laser meets the ground, and hit the enemies near it.
 * @param self Laser.
 * @param point Place on the ground.
 */
void explode_laser_on_ground(BattleGeneralLaser* self, Battle3C6770Object9* point)
{
    u32 color;

    if (self->hit_flash_kind == 0 || self->explodes_on_ground == 0)
    {
        return;
    }

    FieldVec4A center = point->unk00;
    center.y -= 40.0f;

    switch (self->hit_flash_kind & 0xF)
    {
    case 1:
        color = 0x703030FF;
        break;
    case 2:
        color = 0x7040FFFF;
        break;
    case 3:
        color = 0x7020FF40;
        break;
    case 4:
        color = 0x70FFFF30;
        break;
    case 5:
        color = 0x70FF4020;
        break;
    case 6:
        color = 0x70FF30FF;
        break;
    default:
        color = 0x70FFFFFF;
        break;
    }

    Battle3C6770Object* model = create_model();

    if (model != 0)
    {
        model->unk96c = 0x24;
        FieldVec4A model_position = point->unk00;
        model_position.y -= 50.0f;
        model->func_slot20(&model_position);
        model->unk950 = 200.0f;
        model->unk958 = color;
        model->unk954 = (float)((color >> 0x18) & 0xFF);
        model->unk95c = 0;
        model->unk964 = 0;
        model->unk960 = 0;
        model->unk968 = 0;
        model->unk828 = 0;
        model->unk82c = 0;
        Battle3C6770Settings* first_sheet = &model->unk970;
        FieldVec4A size;
        FieldVec4A extent;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1500.0f;
        clear_vector((LibVector4*)&extent);
        extent.x = extent.y = 2000.0f;
        set_sheet(first_sheet, &size, &extent, -400.0f, -250.0f);
        Battle3C6770Settings* second_sheet = &model->unk9b0;
        size.x = size.y = 500.0f;
        extent.x = extent.y = 1000.0f;
        set_sheet(second_sheet, &size, &extent, -400.0f, -250.0f);
        bool added = false;

        if (model->func_slot108(second_sheet, first_sheet) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 2);

            if (slot >= 0)
            {
                added = true;
                model->unk820 = 2;
                model->unk824 = slot;
            }
        }

        if (!added)
        {
            model->func_slot10();
            func_00121FE0(0);
        }
    }

    u8 owner_side = battle_get_side((BattleActor*)self->unk338, (BattleActor*)self->unk338);
    Battle3C6770Object6* actor_list = (Battle3C6770Object6*)g_battle->app->characters;

    for (s32 i = 0; i < 11; i++)
    {
        Battle3C6770Object7* actor = actor_list->unk78[i];

        if (actor != 0 && owner_side != battle_get_side((BattleActor*)actor, (BattleActor*)self->unk338) && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor) && !is_actor_invincible((BattleActor*)actor))
        {
            if (is_near(&actor->position(), &center, 350.0f, actor))
            {
                FieldVec4A actor_position = actor->position();
                FieldVec4A hit_position = actor_position;
                float height;
                float offset_x;
                float offset_z;
                float actor_radius;
                float inverse;
                float reach;
                height = 0.5f * actor->height();
                hit_position.y -= height;
                offset_x = center.x - hit_position.x;
                offset_z = center.z - hit_position.z;
                inverse = ee_rsqrt(1.0f, offset_x * offset_x + offset_z * offset_z);
                actor_radius = actor->unk520;
                reach = 1.15f * actor_radius;
                offset_x *= inverse;
                offset_z *= inverse;
                hit_position.x += offset_x * reach;
                hit_position.z += offset_z * reach;
                ((BattleActor*)self->unk338)->unk542_bits.silent_hit = 1;
                ((BattleActor*)self->unk338)->unk5c8 = 0xFF;
                ((BattleActor*)self->unk338)->unk541_bits.touches_ground = 1;
                BattleActor* owner = (BattleActor*)self->unk338;
                owner->knockback_forward = 30.0f;
                owner->knockback_up = 20.0f;
                battle_apply_attack_hit((BattleActor*)self->unk338, actor, &hit_position, self->attack_kind, self->attack_index, &center, 0x9A, 0, 0);
                ((BattleActor*)self->unk338)->unk542_bits.silent_hit = 0;
                ((BattleActor*)self->unk338)->unk541_bits.touches_ground = 0;
            }
        }
    }
}

struct Battle3C6D60Object
{
    u8 unk00[0x18];
    Battle3C6D60Object16* unk18;
    u8 unk1c[0x44];
    float unk60;
    u8 unk64[0x4];
    Battle3C6D60Object17* unk68;
};
struct Battle3C6D60Object17
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
};
class Battle3C6D60Object5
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

    virtual void func_slot60(void* value0, void* value1);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[8];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4;
    u8 unke5[0xB];
    u8 unkf0[88];
    float unk148[11];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x14];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 phase;
    u8 unk1ad[0x23];
    s32 unk1d0;
    float unk1d4;
    u8 unk1d8[0x5];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[16];
    FieldVec4A unk230;
    Battle3C6D60Object11* unk240;
    Battle3C6D60Object8* unk244;
    Battle3C6D60Object18* unk248;
    Battle3C6D60Object19* unk24c;
    Battle3C6D60Object13* unk250;
    Battle3C6D60Object12* unk254;
    float unk258;
    u8 unk25c[0x8];
    float unk264;
    float unk268;
    float unk26c;
    s32 unk270;
    u8 unk274;
    u8 unk275;
    u8 unk276;
    u8 unk277;
    u8 unk278;
    s8 unk279;

    const FieldVec4A& get_position() const
    {
    return unk60;
    }
};
class Battle3C6D60Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};
class Battle3C6D60Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x81C];
    Battle3C6D60Object3 unk820;
    u8 unk83c[0xE4];
    void* unk920;

    inline u8 get_alpha(u8 channel) const;
};
struct Battle3C6D60Object19
{
    u8 unk00[0x634];
    Battle3C6D60Object9* unk634;
};
struct Battle3C6D60Object2
{
    u8 unk00[0x18];
    float unk18;
};
struct Battle3C6D60Object9
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x10];
    u8 unk1c;

    /** @brief Return the packet's data, which starts at the next 128-byte line when the kind is zero. */
    Battle3C6D60Object2* get_data() const
    {
    if (unk08 == 0)
    {
        return 0;
    }

    if (unk1c != 0)
    {
        return (Battle3C6D60Object2*)(unk08 + 0x10);
    }

    return (Battle3C6D60Object2*)(((unk08 + 0x7F) & ~0x7F) + 0x10);
    }
};
struct Battle3C6D60Object11
{
    u8 unk00[0x22C];
    float unk22c;
};
class Battle3C6D60Object13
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;

    void get_position(FieldVec4A* position) const
    {
    position->x = unk9c;
    position->y = unkac;
    position->z = unkbc;
    position->w = 1.0f;
    }
};
struct Battle3C6D60Object16
{
    u8 unk00[0x6C];
    Battle3C6D60Object20* unk6c;
    Battle3C6D60Object6* unk70;
};
struct Battle3C6D60Object20
{
    u8 unk00[0x78];
    BattleStage* unk78;
};
class Battle3C6D60Object12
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;

    void get_position(FieldVec4A* position) const
    {
    position->x = unk9c;
    position->y = unkac;
    position->z = unkbc;
    position->w = 1.0f;
    }
};
struct Battle3C6D60Object6
{
    u8 unk00[0x78];
    Battle3C6D60Object7* unk78[1];
};
struct Battle3C6D60Object7
{
    u8 unk00[0x290];
    void* unk290;
};
struct Battle3C6D60Object15
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};
class Battle3C6D60Object18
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

    virtual void func_slot5C(void* value0, s32 value1);
};
struct Battle3C6D60Object21
{
    FieldVec4A unk00;
};
struct Battle3C6D60Object14
{
    Battle3C6D60Object21 unk00[2];
};

/** @brief Return one channel's alpha, zero without a sprite. */
inline u8 Battle3C6D60Object8::get_alpha(u8 channel) const
{
    u32 alpha = 0;

    if (unk920 != 0)
    {
        alpha = get_faint_light_channel((Battle3AA650Object*)unk920, channel);
    }

    return alpha;
}

/** @brief Set one channel's alpha when there is a sprite. */
static inline void set_sprite_alpha(Battle3C6D60Object5* self, u8 alpha, u8 channel)
{
    if (self->unk244->unk920 != 0)
    {
        set_faint_light_channels((Battle3AA760Object*)self->unk244->unk920, alpha << 24, channel);
    }
}

/**
 * @brief Take a margin off a value.
 * @param value The value.
 * @param margin The margin.
 * @return The difference.
 */
static inline float lowered(float value, float margin)
{
    return value - margin;
}

/**
 * @brief Add a margin to a value.
 * @param value The value.
 * @param margin The margin.
 * @return The sum.
 */
static inline float raised(float value, float margin)
{
    return margin + value;
}

/**
 * @brief Move the laser forward in steps, test for hits and update the beam, the light and the glow.
 *
 * The laser stops at an actor, a wall, the ground or its greatest range, and then shrinks or fades.
 *
 */
void BattleGeneralLaser::update()
{
    Battle3C6D60Object5* self = (Battle3C6D60Object5*)this;
    Battle3C6D60Object7* hit_object;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        return;
    }

    if (self->unk244 != 0)
    {
        FieldVec4A sound_position = self->unk60;
        self->unk244->func_slot20(&sound_position);
    }

    func_003B3710((Battle3B3710Object4*)self);
    float time = self->unk1a8;
    bool ready = true;

    switch (self->phase)
    {
    case 3:
    {
        bool finished = false;

        if (self->unk276 != 0)
        {
            FieldVec4A scale = self->unk70;
            float length = scale.z - self->unk258 / 85.0f * D_1B6688;

            if (length <= 0.0f)
            {
                length = 0.0f;
                finished = true;
            }

            scale.z = length;
            self->unk70 = scale;
            self->unk24c->unk634->get_data()->unk18 = 90.0f * length;
            float alpha = length * (85.0f * self->unk268);

            if (self->unk240 != 0)
            {
                self->unk240->unk22c = alpha;
            }

            if (self->unk244 != 0)
            {
                set_sprite_alpha(self, (u32)(alpha * (float)(u32)self->unk274), 0x81);
                set_sprite_alpha(self, (u32)(alpha * (float)(u32)self->unk275), 0x82);
            }
        }
        else
        {
            FieldVec4A position = self->unk60;
            position.y = 10000.0f;
            self->unk60 = position;
            float step = 0.16666667f * D_1B6688;

            if (self->unk240 != 0)
            {
                float alpha = self->unk240->unk22c - step;

                if (alpha <= 0.0f)
                {
                    alpha = 0.0f;
                }
                else
                {
                    ready = false;
                }

                self->unk240->unk22c = alpha;
            }

            bool gone = true;

            if (self->unk244 != 0)
            {
                u8 first_alpha = self->unk244->get_alpha(0x81);
                u8 first_step = (u32)(step * (float)(u32)self->unk274);
                u8 first;

                if (first_alpha >= first_step)
                {
                    first = first_alpha - first_step;
                }
                else
                {
                    first = 0;
                }

                set_sprite_alpha(self, first, 0x81);
                u8 second_alpha = self->unk244->get_alpha(0x82);
                u8 second_step = (u32)(step * (float)(u32)self->unk275);
                u8 second;

                if (second_alpha >= second_step)
                {
                    second = second_alpha - second_step;
                }
                else
                {
                    second = 0;
                }

                set_sprite_alpha(self, second, 0x82);

                if (first == 0 && second == 0)
                {
                    self->unk244->unk820.func_slot0C();
                    self->unk244 = 0;
                    gone = true;
                }
            }

            if (ready && gone)
            {
                finished = true;
            }
        }

        if (finished)
        {
            self->func_slot5C();
        }

        break;
    }
    case 1:
    case 2:
    {
        float alpha = 1.0f - 0.16666667f * time;

        if (alpha <= 0.0f)
        {
            self->unk1dd = 1;
            self->func_slot5C();
            break;
        }

        FieldVec4A color;
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = alpha;
        battle_effect_body_set_color((Battle270810Object6*)self, &color);

        if (self->unk240 != 0)
        {
            self->unk240->unk22c = alpha;
        }

        if (self->unk244 != 0)
        {
            set_sprite_alpha(self, (u32)(alpha * (float)(u32)self->unk274), 0x81);
            set_sprite_alpha(self, (u32)(alpha * (float)(u32)self->unk275), 0x82);
        }

        if (self->phase == 2 || alpha <= 0.5f)
        {
            ready = false;
        }
    }
    case 0:
    {
        if (g_battle->status->phase >= 6)
        {
            self->phase = 3;
            self->unk1dd = 1;
            break;
        }

        FieldVec4A position;
        FieldVec4A next;

        if (self->unk277 == 0)
        {
            if (self->unk250->unk61 == 0)
            {
                self->unk250->func_slot60();
            }

            self->unk250->get_position(&position);
        }

        s32 steps = self->unk270;
        float step = self->unk258 * D_1B6688 / steps;

        for (s32 i = 0; i < steps; i++)
        {
            vu0_load_points_and_step(&self->unk60, self->unkf0, step, &position);
            vu0_move_points_vf1_vf4(&next, &position);
            u8 follows = true;

            if (self->unk277)
            {
                follows = false;
            }

            s32 hit = -1;

            if (ready && !self->unk1dd)
            {
                if (self->unk277 == 0)
                {
                    BattleStage* field = g_battle->app->stage_holder->stage;
                    float left = lowered(field->unk1b4, 1200.0f);
                    float right = raised(field->unk1b8, 1200.0f);
                    float front = lowered(field->unk1bc, 1200.0f);
                    float back = raised(field->unk1c0, 1200.0f);

                    if (left < position.x && position.x < right && !(position.y < -2000.0f) && front < position.z && position.z < back)
                    {
                        FieldVec4A tip;
                        LibVector4 hits[2];

                        if (self->unk254->unk61 == 0)
                        {
                            self->unk254->func_slot60();
                        }

                        const Battle3C6D60Object12* end = self->unk254;
                        tip.x = end->unk9c;
                        tip.y = end->unkac;
                        tip.z = end->unkbc;
                        BattleState* game = g_battle;
                        tip.w = 1.0f;
                        g_ground_test_radius = self->unk26c;
                        g_shape_test_mask = 1;
                        g_second_shape_test_mask = 1;
                        void* owner = self->unk178;
                        Battle3C6D60Object6* actor_list = (Battle3C6D60Object6*)game->app->characters;
                        u8 side = battle_get_side(self->unk174, owner);

                        for (s32 index = 0; index < 11; index++)
                        {
                            Battle3C6D60Object7* actor = actor_list->unk78[index];

                            if (actor != 0 && side == battle_get_side((BattleActor*)actor, self->unk178) && !battle_actor_is_down((BattleActor*)actor) &&
                                !is_out_of_battle((const BattleObjectB84*)actor) && self->unk148[index] <= 0.0f &&
                                func_0045BD20(actor->unk290, &position, &tip))
                            {
                                s32 nearest = find_nearest_point(&position, hits, func_0045DCC0(hits), 0);
                                hit_object = actor;
                                hit = 0;
                                self->unk230 = *(FieldVec4A*)&hits[nearest];
                                self->unk148[index] = self->unk190;
                                break;
                            }
                        }

                        g_ground_test_radius = 0.0f;
                    }
                    else
                    {
                        hit = 3;
                    }
                }
                else
                {
                    Battle3C6D60Object15 query;
                    query.unk0c = 1;
                    query.unk0f = 1;
                    query.unk11 = 4;
                    query.unk00 = (s32)&next;
                    query.unk04 = (s32)&self->unk230;
                    query.unk08 = (s32)&hit_object;
                    query.unk0d = 0;
                    query.unk0e = 0;
                    hit = find_effect_hit((Battle3B5210Object*)self->unkd0, &query);
                    position = self->unk230;
                }
            }

            bool stopped = false;

            if (hit == 0)
            {
                battle_apply_attack_hit(self->unk178, hit_object, &self->unk230, self->unk198, self->unk19c, &next, (s32)(self->unk1d4 * self->unk1d0), 0, 0);
                show_hit_flash((Battle3B3DF0Object*)self->unkd0, &self->unk230);

                if (self->unk278 == 0)
                {
                    stopped = true;
                    self->phase = 3;
                }
            }
            else if (hit == 3)
            {
                self->phase = 3;
                stopped = true;
            }
            else if (i == steps - 1)
            {
                if (!(time < self->unke0))
                {
                    if (self->unkd8 == 0)
                    {
                        show_hit_flash((Battle3B3DF0Object*)self->unkd0, &position);
                        explode_laser_on_ground((BattleGeneralLaser*)self, (Battle3C6770Object9*)&position);
                        stopped = true;
                        self->phase = 3;
                    }
                    else if (self->phase == 0)
                    {
                        self->phase = 1;
                        time = 0.0f;
                        set_model_render_mode((Battle270480Object4*)self, (u8)2);
                    }
                }
                else if (g_battle->ground_y <= next.y)
                {
                    float ground = get_ground_height(&next);

                    if (!(next.y < ground))
                    {
                        self->unk230 = next;
                        self->unk230.y = ground;
                        show_hit_flash((Battle3B3DF0Object*)self->unkd0, &self->unk230);
                        explode_laser_on_ground((BattleGeneralLaser*)self, (Battle3C6770Object9*)&self->unk230);

                        if (follows)
                        {
                            self->func_slot60(&next, &self->unk230);
                        }

                        self->phase = 3;
                        stopped = true;
                    }
                }
            }

            if (!stopped)
            {
                self->unk60 = next;

                if (self->unk276 != 0)
                {
                    float reach = 85.0f + vector_distance(self->unk220, &next);
                    reach = ee_min(reach, self->unk264);
                    float length = 0.011764706f * reach;
                    FieldVec4A scale;
                    scale.x = 1.0f;
                    scale.y = 1.0f;
                    scale.z = length;
                    scale.w = 1.0f;
                    self->unk70 = scale;
                    self->unk24c->unk634->get_data()->unk18 = 90.0f * length;
                }
            }
            else
            {
                self->unk1dd = 1;
                self->unk279 = 0;
                break;
            }
        }

        break;
    }
    default:
        self->unk1dd = 1;
        self->func_slot5C();
        break;
    }

    if (self->unk248 != 0)
    {
        FieldVec4A position = self->get_position();
        s32 frames = D_1B6688;
        self->unk248->func_slot5C(&position, ee_movn(frames, 1, frames <= 0));
    }

    time += D_1B6688;
    self->unk1a8 = time;
}

struct Battle3C7BF0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x68];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4[0xC];
    u8 unkf0[234];
    s8 unk1da;
    u8 unk1db[0x45];
    FieldVec4A unk220;
    u8 unk230[16];
    s32 unk240;
    u8 unk244[0x14];
    float unk258;
    float unk25c;
    float unk260;
    u8 unk264[0x13];
    s8 unk277;
};

/**
 * @brief Load the laser and find out how long it flies before it meets the ground or a wall.
 * @param self Laser.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero. With one the laser keeps the start position it was given.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 func_003C7BF0(Battle3C7BF0Object* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    if (shape_data != 0)
    {
        self->unk277 = 1;
    }

    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    float distance = cast_battle_ray(&self->unk60, self->unkf0, self->unk230, 0, 0, 1, self->unk25c, self->unk260);

    if (!(distance < 0.0f))
    {
        self->unke0 = distance / self->unk258;
        self->unkd8 = 0;
    }
    else
    {
        self->unke0 = self->unk25c / self->unk258;
        self->unkd8 = 1;
    }

    self->unk240 = func_004737E0(self->unk50, D_3E4C50);
    self->unk220 = self->unk60;
    self->unk1da = 1;
    return 1;
}

struct Battle3C7CE0ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C7CE0Object : public Battle3C7CE0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Release the glow of the laser. */
BattleGeneralLaser::~BattleGeneralLaser()
{
    s32 glow_model = (s32)glow;

    if (glow_model != 0)
    {
        ((Battle3C7CE0Object*)(glow_model + 0x820))->func_slot0C();
        glow = 0;
    }
}

struct Battle3C7DA0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0xC0];
    s8 unk1ac;
    u8 unk1ad[0x93];
    s32 unk240;
    s32 unk244;
    s32 unk248;
    s32 unk24c;
    s32 unk250;
    s32 unk254;
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
    s8 unk277;
    s8 unk278;
    s8 unk279;
};

/**
 * @brief Create a laser with the default speed, length and hit settings.
 * @param self Laser to set up.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C7DA0(Battle3C7DA0Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_1700F0;
    self->unke8 = (s32)D_170110;
    self->unk1ac = 0;
    self->unk240 = 0;
    self->unk244 = 0;
    self->unk248 = 0;
    self->unk24c = 0;
    self->unk250 = 0;
    self->unk254 = 0;
    self->unk258 = 50.0f;
    self->unk25c = 2000.0f;
    self->unk260 = 100.0f;
    self->unk264 = 400.0f;
    self->unk268 = 0x3B23D70A;
    self->unk26c = 10.0f;
    self->unk270 = 1;
    self->unk276 = 0;
    self->unk277 = 0;
    self->unk278 = 0;
    self->unk279 = 0;
    return self;
}
