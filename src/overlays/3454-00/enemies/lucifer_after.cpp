#include "overlays/3454-00/enemies/lucifer_after.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/battle_setup.h"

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
class Battle310BD0Object12;
struct Battle310BD0Object15;
struct Battle310BD0Object16;
struct Battle310BD0Object7;
class Battle311FD0Object4;
struct Battle311FD0Object7;
struct Battle3137C0Object3;
struct Battle3137C0Object4;
class Battle3137C0Object6;
struct Battle3137C0Object7;
struct Battle313FC0Object5;
struct Battle39FAD0Object6;
struct Battle3B3060Object3;
struct Battle3C8B30Object4;

extern u8 D_3E3230[];
extern u8 D_3E3240[];
extern u8 D_3E3250[];
extern u8 D_3E3260[];
extern u8 D_3E3270[];
extern u8 D_3E3280[];
extern u8 D_3E32A0[];
extern u8 D_3E32B0[];
extern float D_3E32C0[];
extern FieldVec4A D_3E3310[];
extern u8 D_3E3320[];
extern u8 D_3E3330[];
extern u8 D_3E3340[];
extern u8 D_3E3368[];
extern FieldVec4A D_3E3380;
extern u8 D_3E3390[];
extern u8 D_3E3B50[];
extern u8 D_3E3B98[];
extern u8 D_3E3BA0[];
extern u8 D_3E3BB0[];

float func_004CCBE0(void* object0, void* object1);

struct Battle30FFE0Object
{
    u8 unk00[0x7D4];
    float unk7d4;
};

/**
 * @brief Update the shot once per frame. The first kind bends its path by a fixed angle, the second kind scrolls the
 *        texture of the beam. Neither turns the model.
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
            func_004CC2D0(turn_angle, &quaternion);
            direction.x = direction_x * quaternion.z + direction_z * quaternion.w;
            direction.z = direction_x * -quaternion.w + direction_z * quaternion.z;
        }
        else
        {
            Battle30FFE0Object* collision_flags = beam_node;

            if (collision_flags != 0)
            {
                collision_flags->unk7d4 = 0.033333335f * scroll_time;
                float time = scroll_time + g_frame_ticks;
                scroll_time = time;

                if (!(time <= 30.0f))
                {
                    scroll_time = 0.0f;
                }
            }
        }
    }

    FieldVec4A rotation = this->rotation;
    func_003C8B30((Battle3C8B30Object4*)this);
    this->rotation = rotation;
}

struct Battle3100F0Object4
{
    u8 unk00[0x55E];
    u8 unk55e;
    u8 unk55f[0x2];
    u8 unk561;
    u8 unk562[0x6EA];
    Battle3100F0Object2* unkc4c;
    u8 unkc50[0x70];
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
 * @brief Create the explosion of a shot at the place it hit, with the values of the fourth skill. Nothing happens when
 *        he is not using a skill.
 * @param self Enemy that acts.
 * @param position Place of the hit.
 * @param target Actor the attack is meant for.
 */
void create_luther_explosion(Battle3100F0Object4* self, void* position, s32 target)
{
    if (g_battle->status->phase <= 4 && self->unk55e == 0xC)
    {
        u8 action = self->unk561;
        self->unk561 = 0x15;
        BattleGeneralAttack* attack2 = (BattleGeneralAttack*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E3340, 4,
                                                                                        (Battle27BF90Object7*)position, 0, 0, 0, 20.0f);
        self->unk561 = action;

        if (attack2 != 0)
        {
            Battle3100F0Object2* action_data = self->unkc4c;
            Battle3100F0Object3* timing = (Battle3100F0Object3*)action_data->unk30;
            set_attack_windows_enabled((Battle3C8350Object*)attack2, 0);
            attack2->window_count = 0;
            add_attack_window((Battle3C8390Object2*)attack2, 4, (float)(u32)timing->unk02, (float)(u32)timing->unk04);

            if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa8, self->unk2fa0, self->unk2fa4) & 0xFF))
            {
                self->unk2fa0 = -1;
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = 0;
            }

            void* attack = (void*)self->unk2fac;

            if (is_other_object(attack, 0) != 0)
            {
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, 0, action_data->unk56);
            }

            attack2->target = (void*)target;
            attack2->hit_interval = 20.0f;
            attack2->hit_mode = 2;
            resident_sound_play_at(g_sound, 0x1BD, attack2->sound_emitter, 0, 0, 0x7F, 0);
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

extern Battle3102C0Record D_3E32E0;

extern Battle3102C0Record D_3E3350;

s32 func_00473940(void* object0, const char* name);

