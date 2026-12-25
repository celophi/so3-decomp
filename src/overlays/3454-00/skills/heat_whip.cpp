#include "overlays/3454-00/skills/heat_whip.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2C4560Object2
{
    s32 unk00;
    u8 unk04[0x470];
};

/**
 * @brief Hit an actor and add it to the list of the actors that get pulled later.
 * @param self Whip effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_heat_whip(BattleHeatWhipEffect* self, void* origin, void* point, void* hit_actor)
{
    battle_apply_attack_hit(self->unk338, hit_actor, point, self->attack_kind, self->attack_index, origin, (s32)(self->power_rate * self->power), 0, 0);
    s32 hit_count = self->hit_actor_count;
    s32 i = 0;

    if (0 < hit_count)
    {
        BattleHeatWhipEffect* entry = self;
    loop_2:

        if (entry->unk474 == (s32)hit_actor)
        {
            return;
        }
        else
        {
            i++;
            entry = (BattleHeatWhipEffect*)((u8*)entry + 4);

            if (i < self->hit_actor_count)
            {
                goto loop_2;
            }
        }
    }

    Battle2C4560Object2* free_entry = (Battle2C4560Object2*)(hit_count * 4);
    free_entry = (Battle2C4560Object2*)((s32)free_entry + (s32)self);
    free_entry++;
    free_entry->unk00 = (s32)hit_actor;
    self->hit_actor_count++;
}

struct Battle2C4620Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x40C];
    s32 unk460[1];
};

struct Battle2C4620Object2
{
    u8 unk00[0x10];
};

/** @brief Find the five nodes along the whip. */
void BattleHeatWhipEffect::on_model_created()
{
    Battle2C4620Object* self = (Battle2C4620Object*)this;
    Battle2C4620Object2 name;
    void* model = (void*)self->unk50;

    for (s32 i = 0; i < 5; i++)
    {
        sprintf((char*)&name, (const char*)D_3E0920, i);
        self->unk460[i] = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)&name);
    }
}

struct Battle2C4690Object7
{
    u8 unk00[0x1F0];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x93];
    s32 unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x18];
    u8 unk36c;
    u8 unk36d[0xF3];
    u8 unk460[20];
    Battle2C4690Object5* unk474[11];
    s32 unk4a0;
};

struct Battle2C4690Object2
{
    Battle2C4690Object3* unk00;
};

class Battle2C4690Object3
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle2C4690Object4
{
    u8 unk00[0x10];
    u8 unk10[1];
};

struct Battle2C4690Object5
{
    u8 unk00[0x60];
    u8 unk60[116];
    s32 unkd4;
};

class Battle2C4690Object6
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle2C4690Object8
{
    u8 unk00[0x50];
};

/**
 * @brief Update the whip.
 *
 * It hits along the lines between its nodes. Then the actors that were hit spin and are pulled to the attacker.
 *
 */
