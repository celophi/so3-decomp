#include "overlays/3454-00/skills/radiation_device.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2D30A0Object6
{
    u8 unk00[0x58];
    LibTransform* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x220];
    u8 unk290[32];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    s32 unk338;
    u8 unk33c[0x8];
    Battle2D30A0Object4* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xD8];
    s32 unk470;
};

class Battle2D30A0Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    s32 unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x80];
    float unk258;
    float unk25c;
    s32 unk260;
    float unk264;
    s32 unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

struct Battle2D30A0Object4
{
    s32 unk00[164];
    u8 unk290[1];
};

struct Battle2D30A0Object8
{
    u8 unk00[0x10];
};

/**
 * @brief Fire a laser from one of the floating bits, with a flash and a sound.
 * @param bit Floating bit.
 * @param target_actor Actor to shoot at.
 */
void shoot_radiation_bit_laser(void* bit, s32 target_actor)
{
    FieldVec4A start_position;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A laser_position;
    Battle2BE290Object4 settings;
    Battle2D30A0Object8 flash_rotation;
    FieldVec4A flash_color;
    Battle2D30A0Object6* self = (Battle2D30A0Object6*)bit;
    void* ability_data = (void*)self->unk470;
    start_position = self->unk60;
    direction = self->unk2b0;
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &direction, 0.0f);
    void* memory = (void*)func_00100AC0(640, 0);

    if (memory != 0)
    {
        memory = func_003C7DA0((Battle3C7DA0Object*)memory);
    }

    Battle2D30A0Object* laser = (Battle2D30A0Object*)memory;

    if (laser != 0)
    {
        laser->unk174 = target_actor;
        laser->unk178 = self->unk338;
        ((Battle2B2F50Object2*)&laser->unkd0)->func_slot2C();
        s32 attack_kind;
        s32 attack_index = self->unk35c;
        attack_kind = self->unk358;
        laser->unk198 = attack_kind;
        laser->unk19c = attack_index;
        laser->unk276 = 1;
        laser->unk264 = 450.0f;
        laser->unk268 = 0x3B11A2B4;
        set_hit_flash((Battle3B4160Object*)&laser->unkd0, 20, 0);
        laser->unk258 = 150.0f;
        laser->unk25c = 1000.0f;
        laser->unk260 = 0x43A6AAAB;
        laser->unk270 = 3;
        func_004CE4C0(laser->unk90, &angles);
        vu0_move_along_xyz(&laser_position, &start_position, &direction, 80.0f);
        bool has_failed = 1;
        laser->unk60 = laser_position;

        if (laser->func_slot50(battle_get_indexed_entry((BattleIndexedData*)ability_data, 4), 0, 0) & 0xFF)
        {
            s32 effect_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), laser, 1, 2);

            if (effect_slot >= 0)
            {
                has_failed = 0;
                laser->unk1d4 = self->unk394;
                laser->unkd0 = 2;
                laser->unkd4 = effect_slot;
            }
        }

        if (has_failed)
        {
            laser->func_slot10();
            func_00121FE0(0);
        }
    }

    settings.unk04 = 5;
    settings.unk08 = 6;
    settings.unk00 = (s32)ability_data;
    settings.unk0c = (s32)&start_position;
    settings.unk1c = 0;
    settings.unk18 = 0;
    settings.unk10 = 0;
    settings.unk14 = 0;
    settings.unk30 = 0;
    func_004CE4C0(&flash_rotation, &angles);
    settings.unk14 = (s32)&flash_rotation;
    settings.unk20 = self->unk338;
    settings.unk24 = target_actor;
    Battle2D30A0Object4* flash = (Battle2D30A0Object4*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

    if (flash != 0)
    {
        flash_color.x = 0.0f;
        s32 index;
        flash_color.y = 255.0f;
        flash_color.z = 255.0f;
        flash_color.w = 128.0f;

        for (index = 0; index < 2; index++)
        {
            Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter(flash->unk290, index & 0xFF);

            if (emitter != 0)
            {
                emitter->unk270 = flash_color;
            }
        }
    }

    s32 sound_index = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

    if (sound_index >= 0)
    {
        s32 sound = play_emitter_sound(self->unk58, 0x1A7, 0x7F, 0);
        Battle2D30A0Object4* sounds = self->unk344;

        if (sounds != 0)
        {
            sounds->unk00[sound_index] = sound;
        }
    }
}