BattleLuciferAfterShot* create_luther_shot(BattleEnemyActor* self, s32 kind, const FieldVec4A* position, const FieldVec4A* rotation,
                                           const FieldVec4A* direction, BattleObjectRef<BattleLuciferAfterShot>* ref)
{
    s32 size;
    bool failed = true;
    BattleLuciferAfterShot* effect = new (0) BattleLuciferAfterShot;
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
        *(FieldVec4A*)effect->unk460 = *direction;
        BattleIndexedData* data = &self->effect_records;
        Battle3102C0Record* record;

        if (kind == 0)
        {
            effect->rotation = *rotation;
            record = &D_3E3350;
        }
        else
        {
            FieldVec4A vector;
            func_004CCBE0((void*)rotation, &vector);
            record = &D_3E32E0;
            effect->direction = vector;
            effect->takes_rotation_direction = 0;

            // TODO: this does nothing, but keeping size in use from the start is what gives the right registers; I haven't found the original form.
            if (size == 0)
            {
                handle = -1;
            }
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
                    effect->beam_node = (Battle30FFE0Object*)func_00473940(effect->model, (const char*)D_3E3B38);
                    effect->unk528 = func_00473390(effect->model, D_3E3B40);
                    effect->unk52c = 30.0f;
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

struct Battle310730Object3
{
    u8 unk00[0x290];
    u8 unk290[614];
    s8 unk4f6;
};

struct Battle310730Object4
{
    u8 unk00[0x290];
    u8 unk290[614];
    s8 unk4f6;
};

struct Battle310730Object5
{
    u8 unk00[0x290];
    u8 unk290[614];
    s8 unk4f6;
};

struct Battle310730Object6
{
    u8 unk00[0x290];
    u8 unk290[614];
    s8 unk4f6;
};

struct Battle310730Object8
{
    u8 unk00[0x10];
};

/**
 * @brief Shoot the flights of the current attack: one forward, three in a fan, or one backward for the special attack.
 * @param self Enemy that acts.
 */
void shoot_luther_flights(Battle310730Object7* self)
{
    FieldVec4A node_position;
    FieldVec4A rotation;
    FieldVec4A rotation2;
    FieldVec4A rotation3;
    FieldVec4A rotation4;
    FieldVec4A rotation5;
    Battle310730Object8 rotation6;
    FieldVec4A rotation7;
    Battle310730Object2* node;

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
    {
        self->unk2fa0 = -1;
        self->unk2fa4 = -1;
        self->unk2fa8 = -1;
        self->unk2fac = 0;
    }

    Battle310730Object* attack = self->unk2fac;

    if (is_other_object(attack, 0) != 0 && (node = (Battle310730Object2*)lib_find_named_entry(attack->unk50, (char*)D_3E3B50), node != 0))
    {
        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        node_position.x = node->unk9c;
        node_position.y = node->unkac;
        node_position.z = node->unkbc;
        node_position.w = 1.0f;
        rotation = self->rotation;

        switch (self->action)
        {
        case 0:
            Battle310730Object3* flight = (Battle310730Object3*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)D_3E3280, 600.0f,
                                                                                           (Battle27B490Object7*)&node_position,
                                                                                           (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E32A0, 0);

            if (flight != 0)
            {
                flight->unk4f6 = 0;
                set_hit_flash((Battle3B4160Object*)flight->unk290, 0x16, 0);
                return;
            }

            break;
        case 6:
            clear_vector((LibVector4*)&rotation3);
            rotation3.w = 1.0f;
            rotation3.y = -0.5235988f;
            lib_quaternion_from_euler((FieldVec4B*)&rotation2, (float*)&rotation3);
            vu0_quaternion_multiply_assign_first_in_vf1((FieldVec4B*)&rotation, (FieldVec4B*)&rotation2);
            lib_normalize_quaternion((FieldVec4B*)&rotation);
            rotation3.y = 0.5235988f;
            lib_quaternion_from_euler((FieldVec4B*)&rotation2, (float*)&rotation3);
            s32 index = 0;

            while (index < 3)
            {
                Battle310730Object4* flight2 = (Battle310730Object4*)battle_enemy_create_flight(
                    (Battle27B490Object5*)self, (Battle27B490Object6*)D_3E3280, 600.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                    (const FieldVec4A*)D_3E32A0, 0);

                if (flight2 != 0)
                {
                    flight2->unk4f6 = 0;
                    set_hit_flash((Battle3B4160Object*)flight2->unk290, 0x16, 0);
                }

                vu0_quaternion_multiply_assign_first_in_vf1((FieldVec4B*)&rotation, (FieldVec4B*)&rotation2);
                lib_normalize_quaternion((FieldVec4B*)&rotation);
                index++;
            }

            break;
        case 7:
            clear_vector((LibVector4*)&rotation5);
            rotation5.w = 1.0f;
            rotation5.y = -0.6981317f;
            lib_quaternion_from_euler((FieldVec4B*)&rotation4, (float*)&rotation5);
            vu0_quaternion_multiply_assign_first_in_vf1((FieldVec4B*)&rotation, (FieldVec4B*)&rotation4);
            lib_normalize_quaternion((FieldVec4B*)&rotation);
            rotation5.y = 0.6981317f;
            lib_quaternion_from_euler((FieldVec4B*)&rotation4, (float*)&rotation5);
            s32 index2 = 0;

            while (index2 < 3)
            {
                Battle310730Object5* flight3 = (Battle310730Object5*)battle_enemy_create_flight(
                    (Battle27B490Object5*)self, (Battle27B490Object6*)D_3E3280, 600.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                    (const FieldVec4A*)D_3E32A0, 0);

                if (flight3 != 0)
                {
                    flight3->unk4f6 = 0;
                    set_hit_flash((Battle3B4160Object*)flight3->unk290, 0x16, 0);
                }

                vu0_quaternion_multiply_assign_first_in_vf1((FieldVec4B*)&rotation, (FieldVec4B*)&rotation4);
                lib_normalize_quaternion((FieldVec4B*)&rotation);
                index2++;
            }

            break;
        case 0xF:
            clear_vector((LibVector4*)&rotation7);
            rotation7.w = 1.0f;
            rotation7.y = -3.1415927f;
            lib_quaternion_from_euler((FieldVec4B*)&rotation6, (float*)&rotation7);
            vu0_quaternion_multiply_assign_first_in_vf1((FieldVec4B*)&rotation, (FieldVec4B*)&rotation6);
            lib_normalize_quaternion((FieldVec4B*)&rotation);
            Battle310730Object6* flight4 = (Battle310730Object6*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)D_3E3280, 600.0f,
                                                                                            (Battle27B490Object7*)&node_position,
                                                                                            (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E32A0, 0);

            if (flight4 != 0)
            {
                flight4->unk4f6 = 0;
                set_hit_flash((Battle3B4160Object*)flight4->unk290, 0x16, 0);
            }

            break;
        }
    }
}

struct Battle310BD0Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle310BD0Particles
{
    Battle310BD0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

struct Battle310BD0Object15
{
    u8 unk00[0x78];
    Battle310BD0Object16* unk78[1];
};

struct Battle310BD0Object16
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk520() const
    {
    return unk520;
    }

    float get_unk698() const
    {
    return unk698;
    }
};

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

extern Battle310BD0PartNames D_3DDB00;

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

class Battle310BD0Object12
{
public:
    virtual void func_slot08(s32 value0);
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
    u8 unk00[0x6A];
    u16 unk6a;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void set_model_render_mode(Battle270480Object4* self, u8 value);

float func_004CE4C0(void* object0, const void* object1);

s32 func_00100AC0(u32 value0, s32 value1);

void* func_0024FFF0(Battle24FFF0Object* self);

/** @brief Set bit 0 on every part of the map model that D_3DDB00 names. */
static inline void show_parts()
{
    Battle310BD0PartNames names = D_3DDB00;
    s32 i;
    void* model = (void*)(s32)g_battle->app->stage_holder->stage->model;

    for (i = 0; names.unk00[i] != 0; i++)
    {
        Battle310BD0Part* part = (Battle310BD0Part*)func_00473390(model, names.unk00[i]);

        if (part != 0)
        {
            part->unk6a |= 1;
        }
    }
}

/** @brief Clear bit 0 on every part of the map model that D_3DDB00 names. */
static inline void hide_parts()
{
    Battle310BD0PartNames names = D_3DDB00;
    s32 i;
    void* model = (void*)(s32)g_battle->app->stage_holder->stage->model;

    for (i = 0; names.unk00[i] != 0; i++)
    {
        Battle310BD0Part* part = (Battle310BD0Part*)func_00473390(model, names.unk00[i]);

        if (part != 0)
        {
            part->unk6a &= ~1;
        }
    }
}

/**
 * @brief Run Insanity Prelude: vanish in a white fade, darken the field and let hits come down on the opponents, then
 *        appear again.
 */
void BattleLuciferAfterActor::update_skill_4()
{
    u8 side;
    Battle310BD0Object15* targets;
    s32 i;
    Battle310BD0Object16* actor;
    Battle310BD0Object12* fade;
    BattleGeneralAttack* attack2;
    bool has_target;
    BattleActionData* attack;
    Battle310BD0Object11* node;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        is_field_hidden = 1;
        loop_motion_section(this, 0x3E7, 3, 3, 0);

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
            wings->set_motion(1, 0.0f, 0, 0);
            loop_motion_section((BattleActor*)this->wings.object, 0x3E7, 3, 3, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x43));
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 100.0f))
        {
            set_field_dimmed((BattleStage*)g_battle->app->stage_holder->stage, 1);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 110.0f))
        {
            FieldVec4A position;
            FieldVec4A size;
            FieldVec4A end_size;
            position = this->position;
            position.y -= 60.0f;
            clear_vector((LibVector4*)&size);
            clear_vector((LibVector4*)&end_size);
            size.y = 1600.0f;
            size.x = 1600.0f;
            end_size.y = 2200.0f;
            end_size.x = 2200.0f;
            Battle310BD0Particles particles;
            Battle310BD0Layer* layer = particles.layers;
            layer->unk30 = -250.0f;
            layer->unk34 = -130.0f;
            layer->unk38 = 500.0f;
            layer->unk3c = 0;
            layer->color = 0x796030FF;
            layer->size = size;
            layer->end_size = end_size;
            layer++;
            layer->unk30 = -250.0f;
            layer->unk34 = -130.0f;
            layer->unk38 = 0.0f;
            layer->unk3c = 0;
            layer->color = 0;
            size.x = size.y = 500.0f;
            end_size.x = end_size.y = 1000.0f;
            layer->size = size;
            layer->end_size = end_size;
            particles.position = position;
            particles.unkb0 = 0x24;
            particles.unkb4 = -1;
            particles.unkb8 = 0;
            particles.unkbc = 0;
            battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
            side = battle_get_side(this->target, 0);
            targets = (Battle310BD0Object15*)g_battle->app->characters;

            for (i = 0; i < 0xB; i++)
            {
                actor = targets->unk78[i];

                if (actor != 0 && side == battle_get_side((BattleActor*)actor, 0) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&position, (BattleActor*)((s32)actor), 500.0f))
                {
                    FieldVec4A center = actor->unk60;
                    FieldVec4A point = center;
                    float height = 0.5f * actor->get_unk698();
                    point.y -= height;
                    float x = position.x - point.x;
                    float z = position.z - point.z;
                    float inverse = ee_rsqrt(1.0f, x * x + z * z);
                    x *= inverse;
                    z *= inverse;
                    float reach = 1.15f * actor->get_unk520();
                    point.x += x * reach;
                    point.z += z * reach;
                    unk542_bits.silent_hit = 1;
                    unk5c8 = 0xFF;
                    unk541_bits.touches_ground = 1;
                    knockback_forward = 65.0f;
                    knockback_up = 25.0f;
                    battle_apply_attack_hit(this, actor, &point, 1, action, &position, 0xC0, 0, 0);
                    unk542_bits.silent_hit = 0;
                    unk541_bits.touches_ground = 0;
                }
            }

            action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 195.0f))
        {
            this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3330, 4, 0, 0, 0,
                                                                                   (Battle27BF90Object9*)&this->attack.slot, 30.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* attack3 = this->attack.object;

            if (is_other_object(attack3, 0) != 0)
            {
                attack = action_data[action];
                BattleActionTiming* timing = (BattleActionTiming*)&attack->timings[1].shape_mask;
                add_attack_window((Battle3C8390Object2*)attack3, 8, timing->start_frame, timing->end_frame);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, attack->unk54);
                attack2 = this->attack.object;
                start_effect_sequencer(attack2, (void*)battle_get_indexed_entry(&effect_records, 0x44), 0);
            }

            action_step++;
            action_counter2 = 0;
        }

        break;
    case 4:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        if (is_other_object(this->attack.object, 0) != 0)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
            {
                this->wings.slot = -1;
                this->wings.serial = -1;
                this->wings.pool = -1;
                this->wings.object = 0;
            }

            if (is_other_object(this->wings.object, 0) != 0)
            {
                float frame = battle_get_part_frame((BattlePartSet*)this->attack.object->part_set.parts);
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
                        FieldVec4A node_position;
                        node_position.x = body_node->unk9c;
                        node_position.y = body_node->unkac;
                        node_position.z = body_node->unkbc;
                        node_position.w = 1.0f;
                        Battle310BD0Object8* effect = (Battle310BD0Object8*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3368,
                                                                                                      (Battle27BD10Object4*)&node_position, 0, 0, 0, 0.0f);

                        if (effect != 0)
                        {
                            const FieldVec4A* wave_scale = &FieldVec4A(2.5f, 2.5f, 2.5f, 1.0f);
                            effect->unk70 = *wave_scale;
                        }

                        set_model_render_mode((Battle270480Object4*)this, 2);
                        set_model_render_mode((Battle270480Object4*)this->wings.object, 2);
                        action_counter2++;
                    }

                    break;
                case 2:
                    FieldVec4A color;
                    FieldVec4A color2;
                    float nearest;
                    color = this->scale;
                    color2 = this->wings.object->scale;

                    if (!(frame < 55.0f))
                    {
                        nearest = 0.0f;
                        action_counter2++;
                    }
                    else
                    {
                        nearest = 0.06666667f * (55.0f - frame);
                    }

                    color.w = nearest;
                    color2.w = nearest;
                    battle_effect_body_set_color((Battle270810Object6*)this, &color);
                    battle_effect_body_set_color((Battle270810Object6*)this->wings.object, &color2);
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
                        action_counter3 = 0;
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
                        float wave_scale = action_timer - D_1B6688;
                        action_timer = wave_scale;

                        if (wave_scale <= 0.0f)
                        {
                            node = (Battle310BD0Object11*)(Battle310BD0Part*)func_00473390(this->attack.object->model, D_3E2F58);

                            FieldVec4A position;

                            if (node != 0)
                            {
                                if (node->unk61 == 0)
                                {
                                    node->func_slot60();
                                }

                                position.x = node->unk9c;
                                position.y = node->unkac;
                                position.z = node->unkbc;
                                position.w = 1.0f;
                                position.y -= 20.0f;
                            }
                            else
                            {
                                position = this->attack.object->position;
                                position.y -= 300.0f;
                            }

                            FieldVec4A rotation;
                            func_004CE4C0(&rotation, &FieldVec4A(-0.13962634f, 6.2831855f * battle_random_unit(), 0.0f, 0.0f));
                            FieldVec4A direction;
                            direction = D_3E3380;
                            direction.x += direction.x * (0.2f * battle_random_unit());
                            direction.z += direction.z * (0.2f * battle_random_unit());
                            create_luther_shot(this, 0, &position, &rotation, &direction, 0);
                            action_counter3++;
                            action_timer = 24.0f - 0.75f * action_counter3;
                        }
                    }

                    break;
                case 6:
                    if (!(frame < 800.0f))
                    {
                        Battle310BD0Object12* fade2 = (Battle310BD0Object12*)func_00100AC0(0x130, 0);

                        if (fade2 != 0)
                        {
                            fade2 = (Battle310BD0Object12*)(s32)func_0024FFF0((Battle24FFF0Object*)fade2);
                        }

                        fade = fade2;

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
                            has_target = 0;

                            if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFEE6B, 3) != 0)
                            {
                                BattleEffectManager* effects = g_battle->app->effects;
                                effects->inserts_first = 1;
                                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, fade, 0, 2);

                                if (slot >= 0)
                                {
                                    screen_fade_slot = slot;
                                    has_target = 1;
                                    screen_fade_pool = 2;
                                }

                                g_battle->app->effects->inserts_first = 0;
                            }

                            if (!has_target)
                            {
                                if (fade != 0)
                                {
                                    fade->func_slot08(1);
                                }

                                fade = 0;
                                func_00121FE0(0);
                            }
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
                        is_field_hidden = 0;
                        set_model_render_mode((Battle270480Object4*)this, 0);
                        FieldVec4A color3;
                        color3 = this->scale;
                        color3.w = 1.0f;
                        battle_effect_body_set_color((Battle270810Object6*)this, &color3);
                        loop_motion_section(this, 0, 3, 3, 0);

                        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
                        {
                            this->wings.slot = -1;
                            this->wings.serial = -1;
                            this->wings.pool = -1;
                            this->wings.object = 0;
                        }

                        if (is_other_object(this->wings.object, 0) != 0)
                        {
                            set_model_render_mode((Battle270480Object4*)this, 0);
                            color3 = this->wings.object->scale;
                            color3.w = 1.0f;
                            battle_effect_body_set_color((Battle270810Object6*)this->wings.object, &color3);
                            this->wings.object->set_motion(0, 0.0f, 1, 0);
                            follow_change_time = 30.0f;
                            *(s32*)&wing_follow_goal = 0x3D4CCCCD;
                            *(s32*)&wing_turn_rate = 0x3DCCCCCD;
                        }

                        action_step++;
                        action_counter2++;
                    }

                    break;
                }
            }
            else
            {
                goto block_114;
            }
        }
        else
        {
        block_114:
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

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(4, 0.0f, 0, 0);
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3320, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 15.0f);

            if (is_other_object(this->attack.get(), 0) != 0)
            {
                BattleIndexedData* records = &effect_records;
                skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(records, 0x41));
                BattleGeneralAttack* attack = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry(records, 0x42), 0);
                BattleActionData* action_data = this->action_data[action];
                BattleActionTiming* timing = &action_data->timings[0];
                s32 start_frame = timing->start_frame;
                float start_time = (float)(u32)start_frame;
                s32 end_frame = timing->end_frame;
                float end_time = (float)(u32)end_frame;
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object,
                                        add_attack_window((Battle3C8390Object2*)this->attack.object, 8, start_time, end_time), action_data->hit_sound);
            }

            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 80.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)this, (BattleActor*)(Battle2A23E0Object2*)this->target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        BattleGeneralAttack* attack2 = this->attack.get();

        if (is_other_object(attack2, 0) != 0)
        {
            attack2->rotation = rotation;

            if (!(battle_get_part_frame(&part_set) < 88.0f))
            {
                action_step++;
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
    u8 unk2c0[0xE2];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;

    void set_unk460(const FieldVec4A& value)
    {
    unk460 = value;
    }

    void set_unk4f8(s8 value)
    {
    unk4f8 = value;
    }
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run Perfect Symmetry: shoot two beams from the wings and keep them there until the skill ends. */
void BattleLuciferAfterActor::update_skill_2()
{
    FieldVec4A node_position;
    FieldVec4A zero;
    FieldVec4A turn;
    FieldVec4A node_position2;
    FieldVec4A turn2;
    FieldVec4A direction;
    FieldVec4A node_position3;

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
            wings->set_motion(3, 0.0f, 0, 0);
            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x3F));
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            clear_vector((LibVector4*)&zero);

            for (s32 i = 0; i < 2; i++)
            {
                Battle311FD0Object4* bone = (Battle311FD0Object4*)wing_nodes[i];

                if (bone != 0)
                {
                    if (bone->unk61 == 0)
                    {
                        bone->func_slot60();
                    }

                    Battle311FD0Object4* bone2 = (Battle311FD0Object4*)wing_nodes[i];
                    node_position.x = bone2->unk9c;
                    node_position.y = bone2->unkac;
                    node_position.z = bone2->unkbc;
                    node_position.w = 1.0f;
                }

                float angle;

                if (i == 0)
                {
                    angle = 0.08726646f;
                }
                else
                {
                    angle = -0.08726646f;
                }

                func_004CE4C0(&turn, &FieldVec4A(-0.6981317f, angle, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)&rotation);
                func_004CD8A0(&turn);
                beams[i].object = create_luther_shot(this, 1, &node_position, &turn, &zero, &beams[i]);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, beams[i].pool, beams[i].slot, beams[i].serial) == 0)
                {
                    beams[i].slot = -1;
                    beams[i].serial = -1;
                    beams[i].pool = -1;
                    beams[i].object = 0;
                }

                Battle311FD0Object7* beam = (Battle311FD0Object7*)beams[i].object;

                if (is_other_object(beam, 0) != 0)
                {
                    loop_motion_section((BattleActor*)beam, 0x270F, 1, 1, 0);
                    ((Battle311FD0Object7*)beams[i].object)->unk4f8 = 0;
                }
            }

            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 100.0f))
        {
            if (brief_invincibility_timer < 240.0f)
            {
                brief_invincibility_timer = 240.0f;
                unk546_bits.overrides_silent_hit = 0;
            }

            action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 234.0f))
        {
            battle_actor_turn_to_actor(this, this->target, 0.1f);
            action_step++;
        }

        break;
    case 4:
        for (s32 i = 0; i < 2; i++)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, beams[i].pool, beams[i].slot, beams[i].serial) == 0)
            {
                beams[i].slot = -1;
                beams[i].serial = -1;
                beams[i].pool = -1;
                beams[i].object = 0;
            }

            if (is_other_object((Battle311FD0Object7*)beams[i].object, 0) != 0)
            {
                Battle311FD0Object4* bone = (Battle311FD0Object4*)wing_nodes[i];

                if (bone != 0)
                {
                    if (bone->unk61 == 0)
                    {
                        bone->func_slot60();
                    }

                    Battle311FD0Object4* bone2 = (Battle311FD0Object4*)wing_nodes[i];
                    node_position2.x = bone2->unk9c;
                    node_position2.y = bone2->unkac;
                    node_position2.z = bone2->unkbc;
                    node_position2.w = 1.0f;
                    ((Battle311FD0Object7*)beams[i].object)->unk60 = node_position2;
                }

                float angle;

                if (i == 0)
                {
                    angle = 0.08726646f;
                }
                else
                {
                    angle = -0.08726646f;
                }

                func_004CE4C0(&turn2, &FieldVec4A(-0.6981317f, angle, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&turn2, (FieldVec4B*)&rotation);
                func_004CD8A0(&turn2);
                func_004CCBE0(&turn2, &direction);
                Battle311FD0Object7* beam2 = (Battle311FD0Object7*)beams[i].object;
                beam2->unk2b0 = direction;
                beam2->unk3a2 = 0;
            }
        }

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 242.0f))
        {
            action_step++;
        }

        break;
    case 5:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, beams[0].pool, beams[0].slot, beams[0].serial) == 0)
            {
                beams[0].slot = -1;
                beams[0].serial = -1;
                beams[0].pool = -1;
                beams[0].object = 0;
            }

            Battle311FD0Object7* first_beam = (Battle311FD0Object7*)beams[0].object;

            if (is_other_object(first_beam, 0) != 0)
            {
                first_beam->unk460 = D_3E3310[0];
                ((Battle311FD0Object7*)beams[0].object)->set_unk4f8(1);
                beams[0].object = 0;
            }

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, beams[1].pool, beams[1].slot, beams[1].serial) == 0)
            {
                beams[1].slot = -1;
                beams[1].serial = -1;
                beams[1].pool = -1;
                beams[1].object = 0;
            }

            Battle311FD0Object7* second_beam = (Battle311FD0Object7*)beams[1].object;

            if (is_other_object(second_beam, 0) != 0)
            {
                second_beam->unk460 = D_3E3310[0];
                ((Battle311FD0Object7*)beams[1].object)->set_unk4f8(1);
                beams[1].object = 0;
            }

            action_step++;
        }
        else
        {
            for (s32 i = 0; i < 2; i++)
            {
                Battle311FD0Object4* bone = (Battle311FD0Object4*)wing_nodes[i];

                if (bone != 0)
                {
                    if (bone->unk61 == 0)
                    {
                        bone->func_slot60();
                    }

                    Battle311FD0Object4* bone2 = (Battle311FD0Object4*)wing_nodes[i];
                    BattleState* battle = g_battle;
                    node_position3.x = bone2->unk9c;
                    node_position3.y = bone2->unkac;
                    node_position3.z = bone2->unkbc;
                    node_position3.w = 1.0f;

                    if (battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, beams[i].pool, beams[i].slot, beams[i].serial) == 0)
                    {
                        beams[i].slot = -1;
                        beams[i].serial = -1;
                        beams[i].pool = -1;
                        beams[i].object = 0;
                    }

                    Battle311FD0Object7* beam3 = (Battle311FD0Object7*)beams[i].object;

                    if (is_other_object(beam3, 0) != 0)
                    {
                        beam3->unk60 = node_position3;
                    }
                }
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

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleIndexedData* records = &effect_records;

        BattleEffect* wings = this->wings.get();

        if (is_other_object(wings, 0) != 0)
        {
            wings->set_motion(2, 0.0f, 0, 0);
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E32B0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3AE8);
                BattleActionData* action_data = this->action_data[action];
                BattleActionTiming* timing = &action_data->timings[1];
                s32 start_frame = timing->start_frame;
                float start_time = (float)(u32)start_frame;
                s32 end_frame = timing->end_frame;
                float end_time = (float)(u32)end_frame;
                s32 window = add_attack_window((Battle3C8390Object2*)this->attack.object, 8, start_time, end_time);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window, 0xFF);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window, 20.0f, 32.0f);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window, action_data->unk54);
                unk2fe0 = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)this->attack.object->model, (char*)D_3E3B98);
                BattleGeneralAttack* attack2 = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(records, 0x3D), 0);
            }

            follow_change_time = 30.0f;
            wing_follow_goal = 1.0f;
            wing_turn_rate = 0.5f;
        }

        skill_sequencer = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(records, 60));
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 136.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)this, (BattleActor*)(Battle2A23E0Object2*)this->target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        BattleGeneralAttack* attack3 = this->attack.get();

        if (is_other_object(attack3, 0) != 0)
        {
            attack3->rotation = rotation;

            if (!(battle_get_part_frame(&part_set) < 144.0f))
            {
                action_step++;
            }
        }
        else
        {
            action_step++;
        }

        break;
    case 3:
        BattleGeneralAttack* attack4 = this->attack.get();

        if (is_other_object(attack4, 0) != 0)
        {
            if (!(battle_get_part_frame(&attack4->part_set) < D_3E32C0[action_counter2]))
            {
                resident_sound_play_at(g_sound, 0x1BD, unk2fe0, 0, 0, 0x7F, 0);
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3270, 4, (Battle27BF90Object7*)&position,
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
                resident_sound_play_at(g_sound, 520, sound_emitter, 0, 0, 90, 0);
                resident_sound_play_at(g_sound, 0x209, sound_emitter, 0, 0, 0x7F, 0);
            }

            action_step++;
        }

        break;
    case 2:
        shoot_luther_flights((Battle310730Object7*)this);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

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

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        u8 part = self->action;

        if (part == 0)
        {
            settings = D_3E3240;
        }

        else if (part == 6)
        {
            settings = D_3E3250;
        }

        else if (part == 7)
        {
            settings = D_3E3260;
        }

        self->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
            self, (Battle27BF90Object6*)settings, (s32)4, (Battle27BF90Object7*)&self->position, (Battle27BF90Object8*)&self->rotation, (s32)self->model,
            (Battle27BF90Object9*)&self->attack.slot, (float)30.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
        {
            self->attack.slot = -1;
            self->attack.serial = -1;
            self->attack.pool = -1;
            self->attack.object = 0;
        }

        BattleGeneralAttack* attack = self->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = self->action_data[self->action];
            BattleActionTiming* timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
            add_attack_window((Battle3C8390Object2*)attack, (s8)8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, 1, action_data->unk54);

            if (self->action == 6)
            {
                BattleGeneralAttack* attack2 = self->attack.object;
                attack2->shape_follows_node = 1;
                attack2->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack2->model, (char*)D_3E3870);
            }
        }

        self->action_step++;
        self->has_turned = 0;
        break;
    case 1:
        if (self->action == 6)
        {
            if (self->has_turned == 0)
            {
                if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 130.0f))
                {
                    battle_actor_turn_to_actor(self, self->target, 0.1f);
                    self->has_turned = 1;
                }
            }
            else
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
                {
                    self->attack.slot = -1;
                    self->attack.serial = -1;
                    self->attack.pool = -1;
                    self->attack.object = 0;
                }

                BattleGeneralAttack* attack3 = self->attack.object;

                if (is_other_object(attack3, 0) != 0)
                {
                    attack3->rotation = self->rotation;

                    if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 138.0f))
                    {
                        self->action_step++;
                    }
                }
                else
                {
                    self->action_step++;
                }
            }
        }
        else
        {
            self->action_step = step + 1;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = self->action_data[self->action]->timings;

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < (float)(u32)timing2->start_frame))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
            {
                self->attack.slot = -1;
                self->attack.serial = -1;
                self->attack.pool = -1;
                self->attack.object = 0;
            }

            if (is_other_object(self->attack.object, 0) != 0)
            {
                u8 part = self->action;

                if (part == 0)
                {
                    resident_sound_play_at(g_sound, 520, self->sound_emitter, 0, 0, 80, 0);
                    resident_sound_play_at(g_sound, 0x209, self->sound_emitter, 0, 0, 0x7F, 0);
                }

                else if (part == 6)
                {
                    resident_sound_play_at(g_sound, 520, self->sound_emitter, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x211, self->sound_emitter, 0, 0, 0x7F, 0);
                }

                else if (part == 7)
                {
                    resident_sound_play_at(g_sound, 520, self->sound_emitter, 0, 0, 100, 0);
                    resident_sound_play_at(g_sound, 0x209, self->sound_emitter, 0, 0, 0x7F, 0);
                }
            }

            self->action_step++;
        }

        break;
    case 3:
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

