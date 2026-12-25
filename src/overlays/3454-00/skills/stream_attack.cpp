#include "overlays/3454-00/skills/stream_attack.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B5570Object;
struct Battle2BF720Object2;
class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2C9920Object19;
class Battle2C9920Object5;
struct Battle3ADD30Object;

float func_004CCBE0(void* object0, void* object1);

struct Battle2C9920Object17
{
    u8 unk00[0x8];
};

struct Battle2C9920Object18
{
    Battle2BF720Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

class Battle2C9920Object11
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
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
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
    Battle2C9920Object17 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2C9920Object5* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x2C];
    Battle2C9920Object18 unk2ef8[15];
    u8 unk2fac[0x4];
    FieldVec4A unk2fb0;
    float unk2fc0;
    float unk2fc4;
    float unk2fc8;
    float unk2fcc;
    u8 unk2fd0[0x11];
    u8 unk2fe1;
    u8 unk2fe2[0x6];
    Battle2B5570Object* unk2fe8[2];
};

class Battle2C9920Object5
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
    Battle2C9920Object19* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    Battle2C9920Object11* unk338;
    s32 unk33c;
    u8 unk340[0x18];
    s32 unk358;
    s32 unk35c;
    s32 unk360;
    u8 unk364[0x30];
    float unk394;
    u8 unk398[0x7];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x3];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0xAD];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
};

struct Battle2C9920Object19
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle2C9920Object14
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2C9920Object11* unk20;
    Battle2C9920Object11* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2C9920Object13
{
    u8 unk00[0x10];
};

static inline bool is_attack_live(const Battle2C9920Object18* attack)
{
    BattleState* battle = g_battle;
    s32 kind = attack->unk06;
    s32 slot = attack->unk04;
    s32 serial = attack->unk08;
    return battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, kind, slot, serial);
}

static inline void set_origin(Battle2C9920Object5* object, s32 kind, s32 index)
{
    object->unk358 = kind;
    object->unk35c = index;
}

/**
 * @brief Update Stream Attack.
 *
 * Roger runs off in a random direction and steers at the target with a growing speed. When an opponent is near he starts the blow, else the skill ends. Two of
 * his models fade out during the blow and come back after it.
 *
 * @param self Roger.
 */
