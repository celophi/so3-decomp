#include "overlays/3253-00/enemies/lucifer_after.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle2440D0Object3;
struct Battle24FE90Object;
struct Battle24FFF0Object;
struct Battle270480Object4;
struct Battle27B490Object5;
struct Battle27B490Object6;
struct Battle27B490Object7;
struct Battle27B490Object8;
struct Battle3100F0Object2;
struct Battle310730Object;
struct Battle310730Object7;
struct Battle310BD0Object7;
class Battle311FD0Object4;
struct Battle311FD0Object7;
struct Battle3137C0Object7;
struct Battle39FAD0Object6;
struct Battle3B3060Object3;
struct Battle3C8B30Object4;

extern u8 D_3E6D10[];
extern u8 D_3E6D20[];
extern u8 D_3E6D30[];
extern u8 D_3E6D40[];
extern u8 D_3E6D50[];
extern u8 D_3E6D60[];
extern u8 D_3E6D80[];
extern u8 D_3E6D90[];
extern float D_3E6DA0[];
extern FieldVec4A D_3E6DF0[];
extern u8 D_3E6E00[];
extern u8 D_3E6E10[];
extern u8 D_3E6E20[];
extern u8 D_3E6E48[];
extern FieldVec4A D_3E6E60;
extern u8 D_3E6E70[];
extern u8 D_3E7138[];
extern u8 D_3E7190[];
extern u8 D_3E3BA0_old[];
extern u8 D_3E7198[];

float func_004E7600(void* object0, void* object1);

struct Battle30FFE0Object
{
    u8 unk00[0x7D4];
    float unk7d4;
};

/**
 * @brief Update the shot once per frame. The first kind bends its path by a fixed angle, the second kind scrolls the
 *        texture of the beam and keeps its box from turning with the parent.
 */
void BattleLuciferAfterShot::update()
{
    FieldVec4A quaternion;
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0 && status->phase < 9)
    {
        if (kind == 0)
        {
            float direction_x = direction.x;
            float direction_z = direction.z;
            func_004E6CF0(turn_angle, &quaternion);
            direction.x = direction_x * quaternion.z + direction_z * quaternion.w;
            direction.z = direction_x * -quaternion.w + direction_z * quaternion.z;
        }
        else
        {
            Battle30FFE0Object* collision_flags = beam_node;

            if (collision_flags != 0)
            {
                collision_flags->unk7d4 = scroll_time / 30.0f;
                scroll_time += g_frame_ticks;

                if (!(scroll_time <= 30.0f))
                {
                    scroll_time = 0.0f;
                }
            }
        }
    }

    if (kind != 0 && beam_box != 0)
    {
        if (!beam_box->matrix_ready)
        {
            beam_box->update_transform_matrix();
        }

        FieldVec4A parent_inverse[4];
        FieldVec4A parent_rotation;
        vu0_start_microprogram_2d0_vf1_vf4(lib_get_parent_matrix(beam_box));
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(parent_inverse);
        func_004E64E0(&parent_rotation, parent_inverse);
        beam_box->copy_orientation((const LibVector4*)&parent_rotation);
        beam_box->update_transform_matrix();
    }

    func_003C40E0((Battle3C8B30Object4*)this);
}

struct Battle3100F0Object4
{
    u8 unk00[0x567];
    u8 unk55e;
    u8 unk55f[0x2];
    u8 unk561;
    u8 unk562[0x6E1];
    Battle3100F0Object2* unkc4c;
    u8 unkc50[0x80];
    u8 unkcc0[1];
    u8 unkcc1[0x22DF];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
};

struct Battle3100F0Object2
{
    u8 unk00[0x30];
    u8 unk30[38];
    u16 unk56;
};

struct Battle3100F0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/**
 * @brief Create the explosion of a shot at the place it hit, with the values of the fourth skill.
 * @param self Enemy that acts.
 * @param position Place of the hit.
 * @param target Actor the attack is meant for.
 */
void create_luther_explosion(Battle3100F0Object4* self, void* position, s32 target)
{
    if (g_battle->status->phase <= 4)
    {
        u8 action = self->unk561;
        self->unk561 = 0x15;
        BattleGeneralAttack* attack2 = (BattleGeneralAttack*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E6E20, 4,
                                                                                        (Battle27BF90Object7*)position, 0, 0, 0, 65535.0f);
        self->unk561 = action;

        if (attack2 != 0)
        {
            Battle3100F0Object2* action_data = self->unkc4c;
            Battle3100F0Object3* timing = (Battle3100F0Object3*)action_data->unk30;
            set_attack_windows_enabled((Battle3C8350Object*)attack2, 0);
            attack2->window_count = 0;
            add_attack_window((Battle3C8390Object2*)attack2, 4, (float)(u32)timing->unk02, (float)(u32)timing->unk04);

            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->unk2fac, 0, action_data->unk56);
            attack2->target = (void*)target;
            attack2->hit_interval = 65535.0f;
            attack2->hit_mode = 2;
            resident_sound_play_at(g_sound, 0x183, attack2->sound_emitter, 0, 0, 0x7F, 0);
        }
    }
}

