#include "overlays/3454-00/skills/adray.h"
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
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/adray_chaos_tide.h"
#include "overlays/3454-00/skills/adray_emotion_torrent.h"
#include "overlays/3454-00/skills/adray_sea_gate.h"
#include "overlays/3454-00/skills/adray_shot.h"
#include "overlays/3454-00/skills/adray_sirocco.h"
#include "overlays/3454-00/skills/adray_titan_fist.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Run Adray's cast of a spell. His motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_adray_spell(BattleAdrayActor* self)
{
    s32 marker;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(80, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 59.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 2:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            self->action_step++;
            set_motion_repeat(&self->part_set, 1);
            BattleIndexedData* skill_data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 started_slot = start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target, skill_data->block, 0);

            if (started_slot >= 0)
            {
                self->action_counter2 = started_slot;
                return;
            }

            self->action_counter2 = 0xFF;
            return;
        }

        break;
    case 3:
        void* magic_slot = (void*)self->action_counter2;

        if ((s32)magic_slot != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, magic_slot) != 0)
            {
                release_magic_slot((Battle264740Object*)g_battle->app->magic, (s32)magic_slot);
                set_motion_repeat(&self->part_set, 0);
                self->action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&self->part_set, 0);
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
        }

        break;
    }
}

struct Battle2F1B10Object4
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
    BattleAdrayActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle2F1B10Object3
{
    u8 unk00[0xC];
};

/**
 * @brief Run Adray's attack 13, which hits the ground in front of him.
 * @param self Actor to work on.
 */
void update_adray_dash_attack(BattleAdrayActor* self)
{
    s32 marker;
    Battle2F1B10Object3 resource;
    Battle2F1B10Object4 settings;
    FieldVec4A direction;
    FieldVec4A position;

    if (self->can_cancel != 0)
    {
        if (check_ability_cancel((Battle278710Object4*)self, 0))
        {
            return;
        }
    }

    switch (self->action_step)
    {
    case 0:
        if (get_motion_marker((BattlePartSet*)self->part_set.parts, (float*)&marker))
        {
            self->action_step++;
            settings.unk20 = 0;
            settings.unk1c = 0;
            settings.unk14 = 0;
            settings.unk18 = 0;
            set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
            settings.unk00 = (s32)&resource;
            settings.unk04 = 0x26;
            settings.unk08 = 40;
            settings.unk0c = 0x27;
            func_004CCBE0((void*)((s32)self->sound_emitter + 0x30), &direction);
            vu0_move_along_xyz(&position, (u8*)&self->position, &direction, 80.0f);
            float ground_height = get_ground_height(&position);
            settings.unk24 = self;
            settings.unk10 = (s32)&position;
            position.y = ground_height;
            settings.unk18 = (s32)&self->rotation;
            settings.unk20 = 9;
            settings.unk28 = (s32)self->target;
            settings.unk2c = 1;
            settings.unk30 = self->action;
            settings.unk34 = 60.0f;
            void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

            if (attack != 0)
            {
                add_attack_window((Battle3C8390Object2*)attack, 4, 5.0f, 33.0f);
                add_attack_window((Battle3C8390Object2*)attack, 8, 14.0f, 33.0f);
                resident_sound_play_at(g_sound, 440, self->sound_emitter, 0, 0, 0x7F, 0);
            }
        }

        break;
    default:
        break;
    }
}

struct Battle2F1CE0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[872];
    u8 unk558;
    u8 unk559[0x8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2364];
    Battle2F1CE0Object* unk2ef0;
    s16 unk2ef4;
    s16 unk2ef6;
    s32 unk2ef8;
    Battle2F1CE0Object4* unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

class Battle2F1CE0Object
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
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle2F1CE0Object6* unk334;
    Battle2F1CE0Object6* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0xC0];
    Battle2B2050Object* unk460;
};

