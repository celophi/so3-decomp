#include "overlays/3253-00/enemies/phantom_striker.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/system/battle_setup.h"

struct IndexedRecordTableOwnertext_003C1A40;
struct Battle270480Object4;
struct Battle3634B0Object4;
class Battle3634B0Object5;
extern float D_3E4ED0[];
extern u8 D_3E4EE0[];
extern u8 D_3E4EF0[];
extern u8 D_3E4F00[];
extern u8 D_3E4F10[];
extern u8 D_3E4F20[];
extern u8 D_3E4F30[];
extern u8 D_3E4F40[];
extern u8 D_3E4F50[];
extern float D_3E4F60[];
extern float D_3E4F80[];

struct Battle3634B0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0xE4];
    s32 unk600[1];
    u8 unk60c_old[0x14];
};

struct Battle3634B0Object3
{
    u8 unk00[0x78];
    Battle3634B0Object4* unk78[1];
};

struct Battle3634B0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x21C];
    Battle3634B0Object5* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle3634B0Object5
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

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within a radius of the enemy once.
 * @param enemy Enemy that acts.
 * @param hit_kind Kind of the hit.
 * @param action Action that the hit counts for.
 * @param margin Distance to add to the enemy's radius.
 */
void hit_actors_around_phantom_striker(void* enemy, s32 hit_kind, s32 action, float margin)
{
    float radius;
    Battle3634B0Object3* characters;
    s32 i;
    Battle3634B0Object4* actor;
    Battle3634B0Object5* node;
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A node_position;
    FieldVec4A unused_copy;
    Battle3634B0Object2* self = (Battle3634B0Object2*)enemy;
    radius = margin + self->unk520;
    BattleState* battle = g_battle;
    center = self->unk60;
    characters = (Battle3634B0Object3*)battle->app->characters;
    i = 0;

    while (i < 0xB)
    {
        actor = characters->unk78[i];

        if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0)
        {
            bool is_enabled = 1;

            if (self->unk600[i] == 0)
            {
                if (is_enabled && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    contact = actor->unk60;
                    subtract_xyz(&contact, &contact, &center);

                    float distance = vector_length(&contact);
                    distance -= radius + actor->unk520;

                    if (distance < 0.0f)
                    {
                        func_004EA000(&contact);
                        float actor_radius = actor->unk520;
                        contact.x *= actor_radius;
                        contact.y *= actor_radius;
                        contact.z *= actor_radius;
                        contact.w *= actor_radius;
                        unused_copy = contact;
                        node = actor->unk28c;

                        if (node->unk61 == 0)
                        {
                            node->func_slot60();
                        }

                        node_position.x = node->unk9c;
                        node_position.y = node->unkac;
                        node_position.z = node->unkbc;
                        node_position.w = 1.0f;
                        add_xyz(&contact, &contact, &node_position);
                        battle_apply_attack_hit(self, actor, &contact, hit_kind, action, 0, 0x100, 0, 0);
                        self->unk600[i]++;
                    }
                }

                goto block_11;
            }

            break;
        }

    block_11:
        i++;
    }
}

/** @brief Run skill 4: make an attack with a second hit window and a sequence of its own. */
void BattlePhantomStrikerActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4F50, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = &action_data->timings[1];
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)attack, 0x80, start_time, end_time);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
            void* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)attack2, (void*)battle_get_indexed_entry(&effect_records, 0x33), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle3638F0Object2
{
    u8 unk00[0x28];
    u8 unk28[8];
    u8 unk30[36];
    u16 unk54;
    u16 unk56;
};

struct Battle3638F0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle3638F0Object5
{
    u8 unk00[0x350];
    s32 unk350;
    u8 unk354[0x264];
    s32 unk5f0;
};

struct Battle3638F0Object6
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/**
 * @brief Run skill 3: make an attack, then more attacks at several places in front of the enemy one after another.
 */