/** Entries of the motion data: first and second motion, and the one whose size is needed. */
struct Battle3102C0Record
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

extern Battle3102C0Record D_3E6DC0;

extern Battle3102C0Record D_3E6E30;

s32 func_004A1120(void* object0, const char* name);

BattleLuciferAfterShot* create_luther_shot(BattleEnemyActor* self, s32 kind, const FieldVec4A* position, const FieldVec4A* rotation,
                                           const FieldVec4A* direction, BattleObjectRef<BattleLuciferAfterShot>* ref)
{
    s32 size;
    bool failed = true;
    BattleLuciferAfterShot* effect = new (964, D_3E7120) BattleLuciferAfterShot;
    s32 handle = -1;
    s32 second = -1;

    if (effect != 0)
    {
        effect->target = self->target;
        effect->unk338 = self;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        s32 action = self->action;
        effect->attack_kind = 1;
        effect->attack_index = action;
        set_flight_homing((Battle3C9A30Object*)effect->unk460, 0, 0, 0.0f);
        effect->unk4f4[1] = 1;
        effect->unk298 = 0;
        effect->unk29c = 0;
        set_hit_flash((Battle3B4160Object*)&effect->unk290, 0x25, 0);
        effect->position = *position;
        effect->rotation = *rotation;
        *(FieldVec4A*)effect->unk460 = *direction;
        BattleIndexedData* data = &self->effect_records;
        Battle3102C0Record* record;

        if (kind == 0)
        {
            record = &D_3E6E30;
        }
        else
        {
            record = &D_3E6DC0;
        }

        s32 start = battle_get_indexed_entry(data, record->unk08);
        size = battle_copy_aligned(start, battle_get_indexed_entry(data, record->unk08 + 1) - start);
        effect->unk3a3 = 1;
        effect->unk458[1] = 1;
        s32 first = battle_get_indexed_entry(data, record->unk00);

        if (effect->load((void*)first, battle_get_indexed_entry(data, record->unk04), size, 1))
        {
            void* manager = g_battle->app->effects;
            handle = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

            if (handle >= 0)
            {
                second = battle_get_effect_serial((Battle243E00Object2*)manager, 2, handle);
                effect->unk290 = 2;
                effect->unk294 = handle;
                effect->hit_mode = 1;
                effect->hit_target_flags = 0xB;
                effect->shooter = (s32)self;
                effect->kind = kind;

                if (kind != 0)
                {
                    effect->beam_node = (Battle30FFE0Object*)func_004A1120(effect->model, (const char*)D_3E7108);
                    effect->beam_box = (LibTransform*)func_004A0B70(effect->model, D_3E7110);
                }

                effect->turn_angle = 4.0f;
                effect->turn_angle *= 0.017453292f;
                failed = false;
            }
        }
    }

    if (failed)
    {
        delete effect;
        effect = 0;
        FlushCache(0);
    }

    if (ref != 0)
    {
        ref->slot = handle;
        ref->serial = second;
        ref->pool = 2;
        ref->object = effect;
    }

    return effect;
}

/** @brief Tear down the shot. */
BattleLuciferAfterShot::~BattleLuciferAfterShot()
{
}

struct Battle310730Object7 : public BattleEnemyActor
{
    u8 unk2f90[0x10];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    Battle310730Object* unk2fac;
};

struct Battle310730Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
};

class Battle310730Object2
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

/**
 * @brief Shoot the flights of the current attack: one forward, three in a fan, or one backward for the special attack.
 * @param self Enemy that acts.
 */
