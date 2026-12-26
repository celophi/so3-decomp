#include "overlays/3253-00/enemies/grape_vine.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/enemies/pyro_hydra.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle33FF70Object8;
struct Battle33FF70Object9;

extern u8 D_3DE010[];
extern s32 D_3DE014[];
extern u8 D_3E5B10[];
extern u8 D_3E5B30[];
extern u8 D_3E5B80[];
extern u8 D_3E7738[];

class Battle33FF70Object
{
public:
    float unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    float unk18;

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

    virtual void func_slotA0(s32 value0);

    s32 unk20;
    u8 unk24[0x5C];
    FieldVec4A unk80;
    u8 unk90[0x20];
    FieldVec4A unkb0;
    u8 unkc0[0x30];
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    u8 unk100[0x8];
    s32 unk108;
    u8 unk10c[0x88];
    s32 unk194;
    Battle33FF70Object8* unk198;
    u8 unk19c[0x1C];
    s32 unk1b8;
    s32 unk1bc;
    u8 unk1c0[0x2E];
    s8 unk1fa;
    u8 unk1fb[0x41];
    FieldVec4A unk240;
    u8 unk250[0x85];
    s8 unk2d5;
    u8 unk2d6[0xA];
    s32 unk2e0;
    u8 unk2e4[0xC];
};

struct Battle33FF70Object8
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[8912];
    s32 unk2f90;
};

class Battle33FF70Object3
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

struct Battle33FF70Object9
{
    FieldVec4A unk00;
};

struct Battle33FF70Object4
{
    s32 unk00;
    s32 unk04;
};

extern Battle33FF70Object4 D_3E5B20[];

class Battle33FF70Object5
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(void* value0);
};

struct Battle33FF70Object7
{
    float unk00;
    float unk04;
    float unk08;
};

extern const Battle33FF70Object7 D_3E5B40[];

struct Battle33FF70Object10
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Lob a seed with a trail.
 * @param self Enemy.
 * @param position Start of the seed.
 * @param angles Direction as angles.
 * @param width Width of the seed.
 * TODO: My guess is that the lobbed object is a seed.
 */
void lob_grape_vine_seed(Battle33FF70Object8* self, Battle33FF70Object9* position, void* angles, float width)
{
    bool has_failed;
    const Battle33FF70Object4* names;
    void* effect_records;
    Battle33FF70Object* seed;
    s32 shape_data;

    FieldVec4A rotation;
    Battle33FF70Object10 trail_settings;
    FieldVec4A seed_scale;
    names = D_3E5B20;
    seed = (Battle33FF70Object*)new (408, D_3E7748) BattleLobbedFlightModel;

    if (seed != 0)
    {
        *(s32*)&seed->unk00 = (s32)D_3E5B30;
        seed->unk06 = 1;
        seed->unk08 = 0x181;
        seed->unk0c = 0x7F;
        seed->unk10 = 0;
        seed->unk14 = 0;
        seed->unk18 = 38.0f;
        seed->unk194 = self->unkb88;
        seed->unk198 = self;
        ((Battle33FF70Object3*)&seed->unkf0)->func_slot2C();
        s32 slot = self->unk561;
        seed->unk1b8 = 1;
        seed->unk1bc = slot;
        init_flight_homing((FlightHoming*)&seed->unk240, 0, 0, 0.0f);
        seed->unkf8 = 1;
        seed->unkfc = 0x459C4000;
        seed->unk2d5 = 1;
        seed_scale.x = width;
        seed_scale.y = 0.0f;
        seed_scale.z = width;
        seed_scale.w = 1.0f;
        seed->unk240 = seed_scale;
        seed->unk80 = position->unk00;
        func_004E8EE0(&rotation, angles);
        effect_records = self->unkcc0;
        seed->unkb0 = rotation;
        shape_data = battle_get_indexed_entry((BattleIndexedData*)effect_records, names->unk04);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)effect_records, names->unk04 + 1) - shape_data);
        has_failed = 1;

        if (shape_data != 0)
        {

            if (((Battle33FF70Object5*)&seed->unk20)->func_slot50(battle_get_indexed_entry((BattleIndexedData*)effect_records, names->unk00), shape_data, 1) &
                0xFF)
            {

                s32 seed_effect = (s32)seed;

                if (seed != 0)
                {
                    seed_effect += 0x20;
                }

                s32 slot2 = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), (void*)seed_effect, 1, 2);

                if (slot2 >= 0)
                {
                    seed->unk1fa = 1;
                    seed->unkf0 = 2;
                    seed->unkf4 = slot2;
                    const Battle33FF70Object7* trail_size = &D_3E5B40[self->unk2f90];
                    float trail_width = trail_size->unk00;
                    trail_settings.unk10 = trail_width;
                    trail_settings.unk00 = trail_width;
                    float trail_height = trail_size->unk04;
                    trail_settings.unk14 = trail_height;
                    trail_settings.unk04 = trail_height;
                    float trail_depth = trail_size->unk08;
                    trail_settings.unk0c = 96.0f;
                    trail_settings.unk18 = trail_depth;
                    trail_settings.unk20 = 20.0f;
                    trail_settings.unk08 = trail_depth;
                    trail_settings.unk24 = 15.0f;
                    trail_settings.unk28 = 0xC;
                    trail_settings.unk2c = 6;
                    trail_settings.unk30 = 1;
                    trail_settings.unk1c = 0;
                    ((Battle33FF70Object5*)&seed->unk20)->func_slot70(&trail_settings);
                    has_failed = 0;
                }
            }
        }

        if (has_failed)
        {
            if (seed != 0)
            {
                seed->func_slotA0(1);
            }

            func_0013DAA0(0);
        }
    }
}

