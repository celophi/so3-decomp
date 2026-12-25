#include "overlays/3454-00/enemies/blair.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle360570Object;
struct Battle360CA0Object7;

extern u8 D_3E15B0[];
extern u8 D_3E15C0[];
extern u8 D_3E15D0[];
extern FieldVec4A D_3E15E0[];
extern u8 D_3E15F0[];
extern u8 D_3E1600[];
extern u8 D_3E1610[];

float func_004CCBE0(void* object0, void* object1);

struct Battle360570Object
{
    FieldVec4A unk00;
};

struct Battle360570Layer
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

struct Battle360570Particles
{
    Battle360570Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Make two dark rings on the ground at a place.
 * @param unused Unused.
 * @param position Place of the rings.
 * @param inner_height Inner height of the rings.
 * @param outer_height Outer height of the rings.
 * @param start_size Size at the start.
 * @param end_radius Size at the end.
 */
void create_blair_ripple(void* unused, Battle360570Object* position, float inner_height, float outer_height, float start_size, float end_radius)
{
    FieldVec4A size;
    FieldVec4A end_size;
    Battle360570Particles particles;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    particles.layers[0].unk30 = inner_height;
    particles.layers[0].unk34 = outer_height;
    particles.layers[0].unk38 = 0.0f;
    particles.layers[0].unk3c = 0;
    particles.layers[0].color = 0x80404040;
    size.x = size.y = start_size;
    end_size.x = end_size.y = end_radius;
    particles.layers[1].unk30 = inner_height;
    particles.layers[1].unk34 = outer_height;
    particles.layers[1].unk38 = 0.0f;
    particles.layers[1].unk3c = 0;
    particles.layers[1].color = 0;
    particles.layers[0].size = size;
    particles.layers[0].end_size = end_size;
    size.x = size.y = start_size - 10.0f;
    end_size.x = end_size.y = end_radius;
    particles.layers[1].size = size;
    particles.layers[1].end_size = end_size;
    particles.position = position->unk00;
    particles.position.y = -15.0f;
    particles.unkb0 = 0x12;
    particles.unkb4 = -1;
    particles.unkb8 = 0;
    particles.unkbc = 0;
    (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
}

class Battle360650Object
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
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleBlairActor* unk338;
    u8 unk33c[0x1C];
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
};

class Battle360650Object2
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

struct Battle360650Object4
{
    FieldVec4A unk00;
};

struct Battle360650Object6
{
    FieldVec4A unk00;
};

struct Battle360650Object5
{
    FieldVec4A unk00;
};

struct Battle360650Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Shoot the wave of attack 6.
 * @param self Enemy that acts.
 * @param records Records of the shot.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param handle Receives the effect slot and the shot, or null.
 * @param range Distance it flies.
 * @return Shot, or null if it could not be created.
 */
void* shoot_blair_wave(BattleBlairActor* self, Battle360650Object3* records, Battle360650Object4* position, Battle360650Object5* direction,
                       Battle360650Object6* handle, float range)
{
    Battle360650Object* new_flight = (Battle360650Object*)new (0) BattleGeneralFlight;
    Battle360650Object* flight = new_flight;

    if (flight != 0)
    {
        flight->unk334 = (s32)self->target;
        flight->unk338 = self;
        ((Battle360650Object2*)&flight->unk290)->func_slot2C();
        s32 action = self->action;
        flight->unk358 = 1;
        flight->unk35c = action;
        set_flight_homing((Battle3C9A30Object*)&flight->unk460, 0, 0, 0.0f);
        void* records_table = (void*)((s32)self + 0xCC0);
        flight->unk298 = 1;
        flight->unk29c = range;
        flight->unk4f5 = 1;
        flight->unk460 = D_3E15E0[0];
        flight->unk60 = position->unk00;
        flight->unk90 = handle->unk00;
        flight->unk2b0 = direction->unk00;
        flight->unk3a2 = 0;
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08);
        s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08 + 1) - shape_data);
        bool has_failed = 1;

        if (copied_shape_data != 0)
        {
            if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00),
                                    battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk04), copied_shape_data, 1) &
                0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight, 1, 2);

                if (slot >= 0)
                {
                    flight->unk39a = 1;
                    flight->unk290 = 2;
                    has_failed = 0;
                    flight->unk294 = slot;
                }
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            flight = 0;
            FlushCache(0);
        }
    }

    return flight;
}

/** @brief Run skill 2: make an attack with a sequence of its own. */
void BattleBlairActor::update_skill_2()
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
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1610, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 0x27), 0);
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

/** @brief Run skill 1: make an attack with two hit windows and a sequence of its own. */
void BattleBlairActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* target = this->attack.object;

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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1600, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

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
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = action_data->timings;
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
            BattleActionTiming* timing2 = (BattleActionTiming*)((u8*)action_data + 0x28);
            s32 start_frame2 = timing2->start_frame;
            float start_time2 = (float)(u32)start_frame2;
            s32 end_frame2 = timing2->end_frame;
            float end_time2 = (float)(u32)end_frame2;
            add_attack_window((Battle3C8390Object2*)this->attack.object, 4, start_time2, end_time2);
            BattleGeneralAttack* attack3 = this->attack.object;
            start_effect_sequencer(attack3, (void*)battle_get_indexed_entry(&effect_records, 0x26), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle360CA0Point
{
    float x;
    float z;
};

struct Battle360CA0Points
{
    Battle360CA0Point point[4];
} __attribute__((aligned(16)));

extern const Battle360CA0Points D_3DD690;

struct Battle360CA0Object7
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    FieldVec4A unkc0;
};

