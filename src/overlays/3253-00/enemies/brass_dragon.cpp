#include "overlays/3253-00/enemies/brass_dragon.h"
#include "overlays/3253-00/enemies/enemy_inlines.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/enemies/earth_dragon.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/vector.h"

/**
 * @brief Start a skill. Variant 4 has no skills.
 * @param action Action of the skill, 18 is skill 1.
 * @param opponent Target, or null to pick one.
 */
void BattleBrassDragonActor::start_skill(s32 action, s32 opponent)
{
    if (variant != 4)
    {
        start_enemy_skill((BattleEnemyActor*)this, action, (BattleActor*)opponent);
    }
}

class BattleActor;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattleMotionPlayer;

extern u8 D_3E51A0[];
extern const char g_brass_dragon_breath_text[];

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void BattleBrassDragonActor::hit_actors_near_brass_dragon(FieldVec4A* position, float radius)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A actor_center;
    center = (*position);
    float hit_interval = (float)(s32)((BattleActionData*)action_data[action])->hit_interval;

    if (hit_interval == 0.0f)
    {
        hit_interval = 3.4028235e38f;
    }

    BattleCharacterManager* characters = g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        BattleActor* actor = (BattleActor*)characters->actors[i];

        if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0 && !actor->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            float time_left = unk2fac[i];

            if (time_left <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center, (BattleActor*)actor, radius))
                {
                    actor_center = actor->position;
                    actor_center.y -= 0.5f * ((BattleActor*)actor)->height;
                    find_contact_point(&contact, &center, &actor_center, actor->radius);
                    battle_apply_attack_hit(this, actor, &contact, 1, action, 0, 0x100, 0, 0);
                    unk2fac[i] = hit_interval;
                }
            }
            else
            {
                unk2fac[i] = time_left - g_frame_ticks;
            }
        }

        i++;
    }
}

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

struct Battle35B6D0Object5
{
    FieldVec4A unk00;
};

struct Battle35B6D0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    BattleEffect* unk0c;
};

/**
 * @brief Create an effect for the dragon and place it.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
void* BattleBrassDragonActor::create_brass_dragon_effect(Battle35B6D0Object3* records, FieldVec4A* position, Battle35B6D0Object5* rotation,
                                 s32 parent, Battle35B6D0Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    BattleEffect* effect;
    s32 slot;
    s32 pool;
    bool has_time_limit;
    s32 animation_index;
    void* records_table;
    s32 animation_data;
    BattleEffectManager* effects;
    effect = new (438, g_brass_dragon_cpp_name) BattleEffect;

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->target = (void*)((s32)target);
        effect->attacker = this;
        ((Battle35B6D0Object2*)&effect->pool)->func_slot2C();
        effect->emitter_count = records->unk08;

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->model->linked = (LibEntryManager*)parent;
        }

        if (duration < 0.0f)
        {
            has_time_limit = 1;
        }
        else if (duration == 0.0f)
        {
            has_time_limit = 0;
            effect->end_mode = 3;
            effect->end_limit = 0.0f;
        }
        else
        {
            effect->end_mode = 1;
            has_time_limit = 1;
            effect->end_limit = duration;
        }

        effect->unk458[0] = has_time_limit;
        effect->ends_itself = 1;
        effect->waits_for_particles = 1;
        effect->has_filters = 1;

        if (position != 0)
        {
            effect->position = (*position);
        }

        if (rotation != 0)
        {
            effect->rotation = rotation->unk00;
        }

        animation_index = records->unk04;
        records_table = &effect_records;
        animation_data = animation_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index) : 0;

        if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00)), animation_data, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = effects->add(effect, 1, pool);

            if (slot >= 0)
            {
                effect->pool = pool;
                effect->slot = slot;
                serial = effects->get_serial(pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            delete effect;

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
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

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

/**
 * @brief Run skill 1: surround the dragon with an effect and a glow, and hit everyone near it while the hit window is open.
 */
