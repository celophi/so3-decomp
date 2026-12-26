#include "overlays/3253-00/enemies/soldier04.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

class Battle3B2750Object11;
class Battle3B31B0Object2;
struct Battle3B5210Object;

extern u8 D_3E6230[];
extern s32 D_3E6240[];
extern s32 D_3E6244[];
extern s32 D_3E6248[];
extern u8 D_3E6250[];

struct Battle32C070Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
    u8 unk290[8];
    s32 unk298;
    u8 unk29c[0x4];
    float unk2a0;
    u8 unk2a4;
    u8 unk2a5[0xB];
    u8 unk2b0[136];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0xE2];
    u8 unk460[0x10];
};

struct Battle32C070Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};

class Battle32C070Object
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/** @brief Move the effect, hit what it meets and fade it out at its end. */
void BattleSoldier04Effect::update()
{
    Battle32C070Object2* self = (Battle32C070Object2*)this;
    void* hit_actor;
    FieldVec4A color;
    FieldVec4A new_position;
    FieldVec4A ray_end;
    Battle32C070Object3 hit_query;
    s32 hit_kind;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    update_effect_shape_lines(&(BattleEffectOwner&)*this);
    u8 phase = self->unk36c;
    float fade_time = self->unk368;

    switch (phase)
    {
    case 2:
        if (has_live_particles((Battle3B5CC0Object7*)self->unk290) == 0)
        {
            self->unk36c = 4;
        }

        break;
    case 3:
        if (!(fade_time < 56.0f))
        {
            self->unk36c = 4;
        }

        float brightness = ee_max(1.0f - 0.055555556f * fade_time, 0.0f);
        color.x = brightness;
        color.y = brightness;
        color.z = brightness;
        color.w = brightness;
        battle_effect_body_set_color((Battle270810Object6*)self, &color);
        const void* point = &self->unk60;
        const void* direction = self->unk2b0;
        vu0_move_along_xyz_scale_first(&new_position, point, direction, 50.0f * g_frame_ticks);
        battle_sample_ground_height(g_battle->app->stage_holder->stage, &new_position, (Battle265660Object3*)&new_position.y);
        self->unk60 = new_position;
        break;
    case 0:
        if (!(fade_time < 20.0f) && 1.0f - 0.16666667f * (fade_time - 20.0f) <= 0.0f)
        {
            self->unk36c = 3;
        }

        const void* point2 = &self->unk60;
        const void* facing = self->unk2b0;
        vu0_move_along_xyz_scale_first(&ray_end, point2, facing, 50.0f * g_frame_ticks);

        if (self->unk36d == 0)
        {
            u8 one = 1;
            hit_query.unk0c = one;
            hit_query.unk0f = one;
            hit_query.unk11 = 4;
            hit_query.unk00 = (s32)&ray_end;
            hit_query.unk04 = (s32)self->unk460;
            hit_query.unk08 = (s32)&hit_actor;
            hit_query.unk0d = 0;
            hit_query.unk0e = 0;
            hit_kind = find_effect_hit((Battle3B5210Object*)self->unk290, &hit_query);
        }
        else
        {
            hit_kind = -1;
        }

        if (hit_kind == 0)
        {
            if (self->unk338 == 0)
            {
                func_115C20(435, D_3E7588, 0x18A97, 0, 0, 0, 0);
            }

            if (self->unk358 == -1)
            {
                func_115C20(436, D_3E7588, 0x18A98, 0, 0, 0, 0);
            }

            if (self->unk35c == -1)
            {
                func_115C20(437, D_3E7588, 0x18A98, 0, 0, 0, 0);
            }

            battle_apply_attack_hit(self->unk338, hit_actor, self->unk460, self->unk358, self->unk35c, &ray_end, 0x100, 0, 0);
            self->unk36c = 2;
        }
        else if (hit_kind == 3)
        {
            self->unk36c = 4;
        }
        else if (!(fade_time < self->unk2a0))
        {
            if (self->unk298 == 0)
            {
                self->unk36c = 2;
            }
            else
            {
                self->unk36c = 3;
                fade_time = 0.0f;
            }
        }

        self->unk60 = ray_end;
        break;
    case 4:
    default:
        ((Battle32C070Object*)self->unk290)->func_slot0C();
        break;
    }

    fade_time += g_frame_ticks;
    self->unk368 = fade_time;
}

