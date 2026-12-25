#include "overlays/3454-00/enemies/harpy.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle366010Object4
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

/** @brief Run skill 5: loop the motion one to three times and make an attack on the ground in each pass. */
void BattleHarpyActor::update_skill_5()
{
    float marker;
    FieldVec4A ground_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            loop_motion_section(this, resident_random_below(3) + 1, 1, 1, 0);
        }

        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        float start_time = (float)(u32)timing->start_frame;

        if (!(frame < start_time))
        {
            float start_time2 = (float)(u32)timing->start_frame;

            if (action_value < start_time2)
            {
                ground_position = position;
                ground_position.y = ((Battle366010Object4*)g_battle->app->stage_holder->stage)->func_slot38(&ground_position, 0);
                BattleGeneralAttack* attack = (BattleGeneralAttack*)battle_enemy_create_attack(
                    this, (Battle27BF90Object6*)D_3E1370, 4, (Battle27BF90Object7*)&ground_position, (Battle27BF90Object8*)&rotation, (s32)model, 0, 40.0f);

                if (attack != 0)
                {
                    resident_sound_play_at(g_sound, 0x1FA, attack->sound_emitter, 0, 0, 0x7F, 0);
                }
            }
        }

        action_value = frame;

        if (is_section_loop_done != 0)
        {
            action_step++;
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

struct Battle366230Object13;
struct Battle366230Object14;
struct Battle366230Object5;
class Battle366230Object6;
struct Battle366230Object9;
struct Battle366720Object;
struct Battle366720Object6;
struct Battle366AA0Object6;
struct Battle366E20Object4;
class Battle3670C0Object3;
class Battle367810Object;

extern s32 D_1B6670;
extern u8 D_3E1350[];
extern u8 D_3E1360[];
extern u8 D_3E3F10[];

s32 func_003743A0(s32 value0);

class Battle366230Object2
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
};

struct Battle366230Object13
{
    u8 unk00[0x208];
    Battle366230Object2* unk208;
};

struct Battle366230Object4
{
    u8 unk00[0x3E4];
    Battle366230Object5* unk3e4;
};

struct Battle366230Object5
{
    u8 unk00[0xA80];
    Battle366230Object6* unka80;
};

class Battle366230Object6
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

struct Battle366230Object8
{
    s32 unk00;
    u8 unk04[0x4];
    Battle366230Object14* unk08;
};