struct Battle2D3390Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    Battle2D3390Object2* unk338;
    u8 unk33c[0x2C];
    float unk368;
    u8 unk36c;
    u8 unk36d[0xF3];
    FieldVec4A unk460;
    u8 unk470[0x4];
    s32 unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    u8 unk488[0x4];
    u8 unk48c;
    u8 unk48d;
    u8 unk48e;
};

struct Battle2D3390Object2
{
    u8 unk00[0x10];
    Battle2D3390Object6* unk10;
    u8 unk14[0x4C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1230];
    u8 unk55e;
    u8 unk55f[0x139];
    float unk698;
};

struct Battle2D3390Object6
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

class Battle2D3390Object4
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Gets the height of a target.
 * @param target The target.
 * @return The height.
 */
static inline float get_height(Battle2D3390Object2* target)
{
    return target->unk698;
}

static inline float get_height(BattleActor* target)
{
    return target->height;
}

/**
 * @brief Update one of the floating bits of Radiation Device.
 *
 * It floats around near Maria. While she attacks it flies to its place in the formation and shoots once at a random opponent. It ends when its time is up.
 *
 */
void BattleRadiationDeviceBit::update()
{
    Battle2D3390Object5* self = (Battle2D3390Object5*)this;
    float time;
    float speed;
    const FieldVec4A* own_position;
    s32 side;
    u8 opponent_count;
    Battle2D3390Object6* characters;
    s32 index;
    BattleActor* actor;
    BattleActor* chosen_actor;
    float marker;
    u8 opponents[11];

    FieldVec4A start_position;
    FieldVec4A start_direction;
    FieldVec4A formation_point;
    FieldVec4A caster_direction;
    FieldVec4A formation_direction;
    FieldVec4A formation_angles;
    FieldVec4A current_position;
    FieldVec4A goal;
    FieldVec4A shot_position;
    FieldVec4A actor_center;
    FieldVec4A shot_direction;
    FieldVec4A shot_angles;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A new_position;
    FieldVec4A ground_angles;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        if (g_battle->status->phase >= 6 && self->unk36c <= 1)
        {
            self->unk36c = 2;
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 82.0f);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        }

        func_003B2750((Battle3B2750Object11*)self);
        time = self->unk368;
        self->unk368 = time + D_1B6688;

        switch (self->unk36c)
        {
        case 0:
            if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < 50.0f)
            {
                start_position = self->unk60;
                start_direction = self->unk2b0;
                start_position.x += 2.0f * start_direction.x;
                start_position.z += 2.0f * start_direction.z;

                if (self->unk474 == 3)
                {
                    start_position.x += 0.5f * start_direction.z;
                    start_position.z -= 0.5f * start_direction.x;
                }
                else if (self->unk474 == 0)
                {
                    start_position.x -= 0.5f * start_direction.z;
                    start_position.z += 0.5f * start_direction.x;
                }

                self->unk60 = start_position;
                return;
            }

            get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

            if (!(marker < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk36c = 1;
                allocate_sound_slots((Battle3B5AC0Object2*)self->unk290, 2);
                return;
            }

            break;
        case 1:
            u8 caster_state = self->unk338->unk55e;

            if (caster_state == 5 || caster_state == 0xD)
            {
                if (self->unk48c == 0)
                {
                    self->unk48c = 1;
                    self->unk48e = 0;
                    func_004CCBE0(self->unk338->unk90, &caster_direction);
                    formation_point = self->unk338->unk60;
                    formation_point.y -= 25.0f + get_height(self->unk338);

                    switch (self->unk474)
                    {
                    case 0:
                        formation_point.x -= 60.0f * caster_direction.x;
                        formation_point.y -= 30.0f;
                        formation_point.z -= 60.0f * caster_direction.z;
                        formation_point.x -= 120.0f * caster_direction.z;
                        formation_point.z += 120.0f * caster_direction.x;
                        break;
                    case 1:
                        formation_point.x += 100.0f * caster_direction.x;
                        formation_point.z += 100.0f * caster_direction.z;
                        formation_point.x -= 60.0f * caster_direction.z;
                        formation_point.z += 60.0f * caster_direction.x;
                        break;
                    case 2:
                        formation_point.x += 100.0f * caster_direction.x;
                        formation_point.z += 100.0f * caster_direction.z;
                        formation_point.x += 60.0f * caster_direction.z;
                        formation_point.z -= 60.0f * caster_direction.x;
                        break;
                    default:
                        formation_point.x -= 60.0f * caster_direction.x;
                        formation_point.y -= 30.0f;
                        formation_point.z -= 60.0f * caster_direction.z;
                        formation_point.x += 120.0f * caster_direction.z;
                        formation_point.z -= 120.0f * caster_direction.x;
                        break;
                    }

                    self->unk460 = formation_point;
                    vu0_difference_xyz_vf1(&formation_direction, &self->unk60, &formation_point);
                    func_004CF5E0(&formation_direction);
                    self->unk2b0 = formation_direction;
                    clear_vector((LibVector4*)&formation_angles);
                    func_004CEE30(&formation_angles, &formation_direction, 0.0f);
                    func_004CE4C0(self->unk90, &formation_angles);
                    own_position = &self->unk60;
                    current_position = *own_position;
                    float exact_time = 0.04f * vector_distance(&current_position, &formation_point);
                    s32 whole_time = exact_time;

                    if (exact_time - whole_time != 0.0f)
                    {
                        whole_time++;
                    }

                    self->unk47c = whole_time;
                    self->unk480 = 0.0f;
                    self->unk478 = 0.0f;
                    self->unk48d = 0;
                }
            }
            else
            {
                self->unk48c = 0;
                self->unk48d = 0;
            }

            if (self->unk48c == 0 || self->unk48e != 0)
            {
                speed = 16.0f * D_1B6688;
                float time_left = self->unk478 - D_1B6688;
                self->unk478 = time_left;

                if (!(time_left <= 0.0f))
                {
                    goal = self->unk460;
                }
                else
                {
                    self->unk478 = 10.0f;
                    Battle2D3390Object2* followed_caster = self->unk338;
                    goal = followed_caster->unk60;
                    goal.x += 250.0f - 400.0f * battle_random_unit();
                    goal.y -= 100.0f + get_height(followed_caster) + 80.0f * battle_random_unit();
                    goal.z += 250.0f - 400.0f * battle_random_unit();
                    self->unk460 = goal;
                }
            }
            else
            {
                if (!(self->unk480 < self->unk47c))
                {
                    speed = 0.0f;

                    if (self->unk48d == 0)
                    {
                        opponent_count = 0;
                        self->unk48d = 1;
                        shot_position = self->unk460;
                        self->unk60 = shot_position;
                        Battle2D3390Object2* caster = self->unk338;
                        side = battle_get_side((BattleActor*)caster, caster) & 0xFF;
                        characters = self->unk338->unk10;
                        index = 0;

                        while (index < 0xB)
                        {
                            actor = characters->unk78[index];

                            if (actor != 0 && (side & 0xFF) != (battle_get_side(actor, self->unk338) & 0xFF) && !battle_actor_is_down(actor) &&
                                !is_out_of_battle((const BattleObjectB84*)actor))
                            {
                                opponents[opponent_count] = index;
                                opponent_count++;
                            }

                            index++;
                        }

                        if (opponent_count > 0)
                        {
                            float random = battle_random_unit();
                            s32 choice = opponent_count * random;

                            if (choice >= opponent_count)
                            {
                                choice = opponent_count - 1;
                            }

                            chosen_actor = characters->unk78[opponents[choice]];
                            const FieldVec4A* actor_position = &chosen_actor->position;
                            actor_center = *actor_position;
                            actor_center.y -= 0.5f * get_height(chosen_actor);
                            vu0_difference_xyz_vf1(&shot_direction, &shot_position, &actor_center);
                            func_004CF5E0(&shot_direction);
                            self->unk2b0 = shot_direction;
                            clear_vector((LibVector4*)&shot_angles);
                            func_004CEE30(&shot_angles, &shot_direction, 0.0f);
                            func_004CE4C0(self->unk90, &shot_angles);
                            shoot_radiation_bit_laser(self, (s32)chosen_actor);
                        }
                    }

                    if (!(self->unk480 < 14.0f + self->unk47c))
                    {
                        self->unk48e = 1;
                        return;
                    }
                }
                else
                {
                    speed = 25.0f * D_1B6688;
                }

                self->unk480 += D_1B6688;
            }

            if (self->unk48d == 0 || self->unk48e != 0)
            {
                direction = self->unk2b0;

                if (self->unk48c == 0 || self->unk48e != 0)
                {
                    turn_direction_toward(&self->unk60, &goal, (Battle3ADD30Object*)&direction, 0.1134464f, 0);
                    self->unk2b0 = direction;
                    clear_vector((LibVector4*)&angles);
                    func_004CEE30(&angles, &direction, 0.0f);
                    func_004CE4C0(self->unk90, &angles);
                }

                vu0_move_along_xyz(&new_position, &self->unk60, &direction, speed);

                BattleState* battle = g_battle;
                float ground_max_y = battle->ground_max_y;
                float ground_y = battle->ground_y;

                if (!(new_position.y < ground_y))
                {
                    float lowest_y = get_ground_height(&new_position) - 25.0f;

                    if (!(new_position.y < lowest_y))
                    {
                        new_position.y = lowest_y;
                        direction.y = 0.0f;
                        func_004CF5E0(&direction);
                        direction.y = -0.1f;
                        func_004CF5E0(&direction);
                        self->unk2b0 = direction;
                        clear_vector((LibVector4*)&ground_angles);
                        func_004CEE30(&ground_angles, &direction, 0.0f);
                        func_004CE4C0(self->unk90, &ground_angles);
                    }
                }

                self->unk60 = new_position;
            }

            if (!(time < self->unk484))
            {
                self->unk36c = 2;
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 82.0f);
                set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
                return;
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)self->unk1f0) && !has_live_particles((Battle3B5CC0Object7*)self->unk290))
            {
                ((Battle2D3390Object4*)self->unk290)->func_slot0C();
            }

            break;
        }
    }
}