class Battle3137C0Object5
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

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x5C];
    u8 unk60[16];
    FieldVec4A unk70;
    u8 unk80[0x10];
    u8 unk90[1204];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2B];
    FieldVec4A unk570;
    u8 unk580[0x2A10];
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    Battle3137C0Object6* unk2f9c;
    u8 unk2fa0[0x38];
    Battle3137C0Object4* unk2fd8;
    float unk2fdc;
    u8 unk2fe0[0x4];
    float unk2fe4[11];
    Battle3137C0Object7* unk3010;
    s16 unk3014;
    s16 unk3016;
    float unk3018;
    float unk301c;
    float unk3020;
    float unk3024;
    u8 unk3028[0x8];
    Battle3137C0Object3* unk3030;
    u8 unk3034;
    u8 unk3035;
    u8 unk3036[0x1];
    u8 unk3037;

    u8* get_unk60()
    {
    return unk60;
    }

    u8* get_unk90()
    {
    return unk90;
    }
};

class Battle3137C0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[16];
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x2C0];
    s32 unk360;
    u8 unk364[0x3B];
    s8 unk39f;
    u8 unk3a0[0x9];
    s8 unk3a9;

    u8* get_unk60()
    {
    return unk60;
    }
};

struct Battle3137C0Object3
{
    u8 unk00[0x5C];
    float unk5c;
};

