#include "overlays/3454-00/enemies/enemy_fayt.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

class Battle2A0C90Object5;
struct Battle309970Object4;
struct Battle30B000Object4;
struct Battle30B4D0Object4;
struct Battle30B840Object4;

extern const u8 D_3E3A60[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

/** @brief Find the joints and the sword in the new model. */
void BattleEnemyFaytActor::on_model_created()
{
    N57Owner2FECtext_002FFF90* actor = (N57Owner2FECtext_002FFF90*)this;
    find_model_joints((Battle2A1390Object4*)this);
    actor->unk2fec = func_473940(actor->unk50, D_3E3A60);
}

/**
 * @brief Remember that an attack did damage and whether it hit the target. The far light attack also collects
 *        everybody it hurt.
 * @param hit_actor Actor that was hit.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param attack_index Action number of the attack.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 * @param is_guarded Whether the actor guarded.
 */
void BattleEnemyFaytActor::record_enemy_fayt_hit(s32 hit_actor, s32 attack_kind, s32 attack_index, s32 damage, s32 mp_damage, s32 is_guarded)
{
    has_hit = 1;

    if (hit_actor == (s32)target)
    {
        has_hit_target = 1;
    }

    if (action == 2 && is_guarded == 0 && (damage > 0 || mp_damage > 0) && action_step == 1)
    {
        hit_actors[action_counter2] = hit_actor;
        action_counter2++;
    }
}

/**
 * @brief Run the hop to the side.
 * @return 1 when the hop is over, 0 while it lasts.
 */
s32 BattleEnemyFaytActor::update_enemy_fayt_dodge()
{
    float marker;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        part_index = -1;
        set_motion(dodge_motion, 0.0f, 0, 0);
        s32 emitter = (s32)sound_emitter;
        resident_sound_play_at(g_sound, 0x14E, (LibTransform*)emitter, 0, 0, 0x68, 0x5DC);
        action_step++;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&dodge_velocity, 0, 1);
            set_fall_motion_speed();
            motion_speed = reaction_motion_speed;
            action_step++;
        }

        break;
    case 2:
        float speed_x = ee_abs(velocity.x);
        float speed_z = ee_abs(velocity.z);

        if (speed_x <= 1.0f && speed_z <= 1.0f && (is_on_ground != 0 || is_blocked != 0))
        {
            motion_speed = 1.0f;
            action_step++;
        }

        break;
    case 3:
        return 1;
    }

    return 0;
}

class Battle3095F0Object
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

    virtual void func_slot84(s32 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 * @param last_fade_frame The effect only fades up to this frame. Zero to fade it at any time and show the sword again.
 */
void BattleEnemyFaytActor::stop_enemy_fayt_skill(float last_fade_frame)
{
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (last_fade_frame == 0.0f)
    {
        Battle3095F0Object* sword_node = this->sword_node;

        if (sword_node != 0)
        {
            sword_node->func_slot84(0);
            FieldVec4A step = (this->sword_node)->unk570;
            step.w = 128.0f;
            Battle3095F0Object* sword_node2 = this->sword_node;
            sword_node2->unk570 = step;
            sword_node2->func_slot8C();
        }
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* skill_effect = this->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = this->skill_effect.is_registered();

            if (is_loaded && (battle_get_part_frame(&skill_effect->part_set) <= last_fade_frame || last_fade_frame == 0.0f))
            {
                skill_effect->is_fading = 1;
                skill_effect->fade_rate = 0.035714287f;
            }

            this->skill_effect.clear();
        }
    }
    else
    {
        this->skill_effect.object = 0;
    }
}

struct Battle309750Object4
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1233];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle309750Object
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle309750Object2
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle309750Object2 D_3E35E0[];

struct Battle309750Object5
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
    Battle309750Object4* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Create the attack for one blow of Blade of Fury.
 * @param self Enemy that acts.
 * @param stage Number of the blow, 0 to 2.
 */
