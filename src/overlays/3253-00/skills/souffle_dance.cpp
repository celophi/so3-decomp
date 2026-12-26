#include "overlays/3253-00/skills/souffle_dance.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/skills/souffle_dance_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2B7DA0Object2;
struct Battle2B7DA0Object7;

struct Battle2B7C80Object
{
    u8 unk00[0x460];
    u8 unk470[128];
    s32 unk4f0;
    u8 unk4f4[0x10];
    s8 unk504;
};

struct Battle2B7C80Object4
{
    s32 unk00;
    u8 unk04[0x4];
    u8 unk08;
    u8 unk09[0x7];
};

struct Battle2B7C80Object2
{
    u8 unk00[0x4];
    Battle2B7C80Object4 unk04[1];
};

/**
 * @brief Stop the dance and the effects on everybody it works on.
 * @param self Peppita.
 */
void stop_souffle_dance(BattlePeppitaActor* self)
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
        Battle2B7C80Object* effect = (Battle2B7C80Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                Battle2B7C80Object2* members = (Battle2B7C80Object2*)effect->unk470;
                effect->unk504 = 1;
                s32 member_count = effect->unk4f0;

                for (s32 i = 0; i < member_count; i++)
                {
                    if (members->unk04[i].unk08 != 0)
                    {
                        s32 member_effect = members->unk04[i].unk00;

                        if (member_effect != 0)
                        {
                            stop_effect_emitters((void*)(member_effect + 0xD0));
                        }

                        members->unk04[i].unk08 = 0;
                    }
                }
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2B7DA0Object5
{
    u8 unk00[0x8];
};

class Battle2B7DA0Object4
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

        virtual s32 func_slot7C();

        u8 unk04[0x4C];
        s32 unk50;
        u8 unk54[0xC];
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x150];
        u8 unk1f0[854];
        u8 flag545;

        u8 flag546;

        u8 flag547;

        u8 flag548;

        u8 flag549;

        u8 flag54a;

        u8 flag54b;

        u8 flag54c;

        u8 flag54d;

        u8 flag54e;

        u8 flag54f;

        u8 flag550;
        u8 unk547[0x27];
        u8 unk570;
        u8 unk571[0x142];
        float unk6b4;
        u8 unk6b8[0x4F8];
        s32 unkbb8;
        u8 unkbbc[0x125];
        s8 unkcd1;
        u8 unkcd2[0xC];
        u8 unkcdf;
        u8 unkce0[0xAD];
        Battle2B7DA0Object5 unkda4[6];
        u8 unkdd4[0x20E8];
        u8 unk2ebc[0x4];
        Battle2B7DA0Object2* unk2ec0;
        s16 unk2ec4;
        s16 unk2ec6;
        s32 unk2ec8;
};

class Battle2B7DA0Object2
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

        u8 unk04[0x4C];
        Battle2B7DA0Object7* unk50;
        u8 unk54[0xC];
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x1F0];
        s32 unk290;
        s32 unk294;
        u8 unk298[0x10];
        s32 unk2a8;
        u8 unk2ac[0x88];
        Battle2B7DA0Object4* unk334;
        Battle2B7DA0Object4* unk338;
        u8 unk33c[0x1C];
        s32 unk358;
        s32 unk35c;
        u8 unk360[0xE8];
        s8 unk458;
        u8 unk459[0x9B];
        s32 unk4f4;
        u8 unk4f8[0x8];
        s32 unk500;
        s8 unk504;
};

struct Battle2B7DA0Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Update the abilities in which Peppita dances. The first moments protect her from hits.
 *
 * The four dances raise the attack, restore HP, restore MP and confuse the opponents.
 *
 * @param self Peppita.
 */
void update_souffle_dance_skill(BattlePeppitaActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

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

        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (70, D_3E2490) BattleDebugText, D_3E24B0);
        }

        if (self->func_slot7C() != 0)
        {
            if (self->brief_invincibility_timer < 120.0f)
            {
                self->brief_invincibility_timer = 120.0f;
            }
        }
        else if (self->brief_invincibility_timer < 60.0f)
        {
            self->brief_invincibility_timer = 60.0f;
        }

        BattleSouffleDanceEffect* effect = new (81, D_3E2490) BattleSouffleDanceEffect;

        if (effect != 0)
        {
            effect->target = self;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 dance_kind;
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            position = self->position;
            position.y -= 40.0f;
            effect->position = position;
            rotation = self->rotation;
            effect->rotation = rotation;

            switch (self->ability)
            {
            case 0x61:
                dance_kind = 0;
                break;
            case 0x62:
                dance_kind = 1;
                break;
            case 0x63:
                dance_kind = 2;
                break;
            default:
                dance_kind = 3;
                break;
            }

            effect->dance_kind = dance_kind;
            effect->unk500 = battle_get_indexed_entry(record, 5);
            effect->unk458[0] = 0;
            bool has_failed = 1;
            effect->model->linked = (LibEntryManager*)self->model;

            if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->unk290 = 4;
                    has_failed = 0;
                    effect->unk294 = slot;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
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
            battle_show_debug_text(new (141, D_3E2490) BattleDebugText, D_3E24D0);
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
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
