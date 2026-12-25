#include "overlays/3454-00/skills/adray_titan_fist.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2F3850Object9
{
    u8 unk00[0x8];
};

class Battle2F3850Object4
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

    virtual s32 func_slot6C(s32 value0);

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
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    Battle2F3850Object8* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x88];
    Battle2F3850Object2* unkc44;
    u8 unkc48[0x89];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2F3850Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x3C];
    BattleEffect* unk2f08;
    s16 unk2f0c;
    s16 unk2f0e;
    s32 unk2f10;
};

struct Battle2F3850Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2F3850Object4* unk20;
    Battle2F3850Object8* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0x7];
};

struct Battle2F3850Object8
{
    u8 unk00[0x60];
    u8 unk60[1216];
    float unk520;
};

struct Battle2F3850Object2
{
    u8 unk00;
    u8 unk01[0x3];
    s32 unk04;
    s32 unk08;
    u8 unk0c;
    u8 unk0d;
};

struct Battle2F3850Object7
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
    Battle2F3850Object4* unk24;
    Battle2F3850Object8* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2F3850Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Run Adray's Titan Fist: an attack placed near the target that shakes the camera. Its model and its added effects depend on the skill level.
 * @param self Actor to work on.
 */
void update_adray_titan_fist(Battle2F3850Object4* self)
{
    Battle2F3850Object5 start_settings;
    FieldVec4A direction;
    FieldVec4A position;
    Battle2F3850Object6 rotation;
    FieldVec4A angles;
    Battle2F3850Object7 attack_settings;
    FieldVec4A shake;
    float distance;
    s32 animation_entry;

    switch (self->unk570)
    {
    case 0:
        reset_adray_skill_effects((BattleAdrayActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0xB));
        start_settings.unk00 = (s32)skill_data;
        start_settings.unk08 = 1;
        start_settings.unk0c = (s32)self->unk60;
        start_settings.unk14 = (s32)self->unk90;
        start_settings.unk1c = 0;
        start_settings.unk18 = 0;
        start_settings.unk10 = 0;
        start_settings.unk30 = 0;
        start_settings.unk04 = 0;
        start_settings.unk18 = self->unk50;
        start_settings.unk20 = self;
        start_settings.unk24 = self->unkb88;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&start_settings);

        if (start_effect != 0)
        {
            self->unk2ec6 = start_settings.unk2a;
            self->unk2ec4 = start_settings.unk28;
            self->unk2ec8 = start_settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 108.0f))
        {
            s32 skill_level = self->func_slot6C(0x6C);

            if (skill_level < 0)
            {
                skill_level = -skill_level;
            }

            clear_vector((LibVector4*)&direction);
            direction.w = 1.0f;
            direction.x = 0.5f - battle_random_fraction();
            direction.z = 0.5f * battle_random_fraction();
            func_004CF5E0(&direction);
            vu0_load_bounds_vf1_vf2(self->unkb88->unk60, &direction);
            Battle2F3850Object2* action_data = self->unkc44;

            switch (skill_level)
            {
            case 2:
            case 1:
            case 0:
                distance = 560.0f;
                animation_entry = 4;
                break;
            case 4:
            case 3:
                animation_entry = 5;
                distance = 640.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 50;
                break;
            case 6:
            case 5:
                animation_entry = 6;
                distance = 710.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 0x80;
                break;
            case 8:
            case 7:
                animation_entry = 7;
                distance = 770.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 0x80;
                action_data->unk08 = 0x10;
                action_data->unk0d = 100;
                break;
            default:
                animation_entry = 8;
                distance = 840.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 160;
                s32 roll = battle_random() & 0xFF;

                if (roll <= 7)
                {
                    action_data->unk08 = 4;
                    action_data->unk0d = 0x40;
                }
                else if (roll <= 0xBF)
                {
                    action_data->unk08 = 0x10;
                    action_data->unk0d = 160;
                }
                else
                {
                    action_data->unk08 = 2;
                    action_data->unk0d = 80;
                }

                break;
            }

            distance += self->unkb88->unk520;
            vu0_set_vf3(distance);
            vu0_end_move_along_xyz(&position);
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&direction, &angles, 0.0f);
            func_004CE4C0(&rotation, &direction);
            attack_settings.unk20 = 0;
            attack_settings.unk1c = 0;
            attack_settings.unk14 = 0;
            attack_settings.unk18 = 0;
            s32 fist_data = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            attack_settings.unk08 = animation_entry;
            void* fist_resource = (void*)fist_data;
            attack_settings.unk24 = self;
            attack_settings.unk00 = (s32)fist_resource;
            attack_settings.unk0c = 3;
            attack_settings.unk04 = 2;
            attack_settings.unk10 = (s32)&position;
            attack_settings.unk18 = (s32)&rotation;
            attack_settings.unk28 = self->unkb88;
            attack_settings.unk2c = 2;
            attack_settings.unk30 = self->unkcdf;
            attack_settings.unk34 = 20.0f;
            BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&attack_settings);

            if (attack != 0)
            {
                attack->power_rate = from_sixteenths(self->func_slotC8());
                add_attack_window((Battle3C8390Object2*)attack, 4, 25.0f, 42.0f);
                start_effect_sequencer((BattleGeneralAttack*)attack, (void*)battle_get_indexed_entry((BattleIndexedData*)fist_resource, (s32)0xC), 0);
                self->unk2f0e = attack_settings.unk3a;
                self->unk2f0c = attack_settings.unk38;
                self->unk2f10 = attack_settings.unk3c;
            }

            self->unk2f08 = attack;
            self->unk570++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 144.0f))
        {
            BattleEffect* running_attack = self->unk2f08;

            if (running_attack != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2f0e, (s32)self->unk2f0c, self->unk2f10);

                if (is_loaded)
                {
                    void* wave_node = (void*)func_00473390(running_attack->model, D_3E1078);

                    if (wave_node != 0)
                    {
                        shake.x = 30.0f;
                        shake.y = 30.0f;
                        shake.z = 30.0f;
                        shake.w = 1.0f;
                        start_battle_camera_shake_at(g_battle->app->camera, &shake, (Battle249560Object*)wave_node, 20.0f, 1.0f);
                    }
                }
            }

            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