void create_enemy_fayt_blade_attack(Battle309750Object4* self, s32 stage)
{
    float ground_y;
    float window_start;
    float window_end;
    float back_distance;
    s32 motion_entry;
    s32 model_entry;
    s32 valuec;
    FieldVec4A node_position;
    FieldVec4A direction;
    Battle309750Object5 settings;
    motion_entry = stage * 3 + 0x29;
    model_entry = motion_entry + 1;
    s32 sequence_entry = model_entry + 1;
    node_position = self->unk60;

    if (stage != 0)
    {
        ground_y = node_position.y;
        func_004CCBE0(self->unk90, &direction);
        Battle309750Object* node = (Battle309750Object*)lib_find_named_entry(self->unk50, (char*)D_3E3A70);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        node_position.x = node->unk9c;
        node_position.y = node->unkac;
        node_position.z = node->unkbc;
        node_position.w = 1.0f;

        if (stage == 1)
        {
            back_distance = 90.1f;
        }

        if (stage == 2)
        {
            back_distance = 238.4f;
        }

        node_position.x -= direction.x * back_distance;
        node_position.y = ground_y;
        node_position.z -= direction.z * back_distance;
    }

    Battle309750Object2* row = &D_3E35E0[stage];
    window_start = row->unk00;
    window_end = row->unk04;
    float duration = row->unk08;
    valuec = (s32)row->unk0c;
    settings.unk20 = 0;
    settings.unk1c = 0;
    settings.unk14 = 0;
    settings.unk18 = 0;
    settings.unk00 = (s32)self->unkcc0;
    settings.unk04 = motion_entry;
    settings.unk08 = model_entry;
    settings.unk0c = sequence_entry;
    settings.unk10 = (s32)&node_position;
    settings.unk18 = (s32)self->unk90;
    settings.unk1c = (s32)self->unk50;
    settings.unk24 = self;
    settings.unk28 = self->unkb88;
    settings.unk2c = 1;
    settings.unk30 = self->unk561;
    settings.unk34 = duration;
    BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (stage != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)((s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3A50));
        }

        add_attack_window((Battle3C8390Object2*)attack, 4, window_start, window_end);
        attack->power = valuec;
    }
}

struct Battle309970Object4
{
    u8 unk00[0x21];
    u8 unk21;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run Blade of Fury: up to three blows. The next one needs a hit and enough fury. */
void BattleEnemyFaytActor::update_skill_4()
{
    s32 step = action_step;
    bool is_skill_over = 0;

    switch (step)
    {
    case 0:
        action_step = 1;
        this->sequencer = 0;
        create_enemy_fayt_blade_attack((Battle309750Object4*)this, 0);
        void* sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x35));

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 300);
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 18.0f))
        {
            action_step = 2;
        }

        break;
    case 2:
        if (action_counter3 == 0)
        {
            battle_actor_turn_to_actor(target, (float)0.0f);
            action_counter3 = 1;
        }

        bool reach = has_hit_target != 0 && 0.0625f * record->scaled_fury >= (float)(u32)((Battle309970Object4*)action_data[21])->unk21;

        if (reach)
        {
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)97.0f);
            action_step = 4;
            action_counter2 = 0;
            action_counter3 = 0;
            create_enemy_fayt_blade_attack((Battle309750Object4*)this, 1);
            void* sequencer2 = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x36));

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 300);
            }
        }
        else
        {
            action_step = 3;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 85.0f))
        {
            is_skill_over = 1;
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 114.0f))
        {
            action_step = 5;
        }

        break;
    case 5:
        if (action_counter3 == 0)
        {
            battle_actor_turn_to_actor(target, (float)0.0f);
            action_counter3 = 1;
        }

        bool has_failed = 0;

        if (has_hit_target != 0 && func_0010C8E0() <= 0.5f)
        {
            if (!(0.0625f * record->scaled_fury < (float)(u32)((Battle309970Object4*)action_data[21])->unk21))
            {
                has_failed = 1;
            }
        }

        if (has_failed)
        {
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)115.0f);
            action_step = 7;
            action_counter2 = 0;
            action_counter3 = 0;
            void* sequencer3 = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x37));

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 300);
            }
        }
        else
        {
            action_step = 6;
        }

        break;
    case 6:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 151.0f))
        {
            is_skill_over = 1;
        }

        break;
    case 7:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 140.0f))
        {
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)158.0f);
            action_step = 8;
            create_enemy_fayt_blade_attack((Battle309750Object4*)this, 2);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            is_skill_over = 1;
        }

        break;
    }

    if (is_skill_over)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        void* sequencer4 = this->sequencer;

        if (sequencer4 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 3);
            this->sequencer = 0;
        }
    }
}

