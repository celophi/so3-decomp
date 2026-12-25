#include "overlays/3454-00/enemies/slime.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

class BattleEnemyActor;
struct BattlePartSet;

struct Battle34E280Object7;

extern FieldVec4A D_3E1AA0[];
extern u8 D_3E1AB0[];
extern float D_3E1AF8[];
extern u8 D_3E1B10[];
extern u8 D_3E3E60[];

class Battle34E280Object2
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(void* value0);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle34E280Object7* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x78];
    float unk2a8;
    u8 unk2ac[0x9];
    s8 unk2b5;
    u8 unk2b6[0x3];
    s8 unk2b9;
    u8 unk2ba[0x6];
    s32 unk2c0;
};

struct Battle34E280Object7
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xB34];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[8924];
    s32 unk2f9c;
};

class Battle34E280Object3
{
public:
    u8 unk00[0x18];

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
};

class Battle34E280Object4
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
};

struct Battle34E280Object5
{
    s32 unk00;
    s32 unk04;
};

struct Battle34E280Object6
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle34E280Object8
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
    u8 unk30[0x10];
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Shoot one ball out of the slime in a level direction, with a tail line.
 * @param self Enemy that acts.
 * @param angle Direction to shoot in.
 * @param action Action that the hit counts for.
 */
void shoot_slime_ball(Battle34E280Object7* self, float angle, s32 action)
{
    bool has_failed;
    void* records;
    Battle34E280Object5* record;
    s32 shape_data;
    FieldVec4A start;
    FieldVec4A direction;
    Battle34E280Object8 tail_settings;

    if (g_battle->status->phase <= 4)
    {
        Battle34E280Object2* ball = (Battle34E280Object2*)new (0) BattleGeneralFlightModel;

        if (ball != 0)
        {
            ball->unk174 = self->unkb88;
            ball->unk178 = self;
            ((Battle34E280Object3*)&ball->unkd0)->func_slot2C();
            ball->unk198 = 1;
            ball->unk19c = action;
            ball->unk220 = D_3E1AA0[0];
            set_flight_homing((Battle3C9A30Object*)&ball->unk220, 0, 0, 0.0f);
            ball->unk2b5 = 1;
            ball->unkd8 = 1;
            ball->unkdc = 300.0f;
            set_hit_flash((Battle3B4160Object*)&ball->unkd0, 0, 0);
            Battle34E280Object4* node = (Battle34E280Object4*)func_00473390(self->unk50, D_3E3E60);

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            start.x = node->unk9c;
            start.y = node->unkac;
            start.z = node->unkbc;
            start.w = 1.0f;
            func_004CC2D0(angle, &direction);
            records = self->unkcc0;
            direction.x = direction.w;
            direction.y = 0.0f;
            direction.w = 1.0f;
            ball->unk60 = start;
            ball->unkf0 = direction;
            ball->unk1e2 = 0;
            record = (Battle34E280Object5*)((s32)D_3E1B10 + self->unk2f9c * 8);
            shape_data = battle_get_indexed_entry((BattleIndexedData*)records, record->unk04);
            s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, record->unk04 + 1) - shape_data);
            has_failed = 1;

            if (copied_shape_data != 0 && ball->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, record->unk00), copied_shape_data, 1) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), ball, 1, 2);

                if (slot >= 0)
                {
                    ball->unk1da = 1;
                    ball->unkd0 = 2;
                    ball->unkd4 = slot;
                    s32 variant = self->unk2f9c;

                    Battle34E280Object6* tail_color = &((Battle34E280Object6*)D_3E1AB0)[variant];
                    float red = tail_color->unk00;
                    tail_settings.unk10 = red;
                    tail_settings.unk00 = red;
                    float green = tail_color->unk04;
                    tail_settings.unk14 = green;
                    tail_settings.unk04 = green;
                    float blue = tail_color->unk08;
                    tail_settings.unk0c = 96.0f;
                    tail_settings.unk18 = blue;
                    tail_settings.unk20 = 25.0f;
                    tail_settings.unk08 = blue;
                    tail_settings.unk24 = 4.0f;
                    tail_settings.unk28 = 4;
                    tail_settings.unk2c = 1;
                    tail_settings.unk1c = 0;
                    has_failed = 0;
                    ball->func_slot70(&tail_settings);
                    ball->unk2a8 = 30.0f;
                    ball->unk2b9 = 1;
                }
            }

            if (has_failed)
            {
                ball->func_slot10();
                func_00121FE0(0);
            }
        }
    }
}

/** @brief Run skill 1: shoot a ring of 16 balls. Only the first kind of slime does this. */
void BattleSlimeActor::update_skill_1()
{
    if (g_battle->status->phase > 4 || has_burst == 0)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[18]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            float angle = 0.0f;
            s32 i = 0;
            action_step++;

            do
            {
                shoot_slime_ball((Battle34E280Object7*)this, angle, 0x12);
                i++;
                angle += 0.3926991f;
            } while (i < 0x10);

            resident_sound_play_at(g_sound, 0x1D9, sound_emitter, 0, 0, 0x7F, -0xFA0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. The second kind of slime changes to a hit motion as soon as it touched someone. */
void BattleSlimeActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (has_burst == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);
            float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);

            if (!(frame < (float)(u32)timing->start_frame))
            {
                float end_frame = (float)(u32)timing->end_frame;

                if (frame <= end_frame)
                {
                    for (s32 i = 0; i < 0xB; i++)
                    {
                        if ((&hit_counts)[i] != 0)
                        {
                            if (action == 0)
                            {
                                set_motion(0x29, 0.0f, 0, 0);
                            }
                            else
                            {
                                set_motion(0x59, 0.0f, 0, 0);
                            }

                            action_step++;
                            break;
                        }
                    }
                }
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle34E880Object2
{
    u8 unk00[0x544];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A4B];
    float unk2f90[1];
};

/** @brief Update the slime and scroll the textures of its three model parts. */
void BattleSlimeActor::update()
{
    Battle34E880Object2* self = (Battle34E880Object2*)this;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            for (s32 i = 0; i < 3; i++)
            {
                Battle326ED0Object* part = (Battle326ED0Object*)find_model_part((BattleEnemyActor*)self, i + 0x100, 0);

                if (part != 0)
                {
                    part->unk2f0 = (s32)self->unk2f90[i];
                    self->unk2f90[i] += g_frame_ticks * D_3E1AF8[i];

                    if (!(self->unk2f90[i] < 128.0f))
                    {
                        self->unk2f90[i] = 0.0f;
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

/** @brief Pick the kind and the variant from the character id, then look up the joints. */
void BattleSlimeActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x21:
        has_burst = 1;
        variant = 0;
        break;
    case 0xFE:
        has_burst = 1;
        variant = 1;
        break;
    case 0xFF:
        has_burst = 1;
        variant = 2;
        break;
    case 0x100:
        has_burst = 1;
        variant = 3;
        break;
    case 0x101:
        has_burst = 1;
        variant = 4;
        break;
    case 0x259:
    case 0x275:
        has_burst = 1;
        variant = 5;
        break;
    case 0x62:
        has_burst = 0;
        variant = 0;
        break;
    case 0x102:
        has_burst = 0;
        variant = 1;
        break;
    case 0x103:
        has_burst = 0;
        variant = 2;
        break;
    case 260:
        has_burst = 0;
        variant = 3;
        break;
    case 0x105:
        has_burst = 0;
        variant = 4;
        break;
    }

    texture_scroll = 0;
    unk2f94 = 0;
    unk2f98 = 0;
    find_model_joints((Battle2A1390Object4*)this);
}
