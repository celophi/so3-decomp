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

/**
 * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
 * @param index Distance to use.
 */
void BattleGeneralAttack::place_uraouka_sakkou(s32 index)
{
    FieldVec4A direction;
    FieldVec4A new_position;
    BattleActor* caster = (BattleActor*)attacker;
    rotation = caster->rotation;
    func_004CCBE0(&rotation, &direction);
    this->direction = direction;
    vu0_move_against_xyz(&new_position, &caster->position, &direction, D_3E0460[index]);
    new_position.y = get_ground_height(&new_position);
    position = new_position;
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
    ((BattleGeneralAttack*)self)->start_effect_sequencer(self->unk604, 0);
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

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        func_003C83D0((Battle3C83D0Object6*)this);

        switch (third_step)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                third_step = 1;
                return;
            }

            break;
        case 1:
            BattleActor* caster = (BattleActor*)attacker;
            FieldVec4A caster_position = caster->position;
            position = caster_position;
            FieldVec4A caster_rotation = caster->rotation;
            rotation = caster_rotation;
            break;
        case 2:
            if (!(battle_get_part_frame(&part_set) <= unk4d0))
            {
                hit_interval = 6.0f;
                third_step = 3;
                return;
            }

            break;
        case 3:
            if (!(battle_get_part_frame(&part_set) <= unk4f8))
            {
                hit_interval = 20.0f;
                third_step = 4;
                return;
            }

            break;
        case 4:
            if (!(battle_get_part_frame(&part_set) <= unk570))
            {
                hit_interval = 8.0f;
                third_step = 5;
            }

            break;
        }
    }
}

/**
 * @brief Stop Uraouka Sakkou: end its sounds and fade the attack out.
 */