void shoot_luther_flights(Battle310730Object7* self)
{
    FieldVec4A node_position;
    FieldVec4A rotation;

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
    {
        self->unk2fa0 = -1;
        self->unk2fa4 = -1;
        self->unk2fa8 = -1;
        self->unk2fac = 0;
    }

    Battle310730Object* attack = self->unk2fac;

    if (is_other_object(attack, 0) != 0)
    {
        Battle310730Object2* node = (Battle310730Object2*)lib_find_named_entry(attack->unk50, (char*)D_3E7138);

        if (node == 0)
        {
            return;
        }

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        node_position.x = node->unk9c;
        node_position.y = node->unkac;
        node_position.z = node->unkbc;
        node_position.w = 1.0f;
        u8 action = self->action;

        if (action == 0)
        {
            rotation = self->rotation;
            BattleGeneralFlight* flight = (BattleGeneralFlight*)battle_enemy_create_flight(
                (Battle27B490Object5*)self, (Battle27B490Object6*)D_3E6D60, 500.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                (const FieldVec4A*)D_3E6D80, 0);

            if (flight != 0)
            {
                flight->unk4f4[2] = 0;
            }
        }
        else if (action == 6)
        {
            FieldVec4A turn;
            lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&FieldVec4A(0.0f, -0.5235988f, 0.0f, 1.0f));
            rotation = self->rotation;
            func_004E9500(&rotation, &turn);
            lib_normalize_quaternion((FieldVec4B*)&rotation);
            lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&FieldVec4A(0.0f, 0.5235988f, 0.0f, 1.0f));

            for (s32 i = 0; i < 3; i++)
            {
                BattleGeneralFlight* flight = (BattleGeneralFlight*)battle_enemy_create_flight(
                    (Battle27B490Object5*)self, (Battle27B490Object6*)D_3E6D60, 500.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                    (const FieldVec4A*)D_3E6D80, 0);

                if (flight != 0)
                {
                    flight->unk4f4[2] = 0;
                }

                func_004E9500(&rotation, &turn);
                lib_normalize_quaternion((FieldVec4B*)&rotation);
            }
        }
        else if (action == 7)
        {
            FieldVec4A turn;
            lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&FieldVec4A(0.0f, -0.6981317f, 0.0f, 1.0f));
            rotation = self->rotation;
            func_004E9500(&rotation, &turn);
            lib_normalize_quaternion((FieldVec4B*)&rotation);
            lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&FieldVec4A(0.0f, 0.6981317f, 0.0f, 1.0f));

            for (s32 i = 0; i < 3; i++)
            {
                BattleGeneralFlight* flight = (BattleGeneralFlight*)battle_enemy_create_flight(
                    (Battle27B490Object5*)self, (Battle27B490Object6*)D_3E6D60, 500.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                    (const FieldVec4A*)D_3E6D80, 0);

                if (flight != 0)
                {
                    flight->unk4f4[2] = 0;
                }

                func_004E9500(&rotation, &turn);
                lib_normalize_quaternion((FieldVec4B*)&rotation);
            }
        }
        else if (action == 0xF)
        {
            FieldVec4A turn;
            lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&FieldVec4A(0.0f, -3.1415927f, 0.0f, 1.0f));
            rotation = self->rotation;
            func_004E9500(&rotation, &turn);
            lib_normalize_quaternion((FieldVec4B*)&rotation);
            BattleGeneralFlight* flight = (BattleGeneralFlight*)battle_enemy_create_flight(
                (Battle27B490Object5*)self, (Battle27B490Object6*)D_3E6D60, 500.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                (const FieldVec4A*)D_3E6D80, 0);

            if (flight != 0)
            {
                flight->unk4f4[2] = 0;
            }
        }
    }
}

struct Battle310BD0Object7
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle310BD0Object8
{
    u8 unk00[0x70];
    FieldVec4A unk70;

    void set_unk70(const FieldVec4A& value)
    {
        unk70 = value;
    }
};

struct Battle310BD0PartNames
{
    void* unk00[7];
};

extern Battle310BD0PartNames D_3DE120;

class Battle310BD0Object11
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

