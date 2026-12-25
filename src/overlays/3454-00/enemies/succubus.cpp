#include "overlays/3454-00/enemies/succubus.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle36B3F0Object3
{
    u8 unk00[0x7D0];
    float unk7d0;
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Update the shot: spin it and scroll its texture. */
void BattleSuccubusShot::update()
{
    FieldVec4A angles;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C9480((Battle3C9480Object4*)this);
    s32 node = spinning_node;
    void* node_rotation = (void*)(node + 0x30);

    if (node != 0)
    {
        func_004CDA40(&angles, node_rotation);
        angles.x += 0.31415927f * D_1B6688;
        angles.w = 1.0f;

        if (!(angles.x < 6.2831855f))
        {
            angles.x -= 6.2831855f;
        }

        func_004CE4C0(node_rotation, &angles);
    }

    Battle36B3F0Object3* material_part = scrolling_part;

    if (material_part != 0)
    {
        float time = scroll_time + D_1B6688;
        float progress = 0.06666667f * time;

        if (!(progress <= 1.0f))
        {
            progress -= 1.0f;
            time = 15.0f * progress;
        }

        scroll_time = time;
        material_part->unk7d0 = progress;
    }
}

struct Battle36B540Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x27C];
    s32 unk2d0;
    s32 unk2d4;
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Load the shot and look up its spinning node and its animated part.
 * @param self Shot to load.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the shot.
 * @return Whether loading worked.
 */
s32 load_succubus_shot(Battle36B540Object* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    s32 is_loaded = func_003C9A00((BattleSuccubusShot*)self, model_data, shape_data, owns_shape_data) & 0xFF;

    if (is_loaded != 0)
    {
        self->unk2d0 = func_00473940(self->unk50, (const char*)D_3E3F20);
        self->unk2d4 = func_00473940(self->unk50, (const char*)D_3E3F28);
    }

    return is_loaded;
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle294160Object2;
struct Battle36B5B0Object3;
struct Battle36B5B0Object4;
struct Battle36B5B0Object5;
struct Battle36B5B0Object6;
struct Battle36B5B0Object7;
struct Battle36B840Object3;
struct Battle36B840Object5;
struct Battle36BA60Object5;
struct Battle36CD40Object;

extern u8 D_3E10E0[];
extern u8 D_3E10E8[];
extern u8 D_3E1100[];
extern u8 D_3E1110[];
extern u8 D_3E1120[];
extern u8 D_3E1130[];
extern FieldVec4A D_3E1140[];
extern u8 D_3E3F48[];
extern u8 D_3E3F50[];

class Battle36B5B0Object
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
    Battle36B5B0Object7* unk50;
    u8 unk54[0xC];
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
    u8 unk2ac[0x88];
    s32 unk334;
    BattleSuccubusActor* unk338;
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

struct Battle36B5B0Object2Base
{
    u8 unk00[0x18];
};

class Battle36B5B0Object2 : public Battle36B5B0Object2Base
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
};

struct Battle36B5B0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle36B5B0Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle36B5B0Object4
{
    FieldVec4A unk00;
};

struct Battle36B5B0Object5
{
    FieldVec4A unk00;
};

struct Battle36B5B0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle36B5B0Object* unk0c;
};