void BattleNelActor::stop_uraouka_sakkou()
{
    ability_active = 0;
    BattleSequencer* running_sequencer = this->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle2D0EB0Object2;
float func_004CCBE0(void* object0, void* object1);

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
    BattleNelActor* unk338;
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
void update_uraouka_sakkou_skill(BattleNelActor* self)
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
        self->ability_effect.object = 0;
    }

    if (self->action_counter2 != 0)
    {
        float delay = self->unk2f48 - D_1B6688;
        self->unk2f48 = delay;

        if (delay <= 0.0f)
        {
            Battle2D0EB0Object2* waiting_effect = (Battle2D0EB0Object2*)self->ability_effect.object;

            if (waiting_effect != 0)
            {
                bool is_waiting_effect_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->ability_effect.pool, (s32)self->ability_effect.slot, self->ability_effect.serial);

                if (is_waiting_effect_loaded)
                {
                    ((BattleGeneralAttack*)waiting_effect)->place_uraouka_sakkou((self->action_counter2 - 1));
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            self->action_counter2 = 0;
        }
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        ((BattleNelActor*)self)->stop_nel_skill_effects();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleSequencer* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* ability_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5));
        Battle2D0EB0Object2* made = (Battle2D0EB0Object2*)new (0) BattleUraoukaSakkouEffect;
        Battle2D0EB0Object2* effect = made;

        if (effect != 0)
        {
            effect->unk334 = (s32)self->target;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->ability;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk399 = 10;
            start_position = self->position;
            effect->unk60 = start_position;
            start_rotation = self->rotation;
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
                        effect->unk394 = from_sixteenths(self->get_chain_bonus());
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
                        set_all_attack_windows_resistance((BattleGeneralAttack*)effect, 0x20);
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
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = effect_slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, effect_slot);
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

        self->ability_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)&self->part_set, (float*)&marker))
        {
            set_motion_repeat((BattlePartSet*)&self->part_set, (u8)1);
            self->unk2f40 = 30.0f;
            self->unk2f44 = 0.08726646f;
            self->action_step++;
            func_004CCBE0(&self->rotation, &run_direction);
            vu0_scale_xyz(&movement, &run_direction, 30.0f);
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&movement, 0, 1);
            self->previous_run_position = self->position;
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
        func_004CCBE0(&self->rotation, &direction);
        turn_direction_by_yaw_pitch(&self->position, (void*)((s32)self->target + 0x60), (FieldVec4A*)&direction, turn_rate, 0.0f);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(&self->rotation, &angles);
        vu0_scale_xyz(&run_movement, &direction, speed);
        knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&run_movement, 0, 1);
        func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)&self->position, 2, self->radius);
        Battle2D0EB0Object2* run_effect = (Battle2D0EB0Object2*)self->ability_effect.object;
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->ability_effect.pool, (s32)self->ability_effect.slot, self->ability_effect.serial);

        if (!is_loaded)
        {
            self->ability_effect.object = 0;
            run_effect = 0;
        }

        bool has_run_ended = 0;
        front_position = self->position;
        search_center = front_position;
        front_position.x += 100.0f * direction.x;
        front_position.z += 100.0f * direction.z;
        bool has_found_actor = 0;

        if (((BattleActor*)self->target)->is_down() || is_out_of_battle((const BattleObjectB84*)self->target))
        {
            has_run_ended = 1;
        }
        else
        {
            BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
            s32 side = battle_get_side((BattleActor*)self->target, self) & 0xFF;
            s32 index = 0;

            while (index < 0xB)
            {
                void* actor = (void*)(int)characters->actors[index];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, self) & 0xFF) && !((BattleActor*)actor)->is_down() &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&search_center, (BattleActor*)actor, 200.0f) != 0)
                {
                    if (run_effect != 0)
                    {
                        run_effect->unk334 = (s32)actor;
                    }

                    self->action_counter2 = 1;
                    self->strike_target = (s32)((BattleActor*)actor);
                    ((BattleActor*)self)->turn_to_actor((BattleActor*)actor, (float)0.05f);
                    self->unk2f48 = 3.0f;
                    has_found_actor = has_run_ended = 1;
                    break;
                }

                index++;
            }

            if (!has_found_actor)
            {
                previous_position = self->previous_run_position;
                self->previous_run_position = front_position;

                if (vector_distance(&previous_position, &front_position) < 15.0f)
                {
                    has_run_ended = 1;
                }
            }
        }

        if (has_run_ended)
        {
            clear_vector((LibVector4*)&no_movement);
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&no_movement, 0, 1);
            skip_motion_movement((BattlePartSet*)&self->part_set);
            set_motion_repeat((BattlePartSet*)&self->part_set, (u8)0);

            if (has_found_actor)
            {
                battle_set_part_frame((BattlePartSet*)&self->part_set, (float)61.0f);

                if (run_effect != 0)
                {
                    ((BattleGeneralAttack*)run_effect)->start_effect_sequencer(run_effect->unk604, (s32)0);
                    set_motion_repeat((BattlePartSet*)run_effect->unk1f0, (u8)0);
                    battle_set_part_frame((BattlePartSet*)run_effect->unk1f0, (float)61.0f);
                    run_effect->unk350 = 15.0f;
                    run_effect->unk36f = 2;
                }
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 0);
                self->ability_active = 0;
                BattleSequencer* stopped_sequencer = self->sequencer;

                if (stopped_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, stopped_sequencer, 3);
                    self->sequencer = 0;
                }

                if (run_effect != 0)
                {
                    run_effect->unk3a9 = 1;
                    run_effect->unk360 = 0x3D124925;
                    self->ability_effect.object = 0;
                }
            }

            BattleSequencer* looping_sequencer = self->sequencer;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signal7 = 1;
            }

            self->action_step++;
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

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < limit))
        {
            ((BattleActor*)self)->turn_to_actor((BattleActor*)self->strike_target, strike_entry->unk08);
            self->unk2f48 = strike_entry->unk04;
            self->action_step++;
            self->action_counter2 = strike + 1;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleUraoukaSakkouEffect::~BattleUraoukaSakkouEffect()
{
}
