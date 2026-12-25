#include "overlays/3454-00/effects/common_battle_skill_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;

struct Battle270480Object4;
struct Battle3BEB80Object;
struct Battle3BEDD0Object10;
struct Battle3BEDD0Object14;
struct Battle3BEDD0Object15;
struct Battle3BEDD0Object16;
struct Battle3BEDD0Object17;
struct Battle3BEDD0Object18;
struct Battle3BEDD0Object19;
class Battle3BEDD0Object2;
struct Battle3BEDD0Object3;
struct Battle3BEDD0Object4;
struct Battle3BEDD0Object5;
struct Battle3BEDD0Object6;
struct Battle3BF4A0Object2;
struct Battle3BF890Object2;

s32 func_00100B00(u32 value0, s32 value1);

struct Battle3BEB80Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    u8 unkc8[0x8];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x48];
};

class Battle3BEB80Emitter
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(Battle3BEB80Params* params);

    virtual void func_slot10(Battle3BEB80Params* params);
};

struct Battle3BEB80Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Throw a burst of sparks from the place where the effect ended.
 * @param self Common skill effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void burst_common_skill_sparks(Battle3BEB80Object* self)
{
    Battle3B3DF0Task* task = create_task();

    if (task != 0)
    {
        Battle3BEB80Params params;
        ((Battle3BEB80Emitter*)&task->unk30)->func_slot10(&params);
        params.unk00 = self->unk60;
        params.unk88 = 3;
        params.unk8c = 30.0f;
        params.unk90 = 15.0f;
        params.unk94 = 3;
        params.unk9c = 20.0f;
        params.unk80 = (int)g_battle->app->clut_changer->unk00->unk220;
        clear_vector((LibVector4*)&params.unk10);
        params.unk10.y -= 0.5f;
        params.unka0 = 0x28;
        params.unk20.x = 128.0f;
        params.unk20.y = 128.0f;
        params.unk20.w = 128.0f;
        params.unk20.z = 64.0f;
        params.unka8 = 1.4f;
        params.unk30 = 250.0f;
        params.unk34 = 350.0f;
        params.unk38 = 250.0f;
        params.unkb4 = -100.0f;
        params.unkb8 = -150.0f;
        params.unkd0 = 3;
        params.unke4 = 1.0f;
        params.unkd4 = 1.0f;
        params.unkdc = 30;
        params.unke0 = 1;
        task->unk1c = 1.0f;
        bool has_failed = true;

        if (((Battle3BEB80Emitter*)&task->unk30)->func_slot0C(&params) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, task, 1, 2);

            if (slot >= 0)
            {
                has_failed = false;
                task->unk14 = 2;
                task->unk18 = slot;
            }
        }

        if (has_failed)
        {
            task->func_slot10();
            func_00121FE0(0);
        }
    }
}

