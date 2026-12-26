#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;
class LibTransform;

class Battle2D9E70Object3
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
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleMariaActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0xA];
    s8 unk1e2;
    u8 unk1e3[0x75];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    s32 unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

struct Battle2D9E70Object7
{
    float unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Update Pluto Horn: aim, then fire 5, 7 or 10 lasers by the level of the ability. All but the first are scattered.
 */
void BattleMariaActor::update_pluto_horn_skill()
{
    s32 marker;
    FieldVec4A gun_position;
    FieldVec4A aim_direction;
    FieldVec4A zero;
    FieldVec4A direction;
    Battle2B17D0Object5 sine_cosine;
    FieldVec4A angles;
    FieldVec4A laser_position;
    Battle2D9E70Object7 flash_color;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, (u8)0);
        action_step++;
        release_sequencer(3);

        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(&this->ability_data[find_ability_slot(this->ability)]), (s32)4)));
        s32 level = get_ability_level(0x2A);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            action_counter3 = 0;
            return;
        case 3:
        case 2:
        case 1:
            action_counter3 = 5;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            action_counter3 = 7;
            return;
        default:
            action_counter3 = 10;
            return;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 8.0f))
        {
            action_step++;
            is_aiming = 1;
            aim_flags = 0x11;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            action_step = step + 1;
            return;
        }

        is_aiming = 1;
        aim_flags = 0x11;

        if (get_motion_marker(&part_set, (float*)&marker))
        {
            action_step++;
            LibTransform* gun_node = (LibTransform*)control_joint3;

            if (gun_node->matrix_ready == 0)
            {
                gun_node->update_transform_matrix();
            }

            gun_position.x = gun_node->transform.m[0][3];
            gun_position.y = gun_node->transform.m[1][3];
            gun_position.z = gun_node->transform.m[2][3];
            gun_position.w = 1.0f;
            aim_direction = this->aim_direction;
            resident_sound_play_at(g_sound, 0x162, sound_emitter, 0, 0, 0x7F, 0);
            void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
            clear_vector((LibVector4*)&zero);
            float yaw = battle_get_angle_between(&zero, &aim_direction, (u8)0);
            float pitch = battle_get_angle_between(&zero, &aim_direction, (u8)1);
            s32 laser_count = action_counter3;
            s32 laser_index = 0;

            while (laser_index < laser_count)
            {
                void* memory = operator new(640, 0);

                if (memory != 0)
                {
                    memory = (void*)(s32)func_003C7DA0((Battle3C7DA0Object*)memory);
                }

                Battle2D9E70Object3* laser = (Battle2D9E70Object3*)memory;

                if (laser != 0)
                {
                    laser->unk174 = (s32)target;
                    laser->unk178 = this;
                    ((Battle2B2F50Object2*)&laser->unkd0)->func_slot2C();
                    s32 ability = this->ability;
                    laser->unk198 = 2;
                    laser->unk19c = ability;
                    laser->unk276 = 1;
                    laser->unk264 = 800.0f;
                    laser->unk268 = 0x3AA3D70A;
                    laser->unk260 = 400.0f;
                    set_hit_flash((BattleEffectOwner*)&laser->unkd0, 0x11, 0);
                    laser->unk270 = 3;
                    laser->unk25c = 2000.0f;
                    float speed = 150.0f;
                    speed += 10.0f - 20.0f * battle_random_fraction();
                    laser->unk258 = speed;

                    if (laser_index != 0)
                    {
                        direction = aim_direction;
                        lib_compute_sine_cosine_pair_degree9(yaw + 0.017453292f * (24.0f - 48.0f * battle_random_fraction()), (LibVector4*)&sine_cosine);
                        direction.x = sine_cosine.unk08;
                        direction.z = sine_cosine.unk0c;
                        direction.y = lib_sine_degree9(pitch + 0.017453292f * (12.0f - 24.0f * battle_random_fraction()));
                        lib_normalize_vector3((float*)&direction);
                    }
                    else
                    {
                        direction = aim_direction;
                    }

                    laser->unkf0 = direction;
                    laser->unk1e2 = 0;
                    clear_vector((LibVector4*)&angles);
                    lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)laser->unk90, (const float*)&angles);
                    vu0_move_along_xyz(&laser_position, &gun_position, &direction, 60.0f);
                    bool has_failed = 1;
                    laser->unk60 = laser_position;

                    if (laser->func_slot50(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0), 0, 0) & 0xFF)
                    {
                        s32 effect_slot = g_battle->app->effects->add(laser, (s32)1, (s32)2);

                        if (effect_slot >= 0)
                        {
                            float chain_bonus = from_sixteenths(get_chain_bonus());
                            has_failed = 0;
                            laser->unk1d4 = chain_bonus;
                            laser->unkd0 = 2;
                            laser->unkd4 = effect_slot;
                        }
                    }

                    if (has_failed)
                    {
                        laser->func_slot10();
                        FlushCache(0);
                    }
                }

                laser_index++;
            }

            flash_color.unk00 = 255.0f;
            flash_color.unk04 = 0;
            flash_color.unk0c = 128.0f;
            flash_color.unk08 = 0;
            create_muzzle_flash((Battle2D6F30Object5*)&flash_color);
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