struct Battle366230Object9
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle366230Object14
{
    u64 unk00[1];
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Return whether a particle slot is in use.
 * @param mask Slots of the particles.
 * @param index Slot to test.
 * @return True if it is.
 */
static inline bool has_slot(const Battle366230Object8* mask, u32 index)
{
    u32 word = index >> 6;
    u32 bit = index & 63;
    return (mask->unk08->unk00[word] >> bit) & 1;
}

/**
 * @brief Run skill 4: create a particle effect at a node and hit every character that a particle touches. The particle is used up.
 */
void BattleHarpyActor::update_skill_4()
{
    FieldVec4A particle_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        Battle366230Object2* node = (Battle366230Object2*)func_00473390(model, D_3E3F10);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        particle_effect.object = (BattleModelEffect*)create_enemy_effect(this, 0x17, 0, 0, 0, 0, (Battle27C2A0Object7*)&particle_effect.slot);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, particle_effect.pool, particle_effect.slot, particle_effect.serial) == 0)
        {
            particle_effect.slot = -1;
            particle_effect.serial = -1;
            particle_effect.pool = -1;
            particle_effect.object = 0;
        }

        BattleModelEffect* effect = particle_effect.object;

        if (is_other_object(effect, 0) != 0)
        {
            effect->waits_for_particles = 1;
            ((Battle366230Object13*)particle_effect.object->sound_emitter)->unk208 = node;
            particle_emitter = (Battle366230Object4*)func_00473040(particle_effect.object->model, D_3E2F58);
        }

        battle_enemy_play_voice(this, 0x164C);
        memset(hit_delays, 0, 0x2C);
        action_step++;
        break;
    case 1:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, particle_effect.pool, particle_effect.slot, particle_effect.serial) == 0)
        {
            particle_effect.slot = -1;
            particle_effect.serial = -1;
            particle_effect.pool = -1;
            particle_effect.object = 0;
        }

        if (is_other_object(particle_effect.object, 0) != 0)
        {
            Battle366230Object4* renderable = particle_emitter;

            if (renderable != 0 && renderable != 0)
            {
                Battle366230Object5* emitter = renderable->unk3e4;

                if (emitter != 0)
                {
                    Battle366230Object6* particles = emitter->unka80;

                    if (particles != 0 && particles->func_slotC0() != 0)
                    {
                        BattleActionData* action_data = this->action_data[action];
                        Battle366230Object8* particle_slots = (Battle366230Object8*)particles->func_slot30();

                        if (particle_slots != 0)
                        {
                            s32 slot_count = particle_slots->unk00;
                            Battle366230Object9* characters = (Battle366230Object9*)g_battle->app->characters;
                            void* actor;
                            s32 i = 0;

                            while (i < 0xB)
                            {
                                actor = (void*)characters->unk78[i];

                                if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
                                {
                                    float time_left = hit_delays[i];

                                    if (time_left <= 0.0f)
                                    {
                                        if (battle_actor_is_down((BattleActor*)actor) == 0)
                                        {
                                            if (is_out_of_battle((const BattleObjectB84*)actor) == 0)
                                            {
                                                s32 slot = 0;

                                                while (slot < slot_count)
                                                {
                                                    if (has_slot(particle_slots, slot) &&
                                                        (vu0_apply_matrix(particles->unk60, (void*)(particles->func_slot1C(slot) + 0x10), &particle_position),
                                                         battle_point_near_actor((Battle3ACC50Object*)&particle_position, (Battle3ACC50Object2*)actor, 1.0f)))
                                                    {
                                                        battle_apply_attack_hit(this, actor, &particle_position, 1, action, 0, 0x100, 0, 0);
                                                        clear_slot_used((BattleSlotMask*)particle_slots, slot);
                                                        hit_delays[i] = (float)(s32)action_data->hit_interval;
                                                        break;
                                                    }

                                                    slot++;
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        hit_delays[i] = time_left - D_1B6688;
                                    }
                                }

                                i++;
                            }
                        }
                    }
                }
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, particle_effect.pool, particle_effect.slot, particle_effect.serial) == 0)
            {
                particle_effect.slot = -1;
                particle_effect.serial = -1;
                particle_effect.pool = -1;
                particle_effect.object = 0;
            }

            BattleModelEffect* effect2 = particle_effect.object;

            if (is_other_object(effect2, 0) != 0)
            {
                effect2->is_fading = 1;
                effect2->fade_rate = 0.035714287f;
                particle_effect.object = 0;
            }

            particle_emitter = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle366720Object
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x8];
    Battle366720Object6* unk58;
    u8 unk5c[0x304];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

class Battle366720Object3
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
};

struct Battle366720Object6
{
    u8 unk00[0x208];
    Battle366720Object3* unk208;
};

struct Battle366720Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleHarpyActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 3: dive at the target with a yellow effect and a trailing breath between two markers. */
void BattleHarpyActor::update_skill_3()
{
    float marker;
    float marker2;
    FieldVec4A color;
    Battle366720Object5 settings;

    if (g_battle->status->phase >= 5)
    {
        Battle366720Object* effect = (Battle366720Object*)this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->unk3a9 = 1;
            effect->unk360 = 0x3D124925;
            this->effect.object = 0;
        }

        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            Battle366720Object3* node = (Battle366720Object3*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3F10);

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            this->effect.object = (BattleEffect*)((Battle366720Object*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1360, 0, 0, 0,
                                                                                                 (Battle27BD10Object6*)&this->effect.slot, -1.0f));

            Battle366720Object* new_effect = (Battle366720Object*)this->effect.get();

            if (is_other_object(new_effect, 0) != 0)
            {
                new_effect->unk58->unk208 = node;
                color = ((Battle366720Object*)this->effect.object)->unk40;
                color.y = 0.5f;
                color.z = 0.5f;
                battle_effect_body_set_color((Battle270810Object6*)(Battle366720Object*)this->effect.object, &color);
            }

            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
            s32 breath_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3F00);
            BattleIndexedData* records = &effect_records;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x21), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x1F);
            settings.unk124 = this;
            settings.unk128 = 1;
            settings.unk12c = action;
            this->breath = battle_create_breath(this, &settings, breath_node, 2, 1, 50.0f);
        }

        break;
    case 1:
        get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), &marker2);

        if (!(marker2 < 2.0f))
        {
            action_step++;

            Battle366720Object* effect2 = (Battle366720Object*)this->effect.get();

            if (is_other_object(effect2, 0) != 0)
            {
                effect2->unk3a9 = 1;
                effect2->unk360 = 0x3D124925;
                this->effect.object = 0;
            }

            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }
        }

        break;
    }

    update_harpy_dive(this);
    battle_enemy_update_action(this);
}