class Battle2F1CE0Object4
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
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2F1CE0Object6* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0xC5];
    FieldVec4A unk460;
    u8 unk470[0x80];
    s8 unk4f0;
    u8 unk4f1[0x4];
    s8 unk4f5;
    s8 unk4f6;
    u8 unk4f7[0x1];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
    u8 unk504[0x14];
    s32 unk518;
    s32 unk51c;
    s32 unk520;
    u8 unk524[0xC];
    FieldVec4A unk530;
    s32 unk540;
    Battle2F1CE0Object* unk544;
    s32 unk548;
    s32 unk54c;
    s32 unk550;
};

struct Battle2F1CE0Object8
{
    u8 unk00[0x8];
};

struct Battle2F1CE0Object9
{
    u8 unk00[0x8];
};

/**
 * @brief Run Adray's charged shot: create the charge and the shot that starts from it.
 * @param self Actor to work on.
 */
void update_adray_charged_shot_attack(Battle2F1CE0Object6* self)
{
    Battle2F1CE0Object* charge;
    Battle2F1CE0Object4* shot;
    s32 shot_slot;
    void* effects;
    bool is_shot_unused;
    s32 shape_start;
    void* shot_effects;
    bool has_failed;
    Battle2B2050Object* ball_node;
    FieldVec4A position;
    Battle2F1CE0Object* new_charge;
    s32 charge_slot;
    Battle2F1CE0Object4* new_shot;
    s32 shape_data;

    Battle2F1CE0Object8 resource;
    Battle2F1CE0Object9 shot_resource;
    FieldVec4A velocity;
    FieldVec4A ball_position;

    switch (self->unk570)
    {
    case 0:
        new_charge = (Battle2F1CE0Object*)new (0) BattleAdrayCharge;
        charge = new_charge;

        if (charge != 0)
        {
            charge->unk334 = self;
            charge->unk338 = self;
            ((Battle2B2F50Object2*)&charge->unk290)->func_slot2C();
            position = self->unk60;
            charge->unk60 = position;
            charge->unk90 = self->unk90;
            set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
            has_failed = 1;

            if (charge->func_slot54(battle_get_indexed_entry((BattleIndexedData*)&resource, (s32)0x21),
                                    battle_get_indexed_entry((BattleIndexedData*)&resource, (s32)0x22), 0, 0) &
                0xFF)
            {
                effects = (void*)(s32)g_battle->app->effects;
                charge_slot = battle_add_effect((Battle243E90Object3*)effects, charge, 1, 2);

                if (charge_slot >= 0)
                {
                    charge->unk39f = 1;
                    has_failed = 0;
                    charge->unk298 = 3;
                    charge->unk29c = 0;
                    charge->unk290 = 2;
                    charge->unk294 = charge_slot;
                    self->unk2ef6 = 2;
                    self->unk2ef4 = charge_slot;
                    self->unk2ef8 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, charge_slot);
                }
            }

            if (has_failed)
            {
                charge->func_slot10();
                charge = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ef0 = charge;

        if (charge != 0)
        {
            new_shot = (Battle2F1CE0Object4*)new (0) BattleAdrayShot;
            shot = new_shot;

            if (shot != 0)
            {
                shot->unk334 = self->unkb88;
                shot->unk338 = self;
                ((Battle2B2F50Object2*)&shot->unk290)->func_slot2C();
                s32 action = self->unk561;
                shot->unk358 = 1;
                shot->unk35c = action;
                set_flight_homing((Battle3C9A30Object*)&shot->unk460, (s32)0, (Battle3C9A30Object2*)0, (float)0.0f);
                clear_vector((LibVector4*)&velocity);
                shot->unk460 = velocity;
                shot->unk298 = 1;
                shot->unk29c = 0x44548000;
                shot->unk4f5 = 1;
                ball_node = charge->unk460;

                if (ball_node->unk61 == 0)
                {
                    ball_node->func_slot60();
                }

                ball_position.x = ball_node->unk9c;
                ball_position.y = ball_node->unkac;
                ball_position.z = ball_node->unkbc;
                ball_position.w = 1.0f;
                shot->unk60 = ball_position;
                shot->unk90 = self->unk90;
                set_indexed_data((CachedDescriptorF2520*)&shot_resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
                shape_start = battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x24);
                shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x25) - shape_start);
                is_shot_unused = 1;

                if (shape_data != 0)
                {
                    if (shot->func_slot54(battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x23),
                                          battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x25), shape_data, 1) &
                        0xFF)
                    {
                        shot_effects = (void*)(s32)g_battle->app->effects;
                        shot_slot = battle_add_effect((Battle243E90Object3*)shot_effects, shot, 1, 2);

                        if (shot_slot >= 0)
                        {
                            s32 id = self->unk2ef8;
                            s32 slot = self->unk2ef4;
                            s32 kind = self->unk2ef6;
                            shot->unk544 = charge;
                            shot->unk548 = kind;
                            shot->unk54c = slot;
                            shot->unk550 = id;
                            shot->unk4f0 = 7;
                            shot->unk39a = 1;
                            shot->unk290 = 2;
                            shot->unk294 = shot_slot;
                            set_hit_flash((Battle3B4160Object*)&shot->unk290, (s8)0x26, (Battle3B4160Object2*)0);
                            shot->unk4f8 = 0;
                            shot->unk4f6 = 0;
                            self->unk2f02 = 2;
                            is_shot_unused = 0;
                            self->unk2f00 = shot_slot;
                            self->unk2f04 = battle_get_effect_serial((Battle243E00Object2*)shot_effects, (s32)2, shot_slot);
                        }
                    }
                }

                if (is_shot_unused)
                {
                    shot->func_slot10();
                    shot = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2efc = shot;
        }

        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 77.0f))
        {
            self->unk2efc = 0;
            self->unk570++;
        }

        break;
    }
}

