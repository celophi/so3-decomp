#include "overlays/3454-00/enemies/demonic_hound.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle353700Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0xDC];
    s32 unk600[1];
};

struct Battle353700Object3
{
    u8 unk00[0x78];
    Battle353700Object4* unk78[1];
};

struct Battle353700Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x21C];
    Battle353700Object5* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle353700Object5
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
 * @brief Hit every character within a radius of the hound once.
 * @param hound Enemy that acts.
 * @param hit_kind Kind of the hit.
 * @param action Action that the hit counts for.
 * @param margin Distance to add to the hound's radius.
 */
void hit_actors_around_demonic_hound(void* hound, s32 hit_kind, s32 action, float margin)
{
    float radius;
    Battle353700Object3* characters;
    s32 i;
    Battle353700Object4* actor;
    Battle353700Object5* node;
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A node_position;
    FieldVec4A unused_copy;
    Battle353700Object2* self = (Battle353700Object2*)hound;
    radius = margin + self->unk520;
    BattleState* battle = g_battle;
    center = self->unk60;
    characters = (Battle353700Object3*)battle->app->characters;
    i = 0;

    while (i < 0xB)
    {
        actor = characters->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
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
                        func_004CF5E0(&contact);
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

/** @brief Run skill 4: make a burst at the mouth and hit everyone around the hound while the hit window is open. */
void BattleDemonicHoundActor::update_skill_4()
{
    FieldVec4A position;

    if (g_battle->status->phase >= 5)
    {
        effect.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            LibTransform* node = (LibTransform*)control_joint3;

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            position.x = node->transform.m[0][3];
            position.y = node->transform.m[1][3];
            position.z = node->transform.m[2][3];
            position.w = 1.0f;
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1828, (Battle27BD10Object4*)&position, 0, 0,
                                                                     (Battle27BD10Object6*)&effect.slot, 1.0f);
            resident_sound_play_at(g_sound, 0x220, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            effect.object = 0;
            action_step++;
        }
        else
        {
            hit_actors_around_demonic_hound(this, 1, action, 100.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle264D50Object2;
struct Battle354320Object;
struct Battle354320Object3;
struct Battle354320Object5;
struct Battle354430Object;
struct Battle354590Object2;

extern u8 D_3E1840[];
extern u8 D_3E1850[];

struct Battle353B80Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDemonicHoundActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 3: breathe on the characters while the hit window is open. */
void BattleDemonicHoundActor::update_skill_3()
{
    Battle353B80Object5 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            BattleIndexedData* records = &effect_records;
            action_step++;
            s32 node = (s32)control_joint3;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x1C), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x13);
            settings.unk124 = this;
            settings.unk128 = 1;
            settings.unk12c = action;
            this->breath = battle_create_breath(this, &settings, node, 1, 1, 300.0f);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x1D));
            }
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            action_step++;
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 2: make an attack that follows a node, with a sound for each of its two swings. */
void BattleDemonicHoundActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1850, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3870);
        }

        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 32.0f))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 80.0f))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: make an attack that follows a node, with a sound when the hit window opens. */
void BattleDemonicHoundActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1840, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3870);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: stop the breath and let the effect and the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleDemonicHoundActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleBreathObject* breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleDemonicHoundActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x17:
        variant = 0;
        break;
    case 210:
        variant = 1;
        break;
    case 0xD3:
        variant = 2;
        break;
    case 0xD4:
        variant = 3;
        break;
    case 0xD5:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
