#include "overlays/3253-00/enemies/bat.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle34FBC0Object5;
struct Battle350230Object;
struct Battle350230Object5;
class Battle350230Object9;

extern u8 D_3E54C0[];
extern FieldVec4A D_3E54D0[];
extern float D_3E54E0[];
extern float D_3E54E4[];
extern float D_3E54E8[];
extern float D_3E54EC[];
extern float D_3E54F0[];
extern float D_3E54F4[];
extern const float D_3E54F8;
extern u8 D_3E5520[];

float func_004E7600(void* object0, void* object1);

class Battle34FBC0Object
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x58];
    ResidentSoundEmitter* unk58;
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x50];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle34FBC0Object5* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x39];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x8];
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

struct Battle34FBC0Object5
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[0x4];
};

class Battle34FBC0Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle34FBC0Object7
{
    FieldVec4A unk00;
};

struct Battle34FBC0Object8
{
    FieldVec4A unk00;
};

struct Battle34FBC0Object6
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Send out a sound wave that grows while it flies.
 * @param self Enemy that acts.
 * @param record Record of the wave.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param range Distance it flies.
 */
void shoot_bat_sound_wave(Battle34FBC0Object5* self, Battle34FBC0Object6* record, Battle34FBC0Object7* position, Battle34FBC0Object8* direction, float range)
{

    FieldVec4A start_scale;
    FieldVec4A scale_step;
    Battle34FBC0Object* new_wave = (Battle34FBC0Object*)new (347, D_3E7A78) BattleSoundWave;
    Battle34FBC0Object* wave = new_wave;

    if (wave != 0)
    {
        wave->unk174 = self->unkb88;
        wave->unk178 = self;
        ((Battle34FBC0Object2*)&wave->unkd0)->func_slot2C();
        s32 action = self->unk561;
        wave->unk198 = 1;
        wave->unk19c = action;
        wave->unk2b5 = 1;
        wave->unk1da = 1;

        wave->unkd8 = 1;
        wave->unkdc = range;
        init_flight_homing((FlightHoming*)&wave->unk220, 0, 0, 0.0f);
        wave->unk60 = position->unk00;
        void* records = self->unkcc0;
        wave->unkf0 = direction->unk00;
        wave->unk1e2 = 0;
        wave->unk220 = D_3E54D0[0];
        start_scale.x = D_3E54E0[0];
        start_scale.y = D_3E54E4[0];
        start_scale.z = D_3E54E8[0];
        scale_step.x = D_3E54EC[0];
        scale_step.y = D_3E54F0[0];
        scale_step.z = D_3E54F4[0];
        float scale_limit = D_3E54F8;
        wave->unk2e0 = start_scale;
        wave->unk2f0 = scale_step;
        wave->unk2d0 = scale_limit;
        wave->unk2d4 = scale_limit;
        wave->unk70 = wave->unk2e0;
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, record->unk04);
        s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, record->unk04 + 1) - shape_data);
        bool has_failed = 1;

        if (copied_shape_data != 0 && wave->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, record->unk00), copied_shape_data, 1) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                wave->unkd0 = 2;
                wave->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            wave->func_slot10();
            wave = 0;
            func_0013DAA0(0);
        }

        if (wave == 0)
        {
            battle_show_debug_text(new (391, D_3E7A78) BattleDebugText, D_3E7770);
        }
    }

    if (wave != 0)
    {
        resident_sound_play_at(g_sound, 0x1CF, wave->unk58, 0, 0, 100, 0);
    }
}

/** @brief Run skill 2: dive at the target with an attack that stays around the bat. */
void BattleBatActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_counter2 = 100;

        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }
    }

    update_bat_dive((Battle350230Object5*)this, 0x1CF, 100, 0);

    switch (action_counter2)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5520, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 0;
        }

        action_counter2++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle350030Object6
{
    u8 unk00[0x10];
};