struct Battle3BEDD0Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x4];
    Battle3BEDD0Object14* unk18;
    u8 unk1c[0x4C];
    Battle3BEDD0Object15* unk68;
};
struct Battle3BEDD0Object15
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    u8 unk03[0x81];
    void* unk84;
    u8 unk88[0x68];
    s32 unkf0;
};
struct Battle3BEDD0Object9
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    float unkf0;
    u8 unkf4[0x4];
    float unkf8;
    u8 unkfc[0x28];
    Battle3BEDD0Object5* unk124;
    u8 unk128[0x50];
    Battle3BEDD0Object3* unk178;
    u8 unk17c[0x8];
    Battle3BEDD0Object4* unk184;
    s32 unk188;
    u8 unk18c[0x1C];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x2C];
    u8 unk1d9;
    u8 unk1da[0x46];
    Battle3BEDD0Object2* unk220;
};
class Battle3BEDD0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* value0);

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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xFC];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    u8 unk946;
    u8 unk947[0x15];
    float unk95c;
    s32 unk960;
    s32 unk964;
    u8 unk968[0xC];
    s32 unk974;
    float unk978;
};
struct Battle3BEDD0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};
struct Battle3BEDD0Object14
{
    u8 unk00[0x70];
    Battle3BEDD0Object16* unk70;
    u8 unk74[0x40];
    void* unkb4;
    u8 unkb8[0x2C];
    Battle3BEDD0Object17* unke4;
};
struct Battle3BEDD0Object17
{
    Battle3BEDD0Object18* unk00;
};
struct Battle3BEDD0Object18
{
    u8 unk00[0x220];
    s32 unk220;
};
struct Battle3BEDD0Object13
{
    u8 unk00[0x4];
    Battle3BEDD0Object19* unk04;
};
struct Battle3BEDD0Object19
{
    u8 unk00[0x7B0];
    s32 unk7b0;
    s32 unk7b4;
    u8 unk7b8[0x4];
    u8 unk7bc;
};
struct Battle3BEDD0Object16
{
    u8 unk00[0x78];
    Battle3BEDD0Object10* unk78[1];
};
struct Battle3BEDD0Object10
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
};
struct Battle3BEDD0Object20
{
    s32 unk00;
};
struct Battle3BEDD0Object4
{
    Battle3BEDD0Object20 unk00[1];
};
struct Battle3BEDD0Object21
{
    s32 unk00;
};
struct Battle3BEDD0Object11
{
    Battle3BEDD0Object21 unk00[4];
};
struct Battle3BEDD0Object5
{
    Battle3BEDD0Object6* unk00[1];
};
struct Battle3BEDD0Object6
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};
class Battle3BEDD0Object7
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};
class Battle3BEDD0Object8
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};
struct Battle3BEDD0Object12
{
    u8 unk00[0x8];
};

/**
 * @brief Turn a number of frames into seconds.
 * @param frames Number of frames.
 * @return The time in seconds.
 */
static inline float to_seconds(float frames)
{
    return 0.016666668f * frames;
}

/**
 * @brief Let the object fall, give the bonus to an actor that catches it, and end the effect.
 *
 * An actor on the owner's side catches it by standing close. A ring on the ground shrinks as the object comes
 * down.
 *
 */
