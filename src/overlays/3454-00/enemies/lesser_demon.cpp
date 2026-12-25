#include "overlays/3454-00/enemies/lesser_demon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Hit an actor, but keep the shot flying.
 * @param self Shot.
 * @param origin Origin of the hit.
 * @param point Point of contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_lesser_demon_shot(void* self, s32 origin, void* point, void* hit_actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)self + 0x290), origin, (s32)point, (s32)hit_actor);
    ((u8*)self)[0x39D] = 0;
    ((u8*)self)[0x4FC] = 1;
}

struct Battle3368F0Object2
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0xC3];
    float unk368;
    u8 unk36c[0xF4];
    FieldVec4A unk460;
    u8 unk470[0x84];
    s8 unk4f4;
    u8 unk4f5[0x1B];
    s32 unk510;
    float unk514;
    Battle3368F0Object* unk518;
};

struct Battle3368F0Object
{
    u8 unk00[0x7D0];
    float unk7d0;
    u8 unk7d4[0x4];
    float unk7d8;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/** @brief Move the shot through its steps and animate its color. */
void BattleLesserDemonShot::update()
{
    Battle3368F0Object2* self = (Battle3368F0Object2*)this;
    float marker;
    FieldVec4A color_low;
    FieldVec4A color_high;
    u8 second_ground_shape = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, second_ground_shape) || status->phase >= 9)
    {
        return;
    }

    func_003C8B30((Battle3C8B30Object4*)self);
    color_high.x = 0.0f;
    color_high.w = 1.0f;
    color_high.y = 0.0f;
    color_high.z = 0.0f;
    self->unk90 = color_high;

    switch (self->unk510)
    {
    case 0:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            color_low.y = 0.0f;
            color_low.w = 1.0f;
            color_low.x = 10.0f;
            color_low.z = 10.0f;
            self->unk460 = color_low;
            self->unk510++;
        }

        break;
    case 1:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            set_model_render_mode((Battle270480Object4*)self, 2);
            self->unk4f4 = 1;
            self->unk510++;
        }

        break;
    }

    self->unk368 += g_frame_ticks;
    Battle3368F0Object* animated_node = self->unk518;

    if (animated_node != 0)
    {
        float ticks = self->unk514 + g_frame_ticks;
        float cycle = 0.016666668f * ticks;

        if (!(cycle <= 1.0f))
        {
            cycle -= 1.0f;
            ticks = 60.0f * cycle;
        }

        self->unk514 = ticks;

        if ((s32)cycle != 0)
        {
            animated_node->unk7d8 = cycle;
            return;
        }

        animated_node->unk7d0 = cycle;
    }
}

struct Battle336AA0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4C4];
    s32 unk518;
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Load the shot and find its animated node.
 * @param self Shot.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_lesser_demon_shot(Battle336AA0Object* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    s32 has_loaded = load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF;

    if (has_loaded != 0)
    {
        self->unk518 = func_00473940(self->unk50, (const char*)D_3E3B38);
    }

    return has_loaded;
}

struct Battle337800Object2;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
class BattleLesserDemonActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle273110Object4;
struct Battle273110Object5;
struct Battle337800Object3;
struct Battle338840Object12;
struct Battle338840Object13;
struct Battle338840Object3;
struct Battle39FE30Object2;
struct Battle39FE80Object2;
struct Battle39FF00Object2;
struct Battle39FF50Object3;
struct Battle3A16D0Object3;

extern u8 D_3E2478[];
extern u8 D_3E2490[];
extern u8 D_3E24A0[];
extern u8 D_3E24B0[];
extern u8 D_3E24C0[];
extern u8 D_3E24D0[];
extern u8 D_3E24E0[];

float func_004CCBE0(void* object0, void* object1);

struct Battle336AF0Object
{
    FieldVec4A unk00;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle336AF0Object2
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    s32 unk88;
    s32 unk8c;
    u8 unk90[0x4];
    s32 unk94;
};