struct Battle309DB0Object3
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
    BattleEnemyFaytActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Side Kick: hop to the open side first, then kick. */
void BattleEnemyFaytActor::update_skill_3()
{
    FieldVec4A side_velocity;
    Battle309DB0Object3 settings;

    switch (action_counter2)
    {
    case 0:
        skill_effect.object = 0;
        action_counter2++;

        if (choose_open_side(this, &side_velocity, 0.80285144f) == 0)
        {
            dodge_motion = 0xD;
        }
        else
        {
            dodge_motion = 0xE;
        }

        side_velocity.x *= 25.0f;
        side_velocity.y = -8.5f;
        side_velocity.z *= 25.0f;
        dodge_velocity = side_velocity;

        if (brief_invincibility_timer < 120.0f)
        {
            brief_invincibility_timer = 120.0f;
            has_dodge_invincibility = 0;
        }

        action_step = 0;
    case 1:
        if (update_enemy_fayt_dodge() != 0)
        {
            set_motion(0xC4, 0.0f, 0, 0);
            void* records = &effect_records;
            action_counter2++;
            this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x34));
            settings.unk20 = 0;
            settings.unk1c = 0;
            settings.unk14 = 0;
            settings.unk18 = 0;
            settings.unk00 = (s32)records;
            settings.unk04 = 0x26;
            settings.unk08 = 0x28;
            settings.unk0c = 0x27;
            settings.unk10 = (s32)&position;
            settings.unk18 = (s32)&rotation;
            settings.unk24 = this;
            settings.unk28 = (s32)target;
            settings.unk2c = 1;
            settings.unk30 = action;
            settings.unk34 = 8.0f;
            void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

            if (attack != 0)
            {
                add_attack_window((Battle3C8390Object2*)attack, 4, 26.0f, 45.0f);
                skill_effect.pool = settings.unk3a;
                skill_effect.slot = settings.unk38;
                skill_effect.serial = settings.unk3c;
            }

            skill_effect.object = (BattleEffect*)attack;
        }

        battle_actor_turn_to_actor(target, (float)0.0f);
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle30A010Object4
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
    BattleEnemyFaytActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Ethereal Blast: fade the sword out, create the beam and fade the sword in again. He cannot be hit
 *        meanwhile.
 */
