#include "overlays/3253-00/magic/angel_feather_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle393750Object;

struct Battle393750Object2
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
    u8 unk368[0xE8];
    Battle393750Object* unk460;
};

struct Battle393750Object
{
    u8 unk00[0xA52];
    s8 unka56;
};

/**
 * @brief Stop the particles. On the first call also stop the sounds and let the waves of light run out.
 * @param self Effect to work on.
 */
void fade_out_angel_feather(Battle393750Object2* self)
{
    stop_effect_emitters(self->unk290);

    if (self->unk364 == 0.0f)
    {
        ((BattleEffectOwner*)self->unk290)->BattleEffectOwner::fade_out();
        Battle393750Object* waves = self->unk460;

        if (waves != 0)
        {
            waves->unka56 = 1;
            self->unk460 = 0;
        }
    }

    self->unk364 += g_frame_ticks;
}

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

class Battle393AA0Object;
struct Battle393AA0Object5;
struct Battle39B100Object;

struct Battle3937C0Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x8];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    u8 unk8c[0x8];
    s32 unk94;
};

/**
 * @brief Start one more wave of light around the target, as wide as the target.
 * @param self Effect to work on.
 * TODO: My guess is that the two vectors of a ring are its speed and its acceleration.
 */
void start_angel_feather_wave(BattleAngelFeatherEffect* self)
{
    FieldVec4A speed;
    FieldVec4A acceleration;
    void* waves = self->waves;

    if (waves != 0)
    {
        s32 wave_index = find_free_wave((Battle39FF00Object2*)waves);

        if (wave_index >= 0)
        {
            reset_wave((Battle39FE30Object2*)waves, wave_index);
            reset_wave((Battle39FE30Object2*)waves, wave_index);
            Battle3937C0Object* inner_ring = (Battle3937C0Object*)reset_wave_ring((Battle39FE80Object2*)waves, wave_index);
            Battle3937C0Object* outer_ring = inner_ring;
            outer_ring = (Battle3937C0Object*)((u8*)outer_ring + 0x50);
            float radius = ((BattleActor*)self->target)->radius - 50.0f;
            radius = ee_max(radius, 1.0f);
            inner_ring->unk30 = -100.0f;
            inner_ring->unk34 = -30.0f;
            inner_ring->unk38 = 30.0f + radius;
            inner_ring->unk44 = 0x20808080;
            outer_ring->unk30 = -100.0f;
            outer_ring->unk34 = -30.0f;
            outer_ring->unk38 = radius;
            outer_ring->unk44 = 0x20808080;
            clear_vector((LibVector4*)&speed);
            float start_speed = 500.0f;
            speed.y = start_speed;
            clear_vector((LibVector4*)&acceleration);
            speed.x = start_speed;
            acceleration.x = acceleration.y = 200.0f;
            inner_ring->unk00 = speed;
            inner_ring->unk10 = acceleration;
            outer_ring->unk00 = speed;
            outer_ring->unk10 = acceleration;
            start_wave((Battle39FF50Object3*)waves, wave_index);
        }
    }
}

struct Battle393910Object2
{
    u8 unk00[0xA52];
    s8 unka56;
};

/**
 * @brief Keep the effect at its target and start a wave of light every 8 ticks. It stops with its animation or when the battle is over, and finishes once its
 * particles are gone.
 */
void BattleAngelFeatherEffect::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)this);
    u8 step = state;

    switch (step)
    {
    case 0:
        if (g_battle->status->phase >= 6)
        {
            state = step + 1;
        }
        else
        {
            advance_body_motion(this, 0, 0, 1.0f);

            if (!(timer < 8.0f))
            {
                start_angel_feather_wave(this);
                timer = 0.0f;
            }

            if (!battle_part_is_finished(&part_set))
            {
                FieldVec4A position = ((BattleActor*)this->target)->position;
                Battle3773A0Object* emitter = (Battle3773A0Object*)get_effect_emitter((u8*)&unk290, 0);

                if (emitter != 0)
                {
                    position.y += emitter->unk24;
                }

                this->position = position;
            }
            else
            {
                stop_effect_emitters(&unk290);
                state++;
                Battle393910Object2* waves = (Battle393910Object2*)this->waves;

                if (waves != 0)
                {
                    waves->unka56 = 1;
                    this->waves = 0;
                }
            }
        }

        break;
    case 1:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            is_finished = 1;
        }

        break;
    }

    timer += g_frame_ticks;
}

struct Battle393AA0Object2
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x6B];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[164];
    Battle393AA0Object5* unk334;
    u8 unk338[0x118];
    Battle393AA0Object* unk460;
};

class Battle393AA0Object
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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x119];
    s8 unk949;
};

struct Battle393AA0Object6
{
    u8 unk00[0x1E0];
    s32 unk1e0;
    s32 unk1e4;
};

struct Battle393AA0Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Load the effect, scale it to the size of its target and make the object that draws its waves of light.
 * @param self Object to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_angel_feather(Battle393AA0Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    BattleIndexedData common_files;
    LibChunkData image_table;
    FieldVec4A center;
    FieldVec4A scale;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    self->unkeb = 0;
    get_target_scale((Battle3B5900Object2*)self->unk290, &scale, 2);
    self->unk70 = scale;
    Battle393AA0Object* waves = (Battle393AA0Object*)operator new(0xA60, 91, D_3E92D0);

    if (waves != 0)
    {
        waves = (Battle393AA0Object*)func_0039B6A0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        bool was_added = false;

        if (allocate_waves((Battle3A16D0Object3*)waves, 3) != 0)
        {
            s32 texture = get_effect_texture(g_battle->app->clut_changer);
            set_indexed_data((CachedDescriptorF2520*)&common_files, (BattleIndexedDataBlock*)g_battle->status->common_file);
            (&image_table)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry(&common_files, 3));
            set_effect_texture((Battle39B100Object*)waves, texture, ((Battle393AA0Object6*)image_table.data)->unk1e0,
                               ((Battle393AA0Object6*)image_table.data)->unk1e4, 4);
            center = self->unk334->unk60;
            center.y -= 0.5f * self->unk334->unk698;
            waves->func_slot20(&center);
            waves->unk949 = 1;
            waves->unk828 = 0;
            waves->unk82c = 0;

            if (waves->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, 0, 2);

                if (slot >= 0)
                {
                    was_added = true;
                    waves->unk820 = 2;
                    waves->unk824 = slot;
                    self->unk460 = waves;
                }
            }
        }

        if (!was_added)
        {
            waves->func_slot10();
            waves = 0;
            FlushCache(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (133, D_3E92D0) BattleDebugText, D_3E92F0);
    }

    return 1;
}
#pragma pop

/** @brief Destroy the object. */
BattleAngelFeatherEffect::~BattleAngelFeatherEffect()
{
}
