#include "overlays/3454-00/enemies/brass_dragon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/enemies/earth_dragon.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Start a skill. Variant 4 has no skills.
 * @param action Action of the skill, 18 is skill 1.
 * @param opponent Target, or null to pick one.
 */
void BattleBrassDragonActor::start_skill(s32 action, s32 opponent)
{
    if (variant != 4)
    {
        start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
    }
}

class BattleActor;
struct BattleIndexedData;

class BattleEarthDragonActor;
class BattleEnemyActor;
struct BattlePartSet;

struct Battle35B4B0Object2;
struct Battle35B4B0Object3;
struct Battle35B4B0Object6;
struct Battle35B6D0Object7;
struct Battle35BA00Object2;
struct Battle35BA00Object3;
struct Battle35C220Object4;

extern u8 D_3E16B0[];

float func_004CCBE0(void* object0, void* object1);

struct Battle35B4B0Object5
{
    FieldVec4A unk00;
};

struct Battle35B4B0Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x696];
    Battle35B4B0Object6* unkbf8[2285];
    float unk2fac[1];
};

struct Battle35B4B0Object6
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle35B4B0Object2
{
    u8 unk00[0x78];
    Battle35B4B0Object3* unk78[1];
};

struct Battle35B4B0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_brass_dragon(Battle35B4B0Object4* self, Battle35B4B0Object5* position, float radius)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A actor_center;
    center = position->unk00;
    float hit_interval = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_interval == 0.0f)
    {
        hit_interval = 3.4028235e38f;
    }

    Battle35B4B0Object2* characters = (Battle35B4B0Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle35B4B0Object3* actor = characters->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            float time_left = self->unk2fac[i];

            if (time_left <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)actor, radius))
                {
                    actor_center = actor->unk60;
                    actor_center.y -= 0.5f * actor->get_unk698();
                    contact = actor_center;
                    contact.x = center.x - contact.x;
                    contact.y = center.y - contact.y;
                    contact.z = center.z - contact.z;
                    contact.w = center.w;
                    func_004CF5E0(&contact);
                    vu0_scale_and_add_xyz(&contact, &contact, &actor_center, actor->unk520);
                    battle_apply_attack_hit(self, actor, &contact, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fac[i] = hit_interval;
                }
            }
            else
            {
                self->unk2fac[i] = time_left - D_1B6688;
            }
        }

        i++;
    }
}

class Battle35B6D0Object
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
    Battle35B6D0Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x94];
    s32 unk334;
    BattleBrassDragonActor* unk338;
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

struct Battle35B6D0Object2Base
{
    u8 unk00[0x18];
};

class Battle35B6D0Object2 : public Battle35B6D0Object2Base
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

struct Battle35B6D0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle35B6D0Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle35B6D0Object4
{
    FieldVec4A unk00;
};

struct Battle35B6D0Object5
{
    FieldVec4A unk00;
};

struct Battle35B6D0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle35B6D0Object* unk0c;
};

/**
 * @brief Create an effect for the dragon and place it.
 * @param self Enemy that acts.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
void* create_brass_dragon_effect(BattleBrassDragonActor* self, Battle35B6D0Object3* records, Battle35B6D0Object4* position, Battle35B6D0Object5* rotation,
                                 s32 parent, Battle35B6D0Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    Battle35B6D0Object* effect;
    s32 slot;
    s32 pool;
    bool has_time_limit;
    s32 animation_index;
    void* records_table;
    s32 animation_data;
    void* effects;
    effect = (Battle35B6D0Object*)operator new(0x460, 0);

    if (effect != 0)
    {
        effect = (Battle35B6D0Object*)func_003B3430(effect);
    }

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->unk334 = (s32)self->target;
        effect->unk338 = self;
        ((Battle35B6D0Object2*)&effect->unk290)->func_slot2C();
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
        animation_data = animation_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index) : 0;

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

/** @brief Run skill 2: play one of three idle motions. */
void BattleBrassDragonActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(resident_random_below(3) + 0xC, 0.0f, 0, 0);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

struct Battle35BA00Object9
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2279];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle35BA00Object2* unk2fa0;
    u8 unk2fa4[0x8];
    u8 unk2fac[1];
};

struct Battle35BA00Object2
{
    u8 unk00[0x290];
    u8 unk290[176];
    Battle35BA00Object3* unk340;
};