void BattleEnemyFaytActor::update_skill_2()
{
    Battle30A010Object4 settings;
    FieldVec4A step;
    FieldVec4A step2;
    s32 step3 = action_step;

    switch (step3)
    {
    case 0:
        BattleIndexedData* records = &effect_records;
        action_step = step3 + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x33));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0x21;
        settings.unk08 = 0x23;
        settings.unk0c = 0x22;
        settings.unk10 = (s32)&position;
        settings.unk00 = (s32)records;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk20 = 9;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(records, 0x24), battle_get_indexed_entry(records, 0x25));
            attack->follows_owner_position = 0;
            attack->follows_owner_rotation = 1;
            attack->follows_owner_direction = 0;
            add_attack_window((Battle3C8390Object2*)attack, 4, 260.0f, 360.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 383.0f, 388.0f);
            s32 window2 = add_attack_window((Battle3C8390Object2*)attack, 8, 390.0f, 420.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 20.0f, 50.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 20.0f, 20.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 0xFF);
            skill_effect.pool = settings.unk3a;
            skill_effect.slot = settings.unk38;
            skill_effect.serial = settings.unk3c;
        }

        skill_effect.object = attack;
        break;
    case 1:
        void* parts = (void*)((s32)this + 0x1F0);

        if (parts != 0 && !(battle_get_part_frame((BattlePartSet*)parts) < 60.0f))
        {
            if (invincibility_timer < 320.0f)
            {
                invincibility_timer = 320.0f;
            }

            action_step++;
        }

        break;
    case 2:
        void* parts2 = (void*)((s32)this + 0x1F0);

        if (parts2 != 0 && !(battle_get_part_frame((BattlePartSet*)parts2) < 79.0f))
        {
            Battle3095F0Object* sword_node = this->sword_node;

            if (sword_node != 0)
            {
                sword_node->func_slot84(2);
            }

            action_timer = 0.0f;
            action_step++;
            return;
        }

        break;
    case 3:
        float time = action_timer + g_frame_ticks;

        if (!(time < 10.0f))
        {
            time = 10.0f;
            action_step = step3 + 1;
        }

        action_timer = time;
        Battle3095F0Object* sword_node2 = this->sword_node;

        if (sword_node2 != 0)
        {
            step = sword_node2->unk570;
            step.w = 128.0f - 12.8f * time;
            Battle3095F0Object* sword_node3 = this->sword_node;
            sword_node3->unk570 = step;
            sword_node3->func_slot8C();
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase >= 6)
        {
            action_timer = 0.0f;
            action_step += 2;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 230.0f))
        {
            battle_actor_turn_to_actor(this->target, 0.15f);
            action_step++;
            return;
        }

        break;
    case 5:
        if (g_battle->status->phase >= 6)
        {
            action_timer = 0.0f;
            action_step++;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 397.0f))
        {
            action_timer = 0.0f;
            action_step++;
            return;
        }

        break;
    case 6:
        float time2 = action_timer + g_frame_ticks;

        if (!(time2 < 10.0f))
        {
            action_step = step3 + 1;
            Battle3095F0Object* sword_node4 = this->sword_node;
            time2 = 10.0f;

            if (sword_node4 != 0)
            {
                sword_node4->func_slot84(0);
            }
        }

        action_timer = time2;
        Battle3095F0Object* sword_node5 = this->sword_node;

        if (sword_node5 != 0)
        {
            step2 = sword_node5->unk570;
            step2.w = 12.8f * time2;
            Battle3095F0Object* sword_node6 = this->sword_node;
            sword_node6->unk570 = step2;
            sword_node6->func_slot8C();
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle30A570Object2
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
    BattleEnemyFaytActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Air Raid: create the attack at once with two hit windows. */
void BattleEnemyFaytActor::update_skill_1()
{
    Battle30A570Object2 settings;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        BattleIndexedData* records = &effect_records;
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 50));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 30;
        settings.unk08 = 0x1F;
        settings.unk0c = 0x20;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk20 = 9;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 8.0f;
        void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)attack, 4, 21.0f, 41.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 57.0f, 87.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x18D);
            skill_effect.pool = settings.unk3a;
            skill_effect.slot = settings.unk38;
            skill_effect.serial = settings.unk3c;
        }

        skill_effect.object = (BattleEffect*)attack;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

/**
 * @brief Choose the motion while he moves. Before the jump attack he uses a dash of his own and cannot be hit.
 * @return What the common function returns, or false during the dash.
 */
bool BattleEnemyFaytActor::update_enemy_fayt_movement_motion()
{
    if (state == 1 && next_state == 5 && action == 7)
    {
        switch (movement_step)
        {
        case 0:
            set_motion(0x61, 0.0f, 0, 0);
            movement_step++;
            break;
        case 1:
            if (battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                set_motion(0x62, 0.0f, 1, 0);
                movement_step++;
            }

            break;
        default:
            if (brief_invincibility_timer < 4.0f)
            {
                brief_invincibility_timer = 4.0f;
                has_dodge_invincibility = 0;
            }

            break;
        }

        return 0;
    }

    return update_actor_movement_motion((Battle2A0C90Object5*)this);
}

struct FieldByte570
{
    u8 unk00[0x570];
    u8 value;
};

/** @brief Forget the hits of the attack and start over at its first step. */
void BattleEnemyFaytActor::clear_attack_hits()
{
    FieldByte570* step_owner = (FieldByte570*)this;
    clear_actor_attack_hits();
    step_owner->value = 0;
}