/**
 * @brief Create an effect for the succubus and place it.
 * @param self Enemy that acts.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* create_succubus_effect(BattleSuccubusActor* self, Battle36B5B0Object3* records, Battle36B5B0Object4* position, Battle36B5B0Object5* rotation, s32 parent,
                             Battle36B5B0Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    Battle36B5B0Object* new_effect;
    Battle36B5B0Object* effect;
    s32 slot;
    s32 pool;
    bool has_time_limit;
    s32 animation_index;
    void* records_table;
    s32 animation_data;
    void* effects;
    new_effect = (Battle36B5B0Object*)new (0) BattleSuccubusEffect;
    effect = new_effect;

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->unk334 = (s32)self->target;
        effect->unk338 = self;
        ((Battle36B5B0Object2*)&effect->unk290)->func_slot2C();
        effect->unk399 = records->unk08;

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->unk50->unk7c = parent;
        }

        if (duration < 0.0f)
        {
            has_time_limit = 1;
        }
        else if (duration == 0.0f)
        {
            has_time_limit = 0;
            effect->unk298 = 3;
            effect->unk29c = 0.0f;
        }
        else
        {
            effect->unk298 = 1;
            has_time_limit = 1;
            effect->unk29c = duration;
        }

        effect->unk458 = has_time_limit;
        effect->unk39f = 1;
        effect->unk3a1 = 1;
        effect->unk3a0 = 1;

        if (position != 0)
        {
            effect->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            effect->unk90 = rotation->unk00;
        }

        animation_index = records->unk04;
        records_table = &self->effect_records;

        if (animation_index >= 0)
        {
            animation_data = battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index);
        }
        else
        {
            animation_data = 0;
        }

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00), animation_data, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, pool);

            if (slot >= 0)
            {
                effect->unk290 = pool;
                effect->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (effect != 0)
            {
                effect->func_slot08(1);
            }

            effect = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = pool;
        handle->unk0c = effect;
    }

    return effect;
}

struct Battle36B840Object5
{
    u8 unk00[0x78];
    Battle36B840Object3* unk78[1];
};

struct Battle36B840Object6
{
    u8 unk00[0xC];
    s32 unk0c;
};

struct Battle36B840Object2
{
    u8 unk00[0x2FB4];
    Battle36B840Object3* unk2fb4[3];
    Battle36B840Object6 unk2fc0[1];
    u8 unk2fd0[0x20];
    s32 unk2ff0;
};

struct Battle36B840Object3
{
    u8 unk00[0x698];
    float unk698;
    u8 unk69c[0x4E8];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Confuse every male character within a radius once, and show an effect on those it worked on.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void charm_actors_near_succubus(Battle36B840Object2* self, void* position, float radius)
{
    s32 i;
    s32 charmed_count;
    Battle36B840Object5* characters;
    Battle36B840Object3* actor;
    FieldVec4A center;
    FieldVec4A effect_offset;
    s32 character_id;

    center = *(const FieldVec4A*)position;
    characters = (Battle36B840Object5*)g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        actor = characters->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
        {
            charmed_count = self->unk2ff0;
            s32 j;

            for (j = 0; j < charmed_count; j++)
            {
                if (self->unk2fb4[j] == actor)
                {
                    break;
                }
            }

            if (j == charmed_count && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)((s32)actor), radius) &&
                ((character_id = actor->unkb84->character_id, character_id == 1) || character_id == 4 || (character_id == 6 || character_id == 7) ||
                 character_id == 9))
            {
                confuse_actor((Battle294160Object2*)actor);
                self->unk2fb4[charmed_count] = actor;
                self->unk2ff0++;

                if (character_flags(actor->unkb84) & 0x10)
                {
                    float offset_y = 0.5f * -actor->unk698;
                    effect_offset.x = 0.0f;
                    effect_offset.y = offset_y;
                    effect_offset.z = 0.0f;
                    effect_offset.w = 1.0f;
                    self->unk2fc0[charmed_count].unk0c =
                        (s32)create_succubus_effect((BattleSuccubusActor*)self, (Battle36B5B0Object3*)D_3E1120, (Battle36B5B0Object4*)&effect_offset, 0, 0,
                                                    (Battle36B5B0Object6*)&self->unk2fc0[charmed_count], 0.0f);
                }
            }
        }
    }
}

class Battle36BA60Object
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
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
    Battle36BA60Object5* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    s32 unk2d0;
    s32 unk2d4;
    s32 unk2d8;
};

struct Battle36BA60Object5
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x505];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle36BA60Object3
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

struct Battle36BA60Object7
{
    FieldVec4A unk00;
};

struct Battle36BA60Object6
{
    s32 unk00;
    s32 unk04;
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Shoot one shot, turned by an angle from where the succubus faces.
 * @param self Enemy that acts.
 * @param record Record of the shot.
 * @param position Place to start from.
 * @param angle Angle to turn by.
 * @param range Distance it flies.
 */
void shoot_succubus_shot(Battle36BA60Object5* self, Battle36BA60Object6* record, Battle36BA60Object7* position, float angle, float range)
{
    FieldVec4A direction;
    FieldVec4A turn[4];
    FieldVec4A world_matrix[4];
    Battle36BA60Object* shot = (Battle36BA60Object*)new (0) BattleSuccubusShot;

    if (shot != 0)
    {
        shot->unk174 = self->unkb88;
        shot->unk178 = self;
        ((Battle36BA60Object3*)&shot->unkd0)->func_slot2C();
        s32 action = self->unk561;
        shot->unk198 = 1;
        shot->unk19c = action;
        set_flight_homing((Battle3C9A30Object*)&shot->unk220, 0, 0, 0.0f);
        shot->unkd8 = 1;
        shot->unkdc = range;
        shot->unk2b5 = 1;
        set_hit_flash((Battle3B4160Object*)&shot->unkd0, 0x16, 0);
        shot->unk60 = position->unk00;
        shot->unk220 = D_3E1140[0];
        func_004CFF50(turn);
        func_004CFEE0(turn, angle);
        vu0_multiply_matrix_output_first(world_matrix, turn, (void*)(self->unk58 + 0x90));
        clear_vector((LibVector4*)&direction);
        direction.z = 1.0f;
        vu0_dot_matrix_rows(world_matrix, &direction, &direction);
        void* records = self->unkcc0;
        shot->unkf0 = direction;
        shot->unk1e2 = 0;
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, record->unk04);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, record->unk04 + 1) - shape_data);
        bool has_failed = 1;

        if (shape_data != 0 && shot->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, record->unk00), shape_data, 1) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), shot, 1, 2);

            if (slot >= 0)
            {
                shot->unkd0 = 2;
                shot->unkd4 = slot;
                shot->unk1da = 1;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (shot != 0)
            {
                shot->func_slot08(1);
            }

            func_00121FE0(0);
        }
    }
}

