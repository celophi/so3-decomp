#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2CC190Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x104];
    BattleActor* unk174;
    void* unk178;
};

/**
 * @brief Let the lightning look for its next target: a random other opponent within 750 units, or else the nearest one.
 * @param self Lightning effect.
 */
void find_next_raikouha_target(Battle2CC190Object5* self)
{
    FieldVec4A center;
    BattleActor* near_actors[11];
    FieldVec4A actor_center;

    if (g_battle->status->phase <= 5)
    {
        s32 near_count = 0;
        center = self->unk60;
        float nearest_distance = 500000.0f;
        BattleActor* nearest = self->unk174;
        s32 side = battle_get_side(nearest, self->unk178) & 0xFF;
        BattleCharacterManager* characters = g_battle->app->characters;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor != self->unk174 && (side & 0xFF) == (battle_get_side(actor, self->unk178) & 0xFF) && !battle_actor_is_down(actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                actor_center = actor->position;
                float height = actor->height;
                actor_center.y -= 0.5f * height;
                float distance = vector_distance(&center, &actor_center);

                if (distance < 750.0f)
                {
                    near_actors[near_count++] = actor;
                }

                if (distance < nearest_distance)
                {
                    nearest = actor;
                    nearest_distance = distance;
                }
            }

            index++;
        }

        if (near_count > 0)
        {
            self->unk174 = near_actors[func_0010CF80() % near_count];
            return;
        }

        self->unk174 = nearest;
    }
}

/**
 * @brief Hit an actor without ending the flight, and go on to the next target if it was the one the lightning was after.
 * @param self Lightning effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_raikouha(BattleRaikouhaEffect* self, s32 origin, void* contact_point, s32 actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)&self->unk290, origin, (s32)contact_point, (s32)((void*)actor));
    self->is_finished = 0;
    self->has_ended = 1;

    if (actor == (s32)self->target)
    {
        find_next_raikouha_target((Battle2CC190Object5*)self);
    }
}

struct Battle2CC400Object
{
    float unk00;
};

/**
 * @brief Update the lightning: let it bounce off the ground, look for a new target when the old one is down, and finish it once it stops homing.
 */
void BattleRaikouhaEffect::update()
{
    FieldVec4A current_position;
    FieldVec4A direction;
    FieldVec4A angles;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C9480((Battle3C9480Object4*)this);
        current_position = position;
        Battle2CC400Object* ground_level = (Battle2CC400Object*)&g_battle->ground_y;

        if (!(current_position.y < ground_level->unk00))
        {
            float ground_height = get_ground_height(&current_position);

            if (!(current_position.y < ground_height))
            {
                current_position.y = ground_height;
                direction = this->direction;
                direction.y = -battle_random_fraction();
                func_004CF5E0(&direction);
                this->direction = direction;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
            }
        }

        if (is_homing != 0)
        {
            void* target_actor = this->target;

            if (battle_actor_is_down((BattleActor*)target_actor) || is_out_of_battle((const BattleObjectB84*)target_actor))
            {
                find_next_raikouha_target((Battle2CC190Object5*)this);
            }
        }
        else
        {
            if (is_finished == 0)
            {
                BattleSequencer* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    sequencer->signal7 = 1;
                }
            }

            is_finished = 1;
        }
    }
}

/**
 * @brief Stop Raikouha if Nel is interrupted before the lightning has left her.
 * @param self Nel.
 */
void cancel_raikouha(BattleNelActor* self)
{
    if (g_battle->status->phase <= 5 && self->unk2f40 < 0.0f)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }

        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer = (void*)(s32)self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }
    }
}

struct Battle2CC6B0Object9
{
    u8 unk00[0x8];
};

class Battle2CC6B0Object6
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
    void* unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2CC6B0Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2CC6B0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x24];
    Battle2CC6B0Object3* unk2ef0;
    s16 unk2ef4;
    s16 unk2ef6;
    s32 unk2ef8;
    u8 unk2efc[0x44];
    float unk2f40;
    u8 unk2f44[0xC];
    float unk2f50;
};

struct Battle2CC6B0Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2CC6B0Object6* unk20;
    Battle2CC6B0Object6* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2CC6B0Object2
{
    u8 unk00[0x3A5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

class Battle2CC6B0Object3
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle2CC6B0Object6* unk178;
    u8 unk17c[0x14];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x2];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
};