struct Battle2F21C0Object6
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[116];
    Battle2B2050Object* unk264;
    u8 unk268[0x2F0];
    u8 unk558;
    u8 unk559[0x8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2364];
    Battle2CC6B0Object2* unk2ef0;
    s16 unk2ef4;
    s16 unk2ef6;
    s32 unk2ef8;
};

struct Battle2F21C0Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2F21C0Object6* unk20;
    Battle2F21C0Object6* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0x7];
};

class Battle2F21C0Object3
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
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    Battle2F21C0Object6* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
};

struct Battle2F21C0Object7
{
    u8 unk00[0xC];
};

struct Battle2F21C0Object8
{
    u8 unk00[0x8];
};

/**
 * @brief Run Adray's shot: an effect while he prepares, then a shot that flies straight at the target.
 * @param self Actor to work on.
 */
void update_adray_shot_attack(Battle2F21C0Object6* self)
{
    s32 marker;
    Battle2F21C0Object7 resource;
    Battle2F21C0Object8 shot_resource;
    Battle2F21C0Object9 settings;
    FieldVec4A velocity;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A target_position;
    FieldVec4A angles;

    switch (self->unk570)
    {
    case 0:
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)&resource;
        settings.unk04 = 0x1C;
        settings.unk08 = 0x1D;
        settings.unk0c = (s32)self->unk60;
        settings.unk30 = 0;
        settings.unk14 = (s32)self->unk90;
        settings.unk20 = self;
        settings.unk24 = self;
        Battle2CC6B0Object2* effect = (Battle2CC6B0Object2*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            effect->unk3a5 = 0;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->unk2ef6 = settings.unk2a;
            self->unk2ef4 = settings.unk28;
            self->unk2ef8 = settings.unk2c;
        }

        self->unk2ef0 = effect;
        self->unk570++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            Battle2F21C0Object3* shot = (Battle2F21C0Object3*)new (0) BattleGeneralFlight;

            if (shot != 0)
            {
                shot->unk334 = self->unkb88;
                shot->unk338 = self;
                ((Battle2B2F50Object2*)&shot->unk290)->func_slot2C();
                s32 action = self->unk561;
                shot->unk358 = 1;
                shot->unk35c = action;
                set_flight_homing((Battle3C9A30Object*)&shot->unk460, (s32)0, (Battle3C9A30Object2*)0, (float)0.0f);
                velocity.y = 0.0f;
                velocity.x = 40.0f;
                velocity.z = 40.0f;
                velocity.w = 0.0f;
                shot->unk460 = velocity;
                shot->unk298 = 1;
                shot->unk29c = 0x44548000;
                shot->unk4f5 = 1;
                Battle2B2050Object* hand_node = self->unk264;

                if (hand_node->unk61 == 0)
                {
                    hand_node->func_slot60();
                }

                position.x = hand_node->unk9c;
                position.y = hand_node->unkac;
                position.z = hand_node->unkbc;
                position.w = 1.0f;
                func_004CCBE0(self->unk90, &direction);
                position.x += 30.0f * direction.x;
                position.z += 30.0f * direction.z;
                shot->unk60 = position;
                target_position = self->unkb88->position;
                target_position.y -= 0.5f * self->unkb88->height;
                turn_direction_by_yaw_pitch(&position, &target_position, (Battle3AE190Object*)&direction, (float)0.0f, (float)0.20943952f);
                shot->unk2b0 = direction;
                shot->unk3a2 = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(shot->unk90, &angles);
                set_indexed_data((CachedDescriptorF2520*)&shot_resource, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[self->unk558]);
                s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x1F);
                s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x20) - shape_start);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (shot->func_slot54(battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)30),
                                          battle_get_indexed_entry((BattleIndexedData*)&shot_resource, (s32)0x20), shape_data, 1) &
                        0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), shot, 1, 2);

                        if (slot >= 0)
                        {
                            shot->unk39a = 1;
                            shot->unk290 = 2;
                            shot->unk294 = slot;
                            set_hit_flash((Battle3B4160Object*)&shot->unk290, (s8)20, (Battle3B4160Object2*)0);
                            has_failed = 0;
                            resident_sound_play_at(g_sound, 530, self->unk58, 0, 0, 0x7F, 0x1F40);
                        }
                    }
                }

                if (has_failed)
                {
                    shot->func_slot10();
                    func_00121FE0(0);
                }
            }

            self->unk2ef0 = 0;
            self->unk570++;
        }

        break;
    }
}