class Battle30A880Object3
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[851];
    u8 unk543_0 : 1;
    u8 overrides_silent_hit : 1;
    u8 silent_hit : 1;
    u8 skips_push_turn : 1;
    u8 has_attack_connected : 1;
    u8 is_countered : 1;
    u8 has_neck_joint : 1;
    u8 is_strengthened : 1;
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    s8 unk571;
    s8 unk572;
    s8 unk573;
    u8 unk574[0x610];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x74];
    s32 unkc00;
    u8 unkc04[0xBC];
    u8 unkcc0[8992];
    BattleEffect* unk2fe0;
    s16 unk2fe4;
    s16 unk2fe6;
    s32 unk2fe8;
    u8 unk2fec[0x5];
    u8 unk2ff1;
    u8 unk2ff2[0x1];
    s8 unk2ff3;
};

struct Battle30A880Object4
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
    Battle30A880Object3* unk24;
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle30A880Object2
{
    u8 unk00[0x1];
    u8 unk01;
};

/**
 * @brief Run the attack in the air that follows a launched target.
 * @param self Enemy that acts.
 * @return Nonzero when another action was started.
 */
s32 update_enemy_fayt_aerial_attack(Battle30A880Object3* self)
{
    Battle30A880Object4 settings;
    FieldVec4A position;
    FieldVec4A position2;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)self->unkcc0;
        settings.unk04 = 0x1B;
        settings.unk08 = 0x1D;
        settings.unk0c = 0x1C;
        settings.unk10 = (s32)&self->unk60;
        settings.unk18 = (s32)self->unk90;
        settings.unk24 = self;
        settings.unk28 = self->unkb88;
        settings.unk2c = 1;
        settings.unk30 = self->unk561;
        settings.unk34 = 20.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)((s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3870));
            add_attack_window((Battle3C8390Object2*)attack, 4, 15.0f, 24.0f);
            self->unk2fe6 = settings.unk3a;
            self->unk2fe4 = settings.unk38;
            self->unk2fe8 = settings.unk3c;
        }

        self->unk2fe0 = attack;
        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 24.0f))
        {
            self->unk2fe0 = 0;
            self->unk570++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 50.0f))
        {
            self->unk570++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            if (self->unk2ff1 != 0)
            {
                position = self->unk60;
                position2 = self->unkb88->position;

                if (!(position.y - position2.y < 150.0f))
                {
                    s32 next_action_data = self->unkc00;
                    Battle30A880Object2* limits = (Battle30A880Object2*)(next_action_data + 0x20);
                    u8 reach = limits->unk01;
                    float reach_value = (float)(u32)reach;

                    if (!(0.0625f * self->unkb84->scaled_fury < reach_value))
                    {
                        self->unk570 = 0;
                        self->unk571 = 0;
                        self->unk572 = 0;
                        self->unk573 = 0;
                        self->unk561 = 0;
                        battle_actor_set_state((Battle2A0720Object4*)self, 5);
                        self->has_attack_connected = 0;
                        self->func_slot5C();
                        ((BattleActor*)((Battle2A23E0Object*)self))->battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object2*)self->unkb88, 0.0f);
                        self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
                        self->unk55f = 0;
                        u8 reach2 = limits->unk01;
                        float reach_value2 = (float)(u32)reach2;
                        ((BattleActor*)self)->battle_actor_use_fury(reach_value2);
                        ((BattleActor*)self)->play_attack_voice(0);
                        ((BattleEffectBody*)self)->func_002709E0(0, 0);
                        self->unk2ff3 = 0;
                        return 1;
                    }
                }
            }

            self->func_slot28();
            return 1;
        }

        break;
    }

    return 0;
}