struct Battle310BD0Object21
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle310BD0Part
{
    u8 unk00[0x6C];
    u16 unk6a;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void set_model_render_mode(Battle270480Object4* self, u8 value);

float func_004E8EE0(void* object0, const void* object1);

s32 func_00100E70(u32 size, s32 line, const char* file);

void* func_00256FE0(Battle24FFF0Object* self);

/**
 * @brief Draw a random value from 1 up to 2, built from the low 23 bits of the next seed.
 * @return Random value from 1 up to 2.
 */
static inline float random_one_to_two()
{
    float value;
    *(u32*)&value = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    return value;
}

/** @brief Set bit 0 on every part of the map model that D_3DE120 names. */
static inline void show_parts()
{
    Battle310BD0PartNames names = D_3DE120;
    void* model = (void*)(s32)g_battle->app->stage_holder->stage->model;

    if (names.unk00[0] != 0)
    {
        void** name = names.unk00;

        do
        {
            Battle310BD0Part* part = (Battle310BD0Part*)func_004A0B70(model, *name);

            if (part != 0)
            {
                part->unk6a |= 1;
            }

            name++;
        } while (*name != 0);
    }
}

/** @brief Clear bit 0 on every part of the map model that D_3DE120 names. */
static inline void hide_parts()
{
    Battle310BD0PartNames names = D_3DE120;
    void* model = (void*)(s32)g_battle->app->stage_holder->stage->model;

    if (names.unk00[0] != 0)
    {
        void** name = names.unk00;

        do
        {
            Battle310BD0Part* part = (Battle310BD0Part*)func_004A0B70(model, *name);

            if (part != 0)
            {
                part->unk6a &= ~1;
            }

            name++;
        } while (*name != 0);
    }
}

/**
 * @brief Run Insanity Prelude: vanish in a white fade, darken the field and let hits come down on the opponents, then
 *        appear again.
 */
void BattleLuciferAfterActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        loop_motion_section(this, 0x3E7, 3, 3, 0);
        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(1, 0.0f, 0, 0);
            loop_motion_section((BattleActor*)this->wings.object, 0x3E7, 3, 3, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x42));
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 100.0f))
        {
            set_field_dimmed((BattleStage*)g_battle->app->stage_holder->stage, 1);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 195.0f))
        {
            this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6E10, 4, 0, 0, 0,
                                                                                   (Battle27BF90Object9*)&this->attack.slot, 30.0f);
            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                BattleActionData* data = action_data[action];
                BattleActionTiming* timing = &data->timings[1];
                add_attack_window((Battle3C8390Object2*)attack, 8, timing->start_frame, timing->end_frame);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, data->unk54);
                BattleGeneralAttack* sequenced_attack = this->attack.object;
                start_effect_sequencer(sequenced_attack, (void*)battle_get_indexed_entry(&effect_records, 0x43), 0);
            }

            action_step++;
            action_counter2 = 0;
        }

        break;
    case 3:
        if (is_other_object(this->attack.get(), 0) != 0 && is_other_object(this->wings.get(), 0) != 0)
        {
            float frame = battle_get_part_frame(&this->attack.object->part_set);
            u8 counter = action_counter2;

            switch (counter)
            {
            case 0:
                if (!(frame < 30.0f))
                {
                    FieldVec4A shake(25.0f, 25.0f, 0.0f, 1.0f);
                    start_battle_camera_shake_at(g_battle->app->camera, &shake, 0, 15.0f, 0.0f);
                    action_counter2++;
                }

                break;
            case 1:
                if (!(frame < 40.0f))
                {
                    Battle310BD0Object7* body_node = (Battle310BD0Object7*)body_joint;

                    if (body_node == 0)
                    {
                        func_115C20(710, D_3E7120, 0x18A9A, 0, 0, 0, 0);
                    }

                    FieldVec4A node_position;
                    node_position.x = body_node->unk9c;
                    node_position.y = body_node->unkac;
                    node_position.z = body_node->unkbc;
                    node_position.w = 1.0f;
                    Battle310BD0Object8* effect = (Battle310BD0Object8*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6E48,
                                                                                                  (Battle27BD10Object4*)&node_position, 0, 0, 0, 0.0f);

                    if (effect != 0)
                    {
                        const FieldVec4A* effect_scale = &FieldVec4A(2.5f, 2.5f, 2.5f, 1.0f);
                        effect->unk70 = *effect_scale;
                    }

                    set_model_render_mode((Battle270480Object4*)this, 2);
                    set_model_render_mode((Battle270480Object4*)this->wings.object, 2);
                    action_counter2++;
                }

                break;
            case 2:
                FieldVec4A color;
                FieldVec4A wing_color;
                float opacity;
                color = this->scale;
                wing_color = this->wings.object->scale;

                if (!(frame < 55.0f))
                {
                    opacity = 0.0f;
                    action_counter2++;
                }
                else
                {
                    opacity = (55.0f - frame) / 15.0f;
                }

                color.w = opacity;
                wing_color.w = opacity;
                battle_effect_body_set_color((Battle270810Object6*)this, &color);
                battle_effect_body_set_color((Battle270810Object6*)this->wings.object, &wing_color);
                break;
            case 3:
                if (!(frame < 300.0f))
                {
                    FieldVec4A shake(20.0f, 20.0f, 0.0f, 1.0f);
                    start_battle_camera_shake_at(g_battle->app->camera, &shake, 0, 15.0f, 0.0f);
                    show_parts();
                    action_counter2++;
                }

                break;
            case 4:
                if (!(frame < 480.0f))
                {
                    action_timer = 0.0f;
                    action_counter2++;
                }

                break;
            case 5:
                if (!(frame < 740.0f))
                {
                    action_counter2 = counter + 1;
                }
                else
                {
                    action_timer += D_1B66B4;

                    if (!(action_timer < 24.0f))
                    {
                        Battle310BD0Object11* node = (Battle310BD0Object11*)func_004A0B70(this->attack.object->model, D_3E6A38);

                        if (node == 0)
                        {
                            func_115C20(775, D_3E7120, 0x18A9A, 0, 0, 0, 0);
                        }

                        if (node->unk61 == 0)
                        {
                            node->func_slot60();
                        }

                        FieldVec4A position;
                        position.x = node->unk9c;
                        position.y = node->unkac;
                        position.z = node->unkbc;
                        position.w = 1.0f;
                        position.y -= 20.0f;
                        FieldVec4A rotation;
                        func_004E8EE0(&rotation, &FieldVec4A(-0.13962634f, 3.1415927f * (2.0f*(random_one_to_two() - 1.0f)), 0.0f, 0.0f));
                        create_luther_shot(this, 0, &position, &rotation, &D_3E6E60, 0);
                        action_timer = 0.0f;
                    }
                }

                break;
            case 6:
                if (!(frame < 800.0f))
                {
                    BattleScreenFade* fade = new (796, D_3E7120) BattleScreenFade;

                    if (fade != 0)
                    {
                        Battle310BD0Object21 fade_settings;
                        fade_settings.unk00 = 2;
                        fade_settings.unk04 = 0xFFFFFF;
                        fade_settings.unk08 = 0x80FFFFFF;
                        fade_settings.unk14 = 12.0f;
                        fade_settings.unk18 = 60.0f;
                        fade_settings.unk1c = 60.0f;
                        fade_settings.unk10 = 0.0f;
                        fade_settings.unk20 = 0;
                        fade_settings.unk0c = 0;
                        bool is_added = 0;

                        if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFEE6B, 2) != 0)
                        {
                            g_battle->app->effects->inserts_first = 1;
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, fade, 0, 2);

                            if (slot >= 0)
                            {
                                screen_fade_slot = slot;
                                is_added = 1;
                                screen_fade_pool = 2;
                            }

                            g_battle->app->effects->inserts_first = 0;
                        }

                        if (!is_added)
                        {
                            delete fade;
                            fade = 0;
                            func_0013DAA0(0);
                        }
                    }

                    if (fade == 0)
                    {
                        battle_show_debug_text(new (826, D_3E7120) BattleDebugText, D_3E7150);
                    }

                    screen_fade = fade;
                    action_counter2++;
                }

                break;
            case 7:
                if (!(frame < 870.0f))
                {
                    set_field_dimmed((BattleStage*)g_battle->app->stage_holder->stage, 0);
                    hide_parts();
                    set_model_render_mode((Battle270480Object4*)this, 0);
                    FieldVec4A full_color;
                    full_color = this->scale;
                    full_color.w = 1.0f;
                    battle_effect_body_set_color((Battle270810Object6*)this, &full_color);
                    loop_motion_section(this, 0, 3, 3, 0);

                    if (is_other_object(this->wings.get(), 0) != 0)
                    {
                        set_model_render_mode((Battle270480Object4*)this, 0);
                        full_color = this->wings.object->scale;
                        full_color.w = 1.0f;
                        battle_effect_body_set_color((Battle270810Object6*)this->wings.object, &full_color);
                        this->wings.object->set_motion(0, 0.0f, 1, 0);
                        follow_change_time = 30.0f;
                        wing_follow_goal = 0.05f;
                        wing_turn_rate = 0.1f;
                    }

                    action_step++;
                    action_counter2++;
                }

                break;
            }
        }
        else
        {
            action_step++;
        }

        break;
    }

    if (action_step > 2 && invincibility_timer < 10.0f)
    {
        invincibility_timer = 10.0f;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run Expansion Force: create the attack around him with its hit window and turn it with him until frame 88.
 */
void BattleLuciferAfterActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(4, 0.0f, 0, 0);
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6E00, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

            if (is_other_object(this->attack.get(), 0) != 0)
            {
                BattleIndexedData* records = &effect_records;
                skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(records, 0x40));
                BattleGeneralAttack* attack = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry(records, 0x41), 0);
            }

            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

