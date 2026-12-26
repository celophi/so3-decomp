#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel_object.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class BattleTriFunnelFish;
class BattleTriFunnelBall;
class BattleTriFunnelBee;

struct Battle2C03B0Object
{
    u8 unk00[0x240];
    s8 unk240;
};

/**
 * @brief Tell the fish, the ball and the bee to leave, and forget them.
 */
void BattleRogerActor::end_tri_funnel()
{
    Battle2C03B0Object* fish = (Battle2C03B0Object*)tri_funnel_fish.object;

    if (fish != 0)
    {
        bool is_loaded = tri_funnel_fish.is_registered();

        if (is_loaded)
        {
            fish->unk240 = 1;
        }
    }

    BattleTriFunnelBee* ball = (BattleTriFunnelBee*)tri_funnel_ball.object;

    if (ball != 0)
    {
        bool is_loaded2 = tri_funnel_ball.is_registered();

        if (is_loaded2)
        {
            ball->is_ending = 1;
        }
    }

    BattleTriFunnelBee* bee = tri_funnel_bee.object;

    if (bee != 0)
    {
        bool is_loaded3 = tri_funnel_bee.is_registered();

        if (is_loaded3)
        {
            bee->is_ending = 1;
        }
    }

    tri_funnel_fish.clear();
    tri_funnel_ball.clear();
    tri_funnel_bee.clear();
}

struct Battle2C04B0Object11
{
    u8 unk00[0x8];
};

class Battle2C04B0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual s32 func_slot6C(s32 value0);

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

    virtual u8 func_slotC8();

    u8 unk04[0x8C];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[40];
    LibTransform* unk218;
    u8 unk21c[0x354];
    u8 unk570;
    u8 unk571[0x647];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x104];
    s32 unkcc0;
    u8 unkcc4[0xD];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2C04B0Object11 unkda4[1066];
    u8 unk2ef4[0x4];
    Battle2BF720Object9 unk2ef8[10];
    BattleTriFunnelFish* unk2f70;
    s16 unk2f74;
    s16 unk2f76;
    s32 unk2f78;
    BattleTriFunnelBall* unk2f7c;
    s16 unk2f80;
    s16 unk2f82;
    s32 unk2f84;
    BattleTriFunnelBee* unk2f88;
    s16 unk2f8c;
    s16 unk2f8e;
    s32 unk2f90;
    u8 unk2f94[0x50];
    float unk2fe4;
};

/**
 * @brief Update the ability that sends out the fish, the ball and the bee. They stay for 5 to 12 seconds, depending on the level.
 * @param actor Roger.
 */