struct Battle32C3D0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x228];
    s32 unk298;
    u8 unk29c[0x4];
    float unk2a0;
    u8 unk2a4[0xC];
    u8 unk2b0[0x1A0];
    u8 unk460[0x10];
};

/**
 * @brief Load the effect and measure how far it can fly before it hits the stage.
 * @param self Effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_soldier04_effect(Battle32C3D0Object* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    FieldVec4A position = self->unk60;
    float hit_distance = cast_battle_ray(&position, self->unk2b0, self->unk460, 0, 0, 1, 1300.0f, 100.0f);

    if (!(hit_distance < 0.0f))
    {
        self->unk2a0 = 0.02f * hit_distance;
        self->unk298 = 0;
    }
    else
    {
        self->unk2a0 = 26.0f;
        self->unk298 = 1;
    }

    return 1;
}

/** @brief Run the special attack and take over the direction of the model at its end. */
void BattleSoldier04Actor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

class Battle32C550Object2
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

    u8 unk04[0x58];
    ResidentSoundEmitter* unk58;
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleSoldier04Actor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x21];
    s8 unk39a;
    u8 unk38f_old[0x11];
};

class Battle32C550Object3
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

/** @brief Run skill 2: send out the soldier's effect. */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleSoldier04Actor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6250, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)model, 0,
                                      0.0f);
            action_step++;
        }

        break;
    case 1:
        Battle32C550Object2* timing2 = (Battle32C550Object2*)((s32)action_data[action] + 0x30);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32) * (u16*)((u8*)timing2 + 2)))
        {
            action_step++;
            timing2 = (Battle32C550Object2*)new (189, D_3E7588) BattleSoldier04Effect;

            if (timing2 != 0)
            {
                timing2->unk334 = (s32)this->target;
                timing2->unk338 = this;
                ((Battle32C550Object3*)&timing2->unk290)->func_slot2C();
                timing2->unk358 = 1;
                timing2->unk35c = 0x13;
                timing2->unk60 = position;
                timing2->unk90 = rotation;
                void* records = &effect_records;
                s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, D_3E6248[0]);
                s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, D_3E6248[0] + 1) - record_entry);
                bool has_failed = 1;

                if (record_entry2 != 0)
                {
                    if (timing2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, D_3E6240[0]),
                                             battle_get_indexed_entry((BattleIndexedData*)records, D_3E6244[0]), record_entry2, 1) &
                        0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, timing2, 1, 2);

                        if (slot >= 0)
                        {
                            timing2->unk290 = 2;
                            timing2->unk294 = slot;
                            timing2->unk39a = 1;
                            resident_sound_play_at(g_sound, 0x1CD, timing2->unk58, 0, 0, 0x7F, 0);
                            has_failed = 0;
                        }
                    }
                }

                if (has_failed)
                {
                    if (timing2 != 0)
                    {
                        timing2->func_slot08(1);
                    }

                    FlushCache(0);
                }
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Destroy the object. */
BattleSoldier04Effect::~BattleSoldier04Effect()
{
}

/** @brief Run skill 1: attack. */
void BattleSoldier04Actor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6230, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 10.0f);
            action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 40.0f))
        {
            BattleGeneralAttack* target = this->attack.get();

            if (is_other_object(target, 0) != 0)
            {
                resident_sound_play_at(g_sound, 0x1CC, (ResidentSoundEmitter*)(lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E7458)), 0, 0,
                                       0x7F, 0);
            }

            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 96.0f))
        {
            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                resident_sound_play_at(g_sound, 432, (ResidentSoundEmitter*)(lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E7458)), 0, 0, 110,
                                       -0xDAC);
            }

            action_step++;
        }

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

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleSoldier04Actor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    if (previous_state == 13)
    {
        flag54b = 1;
        flag54c = 1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
