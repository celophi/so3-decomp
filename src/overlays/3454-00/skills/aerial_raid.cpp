#include "overlays/3454-00/skills/aerial_raid.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2DB2C0Object2;

u32 func_0010CF80();

struct Battle2DB080Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[192];
    u8 unk2b0[136];
    s32 unk338;
    u8 unk33c[0x33];
    s8 unk36f;
    u8 unk370[0x116];
    s8 unk486;
    u8 unk487[0x27];
    s8 unk4ae;
};

/**
 * @brief Start one of the two endings of the Aerial Raid attack and place it at the actor.
 * @param self Effect to work on.
 * @param phase New phase of the attack. Ten holds the attack at its next stop, any other value jumps to the second ending.
 * @param distance How far behind the actor the attack starts.
 */
void start_aerial_raid_ending(Battle2DB080Object* self, u8 phase, float distance)
{
    FieldVec4A position;
    self->unk36f = phase;

    if (phase == 10)
    {
        set_motion_hold((BattlePartSet*)self->unk1f0, 1);
        self->unk486 = 1;
    }
    else
    {
        battle_set_part_frame((BattlePartSet*)self->unk1f0, 155.0f);
        self->unk4ae = 1;
    }

    vu0_move_against_xyz(&position, (void*)(self->unk338 + 0x60), self->unk2b0, distance);
    position.y = get_ground_height(&position);
    self->unk60 = position;
}

/** @brief Update the attack. In the held ending it waits for its last frame, then for its particles. */
void BattleAerialRaidEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        func_003C83D0((Battle3C83D0Object6*)this);

        switch (third_step)
        {
        case 10:
            if (is_motion_held(&part_set) != 0)
            {
                advances_motion = 0;
                stop_effect_emitters(&pool);
                third_step++;
                return;
            }

            break;
        case 0xB:
            if (!((BattleEffectOwner*)(&pool))->has_live_particles())
            {
                is_finished = 1;
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }
    }
}

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_aerial_raid()
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

class Battle2DB2C0Object2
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
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleCliffActor* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0x1];
    s8 unk399;
    u8 unk39a[0x10];
    s8 unk3aa;
};

struct Battle2DB2C0Object4
{
    u8 unk00[0x6];
    u16 unk06;
};

/**
 * @brief Run Cliff's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
 * @param self Actor to work on.
 */
void update_cliff_aerial_raid(BattleCliffActor* self)
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2DB2C0Object4* hit_data;
    u8 phase;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)((void*)self))->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step = 1;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry(
                      (BattleIndexedData*)((void*)(&self->ability_data[((BattlePlayerActor*)((void*)self))->find_ability_slot((s32)self->ability)])), (s32)5)));
        Battle2DB2C0Object2* new_effect = (Battle2DB2C0Object2*)new (0) BattleAerialRaidEffect;
        Battle2DB2C0Object2* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = (s32)self->target;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->ability;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk399 = 6;
            effect->unk60 = position = self->position;
            effect->unk90 = rotation = self->rotation;
            void* skill_data = &self->ability_data[((BattlePlayerActor*)((void*)self))->find_ability_slot((s32)self->ability)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                u8 is_model_loaded = effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                                         battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2), shape_data, 1);

                if (is_model_loaded)
                {
                    new_effect = (Battle2DB2C0Object2*)g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)new_effect, effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->get_chain_bonus());
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        effect->unk3aa = 1;
                        has_failed = 0;
                        effect->unk33c = func_00473390(effect->unk50, D_3E0CE0);
                        effect->unk350 = 50.0f;
                        add_attack_window((Battle3C8390Object2*)effect, 4, 69.0f, 77.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 183.0f, 202.0f);
                        set_attack_windows_enabled((BattleGeneralAttack*)effect, 0);
                        self->skill_effect.pool = 2;
                        self->skill_effect.slot = slot;
                        self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)((void*)new_effect), (s32)2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
                func_00121FE0(0);
            }
        }

        self->skill_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (self->action_counter2 == 0 && ((BattlePlayerActor*)((void*)self))->check_chain_input((s32)0x16, (s32)0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!get_motion_marker((BattlePartSet*)((void*)&self->part_set), (float*)((void*)&marker)))
        {
            return;
        }

        void* running_sequencer = (void*)(s32)self->sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->sequencer = 0;
        }

        s32 is_controlled = ((BattleActor*)self)->func_003AC860() & 0xFF;
        s32 ability_data = (s32)self->action_data[22];

        if ((is_controlled != 0 && self->action_counter2 == 0) || (is_controlled == 0 && (func_0010CF80() & 0xFF) <= 0xBF))
        {
            self->action_step = 2;
            set_motion_hold((BattlePartSet*)((void*)&self->part_set), (u8)1);
            hit_data = (Battle2DB2C0Object4*)(ability_data + 0x20);
            phase = 10;
            resident_sound_play_at(g_sound, 0x210, self->sound_emitter, 0, 0, 0x7F, 0);
        }
        else
        {
            self->action_step = 4;
            battle_set_part_frame((BattlePartSet*)((void*)&self->part_set), (float)155.0f);
            hit_data = (Battle2DB2C0Object4*)(ability_data + 40);
            phase = 20;
        }

        Battle2DB2C0Object2* running_effect = (Battle2DB2C0Object2*)self->skill_effect.object;

        if (running_effect != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)((void*)((Battle2DB2C0Object2*)g_battle->app->effects)), (s32)self->skill_effect.pool,
                                                     (s32)self->skill_effect.slot, self->skill_effect.serial);

            if (is_loaded)
            {
                running_effect->unk390 = hit_data->unk06;
                start_aerial_raid_ending((Battle2DB080Object*)running_effect, phase, (float)313.558f);
                return;
            }

            self->skill_effect.object = 0;
            return;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)&self->part_set)) < 76.0f))
        {
            resident_sound_play_at(g_sound, 0x1B7, self->sound_emitter, 0, 0, 100, 0);
            self->action_step = 3;
            return;
        }

        break;
    case 3:
        if (is_motion_held((BattlePartSet*)&self->part_set) != 0)
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)&self->part_set)) < 175.0f))
        {
            resident_sound_play_at(g_sound, 440, self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step = 5;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* ended_sequencer = (void*)(s32)self->sequencer;

            if (ended_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, ended_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