void update_tri_funnel(void* actor)
{
    float duration;
    BattleTriFunnelFish* fish;
    BattleTriFunnelBall* ball;
    bool has_failed;
    bool has_failed2;
    BattleTriFunnelBee* bee;
    s32 i;
    bool has_failed3;
    BattleEffectManager* manager;
    BattleEffect* old_effect;
    LibTransform* hand_node;
    Battle2C04B0Object8* self = (Battle2C04B0Object8*)actor;
    void* record;
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A rotation;
    FieldVec4A size;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        BattleSequencer* sequencer = self->unkbb8;

        if (sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer, 3);
            self->unkbb8 = 0;
        }

        for (i = 0; i < 10; i++)
        {
            old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = g_battle->app->effects->is_loaded((s32)self->unk2ef8[i].unk06,
                                                         (s32)self->unk2ef8[i].unk04, self->unk2ef8[i].unk08);

                if (is_loaded)
                {
                    old_effect->is_fading = 1;
                    old_effect->fade_rate = 0.035714287f;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        ((BattleRogerActor*)self)->end_tri_funnel();
        ((BattleRogerActor*)self)->stop_roger_skill_effects();
        self->unkcd1 = 1;
        self->unkcda = 0;
        self->func_slot20(((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unkcc0 = 0;
        BattleSequencer* sequencer2 = self->unkbb8;

        if (sequencer2 != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer2, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = battle_start_sequencer(
            self,
            (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]), (s32)0xC));
        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk570 = step + 1;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 58.0f))
        {
            self->unk570++;
            s32 level = self->func_slot6C(0x5C);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
            case 0:
                duration = 0.0f;
                break;
            case 3:
            case 2:
            case 1:
                duration = 300.0f;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                duration = 480.0f;
                break;
            default:
                duration = 720.0f;
                break;
            }

            record = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)];
            hand_node = self->unk218;

            if (hand_node->matrix_ready == 0)
            {
                hand_node->update_transform_matrix();
            }

            position.x = hand_node->transform.m[0][3];
            position.y = hand_node->transform.m[1][3];
            position.z = hand_node->transform.m[2][3];
            position.w = 1.0f;
            rotation = self->unk90;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&forward);
            size.x = 1.5f;
            size.y = 1.5f;
            size.z = 1.5f;
            size.w = 1.0f;
            manager = g_battle->app->effects;
            BattleTriFunnelFish* new_fish = new (0) BattleTriFunnelFish;
            fish = new_fish;

            if (fish != 0)
            {
                fish->set_actors(self, self);
                has_failed = 1;
                s32 index = self->unkcdf;
                fish->set_attack(2, index);
                fish->position = position;
                fish->direction = forward;
                fish->takes_rotation_direction = 0;
                fish->rotation = rotation;
                fish->record = (BattleIndexedData*)record;
                fish->model_scale = size;
                fish->duration = duration;

                if (fish->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)4), 0, 0) & 0xFF)
                {
                    s32 slot = manager->add(fish, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        fish->power_rate = chain_rate;
                        fish->pool = 2;
                        fish->slot = slot;
                        self->unk2f76 = 2;
                        self->unk2f74 = slot;
                        self->unk2f78 = manager->get_serial((s32)2, slot);
                    }
                }

                if (has_failed)
                {
                    fish->destroy();
                    fish = 0;
                    FlushCache(0);
                }
            }

            self->unk2f70 = fish;
            BattleTriFunnelBall* new_ball = new (0) BattleTriFunnelBall;
            ball = new_ball;

            if (ball != 0)
            {
                ball->set_actors(self, self);
                has_failed2 = 1;
                s32 index = self->unkcdf;
                ball->set_attack(2, index);
                ball->position = position;
                ball->base_position = position;
                ball->direction = forward;
                ball->takes_rotation_direction = 0;
                ball->rotation = rotation;
                ball->record = (BattleIndexedData*)record;
                ball->model_scale = size;
                ball->duration = duration;

                if (ball->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)0),
                                      battle_get_indexed_entry((BattleIndexedData*)record, (s32)1), 0, 0) &
                    0xFF)
                {
                    s32 slot2 = manager->add(ball, (s32)1, (s32)2);

                    if (slot2 >= 0)
                    {
                        float chain_rate2 = from_sixteenths(self->func_slotC8());
                        has_failed2 = 0;
                        ball->power_rate = chain_rate2;
                        ball->pool = 2;
                        ball->slot = slot2;
                        self->unk2f82 = 2;
                        self->unk2f80 = slot2;
                        self->unk2f84 = manager->get_serial((s32)2, slot2);
                    }
                }

                if (has_failed2)
                {
                    ball->destroy();
                    ball = 0;
                    FlushCache(0);
                }
            }

            self->unk2f7c = ball;
            BattleTriFunnelBee* new_bee = new (0) BattleTriFunnelBee;
            bee = new_bee;

            if (bee != 0)
            {
                bee->set_actors(self, self);
                has_failed3 = 1;
                s32 index = self->unkcdf;
                bee->set_attack(2, index);
                bee->position = position;
                bee->direction = forward;
                bee->takes_rotation_direction = 0;
                bee->rotation = rotation;
                bee->record = (BattleIndexedData*)record;
                bee->model_scale = size;
                bee->duration = duration;

                if (bee->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), battle_get_indexed_entry((BattleIndexedData*)record, (s32)3),
                                     0, 0) &
                    0xFF)
                {
                    s32 slot3 = manager->add(bee, (s32)1, (s32)2);

                    if (slot3 >= 0)
                    {
                        float chain_rate3 = from_sixteenths(self->func_slotC8());
                        has_failed3 = 0;
                        bee->power_rate = chain_rate3;
                        bee->pool = 2;
                        bee->slot = slot3;
                        self->unk2f8e = 2;
                        self->unk2f8c = slot3;
                        self->unk2f90 = manager->get_serial((s32)2, slot3);
                    }
                }

                if (has_failed3)
                {
                    bee->destroy();
                    bee = 0;
                    FlushCache(0);
                }
            }

            self->unk2f88 = bee;
            self->unk2fe4 = 30.0f + duration;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* sequencer3 = self->unkbb8;

            if (sequencer3 != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer3, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
