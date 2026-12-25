#include "overlays/3454-00/skills/hammer_of_might.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Hammer of Might early and fade out its effect.
 * @param self Actor to work on.
 */
void stop_cliff_hammer_of_might(BattleCliffActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

struct Battle2E0040Object8
{
    u8 unk00[0x8];
};

class Battle2E0040Object5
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

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    float unk60;
    u8 unk64[0x2C];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    Battle2E0040Object2* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E0040Object8 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E0040Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2E0040Object2
{
    u8 unk00[0x290];
    u8 unk290[277];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

struct Battle2E0040Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2E0040Object5* unk20;
    Battle2E0040Object5* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

struct Battle2E0040Object7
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
    Battle2E0040Object5* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Run Cliff's Hammer of Might: an effect that follows him, then an attack on the ground in front of him.
 * @param self Actor to work on.
 */
void update_cliff_hammer_of_might(Battle2E0040Object5* self)
{
    float ground_height;
    Battle2E0040Object6 effect_settings;
    FieldVec4A position;
    FieldVec4A direction;
    Battle2E0040Object7 attack_settings;
    Battle2E0040Object2* running_object;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        running_object = self->unkbb8;

        if (running_object != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_object, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (Battle2E0040Object2*)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)7));
        effect_settings.unk1c = 0;
        effect_settings.unk18 = 0;
        effect_settings.unk10 = 0;
        effect_settings.unk14 = 0;
        effect_settings.unk00 = (s32)skill_data;
        effect_settings.unk08 = 1;
        effect_settings.unk0c = (s32)&self->unk60;
        effect_settings.unk30 = 0;
        effect_settings.unk04 = 0;
        effect_settings.unk14 = (s32)self->unk90;
        effect_settings.unk18 = self->unk50;
        effect_settings.unk20 = self;
        effect_settings.unk24 = self;
        Battle2E0040Object2* effect = (Battle2E0040Object2*)create_effect_from_settings((Battle3AC3F0Object5*)&effect_settings);

        if (effect != 0)
        {
            effect->unk3a5 = 1;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->unk2ec6 = effect_settings.unk2a;
            self->unk2ec4 = effect_settings.unk28;
            self->unk2ec8 = effect_settings.unk2c;
        }

        self->unk2ec0 = effect;
        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk570 = step + 1;
            return;
        }

        if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < 69.0f)
        {
            return;
        }

        self->unk570++;
        running_object = self->unk2ec0;
        bool has_position = 0;

        if (running_object != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded && get_effect_emitter(running_object->unk290, 2) != 0)
            {
                Battle2B2050Object* node = (Battle2B2050Object*)get_effect_emitter(running_object->unk290, 2);

                if (node->unk61 == 0)
                {
                    node->func_slot60();
                }

                has_position = 1;
                position.x = node->unk9c;
                position.y = node->unkac;
                position.z = node->unkbc;
                position.w = 1.0f;
            }
        }

        if (!has_position)
        {
            func_004CCBE0(self->unk90, &direction);
            position = *(FieldVec4A*)&self->unk60;
            position.x += 530.0f * direction.x;
            position.z += 530.0f * direction.z;
        }

        self->unk2ec0 = 0;
        battle_sample_ground_height((g_battle->app->stage_holder->stage), &position, (Battle265660Object3*)&ground_height);
        attack_settings.unk20 = 0;
        attack_settings.unk1c = 0;
        attack_settings.unk14 = 0;
        position.y = ground_height;
        attack_settings.unk18 = 0;
        s32 attack_data = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        attack_settings.unk04 = 2;
        attack_settings.unk00 = attack_data;
        attack_settings.unk08 = 3;
        attack_settings.unk0c = 4;
        attack_settings.unk10 = (s32)&position;
        attack_settings.unk18 = (s32)self->unk90;
        attack_settings.unk24 = self;
        attack_settings.unk28 = self->unkb88;
        attack_settings.unk2c = 2;
        attack_settings.unk30 = self->unkcdf;
        attack_settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&attack_settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->func_slotC8());
            add_attack_window((Battle3C8390Object2*)attack, 4, 0.0f, 30.0f);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            Battle2E0040Object2* finished_sequencer = self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