/** @brief Run the special attack: make rings at eight places around her and play the sounds of the attack. */
void BattleBlairActor::update_special_attack_1()
{
    FieldVec4A position;
    FieldVec4A matrix[4];
    FieldVec4A rotation[4];
    Battle360CA0Points points;

    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* target = this->attack.object;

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
        const u8* own_rotation = (const u8*)&this->rotation;
        const u8* own_position = (const u8*)&this->position;
        this->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
            this, (Battle27BF90Object6*)D_3E15F0, 4, (Battle27BF90Object7*)((void*)own_position), (Battle27BF90Object8*)((void*)own_rotation), (s32)model,
            (Battle27BF90Object9*)&this->attack.slot, 20.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            s32 i = 0;
            action_step++;
            points = D_3DD690;

            while (i < 4)
            {
                const Battle360CA0Point* point = &points.point[i];
                place(&position, point->x, 0.0f, point->z, 1.0f);
                const FieldVec4A* rows = &((Battle360CA0Object7*)sound_emitter)->unk90;
                matrix[0] = rows[0];
                matrix[1] = rows[1];
                matrix[2] = rows[2];
                matrix[3] = rows[3];
                vu0_dot_matrix_rows(matrix, &position, &position);
                create_blair_ripple(this, (Battle360570Object*)&position, -140.0f, -15.0f, 150.0f, 100.0f);
                i++;
            }

            func_004CFF50(rotation);
            func_004CFEE0(rotation, 0.19198622f);
            s32 j = 0;

            while (j < 4)
            {
                const Battle360CA0Point* point = &points.point[j];
                place(&position, point->x, 0.0f, point->z, 1.0f);
                vu0_dot_matrix_rows(rotation, &position, &position);
                const FieldVec4A* rows = &((Battle360CA0Object7*)sound_emitter)->unk90;
                matrix[0] = rows[0];
                matrix[1] = rows[1];
                matrix[2] = rows[2];
                matrix[3] = rows[3];
                vu0_dot_matrix_rows(matrix, &position, &position);
                create_blair_ripple(this, (Battle360570Object*)&position, -150.0f, -15.0f, 150.0f, 100.0f);
                j++;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->attack.object = 0;
        }

        break;
    }

    if (action_counter2 == 0)
    {
        BattleActionTiming* sound_timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)sound_timing->start_frame))
        {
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
                s32 node = func_00473390(attack->model, D_3E3870);
                resident_sound_play_at(g_sound, 0x1CD, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x1CE, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x206, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
            }

            action_counter2++;
        }
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Attack 0 swings, attack 6 swings and shoots a wave. */
void BattleBlairActor::update_attack()
{
    Battle360650Object5 direction;
    FieldVec4A start;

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

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionData* action_data = this->action_data[action];

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)action_data->timings[2].start_frame))
            {
                action_step++;
                this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E15B0, 8, (Battle27BF90Object7*)&position,
                                                                                       (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                       (Battle27BF90Object9*)&this->attack.slot, 20.0f);

                BattleGeneralAttack* target2 = this->attack.get();

                if (is_other_object(target2, 0) != 0)
                {
                    target2->shape_follows_node = 1;
                    target2->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)target2->model, (char*)D_3E3870);
                    BattleActionTiming* window_timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object,
                                            add_attack_window((Battle3C8390Object2*)this->attack.object, 4, (float)(u32)window_timing->start_frame,
                                                              (float)(u32)window_timing->end_frame),
                                            action_data->unk54);
                    resident_sound_play_at(g_sound, 0x209,
                                           (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)this->attack.object->model, (char*)D_3E3CF8), 0, 0,
                                           0x7F, 0);
                    resident_sound_play_at(g_sound, 0x207,
                                           (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)this->attack.object->model, (char*)D_3E2F58), 0, 0,
                                           0x7F, -0x3E8);
                }
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    u8 action2 = this->action;

    if (action2 == 6)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E15C0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 10.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3870);
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)&this->action_data[action2]->timings[1].shape_mask;

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                func_004CCBE0(&rotation, &direction);
                start = position;
                start.y -= 150.0f;
                BattleEffect* wave = (BattleEffect*)shoot_blair_wave(this, (Battle360650Object3*)D_3E15D0, (Battle360650Object4*)&start, &direction,
                                                                     (Battle360650Object6*)&rotation, 700.0f);

                if (wave != 0)
                {
                    resident_sound_play_at(g_sound, 0x20D, wave->sound_emitter, 0, 0, 0x7F, 0);
                }

                resident_sound_play_at(g_sound, 0x206, sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleBlairActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

struct Battle3617F0Object
{
    u8 unk00[0x60];
    u8 unk60[1252];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2];
    u8 unk547[6];
    u8 unk54d[17];
    u8 unk55e;
};

/** @brief Update Blair and make rings on the ground when a foot comes down while she walks. */
void BattleBlairActor::update()
{
    Battle3617F0Object* self = (Battle3617F0Object*)this;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase < 9 && phase == 4)
            {
                s32 foot = 0;

                if (self->unk55e == 1)
                {
                    do
                    {
                        if (self->unk547[foot] != 0 && self->unk54d[foot] == 0)
                        {
                            create_blair_ripple(self, (Battle360570Object*)self->unk60, -150.0f, -15.0f, 150.0f, 100.0f);
                        }

                        foot++;
                    } while (foot < 2);
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleBlairActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x203:
        variant = 0;
        break;
    case 0x23B:
        variant = 1;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
