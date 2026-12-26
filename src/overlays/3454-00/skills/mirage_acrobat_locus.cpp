#include "overlays/3454-00/skills/mirage_acrobat_locus.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/acrobat_locus_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleAcrobatLocusEffect;

class Battle2ED490Object3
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
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    BattleIndexedData unkda4[1059];
    u8 unk2ebc[0x4];
    BattleAcrobatLocusEffect* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

/**
 * @brief Run Mirage's Acrobat Locus: one attack with nine hit windows.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_mirage_acrobat_locus(Battle2ED490Object3* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(((BattlePlayerActor*)self)->find_ability_slot(self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        BattleSequencer* old_sequencer = self->unkbb8;

        if (old_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot(self->unkcdf)]), 5));
        BattleAcrobatLocusEffect* new_effect = new (0) BattleAcrobatLocusEffect;
        BattleAcrobatLocusEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)self->unkb88, self);
            void* ability_or_effects = (void*)self->unkcdf;
            effect->set_attack(2, (s32)ability_or_effects);
            effect->emitter_count = 7;
            effect->position = position = self->unk60;
            effect->rotation = rotation = self->unk90;
            void* skill_data = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot(self->unkcdf)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 1);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 2) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 2), shape_data, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->func_slotC8());
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->is_mirage = 1;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (char*)D_3E0F08);
                        effect->hit_interval = 6.0f;
                        effect->add_window(8, 36.0f, 41.0f);
                        effect->add_window(4, 50.0f, 55.0f);
                        effect->add_window(8, 99.0f, 105.0f);
                        effect->add_window(8, 111.0f, 117.0f);
                        effect->add_window(8, 132.0f, 137.0f);
                        effect->add_window(8, 143.0f, 148.0f);
                        effect->add_window(8, 164.0f, 166.0f);
                        effect->add_window(4, 204.0f, 209.0f);
                        effect->add_window(8, 246.0f, 274.0f);
                        self->unk2ec6 = 2;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = effects->get_serial(2, slot);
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

        self->unk2ec0 = effect;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* finished_sequencer = self->unkbb8;

            if (finished_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