struct Battle30ABD0Object
{
    u8 unk00[0x1];
    u8 unk01;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the heavy attack for the middle distance: jump at the target. It can lead to the close heavy attack.
 * @return Whether another action was started.
 */
u8 BattleEnemyFaytActor::update_enemy_fayt_jump_attack()
{
    s32 marker;
    FieldVec4A velocity;
    FieldVec4A position;
    FieldVec4A position2;
    get_motion_marker(&part_set, (float*)&marker);
    float frame = battle_get_part_frame(&part_set);

    switch (action_step)
    {
    case 0:
        if (!(frame < 37.0f))
        {
            velocity.x = 0.0f;
            velocity.y = -16.0f;
            velocity.z = 0.0f;
            velocity.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            set_fall_motion_speed();
            motion_speed = 33.0f / (25.0f * reaction_motion_speed);
            set_motion_hold(&part_set, 1);
            action_step++;
        }

        break;
    case 1:
        this->velocity.y += 0.35f;

        if (!(this->velocity.y < -3.0f))
        {
            this->velocity.y += 6.0f;
            motion_speed = 10.0f / (25.0f * reaction_motion_speed);
            set_motion_hold(&part_set, 1);
            resume_motion(&part_set);
            battle_set_part_frame(&part_set, 71.0f);
            action_step++;
        }
        else if (is_on_ground != 0 || is_blocked != 0 || touches_ground != 0)
        {
            battle_set_part_frame(&part_set, 81.0f);
            set_motion_hold(&part_set, 0);
            resume_motion(&part_set);
            action_step += 2;
        }

        break;
    case 2:
        this->velocity.y += 0.35f;

        if (is_on_ground != 0 || is_blocked != 0 || touches_ground != 0)
        {
            battle_set_part_frame(&part_set, 81.0f);
            set_motion_hold(&part_set, 0);
            resume_motion(&part_set);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            if (has_hit_target != 0)
            {
                position = this->position;
                position2 = target->position;

                if (!(position.y - position2.y < 150.0f))
                {
                    Battle30ABD0Object* limits = (Battle30ABD0Object*)((s32)action_data[8] + 0x20);

                    if (!(0.0625f * record->scaled_fury < (float)(u32)limits->unk01))
                    {
                        action_step = 0;
                        action_counter2 = 0;
                        action_counter3 = 0;
                        action_counter4 = 0;
                        action = 6;
                        battle_actor_set_state((Battle2A0720Object4*)this, 5);
                        has_attack_connected = 0;
                        clear_attack_hits();
                        ((BattleActor*)((Battle2A23E0Object*)this))->battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object2*)target, 0.0f);
                        set_motion(action * 8 + 40, 0.0f, 0, 0);
                        next_state = 0;
                        battle_actor_use_fury((float)(u32)limits->unk01);
                        play_attack_voice(1);
                        func_002709E0(1, 0);
                        return 1;
                    }
                }
            }

            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

struct Battle30B000Object4
{
    u8 unk00[0x29];
    u8 unk29;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the heavy attack for the close distance. After a hit he may go on with another attack when the fury
 *        lasts.
 * @return Whether another action was started.
 */
u8 BattleEnemyFaytActor::update_enemy_fayt_close_heavy_attack()
{
    float marker;
    FieldVec4A position;
    FieldVec4A position2;

    switch (action_step)
    {
    case 0:
        position = this->position;
        position2 = target->position;

        if (!(position.y - position2.y < 150.0f))
        {
            action = 8;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            ((BattleActor*)((Battle2A23E0Object*)this))->battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object2*)target, 0.0f);
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(1, 0);
            is_launch_attack = 1;
            return 1;
        }

        if (action == 8)
        {
            action = 6;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(1, 0);
        }

        has_hit_target = 0;
        store_model_direction();
        action_step = 1;
    case 1:
        get_motion_marker((BattlePartSet*)&part_set, &marker);

        if (!(marker < 1.0f))
        {
            float fury_cost = (float)(u32)((Battle30B000Object4*)action_data[action])->unk29;
            float fury = 0.0625f * record->scaled_fury;

            if (has_hit_target != 0 && !(fury < fury_cost))
            {
                action_step = 2;
                set_motion_hold((BattlePartSet*)&part_set, 1);
                battle_actor_use_fury(fury_cost);

                if ((resident_next_random_word() & 0xFFFF) < 0x9C40)
                {
                    play_attack_voice(1);
                }
                else
                {
                    play_attack_voice(2);
                }

                ((BattleActor*)((Battle2A23E0Object*)this))->battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object2*)target, 0.1f);
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)&part_set, 166.0f);
                action_step = 3;
            }

            has_hit_target = 0;
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)&part_set) != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    case 3:
        if (battle_part_is_finished((BattlePartSet*)&part_set))
        {
            unk545_2 = 1;
            aligns_to_model = 1;
            return 0;
        }

        break;
    }

    return 0;
}

