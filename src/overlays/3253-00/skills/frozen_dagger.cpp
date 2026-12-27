#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/skills/frozen_dagger_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/skills/skill_inlines.h"

struct BattleIndexedData;

class Battle2B9A60Object;

class Battle2B9A60Object
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual void func_slot1C();

        u8 unk04[0x10];
        s32 unk14;
        s32 unk18;
        u8 unk1c[0xC];
        BattlePeppitaActor* unk28;
        s32 unk2c;
        s32 unk30;
        u8 unk34[0x58];
};

/**
 * @brief Update the ability that throws four frozen daggers.
 */
void BattlePeppitaActor::update_frozen_dagger_skill()
{
    switch (action_step)
    {
    case 0:
        release_sequencer(3);

        BattleIndexedData* record = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 0xB));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (52, g_frozen_dagger_cpp_name) BattleDebugText, g_frozen_dagger_sequencer_text);
        }

        Battle2B9A60Object* new_effect = (Battle2B9A60Object*)operator new(0x94, 54, g_frozen_dagger_cpp_name);

        if (new_effect != 0)
        {
            new_effect = (Battle2B9A60Object*)func_002BFCD0((Battle2B8D30Object*)new_effect);
        }

        if (new_effect != 0)
        {
            s32 slot;
            BattleEffectManager* effects = get_effect_manager();
            slot = effects->add(new_effect, 1, 2);

            if (slot >= 0)
            {
                new_effect->unk14 = 2;
                new_effect->unk18 = slot;
                s32 target = (s32)this->target;
                new_effect->unk28 = this;
                new_effect->unk2c = target;
                new_effect->unk30 = (s32)record;
                new_effect->func_slot1C();
                ability_effect.pool = 2;
                ability_effect.slot = slot;
                ability_effect.serial = effects->get_serial(2, slot);
            }
            else
            {
                if (new_effect != 0)
                {
                    new_effect->func_slot10();
                    new_effect = 0;
                }

                FlushCache(0);
            }
        }

        ability_effect.object = (BattleGeneralAttack*)new_effect;

        if (new_effect == 0)
        {
            battle_show_debug_text(new (74, g_frozen_dagger_cpp_name) BattleDebugText, g_frozen_dagger_effect_text);
        }

        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}