class Battle311FD0Object4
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

struct Battle311FD0Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x240];
    FieldVec4A unk2b0;
    u8 unk2c0[0x190];
    FieldVec4A unk450;
    u8 unk460[0x88];
    s8 unk4e8;

    void set_unk450(const FieldVec4A& value)
    {
        unk450 = value;
    }

    void set_unk4e8(s8 value)
    {
        unk4e8 = value;
    }
};

float func_004E8EE0(void* object0, const void* object1);

/** @brief Run Perfect Symmetry: shoot two beams from the wings and keep them there until the skill ends. */
void BattleLuciferAfterActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(3, 0.0f, 0, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x3E));
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < timing->start_frame))
        {
            FieldVec4A node_position;
            FieldVec4A zero;
            clear_vector((LibVector4*)&zero);

            for (s32 i = 0; i < 2; i++)
            {
                Battle311FD0Object4* node = (Battle311FD0Object4*)wing_nodes[i];

                if (node->unk61 == 0)
                {
                    node->func_slot60();
                }

                Battle311FD0Object4* placed_node = (Battle311FD0Object4*)wing_nodes[i];
                node_position.x = placed_node->unk9c;
                node_position.y = placed_node->unkac;
                node_position.z = placed_node->unkbc;
                node_position.w = 1.0f;
                float angle;

                if (i == 0)
                {
                    angle = 0.08726646f;
                }
                else
                {
                    angle = -0.08726646f;
                }

                FieldVec4A turn;
                func_004E8EE0(&turn, &FieldVec4A(-0.6981317f, angle, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)&rotation);
                func_004E82C0(&turn);
                beams[i].object = create_luther_shot(this, 1, &node_position, &turn, &zero, &beams[i]);

                if (is_other_object(beams[i].get(), 0) != 0)
                {
                    loop_motion_section((BattleActor*)beams[i].object, 0x270F, 1, 1, 0);
                    ((Battle311FD0Object7*)beams[i].object)->unk4e8 = 0;
                }
            }

            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < timing2->end_frame))
        {
            ((Battle311FD0Object7*)beams[0].object)->unk450 = D_3E6DF0[0];
            ((Battle311FD0Object7*)beams[1].object)->unk450 = D_3E6DF0[0];
            ((Battle311FD0Object7*)beams[0].object)->set_unk4e8(1);
            ((Battle311FD0Object7*)beams[1].object)->set_unk4e8(1);
            beams[0].object = 0;
            beams[1].object = 0;
            action_step++;
        }
        else
        {
            for (s32 i = 0; i < 2; i++)
            {
                Battle311FD0Object4* node = (Battle311FD0Object4*)wing_nodes[i];

                if (node->unk61 == 0)
                {
                    node->func_slot60();
                }

                node = (Battle311FD0Object4*)wing_nodes[i];
                FieldVec4A node_position;
                node_position.x = node->unk9c;
                node_position.y = node->unkac;
                node_position.z = node->unkbc;
                node_position.w = 1.0f;
                ((Battle311FD0Object7*)beams[i].object)->unk60 = node_position;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run Flaming Divide: turn to the target, create the attack and open its hit windows. */
void BattleLuciferAfterActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleIndexedData* records = &effect_records;

        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(2, 0.0f, 0, 0);
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6D90, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                BattleActionData* action_data = this->action_data[action];
                BattleActionTiming* timing = &action_data->timings[1];
                s32 start_frame = timing->start_frame;
                float start_time = (float)(u32)start_frame;
                s32 end_frame = timing->end_frame;
                float end_time = (float)(u32)end_frame;
                add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
                unk2fe0 = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)this->attack.object->model, (char*)D_3E7190);
                BattleGeneralAttack* attack2 = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(records, 0x3C), 0);
            }

            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(records, 0x3B));
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        BattleGeneralAttack* attack3 = this->attack.get();

        if (is_other_object(attack3, 0) != 0)
        {
            if (!(battle_get_part_frame(&attack3->part_set) < D_3E6DA0[action_counter2]))
            {
                resident_sound_play_at(g_sound, 0x183, unk2fe0, 0, 0, 0x7F, 0);
                action_counter2++;
            }
        }
        else
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle312D00Object3
{
    u8 unk00[0x208];
    u8 unk208;
};