void update_stream_attack_skill(Battle2C9920Object11* self)
{
    float speed;
    float turn_rate;
    float fade_time;
    float return_time;
    BattleCharacterManager* characters;
    s32 side;
    bool is_actor_near;
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    Battle2C9920Object13 direction;
    FieldVec4A random_point;
    FieldVec4A zero;
    FieldVec4A angles;
    FieldVec4A movement;
    FieldVec4A run_direction;
    FieldVec4A run_angles;
    FieldVec4A run_movement;
    FieldVec4A current_position;
    FieldVec4A previous_position;
    FieldVec4A goal;
    FieldVec4A no_movement;
    FieldVec4A search_center;
    Battle2C9920Object14 settings;
    FieldVec4A fading_color;
    FieldVec4A returning_color;

    if (g_battle->status->phase >= 6)
    {
        u8 step = self->unk570;

        if (step >= 6 && step <= 7)
        {
            self->unk2fc8 = 0.0f;
            self->unk570 = 8;
        }
        else
        {
            self->unk570 = 9;
        }
    }

    u8 current_step = self->unk570;

    switch (current_step)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_live = is_attack_live(&self->unk2ef8[i]);

                if (is_live)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unk2fe1 = 0;
        void* current_sequencer = (void*)self->unkbb8;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0xB));
        Battle2C9920Object5* made = (Battle2C9920Object5*)new (0) BattleStreamAttackEffect;
        Battle2C9920Object5* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            set_origin(effect, 2, self->unkcdf);
            effect->unk50->unk7c = self->unk50;
            effect->unk3a5 = 1;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            effect->unk458 = 0;
            effect->unk460 = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7);
            effect->unk470 = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)8);
            s32 shell_shape = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6);
            s32 shell_shape_size = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7) - shell_shape;
            effect->unk464 = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5);
            effect->unk468 = shell_shape;
            effect->unk46c = shell_shape_size;
            start_position = self->unk60;
            effect->unk60 = start_position;
            start_rotation = self->unk90;
            effect->unk90 = start_rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2), shape_data, 1) &
                    0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)4);

                    if (effect_slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E06E0);
                        effect->unk39f = 1;
                        effect->unk3a1 = 1;
                        effect->unk298 = 3;
                        effect->unk29c = 0;
                        effect->unk290 = 4;
                        has_failed = 0;
                        effect->unk294 = effect_slot;
                        self->unk2ec6 = 4;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, effect_slot);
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
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 33.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.083333336f);
            self->unk570++;
        }

        break;
    case 2:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk2fc0 = 15.0f;
            self->unk2fc4 = 0.05235988f;
            self->unk2fcc = 0.0f;
            self->unk570++;
            func_004CCBE0(&self->unk90, &direction);
            clear_vector((LibVector4*)&random_point);
            clear_vector((LibVector4*)&zero);
            random_point.x = 1.0f - 2.0f * battle_random_fraction();
            random_point.z = 1.0f - 2.0f * battle_random_fraction();
            turn_direction_toward((void*)&zero, (void*)&random_point, (Battle3ADD30Object*)&direction, (float)1.0471976f, (s32)0);
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(&self->unk90, &angles);
            vu0_scale_xyz(&movement, &direction, 15.0f);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, (s32)0, (s32)1);
            self->unk2fb0 = self->unk60;
            return;
        }

        break;
    case 3:
        if (battle_actor_is_down(self->unkb88) || is_out_of_battle((const BattleObjectB84*)self->unkb88))
        {
            stop_stream_attack((BattleRogerActor*)self);
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            return;
        }

        speed = self->unk2fc0;
        speed += 0.4f * D_1B6688;
        speed = ee_min(speed, 30.0f);
        self->unk2fc0 = speed;
        turn_rate = self->unk2fc4;
        turn_rate += 0.0034906585f * D_1B6688;
        turn_rate = ee_min(turn_rate, 0.43633232f);
        self->unk2fc4 = turn_rate;
        func_004CCBE0(&self->unk90, &run_direction);
        turn_direction_by_yaw_pitch(&self->unk60, &self->unkb88->position, (Battle3AE190Object*)&run_direction, turn_rate, (float)0.0f);
        clear_vector((LibVector4*)&run_angles);
        func_004CEE30(&run_angles, &run_direction, 0.0f);
        func_004CE4C0(&self->unk90, &run_angles);
        vu0_scale_xyz(&run_movement, &run_direction, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&run_movement, (s32)0, (s32)1);
        Battle2C9920Object5* attack_effect = self->unk2ec0;
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

        if (!is_loaded)
        {
            self->unk2ec0 = 0;
            attack_effect = 0;
        }

        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)55.0f);

            if (attack_effect != 0)
            {
                battle_set_part_frame((BattlePartSet*)attack_effect->unk1f0, (float)55.0f);
            }

            resume_motion((BattlePartSet*)self->unk1f0);
        }

        bool is_time_up = 0;
        float run_time = self->unk2fcc + D_1B6688;
        self->unk2fcc = run_time;

        if (!(run_time < 100.0f))
        {
            is_time_up = 1;
        }

        bool must_stop = 0;

        if (battle_actor_is_down(self->unkb88) || is_out_of_battle((const BattleObjectB84*)self->unkb88))
        {
            must_stop = 1;
        }
        else
        {
            const FieldVec4A* position = &self->unk60;
            current_position = *position;
            previous_position = self->unk2fb0;
            self->unk2fb0 = current_position;
            goal = self->unkb88->position;
            goal.y = current_position.y;

            if (vector_distance(&current_position, &previous_position) < 5.0f || vector_distance(&current_position, &goal) < 50.0f || is_time_up)
            {
                clear_vector((LibVector4*)&no_movement);
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, (s32)0, (s32)1);
                search_center = current_position;
                current_position.x += 80.0f * run_direction.x;
                current_position.z += 80.0f * run_direction.z;
                characters = g_battle->app->characters;
                is_actor_near = 0;
                side = battle_get_side(self->unkb88, self) & 0xFF;
                s32 actor_index = 0;

                while (actor_index < 0xB)
                {
                    BattleActor* actor = characters->actors[actor_index];

                    if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, self) & 0xFF) && !battle_actor_is_down(actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&search_center, (BattleActor*)((s32)actor), 160.0f) != 0)
                    {
                        if (attack_effect != 0)
                        {
                            attack_effect->unk334 = actor;
                        }

                        battle_actor_turn_to_actor((BattleActor*)self, actor, (float)0.05f);
                        is_actor_near = 1;
                        break;
                    }

                    actor_index++;
                }

                skip_motion_movement((BattlePartSet*)self->unk1f0);
                set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);

                if (is_actor_near)
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)80.0f);

                    if (attack_effect != 0)
                    {
                        battle_set_part_frame((BattlePartSet*)attack_effect->unk1f0, (float)80.0f);
                    }

                    void* run_sequencer = (void*)self->unkbb8;

                    if (run_sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, run_sequencer, 20);
                        self->unkbb8 = 0;
                    }

                    self->unkbb8 = (s32)battle_start_sequencer(
                        self, (void*)battle_get_indexed_entry(
                                  (BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)0xC));
                    resume_motion((BattlePartSet*)self->unk1f0);
                    self->unk570++;
                }
                else
                {
                    must_stop = 1;
                }
            }
        }

        if (must_stop)
        {
            self->unkcd1 = 0;

            if (attack_effect != 0)
            {
                attack_effect->unk3a9 = 1;
                attack_effect->unk360 = 0x3EAAAAAB;
                self->unk2ec0 = 0;
            }

            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            void* stopped_sequencer = (void*)self->unkbb8;

            if (stopped_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, stopped_sequencer, 3);
                self->unkbb8 = 0;
            }

            resume_motion((BattlePartSet*)self->unk1f0);
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase <= 4)
        {
            settings.unk1c = 0;
            settings.unk18 = 0;
            settings.unk10 = 0;
            settings.unk14 = 0;
            settings.unk30 = 0;
            s32 effect_data = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            settings.unk00 = effect_data;
            settings.unk04 = 3;
            settings.unk08 = 4;
            settings.unk0c = (s32)&self->unk60;
            settings.unk14 = (s32)&self->unk90;
            settings.unk20 = self;
            settings.unk24 = self;
            (s32) create_effect_from_settings((Battle3AC3F0Object5*)&settings);
        }

        self->unk570++;
        break;
    case 5:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 107.0f))
        {
            if (self->unk2fe8[0] != 0)
            {
                self->unk2fe8[0]->func_slot84(2);
            }

            if (self->unk2fe8[1] != 0)
            {
                self->unk2fe8[1]->func_slot84(2);
            }

            self->unk2fc8 = 0.0f;
            self->unk570++;
            return;
        }

        break;
    case 6:
        fade_time = self->unk2fc8 + D_1B6688;

        if (!(fade_time < 5.0f))
        {
            fade_time = 5.0f;
            self->unk570 = current_step + 1;
        }

        s32 fading_index = 0;
        self->unk2fc8 = fade_time;

        while (fading_index < 2)
        {
            Battle2B5570Object* fading_model = self->unk2fe8[fading_index];

            if (fading_model != 0)
            {
                fading_color = fading_model->unk570;
                fading_color.w = 128.0f - 25.6f * fade_time;
                fading_model->unk570 = fading_color;
                fading_model->func_slot8C();
            }

            fading_index++;
        }

        break;
    case 7:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 174.0f))
        {
            self->unk2fc8 = 0.0f;
            self->unk570++;
            return;
        }

        break;
    case 8:
        return_time = self->unk2fc8 + D_1B6688;
        bool is_done = 0;

        if (!(return_time < 4.0f))
        {
            is_done = 1;
            return_time = 4.0f;
            self->unk570 = current_step + 1;
        }

        s32 returning_index = 0;
        self->unk2fc8 = return_time;

        while (returning_index < 2)
        {
            Battle2B5570Object* returning_model = self->unk2fe8[returning_index];

            if (returning_model != 0)
            {
                returning_color = returning_model->unk570;
                returning_color.w = 25.6f * return_time;
                returning_model->unk570 = returning_color;
                returning_model->func_slot8C();

                if (is_done)
                {
                    returning_model->func_slot84(0);
                }
            }

            returning_index++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            s32 release_delay = 60;

            switch (self->unk2fe1)
            {
            case 0:
                release_delay = 0;
                break;
            }

            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, release_delay);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleStreamAttackEffect::~BattleStreamAttackEffect()
{
}
