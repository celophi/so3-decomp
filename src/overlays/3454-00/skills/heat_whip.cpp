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
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2C4690Object3;
struct Battle2C4690Object5;

struct Battle2C4560Object2
{
    s32 unk00;
    u8 unk04[0x470];
};

/**
 * @brief Hit an actor and add it to the list of the actors that get pulled later.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleHeatWhipEffect::hit_actor_with_heat_whip(void* origin, void* point, void* hit_actor)
{
    battle_apply_attack_hit(attacker, hit_actor, point, attack_kind, attack_index, origin, (s32)(power_rate * power), 0, 0);
    s32 hit_count = hit_actor_count;
    s32 i = 0;

    for (i = 0; i < hit_actor_count; i++)
    {
        if ((&unk474)[i] == (s32)hit_actor)
        {
            return;
        }
    }

    Battle2C4560Object2* free_entry = (Battle2C4560Object2*)(hit_count * 4);
    free_entry = (Battle2C4560Object2*)((s32)free_entry + (s32)this);
    free_entry++;
    free_entry->unk00 = (s32)hit_actor;
    hit_actor_count++;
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

    ((BattleEffect*)self)->BattleEffect::update();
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
            test_effect_line_hit((BattleEffectOwner*)self->unk290, segment, segment, segment->unk10, 3, 10.0f);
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

                if (!((BattleActor*)hit_actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)hit_actor))
                {
                    if (((BattleActor*)hit_actor)->is_actor_invincible() == 0 || hit_actor->unkd4 == 8)
                    {
                        if (!((BattleActor*)hit_actor)->get_actor_disable_flags())
                        {
                            ((BattleActor*)hit_actor)->spin_actor(5.0f, 0.6981317f);
                        }

                        vu0_load_vf2(hit_actor->unk60);
                        FieldVec4A* out = &velocity;
                        vu0_sub_xyz_vf2_vf1_vf2();
                        vu0_store_decoded_quaternion_second(out);
                        velocity.y = 0.0f;
                        lib_normalize_vector3((float*)&velocity);
                        velocity.x *= 32.0f;
                        velocity.z *= 32.0f;
                        knock_back_actor((BattleActor*)hit_actor, (Battle2928D0Object3*)&velocity, 0, 1);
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
            ((BattleEffectOwner*)self->unk290)->release();
        }

        break;
    }
}

class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;

class BattleHeatWhipEffect;

/** @brief Destroy the object. */
BattleHeatWhipEffect::~BattleHeatWhipEffect()
{
}

/**
 * @brief Stop the ability and let its whip end.
 */
void BattleRogerActor::stop_heat_whip()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->state = 3;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/** @brief Update the ability that swings a whip of heat. */
void BattleRogerActor::update_heat_whip_skill()
{
    switch (action_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* record = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)4));
        BattleHeatWhipEffect* new_effect = new (0) BattleHeatWhipEffect;
        BattleHeatWhipEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            bool has_failed = 1;
            s32 index = ability;
            effect->set_attack(2, index);
            effect->model->linked = model;

            if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)0), battle_get_indexed_entry((BattleIndexedData*)record, (s32)1),
                                    0, 0) &
                0xFF)
            {
                s32 slot;
                BattleEffectManager* manager = g_battle->app->effects;
                slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    float chain_rate = from_sixteenths(get_chain_bonus());
                    has_failed = 0;
                    effect->power_rate = chain_rate;
                    effect->pool = 4;
                    effect->slot = slot;
                    effect->hit_mode = 2;
                    ability_effect.pool = 4;
                    ability_effect.slot = slot;
                    ability_effect.serial = manager->get_serial((s32)4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
