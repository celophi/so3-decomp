#include "overlays/3454-00/skills/frozen_dagger.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/skills/frozen_dagger_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2B9A60Object;

struct Battle2B9A60Object3
{
    u8 unk00[0x8];
};

class Battle2B9A60Object2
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

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2B9A60Object3 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2B9A60Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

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
    Battle2B9A60Object2* unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0x58];
    float unk8c;
};

/**
 * @brief Update the ability that throws four frozen daggers.
 * @param self Peppita.
 */
void update_frozen_dagger_skill(Battle2B9A60Object2* self)
{
    switch (self->unk570)
    {
    case 0:
        void* item = (void*)self->unkbb8;

        if (item != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, item, 3);
            self->unkbb8 = 0;
        }

        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB));
        Battle2B9A60Object* new_effect = (Battle2B9A60Object*)operator new(0x98, 0);

        if (new_effect != 0)
        {
            new_effect = (Battle2B9A60Object*)func_002B8D30((Battle2B8D30Object*)new_effect);
        }

        if (new_effect != 0)
        {
            item = g_battle->app->effects;
            s32 slot = battle_add_effect((Battle243E90Object3*)item, new_effect, 1, 2);

            if (slot >= 0)
            {
                new_effect->unk8c = from_sixteenths(self->func_slotC8());
                new_effect->unk14 = 2;
                new_effect->unk18 = slot;
                s32 target = self->unkb88;
                new_effect->unk28 = self;
                new_effect->unk2c = target;
                new_effect->unk30 = (s32)record;
                new_effect->func_slot1C();
                self->unk2ec6 = 2;
                self->unk2ec4 = slot;
                self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)item, 2, slot);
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

        self->unk2ec0 = new_effect;
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer = (void*)self->unkbb8;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
