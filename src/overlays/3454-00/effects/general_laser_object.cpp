class BattleFaintLightModelEntry;

#include "overlays/3454-00/effects/general_laser_object.h"
#include "align.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_sounds.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/Init.h"

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle3C6240Object2;
struct Battle3C6770Object7;
struct Battle3C6D60Object11;
class Battle3C6D60Object12;
class Battle3C6D60Object13;
class Battle3C6D60Object18;
struct Battle3C6D60Object19;
class Battle3C6D60Object8;
struct Battle3C6D60Object9;

extern u8 D_1700F0[];
extern u8 D_170110[];
extern const char g_box01_text_2[];
extern const char g_dummy_front_text[];
extern const char g_dummy_rear_text[];
extern const char g_light00_text_2[];

/**
 * @brief Find an empty place in a sound list. Sounds that have ended still count.
 * @param sounds The list, or null.
 * @param count Number of places.
 * @return The place, or -1.
 */
static inline s32 find_empty_sound_slot(const s32* sounds, const s32& count)
{
    if (sounds != 0)
    {
        s32 slot_count = count;

        for (s32 i = 0; i < slot_count; i++)
        {
            if (sounds[i] < 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/** @brief Start a wave with a sound at every interval, and release the effect after the last one. */
void BattleWaveRings::update()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= BATTLE_PHASE_FADED_OUT)
    {
        return;
    }

    timer += g_frame_ticks;

    if (timer >= interval)
    {
        timer -= interval;
        BattleMultiWaveModel* waves = model;

        if (waves != 0)
        {
            s32 wave = find_idle_wave(waves);

            if (wave >= 0)
            {
                clear_wave(waves, wave);
                BattleWaveRing* rings = waves->reset_wave_ring(wave);
                rings[0].velocity = circles[0].velocity;
                rings[0].acceleration = circles[0].acceleration;
                rings[0].alpha_speed = circles[0].alpha_speed;
                rings[0].alpha_acceleration = circles[0].alpha_acceleration;
                rings[0].radius = circles[0].radius;
                rings[0].height = circles[0].height;
                rings[0].color = circles[0].color;
                rings[1].velocity = circles[1].velocity;
                rings[1].acceleration = circles[1].acceleration;
                rings[1].alpha_speed = circles[1].alpha_speed;
                rings[1].alpha_acceleration = circles[1].alpha_acceleration;
                rings[1].radius = circles[1].radius;
                rings[1].height = circles[1].height;
                rings[1].color = circles[1].color;
                run_wave(waves, wave);
            }

            s32 sound_index = find_empty_sound_slot(sound_handles, sound_count);

            if (sound_index >= 0)
            {
                s32 sound = resident_sound_play_at(g_sound, SOUND_WAVE_RING, waves, 0, 0, 0x7F, 0);

                if (sound_handles != 0)
                {
                    sound_handles[sound_index] = sound;
                }
            }
        }

        started_count++;

        if (started_count >= wave_count)
        {
            waves->ends_when_idle = 1;
            model = 0;
            release();
        }
    }
}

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
    s32* unk1c;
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

struct Battle3C6240Object2
{
    u8 unk00[0x290];
    s32 unk290;
    s32 unk294;
};

/**
 * @brief Create the ring model from the settings and make room for the sounds.
 * @param self Wave ring emitter.
 * @return One if the model was created.
 */
s32 start_wave_rings(Battle3C6240Object4* self)
{
    BattleIndexedData resources;
    LibChunkData image_file;
    Battle3C6240Object* model = (Battle3C6240Object*)operator new(0xA60, 0);

    if (model != 0)
    {
        model = (Battle3C6240Object*)func_003A1AD0((BattleEffectBody*)model);
    }

    if (model != 0)
    {
        model->unka54 = self->unk100;
        bool is_added = 0;

        if (((BattleMultiWaveModel*)model)->allocate_waves(self->unk101) != 0)
        {
            model->func_slot20(self->unk30);
            model->unk910 = self->unk40;
            model->unk938 = 2;
            model->unk828 = 0;
            model->unk82c = 0;
            model->unk924 = g_battle->app->effect_textures->model->texture;
            set_indexed_data(&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);
            ((LibChunkData*)&image_file)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry(&resources, 3));
            Battle3C6240Object2* image_entry = ((Battle3C6240Object2*)image_file.data);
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
                s32 slot = g_battle->app->effects->add(model, 0, 2);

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
    self->unk1c = (s32*)operator new[](ring_count * 4, 0);

    if (self->unk1c != 0)
    {
        s32 index = 0;

        while (index < ring_count)
        {
            self->unk1c[index] = -1;
            index++;
        }

        self->unk20 = ring_count;
    }

    return 1;
}

/** @brief Stop the sounds and destroy the effect. */
BattleWaveRings::~BattleWaveRings()
{
}

/** @brief Start with three waves of 16 segments and without a model. */
BattleWaveRings::BattleWaveRings()
{
    model = 0;
    timer = 0.0f;
    started_count = 0;
    segment_count = 16;
    wave_count = 3;
}

/**
 * @brief Begin to fade the laser out.
 */
void BattleGeneralLaser::func_003C66D0()
{
    set_model_render_mode(2);
    state = 2;
}

/** @brief Look up the nodes of the beam and of its two ends in the model. */
void BattleGeneralLaser::on_model_created()
{
    void* nodes = model;
    beam_node = (void*)lib_find_renderable_entry((LibEntryManager*)nodes, g_box01_text_2);
    front_node = lib_find_named_entry((LibEntryManager*)nodes, g_dummy_front_text);
    rear_node = lib_find_named_entry((LibEntryManager*)nodes, g_dummy_rear_text);
}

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

    virtual s32 func_slot108(BattleWaveMotion* value0, BattleWaveMotion* value1);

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
    BattleWaveMotion unk970;
    BattleWaveMotion unk9b0;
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
    void* memory = new (0) BattleShockWaveModel;

    return (Battle3C6770Object*)memory;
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
 * @param point Place on the ground.
 */
void BattleGeneralLaser::explode_laser_on_ground(FieldVec4A* point)
{
    u32 color;

    if (hit_flash_kind == HIT_FLASH_NONE || explodes_on_ground == 0)
    {
        return;
    }

    FieldVec4A center = (*point);
    center.y -= 40.0f;

    switch (hit_flash_kind & 0xF)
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
        FieldVec4A model_position = (*point);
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
        BattleWaveMotion* first_sheet = &model->unk970;
        FieldVec4A size;
        FieldVec4A extent;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1500.0f;
        clear_vector((LibVector4*)&extent);
        extent.x = extent.y = 2000.0f;
        first_sheet->set(size, extent, -400.0f, -250.0f);
        BattleWaveMotion* second_sheet = &model->unk9b0;
        size.x = size.y = 500.0f;
        extent.x = extent.y = 1000.0f;
        second_sheet->set(size, extent, -400.0f, -250.0f);
        bool added = false;

        if (model->func_slot108(second_sheet, first_sheet) != 0)
        {
            s32 slot = g_battle->app->effects->add(model, 0, 2);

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
            FlushCache(0);
        }
    }

    u8 owner_side = battle_get_side(attacker, attacker);
    BattleCharacterManager* actor_list = (BattleCharacterManager*)g_battle->app->characters;

    for (s32 i = 0; i < 11; i++)
    {
        Battle3C6770Object7* actor = (Battle3C6770Object7*)actor_list->actors[i];

        if (actor != 0 && owner_side != battle_get_side((BattleActor*)actor, attacker) && !((BattleActor*)actor)->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)actor) && !((BattleActor*)actor)->is_actor_invincible())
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
                attacker->overrides_down_chance = 1;
                attacker->down_chance = 0xFF;
                attacker->overrides_knockback = 1;
                BattleActor* owner = attacker;
                owner->knockback_forward = 30.0f;
                owner->knockback_up = 20.0f;
                battle_apply_attack_hit(attacker, actor, &hit_position, attack_kind, attack_index, &center, 0x9A, 0, 0);
                attacker->overrides_down_chance = 0;
                attacker->overrides_knockback = 0;
            }
        }
    }
}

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
    BattleFaintLightModelEntry* unk920;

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

    return (Battle3C6D60Object2*)(align_128(unk08) + 0x10);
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