/** @brief Destroy the object. */
BattleRadiationDeviceBit::~BattleRadiationDeviceBit()
{
}

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2D4100Object2;

extern u8 D_160B30[];
extern u8 D_160B54[];

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Stop Radiation Device if Maria is interrupted before the bits are out.
 * @param self Maria.
 */
void cancel_radiation_device(BattleMariaActor* self)
{
    if (g_battle->status->phase <= 5 && self->unkcc0 < 29.0f)
    {
        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer = (void*)(s32)self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        if (g_battle->status->phase <= 5)
        {
            self->ability_effect.release(0.035714287f);
        }
    }
}

struct Battle2D4100Object6
{
    u8 unk00[0x8];
};

struct Battle2D4100Object7
{
    Battle2D4100Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

class Battle2D4100Object4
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x127];
    float unk698;
    u8 unk69c[0x4EC];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x104];
    s32 unkcc0;
    u8 unkcc4[0xD];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D4100Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x58];
    float unk2f24;
    u8 unk2f28[0x18];
    Battle2D4100Object7 unk2f40[1];
};

struct Battle2D4100Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2D4100Object4* unk20;
    Battle2D4100Object4* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2D4100Object2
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
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    Battle2D4100Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xB5];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    u8 unk47c[0x8];
    float unk484;
    u8 unk488[0x4];
    s8 unk48c;
    s8 unk48d;
};

