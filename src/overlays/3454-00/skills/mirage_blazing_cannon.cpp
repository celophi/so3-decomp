#include "overlays/3454-00/skills/mirage_blazing_cannon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2EB120Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
};

/**
 * @brief Stop the shot where it is and hit an actor.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_blazing_cannon(Battle2EB120Object* self, s32 origin, void* point, void* hit_actor)
{
    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
    set_flight_homing((Battle3C9A30Object*)&self->unk460, 0, 0, 0.0f);
    FieldVec4A velocity;
    clear_vector((LibVector4*)&velocity);
    self->unk460 = velocity;
    self->unk298 = 1;
    self->unk29c = 0;
    hit_actor_with_flight((Battle3C8990Object*)self, origin, (Battle3C8990Object2*)point, hit_actor);
}

struct Battle2EB1B0Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleMirageActor* unk20;
    BattleMirageActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2EB1B0Object
{
    FieldVec4A unk00;
};

/**
 * @brief Show an effect during Blazing Cannon. The first one appears in front of Mirage, the later ones at the given position.
 * @param self Actor to work on.
 * @param position Position of the effect.
 */
void show_mirage_blazing_cannon_hit(BattleMirageActor* self, Battle2EB1B0Object* position)
{
    Battle2EB1B0Object2 settings;
    FieldVec4A effect_position;
    FieldVec4A direction;

    if (g_battle->status->phase <= 5 && battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 120.0f && self->action_counter2 == 0)
    {
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk30 = 0;
        s32 data_offset = find_ability_slot(self, self->ability) * 8;
        settings.unk04 = 7;
        settings.unk00 = (s32)self + data_offset + 0xDA4;
        settings.unk08 = 8;

        if (self->action_counter3 != 0)
        {
            effect_position = position->unk00;
        }
        else
        {
            effect_position = self->position;
            func_004CCBE0(&self->rotation, &direction);
            effect_position.x += 60.0f * direction.x;
            effect_position.y -= 0.6f * self->height;
            effect_position.z += 60.0f * direction.z;
            self->action_counter3++;
        }

        settings.unk0c = (s32)&effect_position;
        settings.unk14 = (s32)&self->rotation;
        settings.unk20 = self;
        settings.unk24 = self;
        create_effect_from_settings((Battle3AC3F0Object5*)&settings);
        self->action_counter2 = 1;
    }
}

/**
 * @brief Stop Blazing Cannon early, end its particles and fade out its attack.
 * @param self Actor to work on.
 */
void stop_mirage_blazing_cannon(BattleMirageActor* self)
{
    self->ability_active = 0;
    BattleSequencer* ending_sequencer = self->sequencer;

    if (ending_sequencer != 0)
    {
        ending_sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* particles = self->skill_effect.object;

        if (particles != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                particles->unk1dd = 1;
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

    if (g_battle->status->phase <= 5)
    {
        Battle2BF720Object2* attack = self->combo_attack;

        if (attack != 0)
        {
            bool is_attack_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->combo_attack_pool, self->combo_attack_slot,
                                                            self->combo_attack_serial);

            if (is_attack_loaded != 0)
            {
                attack->unk3a9 = 1;
                attack->unk360 = 0x3D124925;
            }

            self->combo_attack = 0;
            self->combo_attack_pool = -1;
            self->combo_attack_slot = -1;
            self->combo_attack_serial = -1;
        }
    }
    else
    {
        self->combo_attack = 0;
    }
}

struct Battle2EB470Object15
{
    u8 unk00[0x8];
};

class Battle2EB470Object11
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
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[40];
    Battle2B2050Object* unk218;
    Battle2B2050Object* unk21c;
    u8 unk220[0x350];
    u8 unk570;
    s8 unk571;
    u8 unk572;
    u8 unk573;
    u8 unk574[0x614];
    void* unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2EB470Object15 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2EB470Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    BattleActor* unk2ecc;
    u8 unk2ed0[0x8];
    Battle2EB470Object5* unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    u8 unk2ee4[0xC];
    FieldVec4A unk2ef0;
    float unk2f00;
    float unk2f04;
    float unk2f08;
    float unk2f0c;
};

class Battle2EB470Object3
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
};