class Battle340310Object5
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

struct Battle340310Object4
{
    u8 unk00[0x10];
};

/**
 * @brief Let an attack come out of the ground under the target.
 * @param self Enemy.
 * @param down_chance Chance to knock the target down, or -1 for the normal one.
 * @param forward_knockback Knockback along the ground.
 * @param up_knockback Knockback into the air.
 * TODO: My guess is that the attack shows a root.
 */
void create_grape_vine_root(BattleGrapeVineActor* self, s32 down_chance, float forward_knockback, float up_knockback)
{
    FieldVec4A root_position;
    Battle340310Object4 rotation;
    FieldVec4A root_angles;
    root_position = self->target->position;
    root_position.y = ((Battle340310Object5*)g_battle->app->stage_holder->stage)->func_slot38(&root_position, 0);
    FieldVec4A* origin = &self->position;
    root_angles.y = atan2f(root_position.x - origin->x, root_position.z - origin->z);
    root_angles.w = 1.0f;
    root_angles.x = 0.0f;
    root_angles.z = 0.0f;
    lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&root_angles);
    self->root_attack.object =
        (BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E5B10, 0, (Battle27BF90Object7*)&root_position,
                                                         (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&self->root_attack.slot, 0.0f);

    BattleGeneralAttack* attack = self->root_attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->hit_interval = 3.4028235e+38f;
        s32 window_index = add_attack_window((Battle3C8390Object2*)self->root_attack.object, 4, 0.0f, 3.4028235e38f);

        if (down_chance != -1)
        {
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)self->root_attack.object, window_index, forward_knockback, up_knockback);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)self->root_attack.object, window_index, down_chance);
            set_attack_window_knockback_power((IndexedRecordTableOwnertext_003C1A40*)self->root_attack.object, window_index, 0x20);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)self->root_attack.object, window_index, 0);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->root_attack.object, window_index, 0x153);
        }

        func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&root_position, 0, 10.0f);
        resident_sound_play_at(g_sound, 0x17F, self->root_attack.object->sound_emitter, 0, 0, 0x7F, 0x5DC);
    }
}

struct Battle340520Object
{
    float unk00;
    float unk04;
    float unk08;
};