void BattlePhantomStrikerActor::update_skill_3()
{
    FieldVec4A place;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        void* rotation = &this->rotation;
        void* position = &this->position.x;
        this->attack.object = (BattleGeneralAttack*)(void*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4F30, (s32)4,
                                                                                           (Battle27BF90Object7*)position, (Battle27BF90Object8*)rotation,
                                                                                           (s32)model, (Battle27BF90Object9*)&this->attack.slot, (float)0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        void* attack = this->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            Battle3638F0Object2* action_data = (Battle3638F0Object2*)this->action_data[action];
            Battle3638F0Object3* window_timing = (Battle3638F0Object3*)action_data->unk28;
            add_attack_window((Battle3C8390Object2*)attack, (s8)8, (float)(u32)window_timing->unk02, (float)(u32)window_timing->unk04);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
            void* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)attack2, (void*)battle_get_indexed_entry(&effect_records, (s32)50), (s32)0);
        }

        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= D_3E4F60[action_counter2]))
        {
            place.x = D_3E4F80[action_counter2];
            place.y = 0.0f;
            place.z = 480.0f;
            place.w = 0.0f;
            vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &place, &place);
            const FieldVec4A* own_position = (const FieldVec4A*)&this->position.x;
            place.x += own_position->x;
            place.y += own_position->y;
            place.z += own_position->z;
            place.w = own_position->w;
            Battle3638F0Object5* burst =
                (Battle3638F0Object5*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4F40, (s32)4, (Battle27BF90Object7*)&place,
                                                                      (Battle27BF90Object8*)0, (s32)0, (Battle27BF90Object9*)0, (float)0.0f);

            if (burst != 0)
            {
                Battle3638F0Object2* burst_action_data = (Battle3638F0Object2*)this->action_data[action];
                set_attack_windows_enabled((Battle3C8350Object*)burst, 0);
                burst->unk5f0 = 0;
                Battle3638F0Object6* burst_timing = (Battle3638F0Object6*)burst_action_data->unk30;
                add_attack_window((Battle3C8390Object2*)burst, (s8)4, (float)(u32)burst_timing->unk02, (float)(u32)burst_timing->unk04);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)burst, 0, burst_action_data->unk56);
                burst->unk350 = 0x477FFF00;
            }

            action_counter2++;

            if (D_3E4F60[action_counter2] == 0.0f)
            {
                action_step++;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 2: make an attack that follows a node and has a sequence of its own. */
void BattlePhantomStrikerActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4F20, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 0x31), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

class Battle363E00Object2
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

class Battle363E00Object3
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

struct Battle363E00Layer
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