void BattleCommonSkillEffect::update()
{
    Battle3BEDD0Object9* self = (Battle3BEDD0Object9*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)self);

    switch (self->unk1ac)
    {
    case 0:
        bool is_added;
        Battle3BEDD0Object2* ring = (Battle3BEDD0Object2*)func_00100AC0(0x980, 0);

        if (ring != 0)
        {
            ring = (Battle3BEDD0Object2*)(s32)func_003A4380((Battle3A4380Object*)ring);
        }

        if (ring != 0)
        {
            FieldVec4A ring_position = self->unk178->unk60;
            ring->func_slot20(&ring_position);
            ring->unk974 = 2;
            ring->unk964 = 5;
            ring->unk95c = 140.0f;
            ring->unk960 = 0x1846807B;
            ring->unk978 = 7.0f;
            ring->unk924 = (int)g_battle->app->clut_changer->unk00->unk220;
            Battle3BEDD0Object12 resources;
            set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);
            Battle3BEDD0Object13 image_file;
            func_00456D60(&image_file, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 3));
            Battle3BEDD0Object19* image_entry = image_file.unk04;
            ring->unk93c = image_entry->unk7b0;
            ring->unk940 = image_entry->unk7b4;
            ring->unk946 = image_entry->unk7bc;
            is_added = false;

            if (ring->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                if (slot >= 0)
                {
                    is_added = true;
                    ring->unk820 = 2;
                    ring->unk824 = slot;
                    self->unk220 = ring;
                }
            }

            if (!is_added)
            {
                ring->func_slot10();
                func_00121FE0(0);
            }
        }

        self->unk1ac++;
    case 1:
        float fall_time = self->unk1a8 + D_1B6688;
        self->unk1a8 = fall_time;
        FieldVec4A position = self->unk60;
        position.x += self->unkf0 * D_1B6688;
        position.y += 25.0f * to_seconds(fall_time);
        position.z += self->unkf8 * D_1B6688;
        bool has_ended = false;
        u8 side = battle_get_side((BattleActor*)self->unk178, self->unk178);
        s32 i;
        Battle3BEDD0Object16* actor_list = (Battle3BEDD0Object16*)g_battle->app->characters;

        for (i = 0; i < 0xB; i++)
        {
            Battle3BEDD0Object10* actor = actor_list->unk78[i];

            if (actor != 0 && side == battle_get_side((BattleActor*)actor, self->unk178) && !battle_actor_is_down((BattleActor*)actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor) && battle_point_near_actor((Battle3ACC50Object*)&position, (Battle3ACC50Object2*)actor, 30.0f))
            {
                BattleTrophies* trophies = g_battle->status->trophies;

                if (trophies != 0)
                {
                    count_lucky_star(trophies, (BattleActor*)actor);
                }

                resident_sound_play_at(g_sound, 0xC, actor->unk58, 0, 0, 0x68, 0x898);
                void* results = g_battle->bonus_values;
                func_003F5D70(results, func_003F5D40(results) + 0x780);
                fill_bonus_gauge((BattleActor*)actor, 0, -1);
                resident_sound_play_at(g_sound, 0x1CA, actor->unk58, 0, 0, 0x7F, 0);
                has_ended = true;
            }
        }

        float height = get_ground_height(&position);

        if (!has_ended && !(position.y < height))
        {
            position.y = height;
            has_ended = true;
            s32 sound_index = find_free_sound(self->unk184, self->unk188);

            if (sound_index >= 0)
            {
                s32 sound = resident_sound_play_at(g_sound, 0x1E2, self->unk58, 0, 0, 0x7F, 0);

                if (self->unk184 != 0)
                {
                    self->unk184->unk00[sound_index].unk00 = sound;
                }
            }
        }

        self->unk60 = position;

        if (has_ended)
        {
            reset_parts(self->unk124, self->unk1d9);
            self->unk1ac++;
        }

        Battle3BEDD0Object2* ground_ring = self->unk220;

        if (ground_ring != 0)
        {
            float ratio = 0.002f * (height - position.y);
            ground_ring->func_slot20(&position);
            float alpha = 64.0f - 40.0f * ratio;
            ground_ring->unk95c = 70.0f + 70.0f * ratio;
            ground_ring->unk960 = (u8)alpha << 0x18 | 0x46807B;
        }

        break;
    case 2:
        self->unk1ac++;
        FieldVec4A no_color;
        clear_vector((LibVector4*)&no_color);
        set_model_render_mode((Battle270480Object4*)self, (u8)2);
        battle_effect_body_set_color((Battle270810Object6*)self, &no_color);
        Battle3BEDD0Object2* old_ring = self->unk220;

        if (old_ring != 0)
        {
            ((Battle3BEDD0Object7*)&old_ring->unk820)->func_slot0C();
            self->unk220 = 0;
        }

        if (g_battle->status->phase <= 5)
        {
            burst_common_skill_sparks((Battle3BEB80Object*)self);
        }

        break;
    case 3:
        if (!has_live_particles((Battle3B5CC0Object7*)self->unkd0))
        {
            if (!has_playing_sound(self->unk184, self->unk188))
            {
                ((Battle3BEDD0Object8*)self->unkd0)->func_slot0C();
            }
        }

        break;
    }
}

struct Battle3BF4A0Object3
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3BF4A0Object2* unk184;
    s32 unk188;
};

struct Battle3BF4A0Object2
{
    s32 unk00[2];
};

struct Battle3BF4A0Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Start the object that falls from high above the actor, with a small random drift.
 * @param self Common skill effect.
 * @param actor Actor whose skill it is.
 * @return One if the effect was started.
 */
s32 start_common_skill_effect(Battle3BF4A0Object3* self, BattleActor* actor)
{
    Battle3BF4A0Object5 resources;
    FieldVec4A start_position;
    FieldVec4A drift;
    self->unk174 = actor;
    self->unk178 = actor;
    start_position = actor->position;
    start_position.y -= 500.0f;
    self->unk60 = start_position;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 10), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    self->unk184 = (Battle3BF4A0Object2*)func_00100B00(8, 0);

    if (self->unk184 != 0)
    {
        self->unk184->unk00[0] = -1;
        self->unk184->unk00[1] = -1;
        self->unk188 = 2;
    }

    s32 sound_index = find_free_sound(self->unk184, self->unk188);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x1C9, self->unk58, 0, 0, 0x7F, 0);

        if (self->unk184 != 0)
        {
            self->unk184->unk00[sound_index] = sound;
        }
    }

    clear_vector((LibVector4*)&drift);
    drift.x = 5.0f - 10.0f * func_0010C8E0();
    drift.z = 5.0f - 10.0f * func_0010C8E0();
    self->unkf0 = drift;
    return 1;
}