struct Battle3137C0Object4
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

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Update him once per frame: let the wings follow him, glow and fade, take them down after his death and count
 *        the timers of the actors down.
 */
void BattleLuciferAfterActor::update()
{
    Battle3137C0Object5* self = (Battle3137C0Object5*)this;
    FieldVec4A wing_rotation;
    FieldVec4A model_scale;
    FieldVec4A step;
    float opacity;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (self->unk3024 != 0.0f)
            {
                self->unk3024 -= D_1B6688;

                if (!(self->unk3024 < 1.0f))
                {
                    self->unk3018 += (self->unk301c - self->unk3018) / self->unk3024;
                }
                else
                {
                    self->unk3024 = 0.0f;
                    self->unk3018 = self->unk301c;
                }
            }

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f98, self->unk2f90, self->unk2f94) == 0)
            {
                self->unk2f90 = -1;
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = 0;
            }

            if (is_other_object(self->unk2f9c, 0) != 0)
            {
                const void* target_position = self->unk60;
                vu0_begin_move_toward_xyz(self->unk2f9c->unk60, target_position, self->unk3018);
                vu0_end_move_toward_xyz(self->unk2f9c->unk60);
                func_004CD3A0(&wing_rotation, &self->unk2f9c->unk90, self->get_unk90(), self->unk3020);
                self->unk2f9c->unk90 = wing_rotation;
                Battle3137C0Object3* wing_material = self->unk3030;

                if (wing_material != 0)
                {
                    float old_opacity = wing_material->unk5c;

                    if (self->unk3034 != 0)
                    {
                        old_opacity += 0.016666668f * D_1B6688;
                        opacity = old_opacity;

                        if (!(opacity < 1.0f))
                        {
                            self->unk3034 = 0;
                            opacity -= opacity - 1.0f;
                        }
                    }
                    else
                    {
                        opacity = old_opacity - 0.016666668f * D_1B6688;

                        if (opacity <= 0.0f)
                        {
                            opacity = -opacity;
                            self->unk3034 = 1;
                        }
                    }

                    self->unk3030->unk5c = opacity;
                }

                if (self->unk3035 != 0)
                {
                    Battle3137C0Object4* wing_node = self->unk2fd8;

                    if (wing_node != 0)
                    {
                        wing_node->unk7d0 = 1.0f - 0.008333334f * self->unk2fdc;
                        float time = self->unk2fdc + D_1B6688;
                        self->unk2fdc = time;

                        if (!(time < 120.0f))
                        {
                            self->unk2fdc = time - 120.0f;
                        }
                    }
                }

                if (battle_actor_is_down((BattleActor*)self))
                {
                    switch (self->unk3037)
                    {
                    case 0:
                        self->unk2f9c->func_slot20(7, 12.0f, 0, 0);
                        loop_motion_section((BattleActor*)self->unk2f9c, 0x270F, 1, 1, 0);
                        self->unk3024 = 30.0f;
                        self->unk301c = 1.0f;
                        self->unk3020 = 0.5f;
                        self->unk3037++;
                        break;
                    case 1:
                        if (self->unk70.x < 1.0f)
                        {
                            set_model_render_mode((Battle270480Object4*)self->unk2f9c, 2);
                            self->unk3037++;
                        }

                        break;
                    default:
                        model_scale = self->unk70;
                        Battle3137C0Object6* wings = self->unk2f9c;
                        wings->unk70 = model_scale;
                        void* list = (void*)self->unk2f9c->unk50;
                        Battle3137C0Object5* node = (Battle3137C0Object5*)func_00473940(list, 0);

                        while (node != 0)
                        {
                            step = node->unk570;
                            step.w = model_scale.x * model_scale.x;
                            node->unk570 = step;
                            node->func_slot8C();
                            node = (Battle3137C0Object5*)func_00472EB0(list, node);
                        }

                        if (model_scale.x < 0.25f)
                        {
                            Battle3137C0Object6* other = self->unk2f9c;
                            other->unk39f = 1;
                            Battle3137C0Object6* wings2 = self->unk2f9c;
                            wings2->unk3a9 = 1;
                            wings2->unk360 = 0x3D124925;
                            self->unk2f9c = 0;
                        }

                        break;
                    }
                }
            }

            s32 index = 0;

            while (index < 0xB)
            {
                self->unk2fe4[index] -= D_1B6688;

                if (self->unk2fe4[index] < 0.0f)
                {
                    self->unk2fe4[index] = 0.0f;
                }

                index++;
            }
        }

        Battle3137C0Object7* screen_fade = self->unk3010;

        if (screen_fade != 0 && screen_fade->unk126_bits.bit2 != 0)
        {
            battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), self->unk3016, self->unk3014);
            self->unk3010 = 0;
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

