#include "overlays/3454-00/skills/shadow_wave.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class BattleRaikouhaEffect;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2CC6B0Object2;
class Battle2CC6B0Object3;
struct Battle3B41F0Object2;
struct Battle3C9480Object4;

extern u8 D_3E0AA0[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct Battle2CBA20Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleNelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update Shadow Wave: create an attack that can hit from frame 38 to 67. From frame 68 on it goes on without Nel.
 */
void BattleNelActor::update_shadow_wave_skill()
{
    Battle2CBA20Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

        void* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 2;
        settings.unk30 = ability;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 38.0f, 67.0f);
            ability_effect.pool = settings.unk3a;
            ability_effect.slot = settings.unk38;
            ability_effect.serial = settings.unk3c;
        }

        ability_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 68.0f))
        {
            ability_effect.object = 0;
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* last_sequencer = sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