/** @brief Cast magic. The wings get their own motion for it. */
void BattleLuciferAfterActor::update_cast()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
        {
            this->wings.slot = -1;
            this->wings.serial = -1;
            this->wings.pool = -1;
            this->wings.object = 0;
        }

        BattleEffect* wings = this->wings.object;

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(5, 0.0f, 0, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        action_step++;
        break;
    case 1:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
        {
            this->wings.slot = -1;
            this->wings.serial = -1;
            this->wings.pool = -1;
            this->wings.object = 0;
        }

        BattleEffect* wings2 = this->wings.object;

        if (is_other_object(wings2, 0) != 0)
        {
            BattlePartSet* parts = (BattlePartSet*)part_set.parts;
            parts = (BattlePartSet*)((s32)parts + part_set.index * 4);
            parts = (BattlePartSet*)((u8*)parts + 0);
            set_motion_repeat((BattlePartSet*)wings2->part_set.parts, ((Battle312D00Object3*)*(s32*)((u8*)parts))->unk208);
        }

        break;
    }

    this->BattleEnemyActor::update_cast();
}

/** @brief Run the special attack: create the attack with its sequence and shoot the flight behind him. */
void BattleLuciferAfterActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6D50, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = &action_data->timings[1];
            add_attack_window((Battle3C8390Object2*)attack, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing2 = &this->action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame))
        {
            if (is_other_object(this->attack.get(), 0) != 0)
            {
                resident_sound_play_at(g_sound, 462, sound_emitter, 0, 0, 90, 0);
                resident_sound_play_at(g_sound, 0x1CF, sound_emitter, 0, 0, 0x7F, 0);
            }

            action_step++;
        }

        break;
    case 2:
        shoot_luther_flights((Battle310730Object7*)this);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the current attack: create it with the files for its distance, turn to the target once and shoot the
 *        flights.
 * @param self Enemy that acts.
 * @param unused Not used.
 */