/**
 * @brief Start a ring around the enemy.
 * @param self Enemy.
 * @param waves Holder of the rings.
 */
void start_lesser_demon_wave(BattleLesserDemonActor* self, void* waves)
{
    s32 result = find_free_wave((Battle39FF00Object2*)waves);
    Battle336AF0Object* wave = (Battle336AF0Object*)reset_wave((Battle39FE30Object2*)waves, result);
    wave->unk15 = 0;
    wave->unk00 = self->position;
    Battle336AF0Object2* ring = (Battle336AF0Object2*)reset_wave_ring((Battle39FE80Object2*)waves, result);
    FieldVec4A angles;
    clear_vector((LibVector4*)&angles);
    FieldVec4A angles2;
    clear_vector((LibVector4*)&angles2);
    angles.y = 500.0f;
    angles.x = 500.0f;
    angles2.y = 2000.0f;
    angles2.x = 2000.0f;
    ring->unk30 = -500.0f;
    ring->unk34 = -120.0f;
    ring->unk38 = 100.0f;
    ring->unk3c = 0;
    ring->unk44 = 0x80000000;
    ring->unk00 = angles;
    ring->unk10 = angles2;
    angles.y = 500.0f;
    angles.x = 500.0f;
    angles2.y = 1500.0f;
    angles2.x = 1500.0f;
    ring->unk80 = -500.0f;
    ring->unk84 = -120.0f;
    ring->unk88 = 0;
    ring->unk8c = 0;
    ring->unk94 = 0x10000000;
    ring->unk50 = angles;
    ring->unk60 = angles2;
    start_wave((Battle39FF50Object3*)waves, result);
}

class Battle336C00Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x224];
    s8 unka54;
    u8 unka55[0x2];
    s8 unka57;
};

/**
 * @brief Create the holder of the rings around the enemy.
 * @param actor Enemy.
 * @return The holder, or null if it could not be made.
 */
void* create_lesser_demon_waves(void* actor)
{
    BattleLesserDemonActor* self = (BattleLesserDemonActor*)actor;
    Battle336C00Object* wave_model = (Battle336C00Object*)operator new(0xA60, 0);

    if (wave_model != 0)
    {
        wave_model = (Battle336C00Object*)func_003A1AD0((BattleEffectBody*)wave_model);
    }

    if (wave_model != 0)
    {
        wave_model->unka54 = 0x10;
        bool has_loaded = 0;

        if (allocate_waves((Battle3A16D0Object3*)wave_model, 8) != 0)
        {
            FieldVec4A position = self->position;
            wave_model->func_slot20(&position);
            wave_model->unk828 = 0;
            wave_model->unk82c = 0;
            wave_model->unka57 = 1;

            if (wave_model->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, wave_model, 0, 2);

                if (slot >= 0)
                {
                    has_loaded = 1;
                    wave_model->unk820 = 2;
                    wave_model->unk824 = slot;
                }
            }
        }

        if (!has_loaded)
        {
            wave_model->func_slot10();
            wave_model = 0;
            FlushCache(0);
        }
    }

    return wave_model;
}

class Battle336D20Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleLesserDemonActor* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
    s32 unk514;
    s32 unk518;
};

class Battle336D20Object2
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

struct Battle336D20Object4
{
    FieldVec4A unk00;
};

struct Battle336D20Object5
{
    FieldVec4A unk00;
};

struct Battle336D20Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle336D20Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle336D20Object* unk0c;
};