struct Battle363E00Particles
{
    Battle363E00Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/** @brief Run skill 1: make a burst with rings and hit everyone around the enemy while the hit window is open. */
void BattlePhantomStrikerActor::update_skill_1()
{
    FieldVec4A burst_position;
    FieldVec4A burst_rotation;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
        {
            Battle363E00Object2* node = (Battle363E00Object2*)control_joint3;

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            burst_position.x = node->unk9c;
            burst_position.y = node->unkac;
            burst_position.z = node->unkbc;
            burst_position.w = 1.0f;
            clear_vector((LibVector4*)&burst_rotation);
            burst_rotation.w = 1.0f;
            void* effect = (void*)(s32)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E4EE0, (Battle27BD10Object4*)&burst_position,
                                                                 (Battle27BD10Object5*)&burst_rotation, 0, 0, 0.0f);

            if (effect != 0)
            {
                start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x30), 0);
            }

            Battle363E00Object3* body_node = (Battle363E00Object3*)body_joint;

            if (body_node != 0)
            {
                if (body_node->unk61 == 0)
                {
                    body_node->func_slot60();
                }

                FieldVec4A size;
                FieldVec4A end_size;
                FieldVec4A position;
                Battle363E00Particles particles;
                position.x = body_node->unk9c;
                position.y = body_node->unkac;
                position.z = body_node->unkbc;
                position.w = 1.0f;
                clear_vector((LibVector4*)&size);
                clear_vector((LibVector4*)&end_size);
                particles.layers[0].unk30 = -200.0f;
                particles.layers[0].unk34 = -120.0f;
                particles.layers[0].unk38 = 50.0f;
                particles.layers[0].unk3c = 0;
                particles.layers[0].color = 0xA0FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 2000.0f;
                particles.layers[1].unk30 = -200.0f;
                particles.layers[1].unk34 = -120.0f;
                particles.layers[1].unk38 = 0.0f;
                particles.layers[1].unk3c = 0;
                particles.layers[1].color = 0x10FFFFFF;
                particles.layers[0].size = size;
                particles.layers[0].end_size = end_size;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1500.0f;
                particles.layers[1].size = size;
                particles.layers[1].end_size = end_size;
                particles.position = position;
                particles.position.y = -25.0f;
                particles.unkb0 = 0x24;
                particles.unkb4 = -1;
                particles.unkb8 = 0;
                particles.unkbc = 0;
                (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 0, 0);
            }

            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing2->end_frame))
        {
            action_step++;
        }
        else
        {
            hit_actors_around_phantom_striker(this, 1, action, 300.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: make an attack with a sequence of its own. */
void BattlePhantomStrikerActor::update_special_attack_1()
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4F10, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

        void* attack = (void*)(s32)this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x2F), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle364290Object3
{
    u8 unk00[0x28];
    u8 unk28[10];
    u16 unk32;
    u16 unk34;
    u8 unk36[0x1E];
    u16 unk54;
    u16 unk56;
};

struct Battle364290Object4
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/**
 * @brief Run a normal attack. Attack 0 makes an attack with three hit windows, all others one with a sequence of its own.
 */
void BattlePhantomStrikerActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4EF0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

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

                Battle364290Object3* action_data = (Battle364290Object3*)this->action_data[action];
                Battle364290Object4* timing = (Battle364290Object4*)action_data->unk28;
                u16 start_frame = timing->unk02;
                float start_time = (float)(u32)start_frame;
                u16 end_frame = timing->unk04;
                float end_time = (float)(u32)end_frame;
                add_attack_window((Battle3C8390Object2*)target, 8, start_time, end_time);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
                Battle364290Object4* timing2 = (Battle364290Object4*)((u8*)action_data + 0x30);
                u16 start_frame2 = timing2->unk02;
                float start_time2 = (float)(u32)start_frame2;
                u16 end_frame2 = timing2->unk04;
                float end_time2 = (float)(u32)end_frame2;
                add_attack_window((Battle3C8390Object2*)this->attack.object, 0x10, start_time2, end_time2);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 2, action_data->unk56);
                BattleGeneralAttack* attack2 = this->attack.object;
                start_effect_sequencer(attack2, (void*)battle_get_indexed_entry(&effect_records, 0x2D), 0);
            }

            action_step++;
            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E4F00, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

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
                start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 0x2E), 0);
            }

            action_step++;
            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: after a hit the enemy may vanish for a few seconds. The attack fades.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattlePhantomStrikerActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xD)
    {
        flag54b = 1;
        flag54c = 1;
    }

    if (new_state == 6 && vanish_step == 0)
    {
        if (battle_random() % 100 < 10)
        {
            vanish_step = 1;
            hidden_time = 2.0f;
            hidden_time += battle_random_below(5.0f);
            hidden_time *= 60.0f;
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

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

struct Battle364780Object
{
    u8 unk00[0x2F0];
    s32 unk2f0;
    s32 unk2f4;
};

class Battle364780Object2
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

    virtual void func_slot50(s32 value0, float value1);
};

struct Battle364780Object3
{
    u8 unk00[0x3EC];
    float unk3ec;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Return a number without its sign.
 * @param value Number.
 * @return Its size.
 */
static inline float magnitude(float value)
{
    if (value >= 0.0f)
    {
        return value;
    }

    return -value;
}

/**
 * @brief Update the enemy: scroll its textures, run through its colors, and fade it out and in again when it vanishes. It cannot be hit while it is gone.
 */
void BattlePhantomStrikerActor::update()
{
    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && !(character_flags(record) & 0x2D))
        {
            for (s32 i = 0; i < 4; i++)
            {
                Battle364780Object* part = (Battle364780Object*)find_model_part(this, i + 0x100, 0);

                if (part != 0)
                {
                    s32 axis = i >> 1;
                    s32 scroll = texture_scroll[i];

                    if (axis == 0)
                    {
                        part->unk2f0 = scroll;
                    }
                    else
                    {
                        part->unk2f4 = scroll;
                    }

                    float new_scroll = texture_scroll[i] + g_frame_ticks * D_3E4ED0[axis];
                    texture_scroll[i] = new_scroll;

                    new_scroll = magnitude(new_scroll);

                    if (!(new_scroll < 64.0f))
                    {
                        texture_scroll[i] = 0.0f;
                    }
                }
            }

            Battle364780Object2* color_track = (Battle364780Object2*)this->color_track;

            if (color_track != 0)
            {
                FieldVec4A color;
                color_track->func_slot50((s32)&color, color_time);
                color.w = this->scale.w;
                battle_effect_body_set_color((Battle270810Object6*)this, &color);
                color_time += g_frame_ticks;

                if (!(color_time < 60.0f))
                {
                    color_time = 0.0f;
                }
            }

            if (vanish_step == 1)
            {
                opacity -= 0.04f * g_frame_ticks;

                if (opacity <= 0.1f)
                {
                    Battle364780Object3* shadow_part = (Battle364780Object3*)((LibScene*)model)->func_00473040((char*)D_3E6A38);

                    if (shadow_part != 0)
                    {
                        shadow_part->unk3ec = 0.0f;
                    }

                    opacity = 0.1f;
                    vanish_step = 2;
                }
            }
            else if (vanish_step == 3)
            {
                opacity += 0.04f * g_frame_ticks;

                if (!(opacity < 1.0f))
                {
                    Battle364780Object3* shadow_part2 = (Battle364780Object3*)((LibScene*)model)->func_00473040((char*)D_3E6A38);

                    if (shadow_part2 != 0)
                    {
                        shadow_part2->unk3ec = 60.0f;
                    }

                    opacity = 1.0f;
                    vanish_step = 0;
                }
            }

            FieldVec4A faded_color = this->scale;
            faded_color.w = opacity;
            battle_effect_body_set_color((Battle270810Object6*)this, &faded_color);

            if (opacity != 1.0f)
            {
                set_model_render_mode((Battle270480Object4*)this, 2);
            }
            else
            {
                set_model_render_mode((Battle270480Object4*)this, 0);
            }

            if (vanish_step != 0)
            {
                if (invincibility_timer < 10.0f)
                {
                    invincibility_timer = 10.0f;
                }

                if (vanish_step == 2)
                {
                    hidden_time -= g_frame_ticks;

                    if (hidden_time <= 0.0f)
                    {
                        vanish_step = 3;
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

class Battle364B30Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18(s32 value0);

    virtual void func_slot1C();

    virtual void func_slot20(void* value0, s32 value1, s32 value2, float value3);
};

/** @brief Pick the variant from the character id. Variant 4 gets a track of changing colors. */
void BattlePhantomStrikerActor::on_model_created()
{
    FieldVec4A color;
    FieldVec4A color2;
    FieldVec4A color3;
    FieldVec4A color4;
    FieldVec4A color5;
    FieldVec4A color6;
    FieldVec4A color7;

    switch (record->character_id)
    {
    case 0x59:
        variant = 0;
        break;
    case 0x1EE:
        variant = 1;
        break;
    case 0x1EF:
        variant = 2;
        break;
    case 0x1F0:
        variant = 3;
        break;
    case 0x1F1:
        variant = 4;
        color_track = (Battle364B30Object*)func_00367820(D_1B6694);
        ((Battle364B30Object*)color_track)->func_slot0C(7);
        ((Battle364B30Object*)color_track)->func_slot18(0);
        color.x = 1.5f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color, 0, 0, 0.0f);
        color2.x = 1.5f;
        color2.y = 1.5f;
        color2.z = 1.0f;
        color2.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color2, 0, 0, 7.0f);
        color3.x = 1.0f;
        color3.y = 1.5f;
        color3.z = 1.0f;
        color3.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color3, 0, 0, 24.0f);
        color4.x = 1.0f;
        color4.y = 1.5f;
        color4.z = 1.5f;
        color4.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color4, 0, 0, 31.0f);
        color5.x = 1.0f;
        color5.y = 1.0f;
        color5.z = 1.5f;
        color5.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color5, 0, 0, 42.0f);
        color6.x = 1.5f;
        color6.y = 1.0f;
        color6.z = 1.5f;
        color6.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color6, 0, 0, 52.0f);
        color7.x = 1.5f;
        color7.y = 1.0f;
        color7.z = 1.0f;
        color7.w = 1.0f;
        ((Battle364B30Object*)color_track)->func_slot20(&color7, 0, 0, 60.0f);
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
    texture_scroll[0] = 0.0f;
    texture_scroll[1] = 0.0f;
    vanish_step = 0;
    opacity = 1.0f;
    color_time = 0.0f;
}

class Battle364DD0Object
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
};

/** @brief Give the track of colors back and destroy the enemy. */
BattlePhantomStrikerActor::~BattlePhantomStrikerActor()
{
    Battle364DD0Object* track = (Battle364DD0Object*)color_track;

    if (track != 0)
    {
        track->func_slot58();
        color_track = 0;
    }
}