/** @brief Run skill 1: send out sound waves, spread evenly over the hit window. */
void BattleBatActor::update_skill_1()
{
    FieldVec4A start;
    Battle34FBC0Object8 direction;
    Battle350030Object6 rotation;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 step = action_step;
    BattleActionData* action_data = this->action_data[action];
    BattleActionTiming* timing = &action_data->timings[0];
    s32 wave_count = action_data->hit_limit;

    switch (step)
    {
    case 0:
        wave_interval = (float)(timing->end_frame - timing->start_frame) / (float)wave_count;
        action_step++;
        break;
    case 1:
        float frame = battle_get_part_frame(&part_set);
        s32 sent_count = action_counter2;
        float sent_count_real = (float)(u32)sent_count;
        s32 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time + wave_interval * sent_count_real))
        {
            action_counter2++;

            if (wave_count < action_counter2)
            {
                action_step++;
            }

            LibTransform* node = (LibTransform*)body_joint;

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            start.x = node->transform.m[0][3];
            start.y = node->transform.m[1][3];
            start.z = node->transform.m[2][3];
            start.w = 1.0f;
            lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)((s32)sound_emitter + 0x90));
            func_004E7600(&rotation, &direction);
            shoot_bat_sound_wave((Battle34FBC0Object5*)this, (Battle34FBC0Object6*)D_3E54C0, (Battle34FBC0Object7*)&start, &direction, 500.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle350230Object5
{
    u8 unk00[0x60];
    u8 unk60[4];
    float unk64;
    u8 unk68[0x38];
    s32 unka0;
    float unka4;
    s32 unka8;
    u8 unkac[0x144];
    u8 unk1f0[156];
    ResidentSoundEmitter* unk28c;
    u8 unk290[0x2DA];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x132];
    float unk6a4;
    u8 unk6a8[0x4D8];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle350230Object* unkbf8[2284];
    u8 unk2fa8_old[0x10];
    float unk2fa8;
};

struct Battle350230Object
{
    u8 unk00[0x30];
    u8 unk30[8];
    u8 unk38[8];
};

struct Battle350230Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

class Battle350230Object9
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

    virtual float func_slot38(s32 value0, s32 value1);
};

/**
 * @brief Move the bat down to its target and back up to its flight height in step with the motion.
 * @param self Enemy that acts.
 * @param sound Sound of the dive, or a negative number.
 * @param volume Volume of the sound.
 * @param is_high Nonzero to dive less deep.
 */
void update_bat_dive(Battle350230Object5* self, s32 sound, s32 volume, s32 is_high)
{
    float dive_end;
    float height;
    float offset;

    if (self->unkb88 != 0)
    {
        float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);
        Battle350230Object* action_data = self->unkbf8[self->unk561];
        Battle350230Object2* dive_timing = (Battle350230Object2*)action_data->unk30;
        float dive_start = (float)(u32)dive_timing->unk02;
        dive_end = (float)(u32)dive_timing->unk04;
        Battle350230Object2* rise_timing = (Battle350230Object2*)action_data->unk38;
        float rise_start = (float)(u32)rise_timing->unk02;
        float rise_end = (float)(u32)rise_timing->unk04;
        s32 step = self->unk570;

        switch (step)
        {
        case 0:
            self->unk2fa8 = 0.0f;
            self->unk570++;
            break;
        case 1:
            if (!(frame < dive_start))
            {
                self->unk570 = step + 1;
                BattleActor* opponent = self->unkb88;
                height = opponent->position.y;
                float width = opponent->height;
                float ratio = is_high != 0 ? 0.4f : 0.6f;
                offset = ratio * width;
                height -= offset;
                height -= self->unk64;
                height /= dive_end - frame;
                self->unk2fa8 = height;

                if (g_battle->status->phase <= 4 && sound >= 0)
                {
                    resident_sound_play_at(g_sound, sound, self->unk28c, 0, 0, volume, 0);
                }
            }

            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.05f);
            break;
        case 2:
            if (!(frame < dive_end))
            {
                self->unk570 = step + 1;
            }

            break;
        case 3:
            if (!(frame < rise_start))
            {
                self->unk570 = step + 1;
                self->unk2fa8 = (((Battle350230Object9*)g_battle->app->stage_holder->stage)->func_slot38((s32)self->unk60, 0) - self->unk6a4 - self->unk64) /
                                (rise_end - frame);
            }

            self->unk2fa8 *= 0.7f;
            break;
        case 4:
            if (!(frame < rise_end))
            {
                self->unk570 = step + 1;
            }

            break;
        case 5:
            self->unk2fa8 *= 0.7f;
            break;
        }

        float speed = self->unk2fa8;
        self->unka0 = 0;
        self->unka4 = speed;
        self->unka8 = 0;
    }
}

/** @brief Run the special attack: dive at the target. */
void BattleBatActor::update_special_attack_1()
{
    update_bat_dive((Battle350230Object5*)this, 0x20D, 0x7F, 0);
    this->BattleEnemyActor::update_special_attack_1();
}

/** @brief Run a normal attack. Attacks 0 and 6 dive at the target. */
void BattleBatActor::update_attack()
{
    u8 action = this->action;

    if (action != 0)
    {
        if (action == 6)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:
        update_bat_dive((Battle350230Object5*)this, 0x20D, 0x7F, 1);
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleBatActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->is_fading = 1;
            attack->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleBatActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x1B:
        variant = 0;
        break;
    case 0xE2:
        variant = 1;
        break;
    case 0xE3:
        variant = 2;
        break;
    case 0xE4:
        variant = 3;
        break;
    case 0xE5:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