void BattleBrassDragonActor::update_skill_1()
{
    bool is_added;
    BattleActionTiming* timing;
    BattleActionTiming* timing2;
    FieldVec4A front;
    FieldVec4A direction;
    FieldVec4A glow_position;
    FieldVec4A center;
    BattleBrassDragonActor* self = (BattleBrassDragonActor*)this;

    if (g_battle->status->phase >= 5)
    {
        BattleEffect* aura = self->aura.get();

        if (is_other_object(aura, 0) != 0)
        {
            BattleSequencer* sequencer = aura->sequencer;

            if (sequencer != 0)
            {
                sequencer->signals[7] = 1;
            }

            self->aura.object->release_sequencer(20);

            self->aura.object = 0;
        }
    }

    switch (self->action_step)
    {
    case 0:
        timing = (BattleActionTiming*)((int)self->action_data[self->action] + 0x20);

        if (!(self->motion_player.get_frame() < (float)(u32)timing->start_frame))
        {
            self->action_step++;
            memset(self->unk2fac, 0, 0x2C);
            ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&direction);
            vu0_move_along_xyz(&front, &self->position, &direction, 150.0f);
            front.y -= 200.0f;
            ((BattleBrassDragonActor*)self)->create_brass_dragon_effect((Battle35B6D0Object3*)D_3E51A0, (FieldVec4A*)&front, 0, (s32)self->model,
                                       (Battle35B6D0Object6*)&self->aura.slot, 0.0f);
            Battle35BA00Object6* new_glow = (Battle35BA00Object6*)operator new(0x970, 342, g_brass_dragon_cpp_name);

            if (new_glow != 0)
            {
                new_glow = (Battle35BA00Object6*)func_00394840((Battle39AFD0Object*)new_glow);
            }

            Battle35BA00Object6* glow = new_glow;

            if (glow != 0)
            {
                glow_position = self->position;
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
                    s32 slot = g_battle->app->effects->add(glow, 0, 2);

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
                    glow = 0;
                    FlushCache(0);
                }
            }

            if (glow == 0)
            {
                battle_show_debug_text(new (369, g_brass_dragon_cpp_name) BattleDebugText, g_brass_dragon_greater_howling_sphere_text);
            }
        }

        break;
    case 1:
        center = self->position;
        center.y -= 150.0f;
        ((BattleBrassDragonActor*)self)->hit_actors_near_brass_dragon((FieldVec4A*)&center, 350.0f);
        timing2 = (BattleActionTiming*)((int)self->action_data[self->action] + 0x20);

        if (!(self->motion_player.get_frame() < (float)(u32)timing2->end_frame))
        {
            self->action_step++;

            BattleEffect* aura2 = self->aura.get();

            if (is_other_object(aura2, 0) != 0)
            {
                BattleSequencer* sequencer2 = aura2->sequencer;

                if (sequencer2 != 0)
                {
                    sequencer2->signals[7] = 1;
                }

                self->aura.object->release_sequencer(20);

                self->aura.object = 0;
            }
        }

        break;
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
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
        store_model_direction();
        action_step++;
        break;
    }

    enemy_update_action();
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

            if (!(motion_player.get_frame() < (float)(u32)timing->start_frame))
            {
                BattleIndexedData* records = &effect_records;
                action_step++;
                s32 node = (s32)control_joint3;

                if (node == 0)
                {
                    debug_report_error(203, g_brass_dragon_cpp_name, 0x18A89, 0, 0, 0, 0);
                }

                for (s32 i = 0; i < 2; i++)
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
                        settings.unkb8 = g_battle->app->effect_textures->get_texture();
                    }

                    (&this->breath)[i] = battle_create_breath(this, &settings, node, 2, 1, 300.0f);

                    if ((&this->breath)[i] == 0)
                    {
                        battle_show_debug_text(new (224, g_brass_dragon_cpp_name) BattleDebugText, g_brass_dragon_breath_text);
                    }
                }

                if (this->breath != 0)
                {
                    this->breath->start_breath_sequencer((void*)battle_get_indexed_entry(records, 0x1B));
                }
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(motion_player.get_frame() < (float)(u32)timing2->end_frame))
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
            if (motion_player.is_finished())
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
            }

            break;
        }
    }

    enemy_update_action();
}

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
        BattleEffect* aura = this->aura.get();

        if (is_other_object(aura, 0) != 0)
        {
            BattleSequencer* sequencer = aura->sequencer;

            if (sequencer != 0)
            {
                sequencer->signals[7] = 1;
            }

            this->aura.object->release_sequencer(20);

            BattleEffect* fading_aura = this->aura.object;
            fading_aura->is_fading = 1;
            fading_aura->fade_rate = 1.0f / 28.0f;
            this->aura.object = 0;
        }
    }
    else if (old_state == 0xD)
    {
        unk545_2 = 1;
        aligns_to_model = 1;
    }

    if (variant != 4)
    {
        if ((float)character_hp(record) / (float)character_max_hp(record) < 0.5f && idle_skill_delay <= 0.0f && resident_random_fraction() < 0.2f)
        {
            wants_idle_skill = 1;
        }
    }

    reset_enemy_plan_on_state_change(new_state, previous_state);
}
#pragma pop

/** @brief Update the dragon and start the planned idle skill. */
void BattleBrassDragonActor::update()
{
    if (is_ready != 0)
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
