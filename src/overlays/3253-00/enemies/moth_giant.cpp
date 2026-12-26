#include "overlays/3253-00/enemies/moth_giant.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"

class BattleActor;
class BattleEffect;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

class Battle32B480Object;
struct Battle32B8B0Object2;
struct Battle32BC30Object12;
struct BattleEmitterNode;
struct Battle32BC30Object4;
class Battle32BC30Object5;
struct Battle32BC30Object7;

extern u8 D_3E6260[];
extern u8 D_3E6270[];
extern u8 D_3E6280[];

void func_004CFDE0(void* object0, void* object1);

struct Battle32B480Object4
{
    u8 unk00[0x90];
    u8 unk90[388];

    u8* get_unk90()
    {
        return unk90;
    }

    Battle32B480Object* unk214;
    u8 unk218[0x970];
    BattleActor* unkb88;
};

class Battle32B480Object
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

struct Battle32B480Matrix
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

class Battle32B480Object3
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

    virtual void func_slot70(void* value0, s32 value1);

    u8 unk04[0x6C];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[32];
    FieldVec4A unkf0;
    u8 unk100[0xD6];
    s8 unk1e2;
    u8 unk1e3[0xC1];
    float unk2a8;
    u8 unk2ac[0xD];
    s8 unk2b9;
};

struct Battle32B480Object6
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

/**
 * @brief Move a position down the height of an actor.
 * @param position Position to change.
 * @param actor Actor whose height is used.
 * @param scale Part of the height.
 */
static inline void lower(FieldVec4A* position, const BattleActor* actor, float scale)
{
    float height = actor->height;
    position->y -= scale * height;
}

/**
 * @brief Shoot forward, turned by an angle.
 * @param self Enemy.
 * @param yaw_offset Angle to the side in radians.
 * @param hit_value Value handed to the flight.
 * TODO: My guess is that hit_value is the reach or the speed of the shot.
 */
void shoot_moth_giant_flight(Battle32B480Object4* self, float yaw_offset, float hit_value)
{
    FieldVec4A joint_position;
    FieldVec4A forward;
    FieldVec4A delta;
    FieldVec4A angle;
    Battle32B480Matrix rotation_matrix;
    Battle32B480Object6 trail_settings;
    FieldVec4A angles;
    FieldVec4A scale_value;

    Battle32B480Object* look_joint = self->unk214;

    if (look_joint == 0)
    {
        func_115C20(297, D_3E7578, 0x18A89, 0, 0, 0, 0);
    }

    if (look_joint->unk61 == 0)
    {
        look_joint->func_slot60();
    }

    joint_position.x = look_joint->unk9c;
    joint_position.y = look_joint->unkac;
    joint_position.z = look_joint->unkbc;
    joint_position.w = 1.0f;
    subtract_xyz(&delta, &self->unkb88->position, &joint_position);
    lower(&delta, self->unkb88, 0.5f);
    float angle2 = func_00133158(delta.x, delta.z);
    float x = delta.x;
    float z = delta.z;
    func_004E6CF0(-angle2, &angle);
    delta.x = x * angle.z + z * angle.w;
    delta.z = x * -angle.w + z * angle.z;
    float pitch = func_00133158(delta.y, delta.z);

    if (!(pitch < 0.5235988f))
    {
        pitch = 0.5235988f;
    }

    func_004CDA40(&angles, self->get_unk90());
    forward.x = -pitch;
    forward.y = yaw_offset + angles.y;
    forward.z = 0.0f;
    func_004CFDE0(&rotation_matrix, &forward);
    clear_vector((LibVector4*)&forward);
    forward.z = 1.0f;
    vu0_dot_matrix_rows(&rotation_matrix, &forward, &forward);
    Battle32B480Object3* flight = (Battle32B480Object3*)battle_enemy_create_flight_model(
        (Battle27B870Object5*)self, (Battle27B870Object6*)D_3E6260, hit_value, (Battle27B870Object7*)&joint_position, (Battle27B870Object8*)self->get_unk90(),
        (Battle27B870Object9*)D_3E6280, 0);

    if (flight != 0)
    {
        flight->unkf0 = forward;
        flight->unk1e2 = 0;
        flight->unk2a8 = 30.0f;
        flight->unk2b9 = 1;
        set_hit_flash((Battle3B4160Object*)flight->unkd0, 7, 0);
        trail_settings.unk0c = 96.0f;
        trail_settings.unk1c = 0;
        trail_settings.unk20 = 8.0f;
        trail_settings.unk00 = 128.0f;
        trail_settings.unk24 = 6.0f;
        trail_settings.unk04 = 128.0f;
        trail_settings.unk08 = 128.0f;
        trail_settings.unk10 = 128.0f;
        trail_settings.unk14 = 128.0f;
        trail_settings.unk18 = 128.0f;
        trail_settings.unk28 = 2;
        trail_settings.unk30 = 1;
        trail_settings.unk2c = 2;
        flight->func_slot70(&trail_settings, 0x43000000);
        scale_value.x = 2.0f;
        scale_value.y = 2.0f;
        scale_value.z = 2.0f;
        scale_value.w = 2.0f;
        FieldVec4A* flight_scale = &scale_value;
        flight->unk70 = *flight_scale;
    }
}