/**
 * @brief Shoot a lesser demon shot.
 * @param actor Enemy that shoots.
 * @param file_data Record numbers of the model and the shape.
 * @param position_data Start of the shot.
 * @param velocity_data Velocity of the shot.
 * @param handle_data Receives slot and serial of the shot, or null.
 * @param duration Life time in ticks.
 * @return The shot, or zero if it could not be made.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 shoot_lesser_demon_shot(void* actor, void* file_data, void* position_data, void* velocity_data, void* handle_data, float duration)
{
    bool has_failed;
    BattleLesserDemonActor* self = (BattleLesserDemonActor*)actor;
    Battle336D20Object3* files = (Battle336D20Object3*)file_data;
    Battle336D20Object4* position = (Battle336D20Object4*)position_data;
    Battle336D20Object5* velocity = (Battle336D20Object5*)velocity_data;
    Battle336D20Object6* handle = (Battle336D20Object6*)handle_data;
    Battle336D20Object* shot = (Battle336D20Object*)new (0) BattleLesserDemonShot;
    Battle336D20Object* shot2 = shot;

    s32 slot = -1;
    s32 serial = -1;

    if (shot2 != 0)
    {
        shot2->unk334 = (s32)self->target;
        shot2->unk338 = self;
        ((Battle336D20Object2*)&shot2->unk290)->func_slot2C();
        s32 action = self->action;
        shot2->unk358 = 1;
        shot2->unk35c = action;
        set_flight_homing((Battle3C9A30Object*)&shot2->unk460, 0, 0, 0.0f);
        void* records = (void*)((s32)self + 0xCC0);
        shot2->unk4f5 = 1;
        shot2->unk60 = position->unk00;
        shot2->unk2b0 = velocity->unk00;
        shot2->unk3a2 = 0;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk08);
        record_entry = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk08 + 1) - record_entry);
        s32 record_entry2 = battle_get_indexed_entry((BattleIndexedData*)records, files->unk00);
        u8 loaded = shot2->func_slot54(record_entry2, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04), record_entry, 1);
        has_failed = 1;

        if (loaded != 0)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, shot2, 1, 2);

            if (slot >= 0)
            {
                shot2->unk290 = 2;
                shot2->unk294 = slot;
                shot2->unk39a = 2;
                shot2->unk350 = 16.0f;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (shot2 != 0)
            {
                shot2->func_slot08(1);
            }

            shot2 = 0;
            FlushCache(0);
        }

        if (handle != 0)
        {
            handle->unk00 = slot;
            handle->unk04 = serial;
            handle->unk08 = 2;
            handle->unk0c = shot2;
        }
    }

    return (s32)shot2;
}

/** @brief Destroy the object. */
BattleLesserDemonShot::~BattleLesserDemonShot()
{
}

class Battle3370C0Object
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

    virtual float func_slot38(void* object0, s32 value1);
};

/** @brief Run skill 5: land. */
void BattleLesserDemonActor::update_skill_5()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    clear_vector((LibVector4*)&velocity);
    velocity.w = 1.0f;

    switch (action_step)
    {
    case 0:
        set_motion(0xEA, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 0.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = 0.02f * (((Battle3370C0Object*)*(s32*)&(g_battle->app->stage_holder)->stage)->func_slot38(&position, 0) - position.y);
        return;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 50.0f))
        {
            action_step++;
            return;
        }

        velocity.y = vertical_speed;
        return;
    case 3:
        velocity.y = ((Battle3370C0Object*)*(s32*)&(g_battle->app->stage_holder)->stage)->func_slot38(&position, 0) - position.y;

        if (!!battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            start_landing(this);
            flight_switch_delay = 1200.0f;
        }

        break;
    }
}

/** @brief Run skill 4: take off. */
void BattleLesserDemonActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE9, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 30.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = -0.05f * default_flight_height;
        return;
    default:
        if (!(battle_get_part_frame(&part_set) < 50.0f))
        {
            vertical_speed = 0.0f;
        }

        if (!battle_part_is_finished(&part_set))
        {
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
            velocity.y = vertical_speed;
            is_on_ground = 0;
            is_falling = 0;
            return;
        }

        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        start_flying(this);
        flight_switch_delay = 1000.0f;
        break;
    }
}

