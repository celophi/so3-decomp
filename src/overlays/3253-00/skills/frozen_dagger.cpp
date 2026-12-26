#include "overlays/3253-00/skills/frozen_dagger.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/skills/frozen_dagger_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/skills/skill_inlines.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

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
 * @param self Peppita.
 */
void update_frozen_dagger_skill(BattlePeppitaActor* self)
{
    switch (self->action_step)
    {
    case 0:
        void* item = self->sequencer;

        if (item != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, item, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 0xB));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (52, D_3E25D0) BattleDebugText, D_3E25F0);
        }

        Battle2B9A60Object* new_effect = (Battle2B9A60Object*)operator new(0x94, 54, D_3E25D0);

        if (new_effect != 0)
        {
            new_effect = (Battle2B9A60Object*)func_002BFCD0((Battle2B8D30Object*)new_effect);
        }

        if (new_effect != 0)
        {
            item = g_battle->app->effects;
            s32 slot = battle_add_effect((Battle243E90Object3*)item, new_effect, 1, 2);

            if (slot >= 0)
            {
                new_effect->unk14 = 2;
                new_effect->unk18 = slot;
                s32 target = (s32)self->target;
                new_effect->unk28 = self;
                new_effect->unk2c = target;
                new_effect->unk30 = (s32)record;
                new_effect->func_slot1C();
                self->ability_effect.pool = 2;
                self->ability_effect.slot = slot;
                self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)item, 2, slot);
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

        self->ability_effect.object = (BattleGeneralAttack*)new_effect;

        if (new_effect == 0)
        {
            battle_show_debug_text(new (74, D_3E25D0) BattleDebugText, D_3E2610);
        }

        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer = self->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