void update_luther_attack(BattleLuciferAfterActor* self, s32 unused)
{
    void* settings = (void*)unused;

    if (g_battle->status->phase >= 5)
    {
        self->attack.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        u8 part = self->action;

        if (part == 0)
        {
            settings = D_3E6D20;
        }
        else if (part == 6)
        {
            settings = D_3E6D30;
        }
        else if (part == 7)
        {
            settings = D_3E6D40;
        }

        self->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
            self, (Battle27BF90Object6*)settings, (s32)4, (Battle27BF90Object7*)&self->position, (Battle27BF90Object8*)&self->rotation, (s32)self->model,
            (Battle27BF90Object9*)&self->attack.slot, (float)30.0f);

        BattleGeneralAttack* attack = self->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = self->action_data[self->action];
            BattleActionTiming* timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
            add_attack_window((Battle3C8390Object2*)attack, (s8)8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, 1, action_data->unk54);
        }

        self->action_step++;
        break;
    case 1:
        BattleActionTiming* timing2 = self->action_data[self->action]->timings;

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing2->start_frame))
        {
            if (is_other_object(self->attack.get(), 0) != 0)
            {
                u8 part = self->action;

                if (part == 0)
                {
                    resident_sound_play_at(g_sound, 0x1CE, self->sound_emitter, 0, 0, 80, 0);
                    resident_sound_play_at(g_sound, 0x1CF, self->sound_emitter, 0, 0, 0x7F, 0);
                }
                else if (part == 6)
                {
                    resident_sound_play_at(g_sound, 0x1CE, self->sound_emitter, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x1D7, self->sound_emitter, 0, 0, 0x7F, 0);
                }
                else if (part == 7)
                {
                    resident_sound_play_at(g_sound, 0x1CE, self->sound_emitter, 0, 0, 100, 0);
                    resident_sound_play_at(g_sound, 0x1CF, self->sound_emitter, 0, 0, 0x7F, 0);
                }
            }

            self->action_step++;
        }

        break;
    case 2:
        shoot_luther_flights((Battle310730Object7*)self);
        self->action_step++;
        break;
    }

    battle_enemy_update_action(self);
}

/** @brief Run the reaction to a push. The wings get their own motion for it. */
void BattleLuciferAfterActor::update_pushed()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(6, 0.0f, 0, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        action_step++;
        break;
    }

    this->BattleEnemyActor::update_pushed();
}

struct Battle313FC0Object4
{
    u8 unk00[0x7D0];
    float unk7d0;
};

struct Battle3137C0Object7Bits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle3137C0Object7
{
    u8 unk00[0x126];
    union
    {
        u8 unk126;
        Battle3137C0Object7Bits126 unk126_bits;
    };
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

s32 func_004A1120(void* object0, const char* name);

/**
 * @brief Add the first three components of a vector in place.
 * @param vector Vector to change; takes the w of the other one.
 * @param other Vector to add.
 */
static inline void add_offset(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    vector.w = other.w;
}

/**
 * @brief Update him once per frame: let the wings follow him, take them down after the battle and count the timers of the
 *        actors down.
 */
void BattleLuciferAfterActor::update()
{
    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (follow_change_time != 0.0f)
            {
                follow_change_time -= D_1B66B4;

                if (follow_change_time <= 0.0f)
                {
                    follow_change_time = 0.0f;
                    wing_follow_rate = wing_follow_goal;
                }
                else
                {
                    wing_follow_rate += (wing_follow_goal - wing_follow_rate) / follow_change_time;
                }
            }

            BattleEffect* wings = this->wings.get();

            if (is_other_object(wings, 0) != 0)
            {
                FieldVec4A step;
                subtract_xyz(&step, &position, &wings->position);
                scale_vector(step, wing_follow_rate);
                add_offset(step, this->wings.object->position);
                this->wings.object->position = step;
                FieldVec4A wing_rotation;
                func_004E7DC0(&wing_rotation, &this->wings.object->rotation, &rotation, wing_turn_rate);
                this->wings.object->rotation = wing_rotation;

                if (wing_node != 0)
                {
                    wing_node->unk7d0 = 1.0f - wing_fade_time / 120.0f;
                    wing_fade_time += D_1B66B4;

                    if (!(wing_fade_time < 120.0f))
                    {
                        wing_fade_time -= 120.0f;
                    }
                }

                if (g_battle->status->phase >= 5)
                {
                    if (death_step == 0)
                    {
                        this->wings.object->set_motion(7, 12.0f, 0, 0);
                        loop_motion_section((BattleActor*)this->wings.object, 0x270F, 1, 1, 0);
                        follow_change_time = 30.0f;
                        wing_follow_goal = 1.0f;
                        wing_turn_rate = 0.5f;
                        death_step = 1;
                    }
                    else if (model_scale.x < 1.0f)
                    {
                        this->wings.object->ends_itself = 1;
                        BattleEffect* fading_wings = this->wings.object;
                        fading_wings->is_fading = 1;
                        fading_wings->fade_rate = 0.035714287f;
                        this->wings.object = 0;
                    }
                }
            }

            for (s32 i = 0; i < 0xB; i++)
            {
                unk2fe4[i] -= D_1B66B4;

                if (unk2fe4[i] < 0.0f)
                {
                    unk2fe4[i] = 0.0f;
                }
            }
        }

        BattleScreenFade* fade = (BattleScreenFade*)screen_fade;