/** @brief Run skill 3: a combo of one to three strikes. */
void BattleLesserDemonActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        s32 roll = (resident_random_below(3) + 1) & 0xFF;
        loop_motion_section(this, roll, 1, 1, 0);
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E24E0, 0, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->hit_interval = 30.0f;
            add_attack_window((Battle3C8390Object2*)this->attack.object, 4, 45.0f, 58.0f);
            add_attack_window((Battle3C8390Object2*)this->attack.object, 4, 102.0f, 115.0f);
            add_attack_window((Battle3C8390Object2*)this->attack.object, 4, 135.0f, 148.0f);
            add_attack_window((Battle3C8390Object2*)this->attack.object, 8, 85.0f, 119.0f);
            add_attack_window((Battle3C8390Object2*)this->attack.object, 0x10, 122.0f, 147.0f);
            loop_motion_section((BattleActor*)this->attack.object, roll, 1, 1, 0);
        }

        action_step++;
        break;
    case 1:
        if (!battle_part_is_finished(&part_set))
        {
            float frame = battle_get_part_frame(&part_set);

            if (frame <= action_timer)
            {
                BattleGeneralAttack* attack2 = this->attack.get();

                if (is_other_object(attack2, 0) != 0)
                {
                    set_attack_windows_enabled((Battle3C8350Object*)attack2, 1);
                }
            }

            action_timer = frame;
        }
        else
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 2: attack. */
void BattleLesserDemonActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E24D0, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 30.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x34), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle337800Object7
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

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[1];
    u8 unk61;
    u8 unk62[0x2E];
    u8 unk90[352];
    u8 unk1f0[120];
    Battle337800Object7* unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x106];
    float unk678;
    u8 unk67c[0x57C];
    s32 unkbf8[50];
    u8 unkcc0[8932];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle337800Object2* unk2fb0;
    s32 unk2fb4;
    s32 unk2fb8;
    s32 unk2fbc;
    Battle337800Object3* unk2fc0;
    s32 unk2fc4;
};

struct Battle337800Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle337800Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle337800Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle337800Object5
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle337800Object6
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle337800Object8
{
    u8 unk00[0x10];
};

struct Battle337800Object9
{
    u8 unk00[0x10];
};