struct Battle3BF6D0Object
{
    float unk00;
};

struct Battle3BF6D0Object2Base
{
    u8 unk00[0x18];
};

class Battle3BF6D0Object2 : public Battle3BF6D0Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Let the dropped item fall to the ground, play its animation there and end. */
void BattleDroppedItemEffect::update()
{
    BattleDroppedItemEffect* self = this;
    FieldVec4A new_position;
    FieldVec4A direction;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);

        switch (self->state)
        {
        case 0:
            float fall_time = self->timer + g_frame_ticks;
            self->timer = fall_time;
            new_position = self->position;
            direction = self->direction;
            new_position.x += g_frame_ticks * (direction.x * self->toss_speed);
            new_position.y += -10.0f + 60.0f * (0.016666668f * fall_time);
            new_position.z += g_frame_ticks * (direction.z * self->toss_speed);
            Battle3BF6D0Object* lowest_ground = (Battle3BF6D0Object*)&g_battle->ground_y;

            if (!(new_position.y < lowest_ground->unk00))
            {
                float ground_height = get_ground_height(&new_position);

                if (!(new_position.y < ground_height))
                {
                    new_position.y = ground_height;
                    set_motion_repeat(&self->part_set, 0);
                    resident_sound_play_at(g_sound, 0x25D, self->sound_emitter, 0, 0, 0x7F, 0);
                    self->state++;
                }
            }

            self->position = new_position;
            break;
        default:
            if (battle_part_is_finished(&self->part_set))
            {
                resident_sound_play_at(g_sound, 6, self->sound_emitter, 0, 0, 0x7F, 0);
                ((Battle3BF6D0Object2*)&self->unk290)->func_slot0C();
            }

            break;
        }
    }
}

struct Battle3BF890Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x18];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleEnemyActor* unk334;
    BattleEnemyActor* unk338;
    u8 unk33c[0x8];
    Battle3BF890Object2* unk344;
    s32 unk348;
    u8 unk34c[0x56];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    float unk460;
};

struct Battle3BF890Object2
{
    s32 unk00[1];
};

struct Battle3BF890Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Start the item that an enemy drops, thrown in a random direction.
 * @param self Dropped item effect.
 * @param enemy Enemy that drops the item.
 * @return One if the effect was started.
 */
s32 start_dropped_item_effect(Battle3BF890Object3* self, BattleEnemyActor* enemy)
{
    Battle3BF890Object5 resources;
    FieldVec4A start_position;
    FieldVec4A direction;
    FieldVec4A angles;
    self->unk334 = enemy;
    self->unk338 = enemy;
    start_position = enemy->position;
    float height = enemy->height;
    start_position.y -= 0.5f * height;
    self->unk60 = start_position;
    clear_vector((LibVector4*)&direction);
    direction.x = 0.5f - battle_random_fraction();
    direction.z = 0.5f - battle_random_fraction();
    func_004CF5E0(&direction);
    self->unk2b0 = direction;
    self->unk3a2 = 0;
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &direction, 0.0f);
    func_004CE4C0(self->unk90, &angles);
    float enemy_radius = enemy->radius;
    float toss_speed = 0.14285715f * enemy_radius;
    toss_speed = ee_max(toss_speed, 5.0f);
    toss_speed = ee_min(toss_speed, 12.0f);
    self->unk460 = toss_speed * (0.5f + 0.5f * func_0010C8E0());
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_effect((Battle3B31B0Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 8),
                    battle_get_indexed_entry((BattleIndexedData*)&resources, 9), 0, 0) == 0)
    {
        return 0;
    }

    set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (slot >= 0)
    {
        self->unk290 = 2;
        self->unk294 = slot;
    }
    else
    {
        return 0;
    }

    self->unk344 = (Battle3BF890Object2*)func_00100B00(8, 0);

    if (self->unk344 != 0)
    {
        for (s32 i = 0; i < 2; i++)
        {
            self->unk344->unk00[i] = -1;
        }

        self->unk348 = 2;
    }

    return 1;
}