struct Battle2D4100Object2Layout
{
    const void* unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    const void* unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    Battle2D4100Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xB5];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    u8 unk47c[0x8];
    float unk484;
    u8 unk488[0x4];
    s8 unk48c;
    s8 unk48d;
};

struct Battle2D4100Object2LayoutInit : Battle2D4100Object2Layout
{
    Battle2D4100Object2LayoutInit()
    {
    (s32) func_003B3430(this);
    }

    ~Battle2D4100Object2LayoutInit();
};

struct Battle2D4100Object2LayoutMade : Battle2D4100Object2LayoutInit
{
    Battle2D4100Object2LayoutMade()
    {
    unk00 = D_160B30;
    unk2a8 = D_160B54;
    unk36c = 0;
    unk478 = 0;
    unk48c = 0;
    unk48d = 0;
    }
};

/**
 * @brief Update Radiation Device: release four bits in front of Maria at frame 29. They stay 300, 480 or 720 frames by the level of the ability.
 * @param self Maria.
 */
void update_radiation_device_skill(Battle2D4100Object4* self)
{
    Battle2D4100Object5 settings;
    FieldVec4A center;
    FieldVec4A direction;
    FieldVec4A new_rotation;
    FieldVec4A bit_position;
    bool has_failed;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        self->unk570++;
        self->unkcc0 = 0;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 9));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)&self->unk60;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)&self->unk90;
        settings.unk20 = self;
        settings.unk24 = self;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        s32 level = self->func_slot6C(50);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->unk2f24 = 0.0f;
            return;
        case 3:
        case 2:
        case 1:
            self->unk2f24 = 300.0f;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            self->unk2f24 = 480.0f;
            return;
        default:
            self->unk2f24 = 720.0f;
            return;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk570 = step + 1;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 29.0f))
        {
            self->unk570++;
            center = self->unk60;
            center.y -= 0.7f * self->unk698;
            new_rotation = self->unk90;
            func_004CCBE0(&new_rotation, &direction);
            center.x += 80.0f * direction.x;
            center.z += 80.0f * direction.z;
            void* bit_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];

            for (s32 i = 0; i < 4; i++)
            {
                Battle2D4100Object2* made = (Battle2D4100Object2*)new (0) Battle2D4100Object2LayoutMade;
                Battle2D4100Object2* effect = made;

                if (effect != 0)
                {
                    effect->unk334 = self->unkb88;
                    effect->unk338 = self;
                    ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
                    s32 ability = self->unkcdf;
                    effect->unk358 = 2;
                    effect->unk35c = ability;
                    effect->unk484 = self->unk2f24;
                    bit_position = center;

                    switch (i)
                    {
                    case 0:
                        bit_position.x -= 45.0f * direction.z;
                        bit_position.z += 45.0f * direction.x;
                        break;
                    case 1:
                        bit_position.x -= 15.0f * direction.z;
                        bit_position.x += 40.0f * direction.x;
                        float left_bit_z = bit_position.z + 15.0f * direction.x;
                        bit_position.z = left_bit_z;
                        bit_position.z = left_bit_z + 40.0f * direction.z;
                        break;
                    case 2:
                        bit_position.x += 15.0f * direction.z;
                        bit_position.x += 40.0f * direction.x;
                        float right_bit_z = bit_position.z - 15.0f * direction.x;
                        bit_position.z = right_bit_z;
                        bit_position.z = right_bit_z + 40.0f * direction.z;
                        break;
                    default:
                        bit_position.x += 45.0f * direction.z;
                        bit_position.z -= 45.0f * direction.x;
                        break;
                    }

                    effect->unk60 = bit_position;
                    effect->unk90 = new_rotation;
                    effect->unk2b0 = direction;
                    effect->unk3a2 = 0;
                    has_failed = 1;
                    effect->unk458 = 0;
                    effect->unk470 = (s32)bit_data;
                    effect->unk474 = i;

                    if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)bit_data, 2),
                                            battle_get_indexed_entry((BattleIndexedData*)bit_data, 3), 0, 0) &
                        0xFF)
                    {
                        void* manager = (void*)(s32)g_battle->app->effects;
                        s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                        if (effect_slot >= 0)
                        {
                            float chain_bonus = from_sixteenths(self->func_slotC8());
                            has_failed = 0;
                            effect->unk394 = chain_bonus;
                            effect->unk290 = 2;
                            effect->unk294 = effect_slot;
                            self->unk2f40[i].unk06 = 2;
                            self->unk2f40[i].unk04 = effect_slot;
                            self->unk2f40[i].unk08 = battle_get_effect_serial((Battle243E00Object2*)manager, 2, effect_slot);
                        }
                    }

                    if (has_failed)
                    {
                        effect->func_slot10();
                        effect = 0;
                        func_00121FE0(0);
                    }
                }

                self->unk2f40[i].unk00 = effect;
            }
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