/** @brief Run skill 1: shoot a ball while rings spread around the enemy. */
void BattleLesserDemonActor::update_skill_1()
{
    FieldVec4A shot_position;
    Battle337800Object8 forward;
    Battle337800Object9 rotation;
    Battle337800Object7* self = (Battle337800Object7*)this;

    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
        {
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = 0;
        }

        Battle337800Object2* shot = self->unk2fb0;

        if (is_other_object(shot, 0) != 0)
        {
            shot->unk3a9 = 1;
            shot->unk360 = 0x3D124925;
            self->unk2fb0 = 0;
        }

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fbc, self->unk2fb4, self->unk2fb8) == 0)
        {
            self->unk2fb4 = -1;
            self->unk2fb8 = -1;
            self->unk2fbc = -1;
            self->unk2fc0 = 0;
        }

        Battle337800Object3* target2 = self->unk2fc0;

        if (is_other_object(target2, 0) != 0)
        {
            target2->unk3a9 = 1;
            target2->unk360 = 0x3D124925;
            self->unk2fc0 = 0;
        }

        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2fc0 =
            (Battle337800Object3*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E24C0, (Battle27BD10Object4*)self->unk60,
                                                            (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)&self->unk2fb4, (float)0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fbc, self->unk2fb4, self->unk2fb8) == 0)
        {
            self->unk2fb4 = -1;
            self->unk2fb8 = -1;
            self->unk2fbc = -1;
            self->unk2fc0 = 0;
        }

        Battle337800Object3* skill_effect = self->unk2fc0;

        if (is_other_object(skill_effect, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)skill_effect, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, (s32)0x33), (s32)0);
        }

        self->unk570++;
        break;
    case 1:
        Battle337800Object4* target4 = (Battle337800Object4*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)target4->unk02))
        {
            Battle337800Object7* part = self->unk268;

            if (part->unk61 == 0)
            {
                part->func_slot60();
            }

            shot_position = func_004DA6F0(part);
            func_004CBAC0(&rotation, (void*)(self->unk58 + 0x90));
            func_004CCBE0(&rotation, &forward);
            self->unk2fb0 = (Battle337800Object2*)shoot_lesser_demon_shot(self, D_3E24B0, &shot_position, &forward, &self->unk2fa4, (float)700.0f);
            self->unk570++;
        }

        break;
    }

    switch (self->unk571)
    {
    case 0:
        Battle337800Object5* timing = (Battle337800Object5*)(self->unkbf8[self->unk561] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            self->unk2fc4 = (int)create_lesser_demon_waves(self);
            self->unk678 = 0.0f;
            self->unk571++;
        }

        break;
    case 1:
        if (!(self->unk678 < 10.0f))
        {
            void* wave_model = (void*)self->unk2fc4;

            if (wave_model != 0)
            {
                start_lesser_demon_wave((BattleLesserDemonActor*)self, wave_model);
            }

            self->unk678 -= 10.0f;
        }

        self->unk678 += D_1B6688;
        Battle337800Object6* timing2 = (Battle337800Object6*)(self->unkbf8[self->unk561] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk04))
        {
            self->unk571++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the special attack: hit in two time windows. */
void BattleLesserDemonActor::update_special_attack_1()
{
    BattleActionTiming* entry;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E24A0, 0, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 40.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* timing = action_data[action];
            s32 i = 0;
            attack->hit_interval = (float)(s32)timing->hit_interval;

            do
            {
                if (i < 0 || i >= 6)
                {
                    entry = 0;
                }
                else
                {
                    entry = timing->timings;
                }

                s32 first_frame = entry->start_frame;
                float window_start = (float)(u32)first_frame;
                s32 last_frame = entry->end_frame;
                float window_end = (float)(u32)last_frame;
                add_attack_window((Battle3C8390Object2*)this->attack.object, (i + 4) & 0xFF, window_start, window_end);
                i++;
                timing = (BattleActionData*)((u8*)timing + 8);
            } while (i < 2);

            BattleGeneralAttack* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(&effect_records, 50), 0);
        }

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

