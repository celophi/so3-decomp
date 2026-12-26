#include "overlays/3454-00/skills/mirage_aerial_raid.h"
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
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/aerial_raid.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleAerialRaidEffect;

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 */
void BattleMirageActor::stop_mirage_aerial_raid()
{
    ability_active = 0;
    release_sequencer(3);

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

struct Battle2EE2E0Object6
{
    u8 unk00[0x8];
};

class Battle2EE2E0Object5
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

    u8 unk04[0x54];
    LibTransform* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x94];
    s32 unkc50;
    u8 unkc54[0x7D];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2EE2E0Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    BattleAerialRaidEffect* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2EE2E0Object4
{
    u8 unk00[0x6];
    u16 unk06;
};

/**
 * @brief Run Mirage's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
 * @param self Actor to work on.
 */
void update_mirage_aerial_raid(Battle2EE2E0Object5* self)
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2EE2E0Object4* hit_data;
    u8 phase;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570 = 1;
        BattleSequencer* old_sequencer = self->unkbb8;

        if (old_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]),
                                                  (s32)5));
        BattleAerialRaidEffect* new_effect = new (0) BattleAerialRaidEffect;
        BattleAerialRaidEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)self->unkb88, self);
            s32 ability = self->unkcdf;
            effect->set_attack(2, ability);
            effect->emitter_count = 6;
            effect->position = position = self->unk60;
            effect->rotation = rotation = self->unk90;
            void* skill_data = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                u8 is_model_loaded = effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                                         battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2), shape_data, 1);

                if (is_model_loaded)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->func_slotC8());
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)lib_find_named_entry((const LibEntryManager*)effect->model, (const char*)D_3E0CE0);
                        effect->hit_interval = 50.0f;
                        effect->add_window(4, 69.0f, 77.0f);
                        effect->add_window(4, 183.0f, 202.0f);
                        effect->set_windows_enabled(0);
                        self->unk2ec6 = 2;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = effects->get_serial((s32)2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
                FlushCache(0);
            }
        }

        self->unk2ec0 = effect;
        break;
    case 1:
        if (self->unk571 == 0 && ((BattlePlayerActor*)self)->check_chain_input((s32)0x16, (s32)0, -1) != 0)
        {
            self->unk571 = 1;
        }

        if (!get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            return;
        }

        BattleSequencer* running_sequencer = self->unkbb8;

        if (running_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(running_sequencer, 3);
            self->unkbb8 = 0;
        }

        s32 is_controlled = ((BattleActor*)self)->func_003AC860() & 0xFF;
        s32 ability_data = self->unkc50;

        if ((is_controlled != 0 && self->unk571 == 0) || (is_controlled == 0 && (resident_next_random_word() & 0xFF) <= 0xBF))
        {
            self->unk570 = 2;
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            hit_data = (Battle2EE2E0Object4*)(ability_data + 0x20);
            phase = 10;
            resident_sound_play_at(g_sound, 0x210, self->unk58, 0, 0, 0x7F, 0);
        }
        else
        {
            self->unk570 = 4;
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)155.0f);
            hit_data = (Battle2EE2E0Object4*)(ability_data + 40);
            phase = 20;
        }

        BattleAerialRaidEffect* running_effect = self->unk2ec0;

        if (running_effect != 0)
        {
            bool is_loaded = g_battle->app->effects->is_loaded((s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded)
            {
                running_effect->power = hit_data->unk06;
                ((BattleAerialRaidEffect*)running_effect)->start_aerial_raid_ending(phase, 200.09f);
                return;
            }

            self->unk2ec0 = 0;
            return;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 76.0f))
        {
            resident_sound_play_at(g_sound, 0x1B7, self->unk58, 0, 0, 100, 0);
            self->unk570 = 3;
            return;
        }

        break;
    case 3:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* finished_sequencer = self->unkbb8;

            if (finished_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_sequencer, 3);
                self->unkbb8 = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 175.0f))
        {
            resident_sound_play_at(g_sound, 440, self->unk58, 0, 0, 0x7F, 0);
            self->unk570 = 5;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* ended_sequencer = self->unkbb8;

            if (ended_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(ended_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