struct Battle35BA00Object3
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

struct Battle35BA00Object4
{
    u8 unk00[0xB0];
    s32 unkb0;
};

struct Battle35BA00Object5
{
    u8 unk00[0x2];
    u16 unk02;
};

class Battle35BA00Object6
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
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    s32 unk950;
    float unk954;
    float unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    s8 unk962;
    s8 unk963;
};

struct Battle35BA00Object7
{
    u8 unk00[0x4];
    u16 unk04;
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Run skill 1: surround the dragon with an effect and a glow, and hit everyone near it while the hit window is open.
 */
void BattleBrassDragonActor::update_skill_1()
{
    bool is_added;
    Battle35BA00Object5* timing;
    Battle35BA00Object7* timing2;
    FieldVec4A front;
    FieldVec4A direction;
    FieldVec4A glow_position;
    FieldVec4A center;
    Battle35BA00Object9* self = (Battle35BA00Object9*)this;

    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        Battle35BA00Object2* aura = self->unk2fa0;

        if (is_other_object(aura, 0) != 0)
        {
            Battle35BA00Object3* sequencer = aura->unk340;

            if (sequencer != 0)
            {
                sequencer->unk1fb = 1;
            }

            Battle35BA00Object4* aura_part = (Battle35BA00Object4*)self->unk2fa0->unk290;
            void* part_sequencer = (void*)aura_part->unkb0;

            if (part_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, part_sequencer, 20);
                aura_part->unkb0 = 0;
            }

            self->unk2fa0 = 0;
        }
    }

    switch (self->unk570)
    {
    case 0:
        timing = (Battle35BA00Object5*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            self->unk570++;
            memset(self->unk2fac, 0, 0x2C);
            func_004CCBE0(self->unk90, &direction);
            vu0_move_along_xyz(&front, &self->unk60, &direction, 150.0f);
            front.y -= 200.0f;
            create_brass_dragon_effect((BattleBrassDragonActor*)self, (Battle35B6D0Object3*)D_3E16B0, (Battle35B6D0Object4*)&front, 0, self->unk50,
                                       (Battle35B6D0Object6*)&self->unk2f94, 0.0f);
            Battle35BA00Object6* new_glow = (Battle35BA00Object6*)func_00100AC0(0x970, 0);

            if (new_glow != 0)
            {
                new_glow = (Battle35BA00Object6*)func_0039AFD0((Battle39AFD0Object*)new_glow);
            }

            Battle35BA00Object6* glow = new_glow;

            if (glow != 0)
            {
                glow_position = self->unk60;
                glow_position.y -= 150.0f;
                glow->func_slot20(&glow_position);
                glow->unk938 = 1;
                glow->unk958 = 80.0f;
                glow->unk95c = 0x28706080;
                glow->unk960 = 0x18;
                glow->unk961 = 10;
                glow->unk962 = 10;
                is_added = 0;

                if (glow->func_slot108() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), glow, 0, 2);

                    if (slot >= 0)
                    {
                        glow->unk963 = 1;
                        glow->unk950 = 0x3D4CCCCD;
                        glow->unk954 = 0.25f;
                        is_added = 1;
                        glow->unk820 = 2;
                        glow->unk824 = slot;
                    }
                }

                if (!is_added)
                {
                    glow->func_slot10();
                    func_00121FE0(0);
                }
            }
        }

        break;
    case 1:
        center = self->unk60;
        center.y -= 150.0f;
        hit_actors_near_brass_dragon((Battle35B4B0Object4*)self, (Battle35B4B0Object5*)&center, 350.0f);
        timing2 = (Battle35BA00Object7*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk04))
        {
            self->unk570++;

            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle35BA00Object2* aura2 = self->unk2fa0;

            if (is_other_object(aura2, 0) != 0)
            {
                Battle35BA00Object3* sequencer2 = aura2->unk340;

                if (sequencer2 != 0)
                {
                    sequencer2->unk1fb = 1;
                }

                Battle35BA00Object4* aura_part2 = (Battle35BA00Object4*)self->unk2fa0->unk290;
                void* part_sequencer2 = (void*)aura_part2->unkb0;

                if (part_sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, part_sequencer2, 20);
                    aura_part2->unkb0 = 0;
                }

                self->unk2fa0 = 0;
            }
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleBrassDragonActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 6)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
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