        if (fade != 0 && ((Battle3137C0Object7*)fade)->unk126_bits.bit2 != 0)
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, screen_fade_pool, screen_fade_slot);
            screen_fade = 0;
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

struct Battle313C80Object14
{
    u8 unk00[0x6C];
    u16 unk6a;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Calm the wings, bring the field back and end the attack, the beams, the sound and the sequence when the state
 *        changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleLuciferAfterActor::on_state_change(u8 new_state, u8 previous_state)
{
    void* model;
    s32 index;
    s32 old_state;
    FieldVec4A color;
    old_state = previous_state;

    if (old_state == 13)
    {
        flag54b = 1;
        flag54c = 1;
    }

    if (old_state == 0xC || old_state == 7 || old_state == 0xB)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
        {
            this->wings.slot = -1;
            this->wings.serial = -1;
            this->wings.pool = -1;
            this->wings.object = 0;
        }

        BattleEffect* wings = this->wings.object;

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(0, 15.0f, 1, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 0.05f;
            wing_turn_rate = 0.1f;
        }

        if (old_state == 0xC)
        {
            set_field_dimmed((BattleStage*)(void*)g_battle->app->stage_holder->stage, (s8)0);
            Battle310BD0PartNames names = D_3DE120;
            model = (void*)(s32)g_battle->app->stage_holder->stage->model;
            void** name = names.unk00;

            if (names.unk00[0] != 0)
            {
                do
                {
                    Battle313C80Object14* part = (Battle313C80Object14*)func_004A0B70(model, *name);

                    if (part != 0)
                    {
                        part->unk6a &= ~1;
                    }

                    name++;
                } while (*name != 0);
            }

            set_model_render_mode((Battle270480Object4*)this, 0);
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            color.w = 1.0f;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);
        }
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
    {
        this->attack.slot = -1;
        this->attack.serial = -1;
        this->attack.pool = -1;
        this->attack.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.object;

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    index = 0;

    do
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, beams[index].pool, beams[index].slot, beams[index].serial) == 0)
        {
            beams[index].slot = -1;
            beams[index].serial = -1;
            beams[index].pool = -1;
            beams[index].object = 0;
        }

        BattleLuciferAfterShot* beam = beams[index].object;

        if (is_other_object(beam, 0) != 0)
        {
            beam->is_fading = 1;
            beam->fade_rate = 0.035714287f;
            beams[index].object = 0;
        }

        index++;
    } while (index < 2);

    s32 sound = this->sound;

    if (sound >= 0)
    {
        func_001114E0(D_1B6624, sound, 10);
        this->sound = -1;
    }

    void* skill_sequencer = (void*)this->skill_sequencer;

    if (skill_sequencer != 0 && skill_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, skill_sequencer, 0);
        this->skill_sequencer = 0;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

struct Battle313FC0Object3
{
    s32 unk00;
};

extern Battle313FC0Object3 D_3E6E80[];

extern char D_1B6130[8];

u8 load_motion(BattleGeneralAttack* self, s32 value, u32 value2, u8 value3, s32 value4);

s32 func_004A1120(void* object0, const char* name);

/**
 * @brief Create the wings with their eight motions and look their nodes up, then go on with the common appearance.
 */
void BattleLuciferAfterActor::update_appearance()
{
    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
    {
        this->wings.slot = -1;
        this->wings.serial = -1;
        this->wings.pool = -1;
        this->wings.object = 0;
    }

    if (is_equal((s32)this->wings.object, 0))
    {
        this->wings.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6E70, (Battle27BD10Object4*)&position,
                                                                      (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&this->wings.slot, -1.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
        {
            this->wings.slot = -1;
            this->wings.serial = -1;
            this->wings.pool = -1;
            this->wings.object = 0;
        }

        BattleEffect* wings = this->wings.object;

        if (is_other_object(wings, 0) != 0)
        {
            wings->ends_itself = 0;
            this->wings.object->unk3a3 = 1;

            if (allocate_motions(this->wings.object, 8) == 0)
            {
                return;
            }

            void* files = &effect_records;

            for (s32 index = 0; index < 8; index++)
            {
                BattleEffect* effect = this->wings.object;

                if (load_motion((BattleGeneralAttack*)effect, battle_get_indexed_entry((BattleIndexedData*)files, D_3E6E80[index].unk00), index, index & 0xFF,
                                1) == 0)
                {
                    return;
                }
            }

            this->wings.object->advances_motion = 1;
            this->wings.object->set_motion(0, 0.0f, 1, 0);

            for (s32 i = 0; i < 2; i++)
            {
                D_1B6130[5] = '2' + i;
                wing_nodes[i] = func_004A0B70(this->wings.object->model, D_1B6130);
            }

            wing_node = (Battle313FC0Object4*)func_004A1120(this->wings.object->model, (const char*)D_3E7198);
        }
    }

    update_actor_appearance(this);
}
