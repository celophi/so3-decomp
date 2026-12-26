#include "overlays/3454-00/magic/southern_cross.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle380EC0Object3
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
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Start the attack of Southern Cross on the ground below the caster.
 */
void BattleMagicScript::create_southern_cross_attack()
{
    Battle380EC0Object3 settings;
    FieldVec4A position;
    settings.unk20 = 0;
    settings.unk1c = 0;
    settings.unk14 = 0;
    settings.unk18 = 0;
    settings.unk00 = (s32)&data;
    settings.unk0c = 0;
    settings.unk04 = 1;
    settings.unk08 = 2;
    position = caster->position;
    float ground = get_ground_height(&position);
    settings.unk10 = (s32)&position;
    position.y = ground;
    settings.unk18 = (s32)&caster->rotation;
    settings.unk24 = caster;
    settings.unk28 = (s32)targets[0];
    settings.unk30 = 0x10;
    settings.unk34 = 12.0f;
    settings.unk2c = 0;
    BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(caster->get_chain_bonus());
        }

        add_attack_window((Battle3C8390Object2*)attack, 4, 70.0f, 135.0f);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));
}

/**
 * @brief Run the spell Southern Cross. The caster is free after 180 ticks and the spell ends after 360.
 */
void BattleMagicScript::update_southern_cross_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                ::create_magic_start_rings(this, 0, 3.0f);
            }

            create_southern_cross_attack();
            step = 1;
            break;
        case 1:
            if (!(timer < 180.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 360.0f))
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