/**
 * @brief Lift everybody the attack has hit into the air.
 */
void BattleEnemyFaytActor::launch_enemy_fayt_hit_actors()
{
    switch (action_step)
    {
    case 0:
        BattleActionData* action_data = this->action_data[action];
        action_data->knockback_forward = 0;
        action_data->knockback_up = 0;
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        u8 counter = action_counter2;

        for (s32 i = 0; i < counter; i++)
        {
            void* hit_actor = (void*)hit_actors[i];

            if (!((BattleActor*)hit_actor)->battle_actor_is_down() && !is_out_of_battle((const BattleObjectB84*)hit_actor))
            {
                FieldVec4A velocity;
                clear_vector((LibVector4*)&velocity);
                velocity.y = -11.5f;
                knock_back_actor((Battle2928D0Object2*)hit_actor, (Battle2928D0Object3*)&velocity, 0, 1);
            }
        }

        action_counter2 = 0;

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 30.0f))
        {
            BattleActionData* action_data2 = this->action_data[action];
            action_data2->knockback_forward = 40;
            action_data2->knockback_up = -20;
            action_step++;
        }

        break;
    }
}

class Battle30B4D0Object2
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

    u8 unk04[0x5C];
    u8 unk60[48];
    u8 unk90[16];
    float unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x144];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0xC];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x2F];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x107];
    float unk678;
    u8 unk67c[0x508];
    LibCharacterRecord* unkb84;
    Battle2A23E0Object2* unkb88;
    u8 unkb8c[0x6C];
    Battle30B4D0Object4* unkbf8[2302];
    u8 unk2ff0[0x1];
    u8 unk2ff1;
};

struct Battle30B4D0Object4
{
    u8 unk00[0x29];
    u8 unk29;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the light attack for the middle distance: slide at the target. After a hit he may go on with another
 *        attack.
 * @param self Enemy that acts.
 * @return Whether another action was started.
 */
u8 update_enemy_fayt_slide_attack(Battle30B4D0Object2* self)
{
    float marker;
    FieldVec4A direction;

    switch (self->unk570)
    {
    case 0:
        self->unk2ff1 = 0;
        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 15.0f))
        {
            func_004CCBE0(self->unk90, &direction);
            direction.x *= 34.0f;
            direction.y = 0.0f;
            direction.z *= 34.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction, 0, 1);
            self->unk570++;
        }

        break;
    case 2:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
            self->unk570++;
        }

        break;
    case 3:
        float velocity = ee_abs(self->unka0);
        float speed_z = ee_abs(self->unka8);

        if ((velocity < 8.0f && speed_z < 8.0f && !(self->unk530 == 0)) || self->unk531 != 0)
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
            self->unk570++;
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 31.0f))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, 1);
            float fury_cost = (float)(u32)self->unkbf8[self->unk561]->unk29;

            float level = 0.0625f * self->unkb84->scaled_fury;

            if (self->unk2ff1 != 0 && !(level < fury_cost))
            {
                if ((func_0010CF80() & 0xFFFF) < 0x9C40)
                {
                    ((BattleActor*)self)->play_attack_voice(1);
                }
                else
                {
                    ((BattleActor*)self)->play_attack_voice(2);
                }

                battle_set_part_frame((BattlePartSet*)self->unk1f0, 32.0f);
                ((BattleActor*)self)->battle_actor_use_fury(fury_cost);
                ((BattleActor*)((Battle2A23E0Object*)self))->battle_actor_turn_to_actor((BattleActor*)self->unkb88, 0.05f);
                self->unk570++;
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 121.0f);
                self->unk570++;
            }

            self->unk2ff1 = 0;
        }

        break;
    default:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            self->func_slot28();
            return 1;
        }

        break;
    }

    s32 step = self->unk570;

    if (step > 0 && step <= 2)
    {
        self->unk678 += g_battle->frame_step;

        if (!(self->unk678 < 1.0f))
        {
            func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)self->unk60, 2, self->unk520);
            self->unk678 = 0.0f;
        }
    }

    return 0;
}

