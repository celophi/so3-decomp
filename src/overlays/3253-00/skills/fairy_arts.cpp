#include "overlays/3253-00/skills/fairy_arts.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/fairy_arts_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class BattleEffect;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2BDAC0Object2;
struct Battle2BDF60Object4;

struct Battle2BDAC0Object5
{
    u8 unk00[0x8];
};

class Battle2BDAC0Object4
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

        u8 unk04[0x5C];
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x150];
        u8 unk1f0[0x389];
        u8 unk570;
        u8 unk571[0x60E];
        s32 unkb88;
        u8 unkb8c[0x2C];
        s32 unkbb8;
        u8 unkbbc[0x125];
        s8 unkcd1;
        u8 unkcd2[0xC];
        u8 unkcdf;
        u8 unkce0[0xAD];
        Battle2BDAC0Object5 unkda4[6];
        u8 unkdd4[0x20E8];
        u8 unk2ebc[0x4];
        Battle2BDAC0Object2* unk2ec0;
        s16 unk2ec4;
        s16 unk2ec6;
        s32 unk2ec8;
};

class Battle2BDAC0Object2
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

        u8 unk04[0x5C];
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
        Battle2BDAC0Object4* unk338;
        u8 unk33c[0x1C];
        s32 unk358;
        s32 unk35c;
        u8 unk360[0xC];
        s8 unk36c;
        u8 unk36d[0x1B];
        float unk394;
        u8 unk398[0x2];
        s8 unk39a;
        u8 unk39b[0xC9];
        s32 unk464;
        u8 unk468[0x8];
        s8 unk470;
        u8 unk465_old[0x1B];
};

/**
 * @brief Update the ability that calls a fairy to attack.
 * @param self Peppita.
 */
void update_fairy_arts_skill(BattlePeppitaActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (57, D_3E2840) BattleDebugText, D_3E2850);
        }

        BattleFairyArtsEffect* effect = new (61, D_3E2840) BattleFairyArtsEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 source = battle_get_indexed_entry(record, 2);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry(record, 3) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), copy, 1) & 0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        effect->hit_mode = 2;
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (109, D_3E2840) BattleDebugText, D_3E2870);
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