/** @brief Run skill 3: a series of attacks from the ground at set frames. */
void BattleGrapeVineActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        D_3DE014[0] = 0x1C;
        effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3DE010, (Battle27BD10Object4*)&position,
                                                                 (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        Battle340520Object* root_event = (Battle340520Object*)((s32)D_3E5B80 + action_counter2 * 0x10);

        if (!(battle_get_part_frame(&part_set) < root_event->unk00))
        {
            create_grape_vine_root(this, 0xFF, root_event->unk04, root_event->unk08);
            action_counter2++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle340630Object3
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

/** @brief Run skill 2: lob eight seeds in a circle. */
void BattleGrapeVineActor::update_skill_2()
{
    FieldVec4A launch_angles;
    FieldVec4A joint_position;
    FieldVec4A angles;
    s32 i;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            launch_angles.x = 0.08726646f;
            Battle340630Object3* mouth_node;
            float* angle = &launch_angles.y;
            func_004CDA40(&angles, &rotation);
            *angle = angles.y;
            launch_angles.z = 0.0f;
            launch_angles.w = 1.0f;
            mouth_node = (Battle340630Object3*)func_004A0B70(model, D_3E7738);

            if (mouth_node->unk61 == 0)
            {
                mouth_node->func_slot60();
            }

            i = 0;
            joint_position.x = mouth_node->unk9c;
            joint_position.y = mouth_node->unkac;
            joint_position.z = mouth_node->unkbc;
            joint_position.w = 1.0f;
            joint_position.y = position.y - 100.0f;

            do
            {
                lob_grape_vine_seed((Battle33FF70Object8*)this, (Battle33FF70Object9*)&joint_position, &launch_angles, 10.0f);
                float next_angle = *angle;
                next_angle += 0.7853982f;

                if (!(next_angle < 6.2831855f))
                {
                    next_angle -= 6.2831855f;
                }

                i++;
                *angle = next_angle;
            } while (i < 8);

            resident_sound_play_at(g_sound, 472, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle340870Object3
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

struct Battle340870Event
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
};

struct Battle340870Action
{
    u8 unk00[0x20];
    Battle340870Event events[6];
};

/**
 * @brief Get an event of an action.
 * @param action Action to read.
 * @param index Number of the event.
 * @return Event, or null when the index is out of range.
 */
static inline Battle340870Event* get_event(Battle340870Action* action, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &action->events[index];
}

/** @brief Run skill 1: lob three seeds at the target. */
void BattleGrapeVineActor::update_skill_1()
{
    FieldVec4A joint_position;
    FieldVec4A joint_position2;
    Battle340870Event* step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 step2 = action_step;

    switch (step2)
    {
    case 0:
    case 1:
    case 2:
        step = get_event((Battle340870Action*)action_data[action], action_step);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)step->unk02))
        {
            action_step++;
            FieldVec4A* opponent_position = (FieldVec4A*)((s32)this->target + 0x60);
            Battle340870Object3* node = (Battle340870Object3*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7738);

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            joint_position.x = node->unk9c;
            joint_position.y = node->unkac;
            joint_position.z = node->unkbc;
            joint_position.w = 1.0f;
            joint_position.y = position.y - 100.0f;
            joint_position2 = joint_position;
            joint_position2.y = opponent_position->y;
            float distance_factor = (vector_distance(&joint_position2, opponent_position) - 200.0f) / 1000.0f;
            distance_factor = ee_min(distance_factor, 1.0f);
            joint_position2.x = distance_factor;
            joint_position2.x *= 0.9599311f;
            joint_position2.x -= 0.2617994f;
            joint_position2.y = atan2f(opponent_position->x - joint_position.x, opponent_position->z - joint_position.z);
            joint_position2.z = 0.0f;
            joint_position2.w = 0.0f;
            lob_grape_vine_seed((Battle33FF70Object8*)this, (Battle33FF70Object9*)&joint_position, &joint_position2, 20.0f);
            resident_sound_play_at(g_sound, 472, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: play its effect. */
void BattleGrapeVineActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        ((s32*)D_3DE014)[0] = 0x1B;
        effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3DE010, (Battle27BD10Object4*)&position,
                                                                 (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the attacks: an effect, or an attack from the ground under the target. */
void BattleGrapeVineActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            ((s32*)D_3DE014)[0] = 0x1A;
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3DE010, (Battle27BD10Object4*)&position,
                                                                     (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                create_grape_vine_root(this, -1, -1.0f, -1.0f);
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack and the effect.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleGrapeVineActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = root_attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        root_attack.object = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleGrapeVineActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x2E:
        variant = 0;
        break;
    case 310:
        variant = 1;
        break;
    case 0x137:
        variant = 2;
        break;
    case 0x138:
        variant = 3;
        break;
    case 0x139:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
