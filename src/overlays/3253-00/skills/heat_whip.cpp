#include "overlays/3253-00/skills/heat_whip.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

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

/**
 * @brief Hit an actor and add it to the list of the actors that get pulled later.
 * @param self Whip effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_heat_whip(BattleHeatWhipEffect* self, void* origin, void* point, void* hit_actor)
{
    check_attacker(self->attacker, 200, D_3E2C70);
    check_attack_number(self->attack_kind, 201, D_3E2C70);
    check_attack_number(self->attack_index, 202, D_3E2C70);
    battle_apply_attack_hit(self->attacker, hit_actor, point, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);

    for (s32 i = 0; i < self->hit_actor_count; i++)
    {
        if (self->hit_actors[i] == hit_actor)
        {
            return;
        }
    }

    self->hit_actors[self->hit_actor_count] = (BattleActor*)hit_actor;
    self->hit_actor_count++;
}

/** @brief Find the five nodes along the whip. */
void BattleHeatWhipEffect::on_model_created()
{
    char name[0x10];
    LibEntryManager* entries = model;

    for (s32 i = 0; i < 5; i++)
    {
        sprintf(name, (const char*)D_3E2C88, i);
        whip_nodes[i] = (LibTransform*)lib_find_named_entry(entries, name);
    }
}

/**
 * @brief Update the whip.
 *
 * It hits along the lines between its nodes. Then the actors that were hit spin and are pulled to the attacker.
 *
 */
void BattleHeatWhipEffect::update()
{
    FieldVec4A points[5];
    FieldVec4A velocity;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    update_effect_shape_lines((BattleEffectOwner*)&pool);
    float frame = battle_get_part_frame(&part_set);

    switch (state)
    {
    case 0:
        if (!(frame < 75.0f))
        {
            hit_actor_count = 0;
            state++;
            hit_interval = 30.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            state++;
            return;
        }

        FieldVec4A* point = points;
        LibTransform** nodes = whip_nodes;

        for (s32 i = 0; i < 5; i++)
        {
            LibTransform* node = *nodes++;

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            point->x = node->transform.m[0][3];
            point->y = node->transform.m[1][3];
            point->z = node->transform.m[2][3];
            point->w = 1.0f;
            point++;
        }

        FieldVec4A* segment = points;

        for (s32 j = 0; j < 4; j++)
        {
            test_effect_line_hit((Battle3B4C50Object*)&pool, segment, segment, segment + 1, 3, 10.0f);
            segment++;
        }

        if (!(frame < 92.0f))
        {
            state++;
        }

        break;
    case 2:
        if (g_battle->status->phase < 5)
        {
            vu0_load_vf1(&((BattleActor*)attacker)->position);

            for (s32 i = 0; i < hit_actor_count; i++)
            {
                BattleActor* hit_actor = hit_actors[i];

                if (!battle_actor_is_down(hit_actor) && !is_out_of_battle((const BattleObjectB84*)hit_actor))
                {
                    if (!get_actor_disable_flags(hit_actor))
                    {
                        spin_actor(hit_actor, 5.0f, 0.6981317f);
                    }

                    vu0_load_vf2(&hit_actor->position);
                    FieldVec4A* out = &velocity;
                    vu0_sub_xyz_vf2_vf1_vf2();
                    vu0_store_decoded_quaternion_second(out);
                    velocity.y = 0.0f;
                    func_004EA000(&velocity);
                    velocity.x *= 32.0f;
                    velocity.z *= 32.0f;
                    knock_back_actor((Battle2928D0Object2*)hit_actor, (FieldVec4A*)&velocity, 0, 1);
                }
            }
        }

        state++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }

        break;
    }
}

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
    void* sequencer = self->sequencer;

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

/**
 * @brief Update the ability that swings a whip of heat.
 * @param self Roger.
 */
void update_heat_whip_skill(BattleRogerActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* last_sequencer = self->sequencer;

        if (last_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (59, D_3E2C98) BattleDebugText, D_3E2CB0);
        }

        BattleHeatWhipEffect* effect = new (62, D_3E2C98) BattleHeatWhipEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->attacker = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            bool has_failed = 1;
            s32 index = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = index;
            effect->model->linked = (LibEntryManager*)self->model;

            if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
            {
                s32 slot;
                Battle243E90Object3* effects = get_effect_manager();
                slot = battle_add_effect(effects, effect, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->pool = 4;
                    effect->slot = slot;
                    effect->hit_mode = 2;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (90, D_3E2C98) BattleDebugText, D_3E2CD0);
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer3 = self->sequencer;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
