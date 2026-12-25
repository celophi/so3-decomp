#include "overlays/3454-00/skills/beyond_lure.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2BABD0Object7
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
    void* unk50;
    u8 unk54[0x80];
    s32 unkd4;
    u8 unkd8[0x118];
    u8 unk1f0[35];
    u8 unk213[2469];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x2242];
    float unk2f14;
    u8 unk2f18[0xC];
    Battle2BABD0Object* unk2f24;
    s32 unk2f28;
    s8 unk2f2c;
};

class Battle2BABD0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);

    u8 unk04[0x1C];
    FieldVec4A unk20;
};

struct Battle2BABD0Object2
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x10];
    u8 unk1c;
};

struct Battle2BABD0Object3
{
    u8 unk00[0x18];
    float unk18;
};

struct Battle2BABD0Object5
{
    u8 unk00[0x18];
    float unk18;
};

struct Battle2BABD0Object6
{
    u8 unk00;
};

/**
 * @brief Put the cord back to its normal length and end the ability, without touching its effect.
 * @param self Peppita.
 *
 * TODO: My guess is that the value lowered by 800 is the size used to test whether the shape is visible.
 */
void reset_beyond_lure(Battle2BABD0Object7* self)
{
    Battle2BABD0Object3* bounds;
    Battle2BABD0Object5* shadow_bounds;
    self->unk2f2c = 0;
    self->unkcd1 = 0;
    void* sequencer = (void*)self->unkbb8;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->unkbb8 = 0;
    }

    if (!(self->unk2f14 <= 0.0f))
    {
        Battle2BABD0Object* lure_tip = self->unk2f24;

        if (lure_tip != 0)
        {
            FieldVec4A tip_position = lure_tip->unk20;
            tip_position.z += self->unk2f14;
            lure_tip->func_slot20(&tip_position);
        }

        Battle2BABD0Object2* block = (Battle2BABD0Object2*)*(s32*)((u8*)func_00473940(self->unk50, (const char*)D_3E07C0) + 0x634);
        s32 address = block->unk08;

        if (address == 0)
        {
            bounds = 0;
        }
        else
        {
            bounds = (Battle2BABD0Object3*)(block->unk1c != 0 ? address + 0x10 : ((address + 0x7F) & ~0x7F) + 0x10);
        }

        bounds->unk18 -= 800.0f;
        Battle2BABD0Object2* shadow_block = (Battle2BABD0Object2*)*(s32*)((u8*)func_00473940(self->unk50, (const char*)D_3E07D0) + 0x634);
        s32 shadow_address = shadow_block->unk08;

        if (shadow_address == 0)
        {
            shadow_bounds = 0;
        }
        else
        {
            shadow_bounds = (Battle2BABD0Object5*)(shadow_block->unk1c != 0 ? shadow_address + 0x10 : ((shadow_address + 0x7F) & ~0x7F) + 0x10);
        }

        shadow_bounds->unk18 -= 800.0f;
    }

    s32 motion = self->unkd4;
    self->func_slot20(self->unk2f28, 0.0f, 0, 0);
    s32 part_set = (s32)self->unk1f0;
    Battle2BABD0Object6* part = (Battle2BABD0Object6*)self->unk213;
    part = (Battle2BABD0Object6*)(part_set + part->unk00 * 4);
    lib_animation_apply_frame((LibAnimation*)(*(s32*)&part->unk00 + 0xB0), 0, 0.0f);
    self->func_slot20(motion, 0.0f, 0, 0);
}

class Battle2BADB0Object7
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
    void* unk50;
    u8 unk54[0x80];
    s32 unkd4;
    u8 unkd8[0x118];
    s32 unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x9A4];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x21EE];
    Battle2BADB0Object6* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x48];
    float unk2f14;
    u8 unk2f18[0xC];
    Battle2BADB0Object* unk2f24;
    s32 unk2f28;
    s8 unk2f2c;
};

class Battle2BADB0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x1C];
    FieldVec4A unk20;
};

struct Battle2BADB0Object3
{
    u8 unk00[0x18];
    float unk18;
};