struct Battle2CC6B0Object8
{
    s32 unk00;
    s32 unk04;
    float unk08;
    s32 unk0c;
};

/**
 * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
 * @param actor Nel.
 */
void update_raikouha_skill(s32 actor)
{
    Battle2CC6B0Object7 settings;
    FieldVec4A position_of_node;
    FieldVec4A direction;
    FieldVec4A speed_settings;
    Battle2CC6B0Object8 homing;
    Battle2CC6B0Object6* self = (Battle2CC6B0Object6*)actor;

    switch (self->unk570)
    {
    case 0:
        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unk2f40 = -1.0f;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk04 = 2;
        settings.unk08 = 3;
        settings.unk0c = (s32)self->unk60;
        settings.unk30 = 0;
        settings.unk14 = (s32)&self->unk90;
        settings.unk18 = (s32)self->unk50;
        settings.unk20 = self;
        settings.unk24 = self;
        Battle2CC6B0Object2* start_effect = (Battle2CC6B0Object2*)(s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            start_effect->unk3a5 = 1;
            start_effect->unk3a6 = 1;
            start_effect->unk3a7 = 0;
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        s32 level = self->func_slot6C(0x42);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->unk2f50 = 0.0f;
            return;
        case 3:
        case 2:
        case 1:
            self->unk2f50 = 180.0f;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            self->unk2f50 = 270.0f;
            return;
        default:
            self->unk2f50 = 360.0f;
            return;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 48.0f))
        {
            self->unk570++;
            self->unk2ec0 = 0;
            *(s32*)&self->unk2f40 = 0;
            Battle2CC6B0Object3* made = (Battle2CC6B0Object3*)new (0) BattleRaikouhaEffect;
            Battle2CC6B0Object3* effect = made;

            if (effect != 0)
            {
                effect->unk174 = self->unkb88;
                effect->unk178 = self;
                ((Battle2B2F50Object2*)&effect->unkd0)->func_slot2C();
                s32 index = self->unkcdf;
                effect->unk198 = 2;
                effect->unk19c = index;
                effect->unk2b5 = 1;
                Battle2B2050Object* node = (Battle2B2050Object*)func_00473390(self->unk50, D_3E0AA0);

                if (node->unk61 == 0)
                {
                    node->func_slot60();
                }

                position_of_node.x = node->unk9c;
                position_of_node.y = node->unkac;
                position_of_node.z = node->unkbc;
                position_of_node.w = 1.0f;
                func_004CCBE0(&self->unk90, &direction);
                position_of_node.x += 20.0f * direction.x;
                position_of_node.z += 20.0f * direction.z;
                effect->unk60 = position_of_node;
                effect->unk90 = self->unk90;
                effect->unkf0 = direction;
                effect->unk1e2 = 0;
                speed_settings.x = 50.0f;
                speed_settings.y = 0.0f;
                speed_settings.z = 50.0f;
                speed_settings.w = 0.0f;
                effect->unk220 = speed_settings;
                homing.unk00 = 0x3F860A92;
                homing.unk04 = 0x40060A92;
                homing.unk08 = 10.0f;
                homing.unk0c = 0;
                set_flight_homing((Battle3C9A30Object*)&effect->unk220, 3, (Battle3C9A30Object2*)&homing, self->unk2f50);
                void* flight_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && effect->func_slot50(battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)0), shape_data, 1) & 0xFF)
                {
                    made = (Battle2CC6B0Object3*)g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)made, effect, (s32)1, (s32)2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk1d4 = chain_bonus;
                        effect->unk190 = 12.0f;
                        effect->unk1da = 2;
                        effect->unkd0 = 2;
                        effect->unkd4 = effect_slot;
                        start_model_effect_sequencer((BattleFireBoltEffect*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)7),
                                                     0);
                        self->unk2ef6 = 2;
                        self->unk2ef4 = effect_slot;
                        self->unk2ef8 = battle_get_effect_serial((Battle243E00Object2*)made, (s32)2, effect_slot);
                    }
                }

                if (has_failed)
                {
                    if (effect != 0)
                    {
                        effect->func_slot08(1);
                    }

                    effect = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2ef0 = effect;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRaikouhaEffect::~BattleRaikouhaEffect()
{
}
