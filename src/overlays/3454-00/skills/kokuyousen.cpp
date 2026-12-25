#include "overlays/3454-00/skills/kokuyousen.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Hit an actor without ending the flight.
 * @param effect Flying blade.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_kokuyousen(void* effect, s32 origin, void* contact_point, void* actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)effect + 0x290), origin, (s32)contact_point, (s32)actor);
    ((u8*)effect)[0x39D] = 0;
    ((u8*)effect)[0x4FC] = 1;
}

/** @brief Find the node that stays on the ground below the blade, and set whom the blade can hit. */
void BattleKokuyousenEffect::on_model_created()
{
    ground_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E0888);
    hit_target_flags = 3;
}

struct Battle2D2660Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    BattleActor* unk338;
    u8 unk33c[0x33];
    u8 unk36f;
    u8 unk370[0x2D];
    u8 unk39d;
    u8 unk39e[0xB];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    FieldVec4A unk460;
    u8 unk470[0x40];
    s32 unk4b0;
    s32 unk4b4;
    s32 unk4b8;
    s32 unk4bc;
    s32 unk4c0;
    u8 unk4c4[0x14];
    s32 unk4d8;
    u8 unk4dc[0x4];
    float unk4e0;
    u8 unk4e4[0xC];
    s8 unk4f0;
    u8 unk4f1[0x2];
    u8 unk4f3;
    u8 unk4f4[0x1C];
    Battle2D2660Object2* unk510;
    float unk514;
};

struct Battle2D2660Object2
{
    u8 unk00[0x24];
    float unk24;
};

/**
 * @brief Update the flying blade: it slows down after 700 units, turns around and comes back to Nel, who ends it when it reaches her.
 *
 * It stays at least 40 units above the ground. Its dust gets weaker with the height.
 *
 */
void BattleKokuyousenEffect::update()
{
    Battle2D2660Object5* self = (Battle2D2660Object5*)this;
    FieldVec4A previous_direction;
    FieldVec4A speed_settings;
    FieldVec4A zero;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A current_position;
    FieldVec4A caster_position;
    FieldVec4A new_position;
    FieldVec4A level_direction;
    FieldVec4A level_angles;
    float emission;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        previous_direction = self->unk2b0;
        func_003C8B30((Battle3C8B30Object4*)self);

        if (g_battle->status->phase <= 6)
        {
            if (self->unk39d != 0)
            {
                goto block_8;
            }

            goto block_11;
        }

    block_8:

        if (self->unk36f <= 2)
        {
            finish_flight((Battle3C8A10Object6*)self);
            self->unk36f = 3;
            return;
        }

    block_11:
        u8 step = self->unk36f;

        switch (step)
        {
        case 0:
            if (!(self->unk4e0 < 700.0f))
            {
                self->unk36f = step + 1;
                self->unk514 = self->unk460.x;
            }

            break;
        case 1:
            speed_settings = self->unk460;
            float speed = speed_settings.x * func_001423C0(0.9f, g_frame_ticks);
            speed_settings.x = speed;

            if (speed <= 5.0f)
            {
                float start_speed = self->unk514;
                speed_settings.y = 0.5f;
                speed_settings.z = start_speed;
                speed_settings.x = 0.0f;
                speed_settings.w = 0.0f;
                self->unk4c0 = 1;
                self->unk4b0 = 0x3DB2B8C2;
                self->unk4b4 = 0x3E567750;
                self->unk4b8 = 0x3C0EFA35;
                self->unk4bc = 0x3EB2B8C2;
                self->unk4e0 = 0.0f;
                self->unk4d8 = 0x48F42400;
                self->unk4f3 = 1;
                self->unk334 = self->unk338;
                self->unk4f0 = 2;
                self->unk2b0.x = -self->unk2b0.x;
                self->unk2b0.z = -self->unk2b0.z;
                self->unk36f++;
            }

            self->unk460 = speed_settings;
            break;
        case 2:
            clear_vector((LibVector4*)&zero);
            direction = self->unk2b0;
            float previous_yaw = battle_get_angle_between(&zero, &previous_direction, 0);
            float yaw = battle_get_angle_between(&zero, &direction, 0);
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            angles.z = ee_min(5.0f * (yaw - previous_yaw), 0.43633232f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
            BattleActor* caster = self->unk338;
            current_position = self->unk60;

            if (is_actor_in_range(&current_position, caster, 100.0f) != 0)
            {
                caster_position = caster->position;
                float height = caster->height;

                if ((!(caster_position.y < current_position.y) && caster_position.y - height <= 40.0f + current_position.y) ||
                    (!(current_position.y <= caster_position.y) && current_position.y - 40.0f <= caster_position.y))
                {
                    finish_flight((Battle3C8A10Object6*)self);
                    self->unk36f++;
                }
            }

            break;
        }

        new_position = self->unk60;
        float ground_height = get_ground_height(&new_position);
        float ground_level = ground_height;
        float height_above_ground = ground_height - new_position.y;

        if (self->unk4f3 == 0 && height_above_ground <= 40.0f)
        {
            level_direction = self->unk2b0;
            level_direction.y = 0.0f;
            func_004CF5E0(&level_direction);
            self->unk2b0 = level_direction;
            clear_vector((LibVector4*)&level_angles);
            func_004CEE30(&level_angles, &level_direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&level_angles);
            new_position.y = ground_level - 40.0f;
            self->unk60 = new_position;
        }

        Battle2D2660Object2* ground_node = self->unk510;

        if (ground_node != 0)
        {
            ground_node->unk24 = height_above_ground;
        }

        if (self->unk39d == 0 && self->unk3a9 == 0)
        {
            if (height_above_ground <= 200.0f)
            {
                emission = 1.0f;
            }
            else if (height_above_ground <= 350.0f)
            {
                emission = 1.0f - 0.006666667f * (height_above_ground - 200.0f);
            }
            else
            {
                emission = 0.0f;
            }

            Battle2B7510Object4* first_emitter = (Battle2B7510Object4*)get_effect_emitter(self->unk290, 1);

            if (first_emitter != 0)
            {
                first_emitter->unk3ec = 40.0f * emission;
            }

            Battle2B7510Object4* second_emitter = (Battle2B7510Object4*)get_effect_emitter(self->unk290, 2);

            if (second_emitter != 0)
            {
                second_emitter->unk3ec = 120.0f * emission;
            }
        }
    }
}

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2D2B30Object2;
struct Battle2D30A0Object4;
struct Battle2D3390Object2;
struct Battle2D3390Object6;
struct Battle3ADD30Object;