struct Battle2BADB0Object5
{
    u8 unk00[0x18];
    float unk18;
};

struct Battle2BADB0Object6
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0xA];
    s8 unk3a8;
};

/**
 * @brief Stop the ability: put the cord back to its normal length and end the hit effect.
 * @param self Peppita.
 *
 * TODO: My guess is that the value lowered by 800 is the size used to test whether the shape is visible.
 */
void stop_beyond_lure(Battle2BADB0Object7* self)
{
    Battle2BADB0Object3* bounds;
    Battle2BADB0Object5* shadow_bounds;
    self->unk2f2c = 0;
    self->unkcd1 = 0;
    void* sequencer = (void*)self->unkbb8;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->unkbb8 = 0;
    }

    if (!(self->unk2f14 <= 0.0f))
    {
        Battle2BADB0Object* lure_tip = self->unk2f24;

        if (lure_tip != 0)
        {
            FieldVec4A tip_position = lure_tip->unk20;
            tip_position.z += self->unk2f14;
            lure_tip->func_slot20((s32)&tip_position);
        }

        Battle2BABD0Object2* block = (Battle2BABD0Object2*)*(s32*)((u8*)func_00473940(self->unk50, (const char*)D_3E07C0) + 0x634);
        s32 address = block->unk08;

        if (address == 0)
        {
            bounds = 0;
        }
        else
        {
            bounds = (Battle2BADB0Object3*)(block->unk1c != 0 ? address + 0x10 : ((address + 0x7F) & ~0x7F) + 0x10);
        }

        bounds->unk18 -= 800.0f;
        Battle2BABD0Object2* shadow_block = (Battle2BABD0Object2*)*(s32*)((u8*)func_00473940(self->unk50, (const char*)D_3E07D0) + 0x634);
        s32 shadow_address = shadow_block->unk08;

        if (shadow_address == 0)
        {
            shadow_bounds = 0;
        }
        else
        {
            shadow_bounds = (Battle2BADB0Object5*)(shadow_block->unk1c != 0 ? shadow_address + 0x10 : ((shadow_address + 0x7F) & ~0x7F) + 0x10);
        }

        shadow_bounds->unk18 -= 800.0f;
    }

    Battle2BADB0Object6* effect = self->unk2ec0;

    if (effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2ec6, self->unk2ec4, self->unk2ec8);

        if (is_loaded)
        {
            set_attack_windows_enabled((Battle3C8350Object*)effect, 0);
            stop_effect_emitters(effect->unk290);
            effect->unkeb = 0;
            effect->unk39d = 1;
            effect->unk3a8 = 1;
        }

        self->unk2ec0 = 0;
    }

    s32 motion = self->unkd4;
    self->func_slot20(self->unk2f28, 0.0f, 0, 0);
    s32 list = (s32)self->unk1f0;
    s32 index = self->unk213;
    index = list + index * 4;
    lib_animation_apply_frame((LibAnimation*)(*(s32*)index + 0xB0), 0.0f, 0);
    self->func_slot20(motion, 0.0f, 0, 0);
}

struct Battle2BAFF0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[1048];
    s8 unk608;
};

/**
 * @brief Give up on the caught actor and start to pull the cord back.
 * @param self Peppita.
 */
void retract_beyond_lure(BattlePeppitaActor* self)
{
    resume_motion(&self->part_set);
    battle_set_part_frame(&self->part_set, 200.0f);
    self->action_step = 6;
    self->step_timer = 0;
    self->lure_target = 0;
    Battle2BAFF0Object* effect = (Battle2BAFF0Object*)self->ability_effect.object;

    if (effect != 0)
    {
        bool is_loaded = self->ability_effect.is_registered();

        if (is_loaded != 0)
        {
            set_attack_windows_enabled((Battle3C8350Object*)effect, 0);
            resume_motion((BattlePartSet*)effect->unk1f0);
            battle_set_part_frame((BattlePartSet*)effect->unk1f0, 200.0f);
            effect->unk608 = 1;
        }

        self->ability_effect.object = 0;
    }
}