struct Battle30B840Object4
{
    u8 unk00[0x29];
    u8 unk29;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the close or the far light attack. After a hit he may go on with another attack.
 * @return Whether another action was started.
 */
u8 BattleEnemyFaytActor::update_enemy_fayt_light_attack()
{
    float marker;
    FieldVec4A position;
    FieldVec4A position2;

    switch (action_step)
    {
    case 0:
        position = this->position;
        position2 = target->position;

        if (!(position.y - position2.y < 150.0f))
        {
            action = 2;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            battle_actor_turn_to_actor(target, 0.0f);
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(0, 0);
            is_launch_attack = 1;
            return 1;
        }

        if (action == 2)
        {
            action = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(0, 0);
        }

        has_hit_target = 0;
        action_step++;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)&part_set, &marker);

        if (!(marker < 1.0f))
        {
            float fury_cost = (float)(u32)((Battle30B840Object4*)action_data[action])->unk29;
            float fury = 0.0625f * record->scaled_fury;

            if (has_hit_target != 0 && !(fury < fury_cost))
            {
                if ((resident_next_random_word() & 0xFFFF) < 0x9C40)
                {
                    play_attack_voice(1);
                }
                else
                {
                    play_attack_voice(2);
                }

                action_step = 2;
                set_motion_hold((BattlePartSet*)&part_set, 1);
                battle_actor_use_fury(fury_cost);
                battle_actor_turn_to_actor(target, 0.05f);
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)&part_set, 103.0f);
                action_step = 3;
            }

            has_hit_target = 0;
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)&part_set) != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/** @brief Run the current attack. The common steps are left out when it has already led to another action. */
void BattleEnemyFaytActor::update_attack()
{
    u8 action = this->action;
    s32 has_moved_on = 0;

    switch (action)
    {
    case 2:
    case 0:
        if (is_launch_attack == 0)
        {
            has_moved_on = update_enemy_fayt_light_attack() & 0xFF;
        }
        else
        {
            launch_enemy_fayt_hit_actors();
        }

        break;
    case 1:
        has_moved_on = update_enemy_fayt_slide_attack((Battle30B4D0Object2*)this) & 0xFF;
        break;
    case 8:
    case 6:
        if (is_launch_attack == 0)
        {
            has_moved_on = update_enemy_fayt_close_heavy_attack() & 0xFF;
        }
        else
        {
            has_moved_on = update_enemy_fayt_aerial_attack((Battle30A880Object3*)this) & 0xFF;
        }

        break;
    case 7:
        has_moved_on = update_enemy_fayt_jump_attack() & 0xFF;
        break;
    }

    if (has_moved_on == 0)
    {
        this->BattleEnemyActor::update_attack();
    }
}

/**
 * @brief Clean up the running skill and show the sword again when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyFaytActor::on_state_change(u8 new_state, u8 previous_state)
{
    has_hit_target = 0;
    has_hit = 0;
    is_launch_attack = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    u8 action = this->action;
    u32 new_state2 = new_state;

    if (action >= 0x12 && (new_state2 - 6 <= 1 || new_state2 == 0x10))
    {
        switch (action)
        {
        case 0x12:
            stop_enemy_fayt_skill(57.0f);
            break;
        case 0x13:
            stop_enemy_fayt_skill(0.0f);
            break;
        case 20:
            stop_enemy_fayt_skill(50.0f);
            break;
        default:
            void* sequencer2 = (void*)(s32)this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }

            break;
        }
    }

    ((BattleEnemyActor*)((Obj27E060*)this))->reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyFaytActor::BattleEnemyFaytActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    unk2f9c.object = 0;
    unk2f9c.slot = -1;
    unk2f9c.pool = -1;
    unk2f9c.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.reset();
    hit_actors[8] = 0;
    has_hit_target = 0;
    has_hit = 0;
    is_launch_attack = 0;
}