struct Battle313C80Object14
{
    u8 unk00[0x6A];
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

        s32 id = record->character_id;

        if (old_state == 0xC && id == 0x205 && is_field_hidden != 0)
        {
            set_field_dimmed((BattleStage*)(void*)g_battle->app->stage_holder->stage, (s8)0);
            Battle310BD0PartNames names = D_3DDB00;
            model = (void*)(s32)g_battle->app->stage_holder->stage->model;
            void** name = names.unk00;

            if (names.unk00[0] != 0)
            {
                do
                {
                    Battle313C80Object14* part = (Battle313C80Object14*)func_00473390(model, *name);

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

        is_field_hidden = 0;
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
        func_00110920(D_1B65F8, sound, 10);
        this->sound = -1;
    }

    void* skill_sequencer = (void*)this->skill_sequencer;

    if (skill_sequencer != 0)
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

extern Battle313FC0Object3 D_3E33A0[];

class Battle313FC0Object4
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

    virtual Battle313FC0Object5* func_slotB0();
};

struct Battle313FC0Object5
{
    u8 unk00[0x8];
    Battle313FC0Object5* unk08;
    u8 unk0c[0x34];
    u8 unk40;
};

struct Battle313FC0Object7
{
    u8 unk00[0x8];
};

u8 load_motion(BattleGeneralAttack* self, s32 value, u32 value2, u8 value3, s32 value4);

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Create the wings with their eight motions and look their nodes up, then go on with the common appearance.
 */
void BattleLuciferAfterActor::update_appearance()
{
    Battle313FC0Object7 node_name;

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->wings.pool, this->wings.slot, this->wings.serial) == 0)
    {
        this->wings.slot = -1;
        this->wings.serial = -1;
        this->wings.pool = -1;
        this->wings.object = 0;
    }