/** @brief Run Adray's normal attacks by action number. */
void BattleAdrayActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    switch (action)
    {
    case 0xC:
        update_dash_attack_loop(this, 16.0f, 18.0f);
        break;
    case 0xD:
        update_adray_dash_attack(this);
        break;
    case 2:
        update_adray_shot_attack((Battle2F21C0Object6*)this);
        break;
    case 8:
        update_adray_charged_shot_attack((Battle2F1CE0Object6*)this);
        break;
    }

    this->BattlePlayerActor::update_attack();
}

/** @brief Run the battle skill or spell in use, unless it was canceled into another one. */
void BattleAdrayActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x6B:
            update_adray_sirocco(this);
            return;
        case 0x6C:
            update_adray_titan_fist((Battle2F3850Object4*)this);
            return;
        case 0x6D:
            update_adray_chaos_tide((Battle2F3190Object5*)this);
            return;
        case 110:
            update_adray_sea_gate((Battle2F0E00Object3*)this);
            return;
        case 0x6F:
            update_adray_emotion_torrent((Battle2F0510Object3*)this);
            return;
        default:
            update_adray_spell(this);
            break;
        }
    }
}

/**
 * @brief End the sequence and the effects that an earlier battle skill left behind.
 * @param self Actor to work on.
 */
void reset_adray_skill_effects(BattleAdrayActor* self)
{
    self->ability_active = 0;
    self->unkcda = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    self->titan_fist_effect.release(0.035714287f);

    self->sea_gate_effect.release(0.083333336f);

    stop_adray_emotion_torrent_effects(self);
}