/** @brief Run skill 1: play the effect whose particles hurt. */
void BattleMothGiantActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        skill_effect.object =
            ((BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6270, 0, 0, (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f));

        BattleEffect* effect = skill_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            emitter_nodes[2] = (BattleEmitterNode*)((LibScene*)effect->model)->func_00473040((char*)D_3E6A38);
        }

        resident_sound_play_at(g_sound, 0x20D, sound_emitter, 0, 0, 0x7F, 0);
        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            emitter_nodes[2] = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle32B8B0Object4
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x190];
    u8 unk1f0[0x37A];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x67E];
    Battle32B8B0Object2* unkbf8[1];
};

struct Battle32B8B0Object2
{
    u8 unk00[0x10];
    u8 unk10;
    u8 unk11[0xF];
    Battle328270Entry unk20[6];
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle32B8B0Object2* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run the attacks: two shots, or a fan of shots. */
void BattleMothGiantActor::update_attack()
{
    Battle32B8B0Object4* self = (Battle32B8B0Object4*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    Battle32B8B0Object2* timing = self->unkbf8[self->unk561];
    float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);
    u8 action = self->unk561;

    if (action == 0)
    {
        u8 step = self->unk570;

        switch (step)
        {
        case 0:
        case 1:
            Battle328270Entry* entry = get_entry(timing, step);

            if (!(frame < (float)(u32)entry->unk02))
            {
                self->unk570++;
                shoot_moth_giant_flight((Battle32B480Object4*)self, 0.0f, 700.0f);
                resident_sound_play_at(g_sound, 472, self->unk58, 0, 0, 90, 0x1B58);
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (self->unk570)
        {
        case 0:
            Battle328270Entry* entry2 = timing->unk20;

            if (!(frame < (float)(u32)entry2->unk02))
            {
                float shot_angle = 0.0f;
                self->unk570++;
                s32 count = timing->unk10;

                for (s32 i = 0; i < count; i++)
                {
                    if (i % 2 != 0)
                    {
                        shot_angle += 0.017453292f * (float)(u32)entry2->unk4;
                        shoot_moth_giant_flight((Battle32B480Object4*)self, shot_angle, 700.0f);
                    }
                    else
                    {
                        shoot_moth_giant_flight((Battle32B480Object4*)self, -shot_angle, 700.0f);
                    }
                }

                resident_sound_play_at(g_sound, 472, self->unk58, 0, 0, 90, 0x1B58);
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/**
 * @brief Fade out the effect of the skill.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleMothGiantActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        BattleEffect* target = skill_effect.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            skill_effect.object = 0;
            emitter_nodes[2] = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

struct BattleEmitterNode
{
    u8 unk00[0x3E4];
    Battle32BC30Object4* unk3e4;
};

struct Battle32BC30Object4
{
    u8 unk00[0xA80];
    Battle32BC30Object5* unka80;
};

class Battle32BC30Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C(s32 value0);

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual s32 func_slot30();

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

    virtual s32 func_slotC0();

    u8 unk04[0x5C];
    u8 unk60[1];
};

struct Battle32BC30Object12
{
    u64 unk00[1];
};

struct Battle32BC30Object6
{
    s32 unk00;
    u8 unk04[0x4];
    Battle32BC30Object12* unk08;

    /**
     * @brief Tell whether a bit is set.
     * @param index Bit to test.
     * @return Whether the bit is set.
     */
    u8 is_set(u32 index) const
    {
        u32 word = index >> 6;
        u32 bit = index & 0x3F;

        return (unk08->unk00[word] >> bit) & 1;
    }

    /**
     * @brief Clear a bit.
     * @param index Bit to clear.
     */
    void clear(u32 index)
    {
        unk08->unk00[index >> 6] &= ~((u64)1 << (index & 0x3F));
    }
};

struct Battle32BC30Object7
{
    u8 unk00[0x78];
    BattleActor* unk78[11];
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Let the particles of the emitters hit the opponents they touch.
 *
 * Each opponent can be hit again only after 30 ticks.
 */
void BattleMothGiantActor::update()
{
    if (flag546 != 0)
    {
        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 8 && g_battle->status->phase == 4)
        {
            for (s32 i = 0; i < 3; i++)
            {
                BattleEmitterNode* emitter_node = emitter_nodes[i];

                // TODO: My guess is that a debug check stood behind one of the two tests.
                if (emitter_node != 0 && emitter_node != 0)
                {
                    Battle32BC30Object5* particle_emitter = emitter_node->unk3e4->unka80;
                    Battle32BC30Object6* particles = (Battle32BC30Object6*)particle_emitter->func_slot30();

                    if (particles != 0)
                    {
                        s32 particle_count = particles->unk00;
                        Battle32BC30Object7* characters = (Battle32BC30Object7*)g_battle->app->characters;

                        for (s32 j = 0; j < 11; j++)
                        {
                            BattleActor* member = characters->unk78[j];

                            if (member != 0 && member->is_enemy == 0)
                            {
                                if (hit_delays[j] <= 0.0f)
                                {
                                    if (!battle_actor_is_down(member) && !is_out_of_battle((const BattleObjectB84*)member))
                                    {
                                        for (s32 k = 0; k < particle_count; k++)
                                        {
                                            if (particles->is_set(k))
                                            {
                                                FieldVec4A hit_position;
                                                vu0_apply_matrix(particle_emitter->unk60, (void*)(particle_emitter->func_slot1C(k) + 0x10), &hit_position);

                                                if (battle_point_near_actor((Battle3ACC50Object*)&hit_position, (Battle3ACC50Object2*)member, 1.0f))
                                                {
                                                    s32 attack_action = 5;

                                                    if (state == 0xC && action == 0x12)
                                                    {
                                                        attack_action = action;
                                                    }

                                                    unk541_bits.ignores_gravity = 1;
                                                    hit_sound = action_data[attack_action]->hit_sound;
                                                    battle_apply_attack_hit(this, member, &hit_position, 1, attack_action, 0, 0x100, 0, 0);
                                                    unk541_bits.ignores_gravity = 0;
                                                    particles->clear(k);
                                                    hit_delays[j] = 30.0f;
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                                else
                                {
                                    hit_delays[j] -= g_frame_ticks;
                                }
                            }
                        }
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character number and find the two emitters. */
void BattleMothGiantActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0xB:
        variant = 0;
        break;
    case 0x8E:
        variant = 1;
        break;
    case 0x8F:
        variant = 2;
        break;
    case 0x90:
        variant = 3;
        break;
    case 0x91:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
    emitter_nodes[0] = (BattleEmitterNode*)((LibScene*)model)->func_00473040((char*)D_3E6A38);
    emitter_nodes[1] = (BattleEmitterNode*)((LibScene*)model)->func_00473040((char*)D_3E7458);
    emitter_nodes[2] = 0;
}