class Battle366AA0Object2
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
};

struct Battle366AA0Object6
{
    u8 unk00[0x208];
    Battle366AA0Object2* unk208;
};

struct Battle366AA0Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleHarpyActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: dive at the target with a blue effect and a trailing breath between two markers. */
void BattleHarpyActor::update_skill_2()
{
    float marker;
    float marker2;
    FieldVec4A color;
    Battle366AA0Object5 settings;
    BattleEffect* records;

    if (g_battle->status->phase >= 5)
    {
        if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, effect.pool, effect.slot, effect.serial) & 0xFF))
        {
            effect.slot = -1;
            effect.serial = -1;
            effect.pool = -1;
            effect.object = 0;
        }

        records = effect.object;

        if (is_other_object(records, 0) != 0)
        {
            records->is_fading = 1;
            records->fade_rate = 0.035714287f;
            effect.object = 0;
        }

        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            Battle366AA0Object2* node = (Battle366AA0Object2*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3F10);

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1360, 0, 0, 0, (Battle27BD10Object6*)&effect.slot, -1.0f);

            if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, effect.pool, effect.slot, effect.serial) & 0xFF))
            {
                effect.slot = -1;
                effect.serial = -1;
                effect.pool = -1;
                effect.object = 0;
            }

            BattleEffect* new_effect = effect.object;

            if (is_other_object(new_effect, 0) != 0)
            {
                ((Battle366AA0Object6*)new_effect->sound_emitter)->unk208 = node;
                color = effect.object->scale;
                color.x = 0.5f;
                color.y = 0.5f;
                battle_effect_body_set_color((Battle270810Object6*)effect.object, &color);
            }

            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
            s32 breath_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3F00);
            records = (BattleEffect*)&effect_records;
            memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x20), 0x160);
            settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 30);
            settings.unk124 = this;
            settings.unk128 = 1;
            settings.unk12c = action;
            this->breath = battle_create_breath(this, &settings, breath_node, 2, 1, 50.0f);
        }

        break;
    case 1:
        get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), &marker2);

        if (!(marker2 < 2.0f))
        {
            action_step++;

            if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, effect.pool, effect.slot, effect.serial) & 0xFF))
            {
                effect.slot = -1;
                effect.serial = -1;
                effect.pool = -1;
                effect.object = 0;
            }

            BattleEffect* effect2 = effect.object;

            if (is_other_object(effect2, 0) != 0)
            {
                effect2->is_fading = 1;
                effect2->fade_rate = 0.035714287f;
                effect.object = 0;
            }

            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }
        }

        break;
    }

    update_harpy_dive(this);
    battle_enemy_update_action(this);
}

class Battle366E20Object2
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
};

struct Battle366E20Object4
{
    u8 unk00[0x208];
    Battle366E20Object2* unk208;
};

/** @brief Run skill 1: dive at the target with an effect between two markers. */
void BattleHarpyActor::update_skill_1()
{
    float marker;
    float marker2;

    if (g_battle->status->phase >= 5)
    {
        BattleEffect* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            this->effect.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            Battle366E20Object2* node = (Battle366E20Object2*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3F10);

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            this->effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1360, 0, 0, 0, (Battle27BD10Object6*)&this->effect.slot, -1.0f);

            BattleEffect* new_effect = this->effect.get();

            if (is_other_object(new_effect, 0) != 0)
            {
                ((Battle366E20Object4*)new_effect->sound_emitter)->unk208 = node;
            }

            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    case 1:
        get_motion_marker(&part_set, &marker2);

        if (!(marker2 < 2.0f))
        {
            action_step++;

            BattleEffect* effect2 = this->effect.get();

            if (is_other_object(effect2, 0) != 0)
            {
                effect2->is_fading = 1;
                effect2->fade_rate = 0.035714287f;
                this->effect.object = 0;
            }
        }

        break;
    }

    update_harpy_dive(this);
    battle_enemy_update_action(this);
}

class Battle3670C0Object3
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

class Battle3670C0Object4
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

    virtual float func_slot38(s32 value0, s32 value1);
};

/**
 * @brief Move the harpy for a dive: rise, fly at the target, then slow down along a curve. It never goes below the ground.
 * @param self Enemy that acts.
 */