float func_004CCBE0(void* object0, void* object1);

struct Battle2D2B30Object9
{
    u8 unk00[0x8];
};

class Battle2D2B30Object5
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
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x127];
    float unk698;
    u8 unk69c[0x4EC];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D2B30Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x3C];
    Battle2D2B30Object2* unk2f08;
    s16 unk2f0c;
    s16 unk2f0e;
    s32 unk2f10;
};

struct Battle2D2B30Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2D2B30Object5* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2D2B30Object2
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
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    Battle2D2B30Object5* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
};

/**
 * @brief Update Kokuyousen: throw the blade at frame 41 and hold the motion until it is over.
 * @param self Nel.
 */
void update_kokuyousen_skill(Battle2D2B30Object5* self)
{
    Battle2D2B30Object6 settings;
    FieldVec4A start_position;
    FieldVec4A direction;
    FieldVec4A goal;
    FieldVec4A angles;
    FieldVec4A speed_settings;

    if (g_battle->status->phase >= 6)
    {
        self->unk2ec0 = 0;
    }

    switch (self->unk570)
    {
    case 0:
        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)&self->unk60;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)self->unk90;
        settings.unk18 = self->unk50;
        settings.unk20 = self;
        settings.unk24 = self->unkb88;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 41.0f))
        {
            Battle2D2B30Object2* made = (Battle2D2B30Object2*)new (0) BattleKokuyousenEffect;
            Battle2D2B30Object2* effect = made;

            if (effect != 0)
            {
                BattleActor* target_actor = self->unkb88;
                effect->unk334 = target_actor;
                effect->unk338 = self;
                ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
                s32 ability = self->unkcdf;
                effect->unk358 = 2;
                effect->unk35c = ability;
                set_flight_homing((Battle3C9A30Object*)&effect->unk460, 0, 0, 0.0f);
                effect->unk4f5 = 1;
                func_004CCBE0(self->unk90, &direction);
                start_position = self->unk60;

                start_position.x += 50.0f * direction.x;
                start_position.y -= 0.5f * self->unk698;
                start_position.z += 50.0f * direction.z;
                effect->unk60 = start_position;
                goal = target_actor->position;
                goal.y -= 0.5f * target_actor->height;
                turn_direction_by_yaw_pitch(&start_position, &goal, (Battle3AE190Object*)&direction, 0.0f, 0.20943952f);
                effect->unk2b0 = direction;
                effect->unk3a2 = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(effect->unk90, &angles);
                speed_settings.x = 38.87f;
                speed_settings.y = 0.0f;
                speed_settings.z = 38.87f;
                speed_settings.w = 0.0f;
                effect->unk460 = speed_settings;
                void* flight_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)3);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)4) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)2),
                                            battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)4), shape_data, 1) &
                        0xFF)
                    {
                        s32 effect_slot;
                        void* manager = (void*)(s32)g_battle->app->effects;
                        effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                        if (effect_slot >= 0)
                        {
                            float chain_bonus = from_sixteenths(self->func_slotC8());
                            has_failed = 0;
                            effect->unk394 = chain_bonus;
                            effect->unk350 = 16.0f;
                            effect->unk39a = 2;
                            effect->unk290 = 2;
                            effect->unk294 = effect_slot;
                            self->unk2f0e = 2;
                            self->unk2f0c = effect_slot;
                            self->unk2f10 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, effect_slot);
                        }
                    }
                }

                if (has_failed)
                {
                    effect->func_slot10();
                    effect = 0;
                    func_00121FE0(0);
                    func_00121FE0(0);
                }
            }

            self->unk2f08 = effect;
            self->unk2ec0 = 0;
            self->unk570++;
        }

        break;
    default:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
            resume_motion((BattlePartSet*)self->unk1f0);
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