class Battle35BF10Object2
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
};

struct Battle35BF10Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleBrassDragonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run a normal attack. For attack 0 the dragon breathes with two breaths at once. */
void BattleBrassDragonActor::update_attack()
{
    Battle35BF10Object6 settings;

    if (action == 0 && variant != 4)
    {
        if (g_battle->status->phase >= 5)
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            Battle35BF10Object2* second_breath = this->second_breath;

            if (second_breath != 0)
            {
                second_breath->func_slot28();
                this->second_breath = 0;
            }

            action_step = 100;
        }

        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                BattleIndexedData* records = &effect_records;
                s32 i = 0;
                action_step++;
                s32 node = (s32)control_joint3;
                BattleBrassDragonActor* breath_slot = this;

                do
                {
                    memcpy(&settings, (void*)battle_get_indexed_entry(records, i + 0x17), 0x160);

                    if (i == 0)
                    {
                        settings.unkb8 = battle_get_indexed_entry(records, 20);
                        settings.unk124 = this;
                        settings.unk128 = 1;
                        settings.unk12c = 0;
                    }
                    else
                    {
                        settings.unkb8 = get_effect_texture(g_battle->app->clut_changer);
                    }

                    breath_slot->breath = battle_create_breath(this, &settings, node, 2, 1, 300.0f);
                    i++;
                    breath_slot = (BattleBrassDragonActor*)((u8*)breath_slot + 4);
                } while (i < 2);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x1B));
                }
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
            {
                action_step++;
                BattleBreathObject* breath2 = this->breath;

                if (breath2 != 0)
                {
                    breath2->stop();
                    this->breath = 0;
                }

                Battle35BF10Object2* second_breath2 = this->second_breath;

                if (second_breath2 != 0)
                {
                    second_breath2->func_slot28();
                    this->second_breath = 0;
                }
            }

            break;
        default:
            if (battle_part_is_finished(&part_set))
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle35C220Object3
{
    u8 unk00[0x290];
    u8 unk290[176];
    Battle35C220Object4* unk340;
    u8 unk344[0x1C];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle35C220Object4
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

struct Battle35C220Object5
{
    u8 unk00[0xB0];
    s32 unkb0;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: stop the breaths and the aura, and plan an idle skill when HP is below 50 percent.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleBrassDragonActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state = previous_state;

    if (old_state == 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        Battle35BF10Object2* second_breath = this->second_breath;

        if (second_breath != 0)
        {
            second_breath->func_slot28();
            this->second_breath = 0;
        }
    }
    else if (old_state == 0xC)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, aura_pool, aura_slot, aura_serial) == 0)
        {
            aura_slot = -1;
            aura_serial = -1;
            aura_pool = -1;
            this->aura = 0;
        }

        Battle35C220Object3* aura = this->aura;

        if (is_other_object(aura, 0) != 0)
        {
            Battle35C220Object4* sequencer = aura->unk340;

            if (sequencer != 0)
            {
                sequencer->unk1fb = 1;
            }

            Battle35C220Object5* aura_part = (Battle35C220Object5*)(this->aura)->unk290;
            void* part_sequencer = (void*)aura_part->unkb0;

            if (part_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, part_sequencer, 20);
                aura_part->unkb0 = 0;
            }

            Battle35C220Object3* fading_aura = this->aura;
            fading_aura->unk3a9 = 1;
            fading_aura->unk360 = 0x3D124925;
            this->aura = 0;
        }
    }

    if (variant != 4)
    {
        if ((float)character_hp(record) / (float)character_max_hp(record) < 0.5f && idle_skill_delay <= 0.0f && resident_random_fraction() < 0.2f)
        {
            wants_idle_skill = 1;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

/** @brief Update the dragon and start the planned idle skill. */
void BattleBrassDragonActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase < 9 && variant != 4)
            {
                if (phase == 4 && wants_idle_skill != 0 && state == 0)
                {
                    wants_idle_skill = 0;
                    idle_skill_delay = 600.0f;
                    battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                    set_action(0x13);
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
void BattleBrassDragonActor::on_model_created()
{
    switch (record->character_id)
    {
    case 3:
        variant = 0;
        break;
    case 110:
        variant = 1;
        break;
    case 0x6F:
        variant = 2;
        break;
    case 0x70:
        variant = 3;
        break;
    case 0x71:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