/**
 * @brief Check whether the caught actor is still at the end of the cord and can be hit.
 * @param self Peppita.
 * @return Nonzero if it is still caught.
 */
s32 is_lure_target_caught(BattlePeppitaActor* self)
{
    FieldVec4A tip_position;
    LibTransform* lure_tip = (LibTransform*)self->lure_tip;

    if (!lure_tip->matrix_ready)
    {
        lure_tip->update_transform_matrix();
    }

    tip_position.x = lure_tip->transform.m[0][3];
    tip_position.y = lure_tip->transform.m[1][3];
    tip_position.z = lure_tip->transform.m[2][3];
    tip_position.w = 1.0f;
    vu0_move_along_xyz(&tip_position, &tip_position, (u8*)&self->lure_direction, 80.0f);

    if (!(battle_point_near_actor((Battle3ACC50Object*)&tip_position, (Battle3ACC50Object2*)self->lure_target, 80.0f) & 0xFF) ||
        is_actor_invincible((BattleActor*)self->lure_target) != 0 || battle_actor_is_down((BattleActor*)self->lure_target) ||
        is_out_of_battle((const BattleObjectB84*)self->lure_target))
    {
        return 0;
    }

    return 1;
}

struct Battle2BB1B0Hit : FieldVec4A
{
    Battle2BB1B0Hit()
    {
    }
};

struct Battle2BB1B0Material
{
    u8 unk00[0x18];
    float unk18;
};

struct Battle2BB1B0Model
{
    u8 unk00[0x7C];
    void* unk7c;
};

struct Battle2BB1B0Block
{
    u8 unk00[0x8];
    s32 address;
    u8 unk0c[0x10];
    u8 unk1c;
};

struct Battle2BB1B0Shape
{
    u8 unk00[0x634];
    Battle2BB1B0Block* unk634;
};

s32 find_attack_targets(Battle272A10Object* value, void* value2, void* value3, void* value4, s8 value5, u8 value6, s8 value7, void* value8, void* value9,
                        s32 value10, u8 value11, u8 value12);

/**
 * @brief Get the record of a shape that starts after its header.
 * @param block Data block of the shape.
 * @return The record, or null.
 *
 * TODO: My guess is that it holds the bounds of the shape.
 */
static inline Battle2BB1B0Material* get_material(const Battle2BB1B0Block* block)
{
    s32 address = block->address;

    if (address == 0)
    {
        return 0;
    }

    if (block->unk1c != 0)
    {
        return (Battle2BB1B0Material*)(address + 0x10);
    }

    return (Battle2BB1B0Material*)((address + 0x7F & ~0x7F) + 0x10);
}

/**
 * @brief Move a transform and rebuild its matrices at once.
 * @param transform Transform to change.
 * @param position New position.
 */
static inline void place_transform(LibTransform* transform, const FieldVec4A* position)
{
    transform->set_translation_vector((const LibVector4*)position);
    transform->update_transform_matrix();
    transform->unk20e_0 = 1;
    transform->unk20e_1 = 0;
    ee_transpose_matrix(&transform->transposed_transform, &transform->transform);
}

/**
 * @brief Get the world position of a transform.
 * @param out Output position.
 * @param transform Transform to read.
 */
static inline void get_place(FieldVec4A* out, LibTransform* transform)
{
    out->x = transform->transform.m[0][3];
    out->y = transform->transform.m[1][3];
    out->z = transform->transform.m[2][3];
    out->w = 1.0f;
}

/**
 * @brief Get the position of an object.
 * @return Its position.
 */
static inline const FieldVec4A* position_of(const BattleActor* actor)
{
    return &actor->position;
}

/**
 * @brief Get one row of the matrix of a transform.
 * @param transform Transform to read.
 * @param row Row number.
 * @return The row.
 */
static inline const FieldVec4A* get_row(LibTransform* transform, s32 row)
{
    return (const FieldVec4A*)transform->transform.m[row];
}