struct Battle2F28D0Object3
{
    Battle2F28D0Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2F28D0Object : public BattlePlayerActor
{
    Battle2F28D0Object3 unk2ec0[1];
};

struct Battle2F28D0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x41];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
};

/**
 * @brief Stop the battle skill early and fade out its effects.
 * @param self Actor to work on.
 * @param count Number of effects the skill uses.
 */
void stop_adray_skill(Battle2F28D0Object* self, s32 count)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;
    Battle2F28D0Object* self2 = self;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self2->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        for (s32 i = 0; i < count; i++)
        {
            Battle2F28D0Object2* effect = self2->unk2ec0[i].unk00;

            if (effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self2->unk2ec0[i].unk06, self2->unk2ec0[i].unk04,
                                                         self2->unk2ec0[i].unk08);

                if (is_loaded)
                {
                    effect->unk3a5 = 0;
                    effect->unk3a6 = 0;
                    effect->unk3a7 = 0;
                    effect->unk3a9 = 1;
                    effect->unk360 = 0x3D124925;
                }

                self2->unk2ec0[i].unk00 = 0;
                self2->unk2ec0[i].unk06 = -1;
                self2->unk2ec0[i].unk04 = -1;
                self2->unk2ec0[i].unk08 = -1;
            }
        }
    }
    else
    {
        s32 index = 0;

        while (index < count)
        {
            self2->unk2ec0[index].unk00 = 0;
            index++;
        }
    }
}

/**
 * @brief Clean up after a battle skill or attack that was interrupted, then do what every player character does on a state change.
 * @param self Actor to work on.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void change_adray_state(BattleAdrayActor* self, u8 new_state, s32 old_state)
{
    if (self->ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if ((u32)(state - 6) > 1 && state != 0x10)
        {
            if (self->cancel_buttons != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:

            switch (self->ability)
            {
            case 0x6D:
                stop_adray_skill((Battle2F28D0Object*)self, 2);
                break;
            case 0x6F:
                stop_adray_emotion_torrent(self);
                break;
            default:
                stop_adray_skill((Battle2F28D0Object*)self, 1);
                break;
            }
        }
    }
    else if ((old_state & 0xFF) == 5 && g_battle->status->phase <= 5)
    {
        self->charge_effect.release(0.06666667f);

        Battle2F13A0Object* shot = self->shot;

        if (shot != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->shot_pool, self->shot_slot, self->shot_serial);

            if (is_loaded)
            {
                shot->unk4f8 = 0;

                if (battle_get_part_frame((BattlePartSet*)shot->unk1f0) <= 95.0f)
                {
                    set_motion_repeat((BattlePartSet*)shot->unk1f0, 0);
                    battle_set_part_frame((BattlePartSet*)shot->unk1f0, 95.0f);
                    shot->unk298 = 1;
                    shot->unk29c = 0;
                    FieldVec4A velocity;
                    clear_vector((LibVector4*)&velocity);
                    shot->unk460 = velocity;
                }
            }

            self->shot = 0;
            self->shot_pool = -1;
            self->shot_slot = -1;
            self->shot_serial = -1;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, old_state);
}

struct Battle2F2C80Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x8];
    s32 unk2efc;
    u8 unk2f00[0x8];
    s32 unk2f08;
    u8 unk2f0c[0x8];
    s32 unk2f14;
    u8 unk2f18[0x8];
    s32 unk2f20;
    u8 unk2f24[0x8];
    s32 unk2f2c;
};

/**
 * @brief Construct Adray with no running effects.
 * @param self Actor to work on.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_adray_actor(Battle2F2C80Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_161B30;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2efc = 0;
    self->unk2f08 = 0;
    self->unk2f14 = 0;
    self->unk2f20 = 0;
    self->unk2f2c = 0;
    return self;
}