/** @brief Return one channel's alpha, zero without a sprite. */
inline u8 Battle3C6D60Object8::get_alpha(u8 channel) const
{
    u32 alpha = 0;

    if (unk920 != 0)
    {
        alpha = unk920->get_faint_light_channel(channel);
    }

    return alpha;
}

/** @brief Set one channel's alpha when there is a sprite. */
static inline void set_sprite_alpha(Battle3C6D60Object5* self, u8 alpha, u8 channel)
{
    if (self->unk244->unk920 != 0)
    {
        self->unk244->unk920->set_faint_light_channels(alpha << 24, channel);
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
    BattleActor* hit_object;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        return;
    }

    if (self->unk244 != 0)
    {
        FieldVec4A sound_position = self->unk60;
        self->unk244->func_slot20(&sound_position);
    }

    BattleModelEffect::update();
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
            float length = scale.z - self->unk258 / 85.0f * g_frame_ticks;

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
            float step = 0.16666667f * g_frame_ticks;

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
        battle_effect_body_set_color((BattleModelObject*)self, &color);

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
        float step = self->unk258 * g_frame_ticks / steps;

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
                    float left = lowered(field->min_x, 1200.0f);
                    float right = raised(field->max_x, 1200.0f);
                    float front = lowered(field->min_z, 1200.0f);
                    float back = raised(field->max_z, 1200.0f);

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
                        BattleCharacterManager* actor_list = (BattleCharacterManager*)game->app->characters;
                        u8 side = battle_get_side(self->unk174, owner);

                        for (s32 index = 0; index < 11; index++)
                        {
                            BattleActor* actor = (BattleActor*)actor_list->actors[index];

                            if (actor != 0 && side == battle_get_side((BattleActor*)actor, self->unk178) && !actor->is_down() &&
                                !is_out_of_battle((const BattleObjectB84*)actor) && self->unk148[index] <= 0.0f &&
                                collision_hits_segment(actor->body_shape, &position, &tip))
                            {
                                s32 nearest = find_nearest_point(&position, hits, shape_hit_contact_points(hits), 0);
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
                    BattleHitQuery query;
                    query.hits_actors = 1;
                    query.hits_target_side = 1;
                    query.shape_mask = FIRST_HIT_SHAPE;
                    query.position = &next;
                    query.contact = &self->unk230;
                    query.actor = &hit_object;
                    query.hits_objects = 0;
                    query.hits_ground = 0;
                    hit = ((BattleEffectOwner*)self->unkd0)->find_effect_hit(&query);
                    position = self->unk230;
                }
            }

            bool stopped = false;

            if (hit == 0)
            {
                battle_apply_attack_hit(self->unk178, hit_object, &self->unk230, self->unk198, self->unk19c, &next, (s32)(self->unk1d4 * self->unk1d0), 0, 0);
                ((BattleEffectOwner*)self->unkd0)->show_hit_flash(&self->unk230);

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
                        ((BattleEffectOwner*)self->unkd0)->show_hit_flash(&position);
                        ((BattleGeneralLaser*)self)->explode_laser_on_ground((FieldVec4A*)&position);
                        stopped = true;
                        self->phase = 3;
                    }
                    else if (self->phase == 0)
                    {
                        self->phase = 1;
                        time = 0.0f;
                        ((BattleModelObject*)self)->set_model_render_mode((u8)2);
                    }
                }
                else if (g_battle->ground_y <= next.y)
                {
                    float ground = get_ground_height(&next);

                    if (!(next.y < ground))
                    {
                        self->unk230 = next;
                        self->unk230.y = ground;
                        ((BattleEffectOwner*)self->unkd0)->show_hit_flash(&self->unk230);
                        ((BattleGeneralLaser*)self)->explode_laser_on_ground((FieldVec4A*)&self->unk230);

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
        s32 frames = g_frame_ticks;
        self->unk248->func_slot5C(&position, ee_movn(frames, 1, frames <= 0));
    }

    time += g_frame_ticks;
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

    if (!(((BattleModelEffect*)self)->BattleModelEffect::load(model_data, shape_data, owns_shape_data) & 0xFF))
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

    self->unk240 = (s32)((LibScene*)self->unk50)->lib_find_light_entry(g_light00_text_2);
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