void update_harpy_dive(BattleHarpyActor* self)
{
    float marker;
    float marker2;
    float curve_height;

    if (g_battle->status->phase >= 5)
    {
        self->action_counter2 = 100;
    }

    switch (self->action_counter2)
    {
    case 0:
        clear_vector((LibVector4*)&self->dive_velocity);
        self->dive_velocity.w = 1.0f;
        self->dive_velocity.y = -400.0f;
        scale_vector(self->dive_velocity, 0.03125f);
        self->action_counter2++;
    case 1:
        get_motion_marker(&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            self->action_counter2++;
            self->dive_velocity = self->target->position;
            self->dive_velocity.y -= 0.5f * self->target->height;
            const FieldVec4A& own_position = self->position;
            subtract_vector(self->dive_velocity, own_position);
            scale_vector(self->dive_velocity, 0.1f);
            self->dive_velocity.w = 1.0f;
        }

        self->velocity = self->dive_velocity;
        battle_actor_turn_to_actor(self, self->target, 0.16666667f);
        break;
    case 2:
        self->velocity = self->dive_velocity;
        get_motion_marker(&self->part_set, &marker2);

        if (!(marker2 < 2.0f))
        {
            self->action_counter2++;
        }

        break;
    case 3:
        scale_vector(self->dive_velocity, 0.7f);

        if (battle_part_is_finished(&self->part_set))
        {
            self->action_counter2++;
            clear_vector((LibVector4*)&self->velocity);
            self->velocity.w = 1.0f;
        }
        else
        {
            ((Battle3670C0Object3*)self->dive_height_track)->func_slot50((s32)&curve_height, battle_get_part_frame(&self->part_set));
            self->velocity = self->dive_velocity;
            self->velocity.y += curve_height;
        }

        break;
    }

    float ground_gap = ((Battle3670C0Object4*)g_battle->app->stage_holder->stage)->func_slot38((s32)&self->position, 0) - (self->velocity.y + self->position.y);

    if (ground_gap < 0.0f)
    {
        self->velocity.y += ground_gap;
    }
}

class Battle3673E0Object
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

/** @brief Run the special attack: make an attack on the ground below and let it fade at frame 70. */
void BattleHarpyActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        FieldVec4A ground_position = position;
        ground_position.y = ((Battle3673E0Object*)*(s32*)&(g_battle->app->stage_holder)->stage)->func_slot38(&ground_position, 0);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1350, 4, (Battle27BF90Object7*)&ground_position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 70.0f))
        {
            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
                this->attack.object = 0;
            }
        }

        break;
    default:
        if (!!battle_part_is_finished(&part_set))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Attack 0 dives, attack 6 loops its motion one or two times. */
void BattleHarpyActor::update_attack()
{
    float marker;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        update_harpy_dive(this);
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            get_motion_marker(&part_set, &marker);

            if (!(marker < 1.0f))
            {
                action_step++;
                loop_motion_section(this, resident_random_below(2) + 1, 1, 1, 0);
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: stop the breath and let the effect and the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleHarpyActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    BattleModelEffect* particle_effect = this->particle_effect.get();

    if (is_other_object(particle_effect, 0) != 0)
    {
        particle_effect->is_fading = 1;
        particle_effect->fade_rate = 0.035714287f;
        this->particle_effect.object = 0;
        particle_emitter = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleBreathObject* breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

class Battle367810Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18(s32 value0);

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

    virtual void func_slot94(float value0, float value1, float value2, float value3);
};

/** @brief Pick the variant from the character id and build the height curve of the dive. */
void BattleHarpyActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x23:
        variant = 0;
        break;
    case 0x10A:
        variant = 1;
        break;
    case 0x10B:
        variant = 2;
        break;
    case 0x10C:
        variant = 3;
        break;
    case 0x10D:
        variant = 4;
        break;
    case 0x254:
    case 0x270:
        variant = 5;
        break;
    }

    Battle367810Object* curve = (Battle367810Object*)func_003743A0(D_1B6670);
    curve->func_slot0C(6);
    curve->func_slot18(0);
    curve->func_slot94(0.0f, 0.0f, 0.0f, 0.0f);
    curve->func_slot94(48.0f, 0.0f, 0.0f, 0.0f);
    curve->func_slot94(55.0f, -3.0f, 0.0f, 0.0f);
    curve->func_slot94(126.0f, 0.0f, 0.0f, 0.0f);
    curve->func_slot94(162.0f, 4.5f, 0.0f, 0.0f);
    curve->func_slot94(176.0f, 0.0f, 0.0f, 0.0f);
    dive_height_track = curve;
    find_model_joints((Battle2A1390Object4*)this);
}