struct Battle2EB470Object4
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle2EB470Object12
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
    Battle2EB470Object11* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2EB470Object5
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[332];
    s32 unk33c;
    u8 unk340[0x54];
    float unk394;
    u8 unk398[0x12];
    s8 unk3aa;
};

class Battle2EB470Object9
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
    u8 unk90[352];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    Battle2EB470Object11* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x18];
    s32 unk378;
    float unk37c;
    s32 unk380;
    u8 unk384[0x8];
    s32 unk38c;
    u8 unk390[0x8];
    u8 unk398;
    u8 unk399[0x1];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    s8 unk4f6;
    u8 unk4f7[0x9];
    s32 unk500;
};

/**
 * @brief Run Mirage's Blazing Cannon. She rushes at the target, and if she reaches an opponent she hits it several times and shoots from both hands. The shots
 * repeat for as long as the player chains it.
 * @param self Actor to work on.
 */
void update_mirage_blazing_cannon(Battle2EB470Object11* self)
{
    FieldVec4A first_direction;
    FieldVec4A first_velocity;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A next_position;
    FieldVec4A reach_position;
    FieldVec4A last_position;
    FieldVec4A zero_velocity;
    Battle2EB470Object12 attack_settings;
    FieldVec4A attack_direction;
    FieldVec4A loop_direction;
    Battle2C6CB0Object6 homing;
    FieldVec4A shot_velocity;
    FieldVec4A shot_position;
    FieldVec4A shot_direction;
    FieldVec4A shot_angles;
    s32 turn_index;
    s32 move_index;
    Battle2B2050Object* hand_node;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
        self->unk570++;
        BattleSequencer* old_sequencer = self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
            self,
            (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)0xB));
        break;
    case 1:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            Battle2EB470Object3* particle_memory = (Battle2EB470Object3*)func_00100AC0(0x240, 0);

            if (particle_memory != 0)
            {
                particle_memory = (Battle2EB470Object3*)(s32)func_0039DE90((Battle39DE90Object*)particle_memory);
            }

            Battle2EB470Object3* particles = particle_memory;

            if (particles != 0)
            {
                bool has_failed = 1;
                u8 is_particle_loaded = particles->func_slot50(
                    battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)6), 0,
                    0);

                if (is_particle_loaded)
                {
                    void* effects = g_battle->app->effects;
                    s32 particle_slot = battle_add_effect((Battle243E90Object3*)effects, particles, (s32)1, (s32)2);

                    if (particle_slot >= 0)
                    {
                        particles->unkd0 = 2;
                        particles->unkd4 = particle_slot;
                        has_failed = 0;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = particle_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, particle_slot);
                    }
                }

                if (has_failed)
                {
                    particles->func_slot10();
                    particles = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2ec0 = particles;
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)52.0f);
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
            resume_motion((BattlePartSet*)self->unk1f0);
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk2f00 = 30.0f;
            self->unk2f04 = 0.08726646f;
            self->unk2f08 = 0.0f;
            func_004CCBE0(&self->unk90, &first_direction);
            vu0_scale_xyz(&first_velocity, &first_direction, 30.0f);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&first_velocity, (s32)0, (s32)1);
            self->unk2ef0 = self->unk60;
            self->unk570++;
        }

        break;
    case 2:
        float speed = self->unk2f00;
        speed += 0.5f * D_1B6688;
        speed = ee_min(speed, 40.0f);
        self->unk2f00 = speed;
        float turn_angle = self->unk2f04;
        turn_angle += 0.004363323f * D_1B6688;
        turn_angle = ee_min(turn_angle, 0.43633232f);
        self->unk2f04 = turn_angle;
        func_004CCBE0(&self->unk90, &direction);
        turn_direction_by_yaw_pitch(&self->unk60, (void*)((s32)self->unkb88 + 0x60), (Battle3AE190Object*)&direction, turn_angle, (float)0.0f);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(&self->unk90, &angles);
        vu0_scale_xyz(&velocity, &direction, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
        Battle2EB470Object3* trail_particles = self->unk2ec0;

        if (trail_particles != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded)
            {
                trail_particles->func_slot5C((s32)&self->unk60, 3);
            }
        }

        bool ends_rush = 0;
        reach_position = self->unk60;
        next_position = reach_position;
        reach_position.x += 150.0f * direction.x;
        reach_position.z += 150.0f * direction.z;
        bool has_hit = 0;

        if (battle_actor_is_down((BattleActor*)self->unkb88) || is_out_of_battle((const BattleObjectB84*)self->unkb88))
        {
            ends_rush = 1;
        }
        else
        {
            Battle2EB470Object4* characters = (Battle2EB470Object4*)g_battle->app->characters;
            s32 side = battle_get_side((BattleActor*)self->unkb88, self) & 0xFF;
            s32 actor_index = 0;

            while (actor_index < 0xB)
            {
                void* actor = (void*)characters->unk78[actor_index];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, self) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&reach_position, (BattleActor*)((s32)actor), 120.0f) != 0)
                {
                    self->unk2ecc = (BattleActor*)actor;
                    has_hit = ends_rush = 1;
                    break;
                }

                actor_index++;
            }

            if (!ends_rush)
            {
                last_position = self->unk2ef0;
                next_position.x += direction.x * speed;
                next_position.z += direction.z * speed;
                self->unk2ef0 = next_position;

                if (vector_distance(&last_position, &next_position) < 15.0f)
                {
                    ends_rush = 1;
                }
            }

            if (!ends_rush)
            {
                float rush_time = self->unk2f08 + D_1B6688;
                self->unk2f08 = rush_time;

                if (!(rush_time < 120.0f))
                {
                    ends_rush = 1;
                }
            }
        }

        if (ends_rush)
        {
            clear_vector((LibVector4*)&zero_velocity);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero_velocity, (s32)0, (s32)1);
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);

            if (has_hit)
            {
                if (g_battle->status->phase <= 5)
                {
                    Battle2EB470Object3* ended_particles = self->unk2ec0;

                    if (ended_particles != 0)
                    {
                        bool is_still_loaded =
                            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                        if (is_still_loaded)
                        {
                            ended_particles->unk1dd = 1;
                        }

                        self->unk2ec0 = 0;
                        self->unk2ec6 = -1;
                        self->unk2ec4 = -1;
                        self->unk2ec8 = -1;
                    }
                }
                else
                {
                    self->unk2ec0 = 0;
                }

                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)54.0f);
                BattleSequencer* rush_sequencer = self->unkbb8;

                if (rush_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, rush_sequencer, 20);
                    self->unkbb8 = 0;
                }

                self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]),
                                                          (s32)0xC));
                attack_settings.unk20 = 0;
                attack_settings.unk1c = 0;
                attack_settings.unk14 = 0;
                attack_settings.unk18 = 0;
                s32 attack_data = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                attack_settings.unk04 = 0;
                attack_settings.unk08 = 2;
                attack_settings.unk00 = attack_data;
                attack_settings.unk0c = 1;
                attack_settings.unk10 = (s32)&self->unk60;
                attack_settings.unk18 = (s32)&self->unk90;
                s32 owner = self->unk50;
                attack_settings.unk1c = owner;
                attack_settings.unk20 = 5;
                attack_settings.unk24 = self;
                attack_settings.unk28 = (s32)self->unk2ecc;
                attack_settings.unk2c = 2;
                attack_settings.unk30 = self->unkcdf;
                attack_settings.unk34 = 10.0f;
                Battle2EB470Object5* attack = (Battle2EB470Object5*)create_attack_from_settings((Battle3AC5F0Object5*)&attack_settings);

                if (attack != 0)
                {
                    attack->unk394 = from_sixteenths(self->func_slotC8());
                    attack->unk3aa = 1;
                    attack->unk33c = func_00473390(attack->unk50, D_3E05D0);
                    s32 first_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)16.0f, (float)21.0f);
                    s32 second_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)51.0f, (float)60.0f);
                    s32 third_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)94.0f, (float)102.0f);
                    s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)192.0f, (float)201.0f);
                    s32 last_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)233.0f, (float)251.0f);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, (u32)0x17E);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (u32)0x180);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (u32)0x17D);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, (u32)0x17D);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0x17E);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, (float)55.0f, (float)0.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (float)0.0f, (float)83.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (float)0.0f, (float)56.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, (float)0.0f, (float)36.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (float)60.0f, (float)25.0f);
                    set_attack_windows_down_chance((s32)attack, second_window, last_window, 0xFF);
                    self->unk2ede = attack_settings.unk3a;
                    self->unk2edc = attack_settings.unk38;
                    self->unk2ee0 = attack_settings.unk3c;
                }

                self->unk2ed8 = attack;
            }
            else
            {
                stop_mirage_blazing_cannon((BattleMirageActor*)self);
                battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            }

            self->unk570++;
            self->unk571 = 0;
            self->unk572 = 0;
            return;
        }

        break;
    case 0xB:
    case 7:
    case 5:
    case 3:
        self->unk571 = 0;
        u8 turn_step = self->unk570;

        if (turn_step <= 7)
        {
            turn_index = (turn_step - 3) >> 1;
        }
        else
        {
            turn_index = 4;
        }

        const Battle2B2050Object2* turn = &D_3E01F0[turn_index];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn->unk00))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unk2ecc, (float)turn->unk04);
            self->unk570++;
            return;
        }

        break;
    case 0xC:
    case 8:
    case 6:
    case 4:
        self->unk571 = 0;
        u8 move_step = self->unk570;

        if (move_step <= 8)
        {
            move_index = (move_step - 4) >> 1;
        }
        else
        {
            move_index = 4;
        }

        const Battle2B2050Object2* move = &D_3E01F0[move_index];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move->unk08))
        {
            Battle2EB470Object5* moved_attack = self->unk2ed8;

            if (moved_attack != 0)
            {
                func_004CCBE0(&self->unk90, &attack_direction);
                vu0_move_against_xyz(moved_attack->unk60, &self->unk60, &attack_direction, move->unk0c);
                const FieldVec4A* rotation = &self->unk90;
                moved_attack->unk90 = *rotation;
            }

            self->unk570++;
            return;
        }

        break;
    case 9:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 181.0f))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            BattleSequencer* combo_sequencer = self->unkbb8;

            if (combo_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, combo_sequencer, 20);
                self->unkbb8 = 0;
            }

            if (g_battle->status->phase == 4)
            {
                self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]),
                                                          (s32)0xD));
            }

            const Battle2B2050Object2* entry = &D_3E0220[0];
            battle_actor_turn_to_actor((BattleActor*)self, self->unk2ecc, (float)entry->unk04);
            self->unk572 = 0;
            self->unk2f0c = entry->unk08 - entry->unk00;
            self->unk573 = 0;
            self->unk570++;
            return;
        }

        break;
    case 10:
        if (self->unk573 == 0 && check_chain_input((BattlePlayerActor*)self, (s32)0x17, (s32)0, (u32)-1) != 0)
        {
            self->unk573 = 1;
        }

        switch (self->unk572)
        {
        case 0:
            float move_delay = self->unk2f0c - D_1B6688;
            self->unk2f0c = move_delay;

            if (move_delay <= 0.0f)
            {
                Battle2EB470Object5* loop_attack = self->unk2ed8;

                if (loop_attack != 0)
                {
                    bool is_attack_loaded =
                        battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ede, (s32)self->unk2edc, self->unk2ee0);

                    if (is_attack_loaded)
                    {
                        const Battle2B2050Object2* entry = &D_3E0220[0];
                        func_004CCBE0(&self->unk90, &loop_direction);
                        vu0_move_against_xyz(loop_attack->unk60, &self->unk60, &loop_direction, entry->unk0c);
                        const FieldVec4A* rotation = &self->unk90;
                        loop_attack->unk90 = *rotation;
                    }
                }

                self->unk572++;
            }

            break;
        case 1:
        case 2:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < D_3E023C[self->unk572]))
            {
                Battle2EB470Object9* shot = (Battle2EB470Object9*)new (0) BattleBlazingCannonShot;

                if (shot != 0)
                {
                    shot->unk334 = (s32)self->unk2ecc;
                    shot->unk338 = self;
                    ((Battle2B2F50Object2*)&shot->unk290)->func_slot2C();
                    s32 ability = self->unkcdf;
                    shot->unk358 = 2;
                    shot->unk35c = ability;
                    homing.unk00 = 0x3C8EFA35;
                    homing.unk08 = 0x3C8EFA35;
                    shot_velocity.x = 40.0f;
                    shot_velocity.z = 40.0f;
                    homing.unk04 = 0;
                    homing.unk0c = 0;
                    shot_velocity.y = 0.0f;
                    shot_velocity.w = 0.0f;
                    set_flight_homing((Battle3C9A30Object*)&shot->unk460, (s32)2, (Battle3C9A30Object2*)&homing, (float)30.0f);
                    shot->unk460 = shot_velocity;
                    shot->unk298 = 1;
                    shot->unk29c = 500.0f;
                    shot->unk4f5 = 1;

                    if (self->unk572 == 1)
                    {
                        hand_node = self->unk21c;
                    }
                    else
                    {
                        hand_node = self->unk218;
                    }

                    if (hand_node->unk61 == 0)
                    {
                        hand_node->func_slot60();
                    }

                    shot_position.x = hand_node->unk9c;
                    shot_position.y = hand_node->unkac;
                    shot_position.z = hand_node->unkbc;
                    shot_position.w = 1.0f;
                    shot->unk60 = shot_position;
                    func_004CCBE0(&self->unk90, &shot_direction);
                    shot_direction.y = -1.1f;
                    func_004CF5E0(&shot_direction);
                    shot->unk2b0 = shot_direction;
                    shot->unk3a2 = 0;
                    clear_vector((LibVector4*)&shot_angles);
                    func_004CEE30(&shot_angles, &shot_direction, 0.0f);
                    func_004CE4C0(shot->unk90, &shot_angles);
                    void* shot_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                    s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)4);
                    shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)5) - shape_data);
                    bool is_shot_unused = 1;

                    if (shape_data != 0)
                    {
                        if (shot->func_slot54(battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)3),
                                              battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)5), shape_data, 1) &
                            0xFF)
                        {
                            s32 shot_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, (s32)1, (s32)2);

                            if (shot_slot >= 0)
                            {
                                shot->unk39a = 1;
                                shot->unk290 = 2;
                                shot->unk294 = shot_slot;
                                set_motion_repeat((BattlePartSet*)shot->unk1f0, (u8)1);
                                shot->unk4f6 = 0;
                                shot->unk380 = 0x17D;
                                is_shot_unused = 0;
                                shot->unk398 |= 2;
                                shot->unk378 = 0;
                                shot->unk37c = 36.0f;
                                shot->unk398 |= 1;
                                shot->unk38c = 0xFF;
                                shot->unk398 |= 0x10;
                            }
                        }
                    }

                    if (is_shot_unused)
                    {
                        shot->func_slot10();
                        func_00121FE0(0);
                    }
                }

                self->unk572++;
            }

            break;
        }

        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            Battle2EB470Object5* held_attack = self->unk2ed8;

            if (held_attack != 0)
            {
                bool is_held_attack_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ede, (s32)self->unk2edc, self->unk2ee0);

                if (!is_held_attack_loaded)
                {
                    self->unk2ed8 = 0;
                    held_attack = 0;
                }
            }

            bool ends_loop = 1;

            if (g_battle->status->phase <= 5 && self->unk573 != 0 && pay_skill_step_fury((BattlePlayerActor*)self, 0x17, 0, 1) != 0)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)181.0f);

                if (held_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)held_attack->unk1f0, (float)127.0f);
                }

                const Battle2B2050Object2* entry = &D_3E0220[0];
                battle_actor_turn_to_actor((BattleActor*)self, self->unk2ecc, (float)entry->unk04);
                self->unk572 = 0;
                ends_loop = 0;
                self->unk2f0c = entry->unk08 - entry->unk00;
                self->unk573 = 0;
            }

            if (ends_loop)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)236.0f);

                if (held_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)held_attack->unk1f0, (float)182.0f);
                }

                set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
                BattleSequencer* loop_sequencer = self->unkbb8;

                if (loop_sequencer != 0)
                {
                    loop_sequencer->signal6 = 1;
                }

                BattleSequencer* released_sequencer = self->unkbb8;

                if (released_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, released_sequencer, 20);
                    self->unkbb8 = 0;
                }

                if (g_battle->status->phase == 4)
                {
                    self->unkbb8 = (BattleSequencer*)(s32)battle_start_sequencer(
                        self, (void*)battle_get_indexed_entry(
                                  (BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)0xE));
                }

                self->unk570++;
            }

            resume_motion((BattlePartSet*)self->unk1f0);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            BattleSequencer* finished_sequencer = self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