/**
 * @brief Update the ability that throws a cord at the target.
 *
 * The cord stretches for 8 ticks. An actor it catches is either pulled to Peppita, or she pulls herself to it and hits it. Without a catch the cord comes back.
 *
 * @param self Peppita.
 */
void update_beyond_lure_skill(BattlePeppitaActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    bool visible = true;

    switch (self->action_step)
    {
    case 0:
    {
        FieldVec4A direction;
        FieldVec4A start;
        FieldVec4A aim;

        s32 motion = find_ability_slot(self, self->ability) * 8 + 0xB8;
        self->lure_motion = motion;
        self->is_lure_out = 1;
        self->ability_active = 1;
        self->set_motion(motion, 0.0f, 0, 0);
        self->action_step = 2;
        set_motion_hold(&self->part_set, 1);
        self->step_timer = 0;
        self->lure_length = 0;
        self->unk2f1c = 0;
        self->lure_target = 0;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 5));
        BattleActor* target = self->target;
        func_004CCBE0(&self->rotation, &direction);
        start = self->position;
        start.y -= 75.5f;
        aim = target->position;
        float height = target->height;
        aim.y -= 0.5f * height;
        turn_direction_by_yaw_pitch(&start, &aim, (Battle3AE190Object*)&direction, 0.0f, 0.6981317f);
        direction.w = ee_sqrt_in_place(1.0f - direction.y * direction.y);
        self->lure_direction = direction;
        BattleBeyondLureEffect* effect = new (0) BattleBeyondLureEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 action = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = action;
            ((Battle2BB1B0Model*)effect->model)->unk7c = self->model;
            FieldVec4A place = self->position;
            effect->position = place;
            effect->rotation = self->rotation;
            s32 first = battle_get_indexed_entry(record, 1);
            s32 size = battle_copy_aligned(first, battle_get_indexed_entry(record, 2) - first);
            bool failed = true;

            if (size != 0)
            {
                s32 base = battle_get_indexed_entry(record, 0);

                if (effect->load((void*)base, battle_get_indexed_entry(record, 2), size, 1) & 0xFF)
                {
                    void* registry = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)registry, effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)func_00473390(effect->model, D_3E06E0);
                        effect->unk290 = 4;
                        effect->unk294 = slot;
                        failed = false;
                        set_motion_hold(&effect->part_set, 1);
                        self->ability_effect.pool = 4;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)registry, 4, slot);
                    }
                }
            }

            if (failed)
            {
                delete effect;
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->ability_effect.object = effect;
        break;
    }

    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 37.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.16666667f);
            self->action_step = 2;
        }

        break;

    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 47.0f))
        {
            battle_set_part_frame(&self->part_set, 52.0f);
            self->action_step = 3;
            self->step_timer = 0;
            Battle2BB1B0Block* block = ((Battle2BB1B0Shape*)func_00473940(self->model, (const char*)D_3E07C0))->unk634;
            Battle2BB1B0Material* material = get_material(block);
            material->unk18 += 800.0f;
            block = ((Battle2BB1B0Shape*)func_00473940(self->model, (const char*)D_3E07D0))->unk634;
            material = get_material(block);
            material->unk18 += 800.0f;
            BattleBeyondLureEffect* effect = (BattleBeyondLureEffect*)self->ability_effect.object;

            if (effect != 0)
            {
                bool registered = self->ability_effect.is_registered();

                if (registered)
                {
                    effect->hit_interval = 1.0f;
                    add_attack_window((Battle3C8390Object2*)effect, (s8)4, 0.0f, 100.0f);
                    effect->tip = (Battle2BCB50Object*)&self->lure_tip;
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }
        }

        break;

    case 3:
    {
        void* reached;
        FieldVec4A previous;
        FieldVec4A place;
        FieldVec4A direction;
        bool done = false;
        float time = self->step_timer;
        float step = D_1B6688;
        float ticks;
        time += step;

        if (time < 8.0f)
        {
            ticks = step;
        }
        else
        {
            done = true;
            ticks = 8.0f - self->step_timer;
        }

        self->step_timer = time;
        LibTransform* tip = (LibTransform*)self->lure_tip;

        if (!tip->matrix_ready)
        {
            tip->update_transform_matrix();
        }

        get_place(&previous, tip);
        float distance = 100.0f * ticks;
        place = *(FieldVec4A*)&tip->translation;
        direction = self->lure_direction;
        place.y += direction.y * distance;
        place.z -= direction.w * distance;
        self->lure_length += distance;
        place_transform(tip, &place);

        if (is_motion_held(&self->part_set) != 0)
        {
            resume_motion(&self->part_set);
            advance_body_motion(self, 0, 0, 1.0f);
        }

        bool search = true;
        u8 hit = 0;
        BattleBeyondLureEffect* effect = (BattleBeyondLureEffect*)self->ability_effect.object;

        if (effect != 0)
        {
            bool registered = self->ability_effect.is_registered();

            if (registered)
            {
                hit = effect->has_hit;

                if (hit != 0)
                {
                    self->lure_target = effect->hit_actor;

                    if (self->lure_target == 0)
                    {
                        hit = 0;
                        done = true;
                    }

                    search = false;
                    self->action_step++;
                }
            }
            else
            {
                self->ability_effect.object = 0;
            }
        }

        if (search)
        {
            void* list = self->owner;
            BattleActor* targets[12];
            Battle2BB1B0Hit hits[22];
            s32 kinds[12];
            s32 group = (s32)self->body_shape;

            if (find_attack_targets((Battle272A10Object*)list, self, (void*)group, targets, 4, (u8)(battle_get_side(self->target, self) + 1), 1, hits, kinds, 0,
                                    0, 1) > 0)
            {
                hit = 1;
                self->lure_target = targets[0];
                self->action_step++;
            }
            else
            {
                FieldVec4A end;
                get_place(&end, tip);
                g_shape_test_mask = 1;
                g_second_shape_test_mask = 1;

                if (find_actor_on_segment((Battle272C90Object*)list, self, &previous, &end, &reached, 0, 1, 1))
                {
                    hit = 1;
                    self->lure_target = reached;
                    self->action_step++;
                }
            }
        }

        if (hit)
        {
            self->target = (BattleActor*)self->lure_target;

            if (is_actor_invincible((BattleActor*)self->lure_target) != 0 || battle_actor_is_down((BattleActor*)self->lure_target) ||
                is_out_of_battle((const BattleObjectB84*)self->lure_target))
            {
                self->lure_target = 0;
                done = true;
            }
            else
            {
                float frame;
                resume_motion(&self->part_set);
                done = false;

                if ((func_0010CF80() & 0xFF) > 0x80)
                {
                    frame = 53.0f;
                    set_motion_hold(&self->part_set, 0);
                    self->action_step = 4;
                    self->step_timer = 0;
                    self->pull_position = ((BattleActor*)self->lure_target)->position;
                }
                else
                {
                    frame = 300.0f;
                    battle_set_part_frame(&self->part_set, frame);
                    self->action_step = 5;
                    self->step_timer = 0;
                    self->pull_position = self->position;
                }

                BattleBeyondLureEffect* launched = (BattleBeyondLureEffect*)self->ability_effect.object;

                if (launched != 0)
                {
                    bool registered = self->ability_effect.is_registered();

                    if (registered)
                    {
                        resume_motion(&launched->part_set);
                        battle_set_part_frame(&launched->part_set, frame);
                        launched->is_ending = 1;
                    }

                    self->ability_effect.object = 0;
                }
            }
        }

        if (done)
        {
            resume_motion(&self->part_set);
            battle_set_part_frame(&self->part_set, 187.0f);
            self->action_step = 6;
            self->step_timer = 0;
            BattleBeyondLureEffect* launched = (BattleBeyondLureEffect*)self->ability_effect.object;

            if (launched != 0)
            {
                bool registered = self->ability_effect.is_registered();

                if (registered)
                {
                    set_attack_windows_enabled((Battle3C8350Object*)launched, 0);
                    resume_motion(&launched->part_set);
                    battle_set_part_frame(&launched->part_set, 187.0f);
                    launched->is_ending = 1;
                }

                self->ability_effect.object = 0;
            }
        }

        break;
    }

    case 4:
        switch (self->action_counter2)
        {
        case 0:
            if (is_lure_target_caught(self) == 0)
            {
                retract_beyond_lure(self);
                set_motion_hold(&self->part_set, 1);
            }
            else if (!(battle_get_part_frame(&self->part_set) < 94.0f))
            {
                FieldVec4A push;
                set_motion_hold(&self->part_set, 1);
                self->action_counter2++;
                self->action_counter3 = 0;
                self->lure_speed = 0.125f * self->lure_length;
                float strength = self->lure_length;
                strength *= 0.01f;
                strength = ee_max(strength, 4.0f);
                strength = ee_min(strength, 8.0f);
                func_004CCBE0(&self->rotation, &push);
                float push_speed = -10.0f * strength;
                push.x *= push_speed;
                push.z *= push_speed;
                knock_back_actor((Battle2928D0Object2*)self->lure_target, (Battle2928D0Object3*)&push, 0, 1);

                if (g_battle->status->phase < 5 && !get_actor_disable_flags((BattleActor*)self->lure_target))
                {
                    spin_actor((BattleActor*)self->lure_target, 5.0f, 0.6981317f);
                }
            }

            break;

        case 1:
        {
            FieldVec4A direction;
            FieldVec4A end;
            FieldVec4A place;
            void* target = self->lure_target;
            float time = self->step_timer;
            float step = D_1B6688;
            float ticks;
            time += step;

            if (time < 8.0f)
            {
                ticks = step;
            }
            else
            {
                ticks = 8.0f - self->step_timer;
                self->action_counter2++;
                self->lure_target = 0;
            }

            self->step_timer = time;
            LibTransform* tip = (LibTransform*)self->lure_tip;
            direction = self->lure_direction;

            if (!tip->matrix_ready)
            {
                tip->update_transform_matrix();
            }

            end.x = get_row(tip, 0)->w;
            end.y = get_row(tip, 1)->w;
            end.z = get_row(tip, 2)->w;
            end.w = 1.0f;
            vu0_move_along_xyz(&end, &end, &direction, 80.0f);

            if (!(battle_point_near_actor((Battle3ACC50Object*)&end, (Battle3ACC50Object2*)target, 80.0f) & 0xFF))
            {
                visible = false;
            }

            place = *(FieldVec4A*)&tip->translation;
            float distance = self->lure_speed * ticks;
            place.y -= direction.y * distance;
            place.z += direction.w * distance;
            self->lure_length -= distance;
            place_transform(tip, &place);
            break;
        }

        default:
            self->lure_length = 0;

            if (is_motion_held(&self->part_set) != 0)
            {
                self->action_step = 100;
            }

            break;
        }

        break;

    case 5:
        switch (self->action_counter2)
        {
        case 0:
            if (is_lure_target_caught(self) == 0)
            {
                retract_beyond_lure(self);
            }
            else if (!(battle_get_part_frame(&self->part_set) < 365.0f))
            {
                self->action_counter2++;
                self->action_counter3 = 0;
                self->action_counter4 = 0;
                self->lure_speed = 0.25f * self->lure_length;
            }

            break;

        case 1:
        {
            FieldVec4A direction = self->lure_direction;
            FieldVec4A place;
            BattleActor* target = (BattleActor*)self->lure_target;
            float time = self->step_timer;
            float step = D_1B6688;
            float ticks;
            time += step;

            if (time < 4.0f)
            {
                ticks = step;
            }
            else
            {
                ticks = 4.0f - self->step_timer;
                self->action_counter2++;
                self->lure_target = 0;
            }

            self->step_timer = time;
            LibTransform* tip = (LibTransform*)self->lure_tip;
            place = *(FieldVec4A*)&tip->translation;
            float distance = self->lure_speed * ticks;
            place.y -= direction.y * distance;
            place.z += direction.w * distance;
            self->lure_length -= distance;
            place_transform(tip, &place);

            if (self->action_counter3 == 0)
            {
                float height;
                FieldVec4A saved;
                FieldVec4A moved;
                s32 count;
                BattleActor* previous = self->target;
                s32 i = 0;
                self->target = 0;
                count = (s32)(0.05f * distance);
                const BattleState* battle = g_battle;
                saved = self->destination;
                distance -= 20.0f * count;
                void* grid = battle->app->stage_holder->stage;
                float ground = battle->ground_y;
                moved = self->pull_position;

                for (; i < count; i++)
                {
                    if (ground <= moved.y)
                    {
                        battle_sample_ground_height((BattleStage*)grid, &moved, (Battle265660Object3*)&height);
                        moved.y = height;
                    }

                    self->destination = moved;
                    self->max_reach = 0;

                    if (find_reachable_place(self, &place, 1) & 0xFF)
                    {
                        moved.x += 20.0f * direction.x;
                        moved.z += 20.0f * direction.z;
                    }
                    else
                    {
                        self->action_counter3 = 1;
                    }
                }

                if (distance != 0.0f)
                {
                    moved.x += direction.x * distance;
                    moved.z += direction.z * distance;
                    self->destination = moved;
                    self->max_reach = 0;
                    find_reachable_place(self, &place, 1);
                }

                self->target = previous;
                self->destination = saved;
                self->pull_position = place;
                self->position = place;
                place_transform((LibTransform*)self->sound_emitter, &place);

                if (self->action_counter4 == 0)
                {
                    place.x += 120.0f * direction.x;
                    float height = self->height;
                    place.y -= 0.5f * height;
                    place.z += 120.0f * direction.z;

                    float radius = self->radius;

                    if (battle_point_near_actor((Battle3ACC50Object*)&place, (Battle3ACC50Object2*)target, 2.0f * radius) & 0xFF)
                    {
                        FieldVec4A point;
                        self->action_counter4 = 1;
                        point = *position_of(target);
                        point.y = place.y;
                        float x = place.x - point.x;
                        float z = place.z - point.z;
                        float one = 1.0f;
                        float factor = ee_rsqrt(one, x * x + z * z);
                        float radius = target->radius;
                        x *= factor;
                        z *= factor;
                        point.x += x * radius;
                        point.z += z * radius;
                        self->unk541_bits.touches_ground = 1;
                        self->unk542_bits.overrides_silent_hit = 1;
                        self->unk542_bits.silent_hit = 1;
                        self->knockback_forward = 25.0f;
                        self->knockback_up = 20.0f;
                        self->knockback_resistance = (void*)0x20;
                        self->unk5c8 = 0xFF;
                        place = *position_of(self);
                        float power = self->get_chain_bonus();
                        power *= 0.0625f;
                        battle_apply_attack_hit(self, target, &point, 2, self->ability, &place, (s32)(256.0f * power), 0, 0);
                        self->unk541_bits.touches_ground = 0;
                        self->unk542_bits.overrides_silent_hit = 0;
                        self->unk542_bits.silent_hit = 0;
                        visible = false;
                    }
                }
                else
                {
                    visible = false;
                }
            }

            break;
        }

        default:
            self->lure_length = 0;

            if (battle_part_is_finished(&self->part_set))
            {
                self->action_step = 100;
            }

            break;
        }

        break;

    case 6:
        switch (self->action_counter2)
        {
        case 0:
            if (!(battle_get_part_frame(&self->part_set) < 201.0f))
            {
                self->action_counter2++;
                self->lure_speed = 0.14285715f * self->lure_length;
            }

            break;

        case 1:
        {
            FieldVec4A place;
            FieldVec4A direction;
            float time = self->step_timer;
            float step = D_1B6688;
            float ticks;
            time += step;

            if (time < 7.0f)
            {
                ticks = step;
            }
            else
            {
                ticks = 7.0f - self->step_timer;
                self->action_counter2++;
            }

            self->step_timer = time;
            LibTransform* tip = (LibTransform*)self->lure_tip;
            place = *(FieldVec4A*)&tip->translation;
            float distance = self->lure_speed * ticks;
            direction = self->lure_direction;
            place.y -= direction.y * distance;
            place.z += direction.w * distance;
            self->lure_length -= distance;
            place_transform(tip, &place);
            break;
        }

        default:
            self->lure_length = 0;

            if (is_motion_held(&self->part_set) != 0)
            {
                self->action_step = 100;
            }

            break;
        }

        break;
    }

    if (self->lure_target != 0 && visible && !get_actor_disable_flags((BattleActor*)self->lure_target) &&
        is_actor_invincible((BattleActor*)self->lure_target) == 0 && g_battle->status->phase < 5)
    {
        func_002AAA10((Battle2AAA10Object*)self->lure_target);
    }

    if (self->action_step >= 100)
    {
        get_material(((Battle2BB1B0Shape*)func_00473940(self->model, (const char*)D_3E07C0))->unk634)->unk18 -= 800.0f;
        get_material(((Battle2BB1B0Shape*)func_00473940(self->model, (const char*)D_3E07D0))->unk634)->unk18 -= 800.0f;
        self->ability_active = 0;
        self->is_lure_out = 0;
        battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }
    }
}