/** @brief Run the attacks: a combo with several hit windows, or a strike with its own knockback. */
void BattleLesserDemonActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 1)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object = ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2490, 0, (Battle27BF90Object7*)&position,
                                                                                    (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                    (Battle27BF90Object9*)&this->attack.slot, 20.0f));

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3A50);
                this->attack.object->hit_interval = 18.0f;
                add_attack_window((Battle3C8390Object2*)this->attack.object, 4, 24.0f, 42.0f);
                add_attack_window((Battle3C8390Object2*)this->attack.object, 8, 45.0f, 67.0f);
                add_attack_window((Battle3C8390Object2*)this->attack.object, 4, 71.0f, 89.0f);
                add_attack_window((Battle3C8390Object2*)this->attack.object, 0x20, 89.0f, 110.0f);
                add_attack_window((Battle3C8390Object2*)this->attack.object, 0x10, 120.0f, 164.0f);
                s32 window_index = add_attack_window((Battle3C8390Object2*)this->attack.object, 0x40, 133.0f, 147.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window_index, 30.0f, 30.0f);
                set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window_index, 0);
                set_attack_window_knockback_power((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window_index, 0x30);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window_index, 0xFF);
            }

            action_step++;
            break;
        default:
            if (battle_part_is_finished(&part_set))
            {
                this->attack.object = 0;
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[1];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                unk541_bits.touches_ground = 1;
                unk542_bits.overrides_silent_hit = 1;
                unk542_bits.silent_hit = 1;
                knockback_forward = 30.0f;
                knockback_up = 30.0f;
                knockback_power = (void*)0x20;
                unk5c8 = 0xFF;
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Start a motion. Motion 10 has another version for the air.
 * @param self Enemy.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void set_lesser_demon_motion(BattleLesserDemonActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 played_motion = motion;

    if (self->flight_height != 0.0f)
    {
        switch (played_motion)
        {
        case 10:
            played_motion = 0xEB;
            break;
        }
    }

    set_actor_motion(self, played_motion, blend_frames, is_looping, keeps_time);
}

struct Battle3381F0Object5
{
    u8 unk00[0xA56];
    s8 unka56;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Clear up after the last action, and roll whether a weak demon takes off or lands.
 *
 * The chance exists only below 20 percent HP and is larger in the air.
 *
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleLesserDemonActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state;
    Battle337800Object2* shot;
    BattleEffect* skill_effect;
    BattleGeneralAttack* attack;
    Battle3381F0Object5* wave_model;
    BattleGeneralAttack* attack2;
    s32 hp;
    s32 max_hp;
    float chance;
    old_state = previous_state;

    if (old_state == 0xC)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, shot_pool, shot_slot, shot_serial) == 0)
        {
            shot_slot = -1;
            shot_serial = -1;
            shot_pool = -1;
            this->shot = 0;
        }

        shot = this->shot;

        if (is_other_object(shot, 0) != 0)
        {
            shot->unk3a9 = 1;
            shot->unk360 = 0x3D124925;
            this->shot = 0;
        }

        skill_effect = this->skill_effect.get();

        if (is_other_object(skill_effect, 0) != 0)
        {
            skill_effect->is_fading = 1;
            skill_effect->fade_rate = 0.035714287f;
            this->skill_effect.object = 0;
        }

        attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->is_fading = 1;
            attack->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        wave_model = this->wave_model;

        if (wave_model != 0)
        {
            wave_model->unka56 = 1;
            this->wave_model = 0;
        }
    }
    else if (old_state == 5)
    {
        unk541_bits.touches_ground = 0;
        unk542_bits.overrides_silent_hit = 0;
        unk542_bits.silent_hit = 0;
    }

    attack2 = this->attack.get();

    if (is_other_object(attack2, 0) != 0)
    {
        attack2->is_fading = 1;
        attack2->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    if (g_battle->status->phase == 4)
    {
        hp = character_hp(record);
        max_hp = character_max_hp(record);

        if ((float)hp / (float)max_hp < 0.2f && flight_switch_delay <= 0.0f && wants_to_switch_flight == 0)
        {
            chance = flight_height != 0.0f ? 0.4f : 0.2f;

            if (resident_random_fraction() < chance)
            {
                wants_to_switch_flight = 1;
            }
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

/** @brief Update the enemy, its height and the wish to take off or land. */
void BattleLesserDemonActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase < 9)
            {
                if (phase == 4 && wants_to_switch_flight != 0 && state == 0 && unk545_bits.slows_in_air == 0)
                {
                    wants_to_switch_flight = 0;

                    if (is_flying == 0)
                    {
                        this->flight_switch_delay = 1200.0f;
                        battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                        set_action(0x15);
                    }
                    else if (!(flight_height < 0.5f * default_flight_height))
                    {
                        this->flight_switch_delay = 1000.0f;
                        battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                        set_action(0x16);
                    }
                }

                float flight_switch_delay = this->flight_switch_delay;

                if (!(flight_switch_delay <= 0.0f))
                {
                    this->flight_switch_delay = flight_switch_delay - g_frame_ticks;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character number and clear the effects. */
void BattleLesserDemonActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x13:
        variant = 0;
        break;
    case 0xC2:
        variant = 1;
        break;
    case 0xC3:
        variant = 2;
        break;
    case 0xC4:
        variant = 3;
        break;
    case 0xC5:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