/** @brief Destroy the object. */
BattleSuccubusShot::~BattleSuccubusShot()
{
}

/** @brief Run skill 3: play a chain of motions with two random branches while turning away from the target. */
void BattleSuccubusActor::update_skill_3()
{
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 is_finished = (battle_part_is_finished(&part_set) & 0xFF) != 0;

    switch (action_step)
    {
    case 0:
        set_motion(0xE9, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (is_finished != 0)
        {
            set_motion(0xEA, 4.0f, 0, 0);
            action_step++;
        }

        break;
    case 2:
        if (is_finished != 0)
        {
            action_step++;

            if ((battle_random() & 0xFF) <= 0x7F)
            {
                set_motion(0xE8, 4.0f, 0, 0);
            }
            else
            {
            case_0:

                if (is_finished != 0)
                {
                    action_step++;

                    if ((battle_random() & 0xFF) <= 0x7F)
                    {
                        set_motion(0xEB, 4.0f, 0, 0);
                    }
                    else
                    {
                    case_1:

                        if (is_finished != 0)
                        {
                            set_motion(0xEC, 4.0f, 0, 0);
                            action_step++;
                        }
                    }
                }
            }
        }

        break;
    case 5:
        if (is_finished != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    case 3:
        goto case_0;
    case 4:
        goto case_1;
    }

    BattleActor* opponent = this->target;

    if (opponent != 0)
    {
        direction.x = position.x - opponent->position.x;
        direction.y = position.y - opponent->position.y;
        direction.z = position.z - opponent->position.z;
        direction.w = position.w;
        direction.y = 0.0f;
        func_004CF5E0(&direction);
        battle_actor_turn_to(this, &direction, 0.16666667f);
    }
}

/** @brief Run skill 2: turn to the target and shoot a fan of shots. */
void BattleSuccubusActor::update_skill_2()
{
    FieldVec4A start;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;
    BattleActionData* shot_index = action_data[action];
    BattleActionTiming* timing = (BattleActionTiming*)&shot_index->timings[1].shape_mask;

    switch (step)
    {
    case 0:
        effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1130, 0, 0, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame - 30.0f))
        {
            action_step++;
            battle_actor_turn_to_actor(this, this->target, 0.5f);
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            action_step++;
            LibTransform* node = (LibTransform*)func_00473390(model, D_3E3F48);

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            start = func_004DA6F0(node);
            float angle = 0.0f;
            u8 shot_count = shot_index->hit_limit;

            for (shot_index = 0; (s32)shot_index < shot_count; shot_index = (BattleActionData*)((u8*)shot_index + 1))
            {
                if ((s32)shot_index & 1)
                {
                    angle += 0.017453292f * (float)(u32)timing->end_frame;
                    shoot_succubus_shot((Battle36BA60Object5*)this, (Battle36BA60Object6*)D_3E10E0, (Battle36BA60Object7*)&start, angle, 700.0f);
                }
                else
                {
                    shoot_succubus_shot((Battle36BA60Object5*)this, (Battle36BA60Object6*)D_3E10E0, (Battle36BA60Object7*)&start, -angle, 700.0f);
                }
            }

            resident_sound_play_at(g_sound, 530, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: dance, then charm the male characters nearby while the hit window is open. */
void BattleSuccubusActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        effect.object = 0;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        effect.object = (BattleEffect*)create_succubus_effect(this, (Battle36B5B0Object3*)D_3E1110, (Battle36B5B0Object4*)&position, 0, (s32)model,
                                                              (Battle36B5B0Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 65.0f))
        {
            resident_sound_play_at(g_sound, 0x1D0, body_joint, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            action_step++;
            charmed_count = 0;
        }

        break;
    case 3:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            action_step++;
        }

        charm_actors_near_succubus((Battle36B840Object2*)this, &position, 300.0f);
        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: make an attack with a second hit window, with three sounds. */
void BattleSuccubusActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1100, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[1];
            add_attack_window((Battle3C8390Object2*)attack, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
        }

        resident_sound_play_at(g_sound, 0x206, body_joint, 0, 0, 0x7F, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 56.0f))
        {
            resident_sound_play_at(g_sound, 0x209, body_joint, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 68.0f))
        {
            resident_sound_play_at(g_sound, 0x1BD, body_joint, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Attack 0 shoots one shot, attack 6 turns to the target and shoots a fan. */
void BattleSuccubusActor::update_attack()
{
    FieldVec4A start;
    FieldVec4A fan_start;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 action = this->action;
    BattleActionData* action_data = this->action_data[action];

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)action_data->timings[0].start_frame))
            {
                action_step++;
                LibTransform* node = (LibTransform*)func_00473390(model, D_3E3F50);

                if (!node->matrix_ready)
                {
                    node->update_transform_matrix();
                }

                start = func_004DA6F0(node);
                shoot_succubus_shot((Battle36BA60Object5*)this, (Battle36BA60Object6*)D_3E10E0, (Battle36BA60Object7*)&start, 0.0f, 700.0f);
                resident_sound_play_at(g_sound, 530, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E10E8, 0, 0, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)action_data->timings[1].start_frame - 30.0f))
            {
                action_step++;
                battle_actor_turn_to_actor(this, this->target, 0.5f);
            }

            break;
        case 2:
            BattleActionTiming* timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                LibTransform* node2 = (LibTransform*)func_00473390(model, D_3E3F48);

                if (!node2->matrix_ready)
                {
                    node2->update_transform_matrix();
                }

                float angle = 0.0f;
                fan_start.x = node2->transform.m[0][3];
                fan_start.y = node2->transform.m[1][3];
                fan_start.z = node2->transform.m[2][3];
                fan_start.w = 1.0f;
                s32 shot_count = action_data->hit_limit;

                for (s32 i = 0; i < shot_count; i++)
                {
                    if (i & 1)
                    {
                        angle += 0.017453292f * (float)(u32)timing->end_frame;
                        shoot_succubus_shot((Battle36BA60Object5*)this, (Battle36BA60Object6*)D_3E10E0, (Battle36BA60Object7*)&fan_start, angle, 700.0f);
                    }
                    else
                    {
                        shoot_succubus_shot((Battle36BA60Object5*)this, (Battle36BA60Object6*)D_3E10E0, (Battle36BA60Object7*)&fan_start, -angle, 700.0f);
                    }
                }

                resident_sound_play_at(g_sound, 530, (ResidentSoundEmitter*)node2, 0, 0, 0x7F, 0);
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                effect.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle36CD40Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: let the effects fade, and plan skill 3 when HP is below 20 percent.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleSuccubusActor::on_state_change(u8 new_state, u8 previous_state)
{
    Battle36CD40Object* effect = (Battle36CD40Object*)this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->unk3a9 = 1;
        effect->unk360 = 0x3D124925;
        this->effect.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    if (g_battle->status->phase == 4)
    {
        if ((float)character_hp(record) / (float)character_max_hp(record) < 0.2f && idle_skill_delay <= 0.0f && resident_random_fraction() < 0.15f)
        {
            wants_idle_skill = 1;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

/** @brief Update the succubus: keep the charm effects on their victims and start the planned skill. */
void BattleSuccubusActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase <= 8)
            {
                if (phase == 4)
                {
                    for (s32 i = 0; i < 3; i++)
                    {
                        if (is_other_object(charm_effects[i].get(), 0) != 0)
                        {
                            FieldVec4A center = charmed_actors[i]->position;
                            center.y -= 0.5f * charmed_actors[i]->height;
                            charm_effects[i].object->position = center;
                        }
                    }

                    if (wants_idle_skill != 0 && state == 0)
                    {
                        wants_idle_skill = 0;
                        idle_skill_delay = 1200.0f;
                        battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                        set_action(20);
                    }
                }

                float time_left = idle_skill_delay;

                if (!(time_left <= 0.0f))
                {
                    idle_skill_delay = time_left - g_frame_ticks;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleSuccubusActor::on_model_created()
{
    switch (record->character_id)
    {
    case 20:
        variant = 0;
        break;
    case 0xC6:
        variant = 1;
        break;
    case 0xC7:
        variant = 2;
        break;
    case 200:
        variant = 3;
        break;
    case 0xC9:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
