#include "overlays/3454-00/skills/uraouka_sakkou.h"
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
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2D0B70Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
};

/**
 * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
 * @param self Attack to place.
 * @param index Distance to use.
 */
void place_uraouka_sakkou(BattleGeneralAttack* self, s32 index)
{
    FieldVec4A direction;
    FieldVec4A new_position;
    Battle2D0B70Object* caster = (Battle2D0B70Object*)self->unk338;
    self->rotation = caster->unk90;
    func_004CCBE0(&self->rotation, &direction);
    self->direction = direction;
    vu0_move_against_xyz(&new_position, caster->unk60, &direction, D_3E0460[index]);
    new_position.y = get_ground_height(&new_position);
    self->position = new_position;
}

struct Battle2D0C20Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[352];
    float unk350;
    u8 unk354[0x1B];
    s8 unk36f;
    u8 unk370[0x294];
    void* unk604;
};

/**
 * @brief Start the strikes of Uraouka Sakkou: start its sounds and go to the part of the motion after the run.
 * @param self Attack effect.
 */
void start_uraouka_sakkou_strikes(Battle2D0C20Object* self)
{
    start_effect_sequencer((BattleGeneralAttack*)self, self->unk604, 0);
    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
    battle_set_part_frame((BattlePartSet*)self->unk1f0, 61.0f);
    self->unk350 = 15.0f;
    self->unk36f = 2;
}

/**
 * @brief Update the attack: follow Nel while she runs, and change the time between two hits from strike to strike.
 */
void BattleUraoukaSakkouEffect::update()
{
    s32 marker;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C83D0((Battle3C83D0Object6*)this);

        switch (unk36f)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                unk36f = 1;
                return;
            }

            break;
        case 1:
            BattleActor* caster = (BattleActor*)unk338;
            FieldVec4A caster_position = caster->position;
            position = caster_position;
            FieldVec4A caster_rotation = caster->rotation;
            rotation = caster_rotation;
            break;
        case 2:
            if (!(battle_get_part_frame(&part_set) <= unk4d0))
            {
                hit_interval = 6.0f;
                unk36f = 3;
                return;
            }

            break;
        case 3:
            if (!(battle_get_part_frame(&part_set) <= unk4f8))
            {
                hit_interval = 20.0f;
                unk36f = 4;
                return;
            }

            break;
        case 4:
            if (!(battle_get_part_frame(&part_set) <= unk570))
            {
                hit_interval = 8.0f;
                unk36f = 5;
            }

            break;
        }
    }
}

/**
 * @brief Stop Uraouka Sakkou: end its sounds and fade the attack out.
 * @param self Nel.
 */
void stop_uraouka_sakkou(BattleNelActor* self)
{
    self->ability_active = 0;
    BattleSequencer* running_sequencer = self->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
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
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle2D0EB0Object2;
struct Battle2D0EB0Object5;

float func_004CCBE0(void* object0, void* object1);

struct Battle2D0EB0Object11
{
    u8 unk00[0x8];
};

class Battle2D0EB0Object7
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x4C];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    void* unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D0EB0Object11 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2D0EB0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    BattleActor* unk2ecc;
    u8 unk2ed0[0x60];
    FieldVec4A unk2f30;
    float unk2f40;
    float unk2f44;
    float unk2f48;
};

class Battle2D0EB0Object2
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

    virtual void func_slot50();

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2D0EB0Object7* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    s32 unk360;
    u8 unk364[0xB];
    s8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0x1];
    s8 unk399;
    u8 unk39a[0xF];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0x259];
    void* unk604;
};

struct Battle2D0EB0Object5
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle2D0EB0Object6
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle2D0EB0Object6 D_3E0420[];

struct Battle2D0EB0Object8
{
    u8 unk00[0x10];
};

/**
 * @brief Update Uraouka Sakkou.
 *
 * Nel runs at the target and gets faster. When an opponent is near she starts a row of strikes and turns to it before each of them, else the skill ends.
 *
 * @param self Nel.
 */