void BattleHeatWhipEffect::update()
{
    Battle2C4690Object7* self = (Battle2C4690Object7*)this;
    Battle2C4690Object8 points;
    FieldVec4A velocity;

    if (!!has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);

    switch (self->unk36c)
    {
    case 0:
        if (!(frame < 75.0f))
        {
            self->unk4a0 = 0;
            self->unk36c++;
            self->unk350 = 30.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk36c++;
            return;
        }

        Battle2B2050Object2* point = (Battle2B2050Object2*)&points;
        Battle2C4690Object2* node = (Battle2C4690Object2*)self->unk460;
        s32 i = 0;

        while (i < 5)
        {
            LibTransform* transform = (LibTransform*)node->unk00;
            node++;

            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            i++;
            point->unk00 = transform->transform.m[0][3];
            point->unk04 = transform->transform.m[1][3];
            point->unk08 = transform->transform.m[2][3];
            point->unk0c = 1.0f;
            point++;
        }

        Battle2C4690Object4* segment = (Battle2C4690Object4*)&points;
        s32 j = 0;

        while (j < 4)
        {
            test_effect_line_hit((Battle3B4C50Object*)self->unk290, segment, segment, segment->unk10, 3, 10.0f);
            segment = (Battle2C4690Object4*)((u8*)segment + 0x10);
            j++;
        }

        if (!(frame < 92.0f))
        {
            self->unk36c++;
            return;
        }

        break;
    case 2:
        if (g_battle->status->phase < 5)
        {
            vu0_load_vf1((void*)(self->unk338 + 0x60));
            s32 k = 0;

            while (k < self->unk4a0)
            {
                Battle2C4690Object5* hit_actor = self->unk474[k];

                if (!battle_actor_is_down((BattleActor*)hit_actor) && !is_out_of_battle((const BattleObjectB84*)hit_actor))
                {
                    if (is_actor_invincible((BattleActor*)hit_actor) == 0 || hit_actor->unkd4 == 8)
                    {
                        if (!get_actor_disable_flags((BattleActor*)hit_actor))
                        {
                            spin_actor((BattleActor*)hit_actor, 5.0f, 0.6981317f);
                        }

                        vu0_load_vf2(hit_actor->unk60);
                        FieldVec4A* out = &velocity;
                        vu0_sub_xyz_vf2_vf1_vf2();
                        vu0_store_decoded_quaternion_second(out);
                        velocity.y = 0.0f;
                        func_004CF5E0(&velocity);
                        velocity.x *= 32.0f;
                        velocity.z *= 32.0f;
                        knock_back_actor((Battle2928D0Object2*)hit_actor, (Battle2928D0Object3*)&velocity, 0, 1);
                    }
                }

                k++;
            }
        }

        self->unk36c++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            ((Battle2C4690Object6*)self->unk290)->func_slot0C();
        }

        break;
    }
}

struct Battle2BF720Object2;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2C4B60Object3;
struct Battle2C4B60Object9;

/** @brief Destroy the object. */
BattleHeatWhipEffect::~BattleHeatWhipEffect()
{
}

/**
 * @brief Stop the ability and let its whip end.
 * @param self Roger.
 */
void stop_heat_whip(BattleRogerActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->state = 3;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2C4B60Object6
{
    u8 unk00[0x8];
};

class Battle2C4B60Object5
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

    virtual u8 func_slotC8();

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x19C];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2C4B60Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2C4B60Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x2C];
    Battle2BF720Object9 unk2ef8[1];
};

class Battle2C4B60Object3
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    Battle2C4B60Object9* unk50;
    u8 unk54[0x23C];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2C4B60Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
};

struct Battle2C4B60Object9
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Update the ability that swings a whip of heat.
 * @param self Roger.
 */
void update_heat_whip_skill(Battle2C4B60Object5* self)
{
    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* sequencer = (void*)self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ef8[i].unk06,
                                                         (s32)self->unk2ef8[i].unk04, self->unk2ef8[i].unk08);

                if (is_loaded)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* sequencer2 = (void*)self->unkbb8;

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
            self->unkbb8 = 0;
        }

        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)4));
        Battle2C4B60Object3* new_effect = (Battle2C4B60Object3*)new (0) BattleHeatWhipEffect;
        Battle2C4B60Object3* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            bool has_failed = 1;
            s32 index = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = index;
            effect->unk50->unk7c = self->unk50;

            if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0), battle_get_indexed_entry((BattleIndexedData*)record, (s32)1),
                                    0, 0) &
                0xFF)
            {
                s32 slot;
                void* manager = g_battle->app->effects;
                slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    float chain_rate = from_sixteenths(self->func_slotC8());
                    has_failed = 0;
                    effect->unk394 = chain_rate;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    effect->unk39a = 2;
                    self->unk2ec6 = 4;
                    self->unk2ec4 = slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, slot);
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = effect;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer3 = (void*)self->unkbb8;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
