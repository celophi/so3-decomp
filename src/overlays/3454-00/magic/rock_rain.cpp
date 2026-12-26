#include "overlays/3454-00/magic/rock_rain.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle3818D0Object5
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
    BattleActor* unk24;
    BattleModelObject* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Start the attack of Rock Rain on the ground below the first target.
 */
void BattleMagicScript::create_rock_rain_attack()
{
    Battle3818D0Object5 settings;
    FieldVec4A position;
    settings.unk20 = 0;
    settings.unk00 = (s32)&data;
    settings.unk1c = 0;
    settings.unk04 = 1;
    settings.unk14 = 0;
    settings.unk08 = 2;
    settings.unk18 = 0;
    settings.unk0c = 0;
    BattleModelObject* target_actor = targets[0];
    position = target_actor->position;
    float ground = get_ground_height(&position);
    settings.unk10 = (s32)&position;
    position.y = ground;
    settings.unk24 = caster;
    settings.unk30 = 10;
    settings.unk34 = 40.0f;
    settings.unk28 = target_actor;
    settings.unk2c = 0;
    BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(caster->get_chain_bonus());
        }

        add_attack_window((Battle3C8390Object2*)attack, 4, 90.0f, 320.0f);
    }

    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && attack != 0)
    {
        sequencer->transform = attack->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Rock Rain. The caster is free after 150 ticks and the spell ends after 600.
 */
void BattleMagicScript::update_rock_rain_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            ::create_magic_start_rings(this, 0, 2.5f);
            create_rock_rain_attack();
            step = 1;
            break;
        case 1:
            if (!(timer < 150.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 600.0f))
            {
                state.is_finished = 1;
                file_index = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        timer += g_frame_ticks;
    }
}