void update_uraouka_sakkou_skill(Battle2D0EB0Object7* self)
{
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    Battle2D0EB0Object8 run_direction;
    FieldVec4A movement;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A run_movement;
    FieldVec4A front_position;
    FieldVec4A search_center;
    FieldVec4A previous_position;
    FieldVec4A no_movement;
    bool has_failed;
    s32 third_window;

    if (g_battle->status->phase >= 6)
    {
        self->unk2ec0 = 0;
    }

    if (self->unk571 != 0)
    {
        float delay = self->unk2f48 - D_1B6688;
        self->unk2f48 = delay;

        if (delay <= 0.0f)
        {
            Battle2D0EB0Object2* waiting_effect = self->unk2ec0;

            if (waiting_effect != 0)
            {
                bool is_waiting_effect_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_waiting_effect_loaded)
                {
                    place_uraouka_sakkou((BattleGeneralAttack*)waiting_effect, (self->unk571 - 1));
                }
                else
                {
                    self->unk2ec0 = 0;
                }
            }

            self->unk571 = 0;
        }
    }

    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        BattleSequencer* old_sequencer = self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5));
        Battle2D0EB0Object2* made = (Battle2D0EB0Object2*)new (0) BattleUraoukaSakkouEffect;
        Battle2D0EB0Object2* effect = made;

        if (effect != 0)
        {
            effect->unk334 = (s32)self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk399 = 10;
            start_position = self->unk60;
            effect->unk60 = start_position;
            start_rotation = self->unk90;
            effect->unk90 = start_rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2) - shape_source);
            has_failed = 1;

            if (shape_data != 0)
            {
                u8 is_effect_ready = effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                                         battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2), shape_data, 1);

                if (is_effect_ready)
                {
                    void* manager = g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)2);

                    if (effect_slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk604 = (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6);
                        effect->unk290 = 2;
                        has_failed = 0;
                        effect->unk294 = effect_slot;
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E0B60);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 67.0f, 77.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 88.0f, 97.0f);
                        third_window = add_attack_window((Battle3C8390Object2*)effect, 4, 112.0f, 125.0f);
                        s32 fourth_window = add_attack_window((Battle3C8390Object2*)effect, 4, 146.0f, 170.0f);
                        s32 fifth_window = add_attack_window((Battle3C8390Object2*)effect, 4, 188.0f, 204.0f);
                        s32 sixth_window = add_attack_window((Battle3C8390Object2*)effect, 4, 215.0f, 226.0f);
                        s32 seventh_window = add_attack_window((Battle3C8390Object2*)effect, 4, 265.0f, 270.0f);
                        s32 last_window = add_attack_window((Battle3C8390Object2*)effect, 4, 300.0f, 350.0f);
                        set_all_attack_windows_resistance((Battle3C8150Object2*)effect, 0x20);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, third_window, 40.0f, 0.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, fourth_window, 17.0f, 15.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, fourth_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, fifth_window, 38.0f, 45.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, fifth_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, sixth_window, 32.0f, 45.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, sixth_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, seventh_window, 50.0f, 40.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, seventh_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 10.0f, 10.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 0xFF);
                        self->unk2ec6 = 2;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, effect_slot);
                    }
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

        self->unk2ec0 = effect;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk2f40 = 30.0f;
            self->unk2f44 = 0.08726646f;
            self->unk570++;
            func_004CCBE0(&self->unk90, &run_direction);
            vu0_scale_xyz(&movement, &run_direction, 30.0f);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, 0, 1);
            self->unk2f30 = self->unk60;
        }

        break;
    case 2:
        float speed = self->unk2f40;
        speed += 0.5f * D_1B6688;
        speed = ee_min(speed, 40.0f);
        self->unk2f40 = speed;
        float turn_rate = self->unk2f44;
        turn_rate += 0.004363323f * D_1B6688;
        turn_rate = ee_min(turn_rate, 0.43633232f);
        self->unk2f44 = turn_rate;
        func_004CCBE0(&self->unk90, &direction);
        turn_direction_by_yaw_pitch(&self->unk60, (void*)((s32)self->unkb88 + 0x60), (Battle3AE190Object*)&direction, turn_rate, 0.0f);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(&self->unk90, &angles);
        vu0_scale_xyz(&run_movement, &direction, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&run_movement, 0, 1);
        func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)&self->unk60, 2, self->unk520);
        Battle2D0EB0Object2* run_effect = self->unk2ec0;
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

        if (!is_loaded)
        {
            self->unk2ec0 = 0;
            run_effect = 0;
        }

        bool has_run_ended = 0;
        front_position = self->unk60;
        search_center = front_position;
        front_position.x += 100.0f * direction.x;
        front_position.z += 100.0f * direction.z;
        bool has_found_actor = 0;

        if (battle_actor_is_down((BattleActor*)self->unkb88) || is_out_of_battle((const BattleObjectB84*)self->unkb88))
        {
            has_run_ended = 1;
        }
        else
        {
            Battle2D0EB0Object5* characters = (Battle2D0EB0Object5*)g_battle->app->characters;
            s32 side = battle_get_side((BattleActor*)self->unkb88, self) & 0xFF;
            s32 index = 0;

            while (index < 0xB)
            {
                void* actor = (void*)characters->unk78[index];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, self) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&search_center, (BattleActor*)actor, 200.0f) != 0)
                {
                    if (run_effect != 0)
                    {
                        run_effect->unk334 = (s32)actor;
                    }

                    self->unk571 = 1;
                    self->unk2ecc = (BattleActor*)actor;
                    battle_actor_turn_to_actor((BattleActor*)self, (BattleActor*)actor, (float)0.05f);
                    self->unk2f48 = 3.0f;
                    has_found_actor = has_run_ended = 1;
                    break;
                }

                index++;
            }

            if (!has_found_actor)
            {
                previous_position = self->unk2f30;
                self->unk2f30 = front_position;

                if (vector_distance(&previous_position, &front_position) < 15.0f)
                {
                    has_run_ended = 1;
                }
            }
        }

        if (has_run_ended)
        {
            clear_vector((LibVector4*)&no_movement);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, 0, 1);
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);

            if (has_found_actor)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)61.0f);

                if (run_effect != 0)
                {
                    start_effect_sequencer((BattleGeneralAttack*)run_effect, run_effect->unk604, (s32)0);
                    set_motion_repeat((BattlePartSet*)run_effect->unk1f0, (u8)0);
                    battle_set_part_frame((BattlePartSet*)run_effect->unk1f0, (float)61.0f);
                    run_effect->unk350 = 15.0f;
                    run_effect->unk36f = 2;
                }
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 0);
                self->unkcd1 = 0;
                BattleSequencer* stopped_sequencer = self->unkbb8;

                if (stopped_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, stopped_sequencer, 3);
                    self->unkbb8 = 0;
                }

                if (run_effect != 0)
                {
                    run_effect->unk3a9 = 1;
                    run_effect->unk360 = 0x3D124925;
                    self->unk2ec0 = 0;
                }
            }

            BattleSequencer* looping_sequencer = self->unkbb8;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signal7 = 1;
            }

            self->unk570++;
            return;
        }

        break;
    case 6:
    case 5:
    case 4:
    case 3:
        s32 strike = step - 2;
        Battle2D0EB0Object6* strike_entry = &D_3E0420[strike];
        float limit = strike_entry->unk00;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < limit))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unk2ecc, strike_entry->unk08);
            self->unk2f48 = strike_entry->unk04;
            self->unk570++;
            self->unk571 = strike + 1;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* last_sequencer = self->unkbb8;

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
BattleUraoukaSakkouEffect::~BattleUraoukaSakkouEffect()
{
}