/** @brief Destroy the object. */
BattleBeyondLureEffect::~BattleBeyondLureEffect()
{
}

/**
 * @brief End the hit test of the cord when it touches the ground. It counts as a hit without an actor.
 * @param self Cord effect.
 */
void end_beyond_lure_on_ground(BattleGeneralAttack* self)
{
    set_attack_windows_enabled((Battle3C8350Object*)self, 0);
    self->has_hit = 1;
}

/**
 * @brief End the hit test of the cord when it touches a field object. It counts as a hit without an actor.
 * @param self Cord effect.
 */
void end_beyond_lure_on_object(BattleGeneralAttack* self)
{
    set_attack_windows_enabled((Battle3C8350Object*)self, 0);
    self->has_hit = 1;
}

struct Battle2BCAB0Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0x25E];
    s8 unk5f6;
    u8 unk5f7[0xD];
    s32 unk604;
};

/**
 * @brief Hit an actor with the cord and remember that it was caught.
 * @param self Cord effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_beyond_lure(Battle2BCAB0Object* self, void* origin, void* point, void* hit_actor)
{
    set_attack_windows_enabled((Battle3C8350Object*)self, 0);
    self->unk604 = (s32)hit_actor;
    self->unk5f6 = 1;
    battle_apply_attack_hit(self->unk338, hit_actor, point, self->unk358, self->unk35c, origin, self->unk394 * self->unk390, 0, 0);
}

struct Battle2BCB50Object
{
    Battle2B2050Object* unk00;
};

/** @brief Keep the hit effect at the tip of the cord, and end it after the motion. */
void BattleBeyondLureEffect::update()
{
    FieldVec4A position;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        if (is_finished == 0)
        {
            Battle2BCB50Object* tip = this->tip;

            if (tip != 0)
            {
                LibTransform* transform = (LibTransform*)tip->unk00;

                if (!transform->matrix_ready)
                {
                    transform->update_transform_matrix();
                }

                position.x = transform->transform.m[0][3];
                position.y = transform->transform.m[1][3];
                position.z = transform->transform.m[2][3];
                position.w = 1.0f;
                this->position = position;
            }

            func_003C83D0((Battle3C83D0Object6*)this);

            if (is_ending != 0)
            {
                if (is_motion_held((BattlePartSet*)part_set.parts) == 0)
                {
                    if (battle_part_is_finished((BattlePartSet*)part_set.parts))
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    is_finished = 1;
                    stop_effect_emitters(&unk290);
                    advances_motion = 0;
                }
            }
        }
        else if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
}

/**
 * @brief Load the attack so that it hits one target only, of any kind.
 * @param self Cord effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_beyond_lure(BattleGeneralAttack* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_general_attack((Battle3C8640Object*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    self->hit_mode = 1;
    self->hit_target_flags = 0xF;
    return 1;
}