    if (is_equal((s32)this->wings.object, 0))
    {
        this->wings.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3390, (Battle27BD10Object4*)&position,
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

                if (load_motion((BattleGeneralAttack*)effect, battle_get_indexed_entry((BattleIndexedData*)files, D_3E33A0[index].unk00), index, index & 0xFF,
                                1) == 0)
                {
                    return;
                }
            }

            this->wings.object->advances_motion = 1;
            this->wings.object->set_motion(0, 0.0f, 1, 0);

            for (s32 i = 0; i < 2; i++)
            {
                sprintf((char*)&node_name, (const char*)D_3E3BA0, i + 2);
                wing_nodes[i] = func_00473390(this->wings.object->model, &node_name);
            }

            wing_node = (Battle313FC0Object4*)func_00473940(this->wings.object->model, (const char*)D_3E3BB0);

            if (record->character_id == 0x260)
            {
                is_wing_brightening = 1;
                is_wing_fading = 0;

                if (wing_node != 0)
                {
                    Battle313FC0Object5* node = (wing_node)->func_slotB0()->unk08;

                    while (true)
                    {
                        if ((wing_node)->func_slotB0() == node)
                        {
                            break;
                        }

                        if (node->unk40 == 2)
                        {
                            wing_material = node;
                            break;
                        }

                        node = node->unk08;
                    }
                }
            }
        }
    }

    update_actor_appearance(this);
}
