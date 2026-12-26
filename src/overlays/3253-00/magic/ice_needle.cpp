#include "overlays/3253-00/magic/ice_needle.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/magic/ice_needle_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEffect;
struct BattleIndexedData;

class Battle387B00Object2;
class Battle387B00Object3;
class Battle388210Object2;
struct Battle39DE90Object;
class Battle3ACD10Object2;

float func_004E7600(void* object0, void* object1);

/** @brief Destroy the object. */
BattleIceNeedleEffect::~BattleIceNeedleEffect()
{
}

/** Script of Ice Needle, which keeps the way of the first needle for the ones after it. */
struct Battle387B00Script
{
    u8 unk00[0x1E0];
    FieldVec4A first_direction;
};

class Battle387B00Object2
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
};

class Battle387B00Object3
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
};

class Battle387B00Object7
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

struct Battle387B00Object10
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

/**
 * @brief Store where the effect manager keeps an effect.
 * @param slot Slot of the script to fill.
 * @param value Slot number in the manager.
 * @param kind Pool of the manager.
 */
static inline void set_slot(BattleMagicScriptEffect* slot, s32 value, s32 kind)
{
    slot->slot = value;
    slot->pool = kind;
}

/**
 * @brief Shoot the next needle. The first one flies straight at the target and brings the particles for all; the others stray a little.
 * @param self Spell script.
 */
void create_ice_needle(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A angles;
    FieldVec4A direction;
    Battle387B00Object10 sine_cosine;
    FieldVec4A goal;

    if (g_battle->status->phase <= 5)
    {
        u8 needle_index = self->step_count;
        BattleIndexedData* data = &self->data;

        if (needle_index == 0)
        {
            Battle387B00Object2* allocated_tail = (Battle387B00Object2*)operator new(0x220, 224, D_3E89F8);

            if (allocated_tail != 0)
            {
                allocated_tail = (Battle387B00Object2*)func_003977C0((Battle39DE90Object*)allocated_tail);
            }

            Battle387B00Object2* tail = allocated_tail;

            if (tail != 0)
            {
                bool tail_failed = 1;

                if (tail->func_slot50(battle_get_indexed_entry(data, 2), 0, 0) & 0xFF)
                {
                    s32 tail_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), tail, 1, 2);

                    if (tail_slot >= 0)
                    {
                        self->effects[11].slot = tail_slot;
                        tail_failed = 0;
                        self->effects[11].pool = 2;
                    }
                }

                if (tail_failed)
                {
                    tail->func_slot10();
                    tail = 0;
                    FlushCache(0);
                }
            }

            self->effects[11].effect = (BattleEffect*)tail;

            if (tail == 0)
            {
                battle_show_debug_text(new (243, D_3E89F8) BattleDebugText, D_3E8A10);
            }
        }

        if (!(needle_index & 0xFF))
        {
            Battle387B00Object3* allocated_hit = (Battle387B00Object3*)operator new(0x220, 250, D_3E89F8);

            if (allocated_hit != 0)
            {
                allocated_hit = (Battle387B00Object3*)func_003977C0((Battle39DE90Object*)allocated_hit);
            }

            Battle387B00Object3* hit_particles = allocated_hit;

            if (hit_particles != 0)
            {
                bool hit_failed = 1;

                if (hit_particles->func_slot50(battle_get_indexed_entry(data, 3), 0, 0) & 0xFF)
                {
                    s32 hit_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), hit_particles, 1, 0);

                    if (hit_slot >= 0)
                    {
                        self->effects[10].slot = hit_slot;
                        hit_failed = 0;
                        self->effects[10].pool = 0;
                    }
                }

                if (hit_failed)
                {
                    hit_particles->func_slot10();
                    hit_particles = 0;
                    FlushCache(0);
                }
            }

            self->effects[10].effect = (BattleEffect*)hit_particles;

            if (hit_particles == 0)
            {
                battle_show_debug_text(new (269, D_3E89F8) BattleDebugText, D_3E8A30);
            }
        }

        BattleIceNeedleEffect* needle = new (275, D_3E89F8) BattleIceNeedleEffect;

        if (needle != 0)
        {
            BattleActorBody* target_actor = (BattleActorBody*)self->targets[0];
            needle->target = target_actor;
            needle->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*needle).link_owner();
            needle->attack_kind = 0;
            needle->attack_index = 5;
            Battle387B00Object7* hand = (Battle387B00Object7*)self->caster->control_joint2;

            if (hand == 0)
            {
                func_115C20(286, D_3E89F8, 0x18A88, 0, 0, 0, 0);
            }

            if (hand->unk61 == 0)
            {
                hand->func_slot60();
            }

            position.x = hand->unk9c;
            position.y = hand->unkac;
            position.z = hand->unkbc;
            position.w = 1.0f;
            clear_vector((LibVector4*)&angles);

            if (needle_index & 0xFF)
            {
                direction = ((Battle387B00Script*)self)->first_direction;
                float yaw = battle_get_angle_between(&angles, &direction, 0);
                yaw += 0.017453292f * (15.0f - 30.0f * battle_random_fraction());
                func_004E6CF0(yaw, &sine_cosine);
                direction.x = sine_cosine.unk08;
                direction.z = sine_cosine.unk0c;
                float pitch = battle_get_angle_between(&angles, &direction, 1);
                pitch += 0.017453292f * (5.0f - 10.0f * battle_random_fraction());
                direction.y = func_004E70B0(pitch);
                func_004EA000(&direction);
            }
            else
            {
                func_004E7600(((u8*)&self->caster->rotation), &direction);
                goal = target_actor->position;
                float distance = vector_distance(&position, &goal);
                goal.x = position.x + direction.x * distance;
                float height = target_actor->height;
                goal.y -= 0.75f * height;
                goal.z = position.z + direction.z * distance;
                void* out = &direction;
                vu0_subtract_xyz(out, &goal, &position);
                func_004EA000(&direction);
                ((Battle387B00Script*)self)->first_direction = direction;
            }

            func_004E9850(&angles, &direction, 0.0f);
            func_004E8EE0(&needle->rotation, &angles);
            vu0_move_along_xyz(&position, &position, &direction, 20.0f);
            needle->position = position;
            s32 shape_data = battle_get_indexed_entry(data, 1);
            shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(data, 2) - shape_data);
            bool has_failed = true;

            if (needle->load((void*)battle_get_indexed_entry(data, 0), shape_data, 1) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), needle, 1, 2);

                if (slot >= 0)
                {
                    needle->tail_line = self->effects[11].effect;
                    set_slot(&self->effects[needle_index & 0xFF], slot, 2);
                    has_failed = false;
                    start_model_effect_sequencer((BattleFireBoltEffect*)needle,
                                                 (void*)battle_get_indexed_entry(data, 4), 1);
                }
            }

            if (has_failed)
            {
                needle->destroy();
                needle = 0;
                FlushCache(0);
            }
        }

        self->effects[needle_index & 0xFF].effect = (BattleEffect*)needle;

        if (needle == 0)
        {
            battle_show_debug_text(new (397, D_3E89F8) BattleDebugText, D_3E8A50);
        }

    }
}

void create_ice_needle(Battle387B00Object9* self);

class Battle388210Object2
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

    virtual void func_slot5C(void* value0, s32 value1);
};

class Battle388210Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};

/**
 * @brief Run the spell Ice Needles: shoot 5 to 10 needles by the level of the spell, show where they break and end when all are gone.
 * @param self Spell script.
 */
void update_ice_needle_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            self->sequencer = 0;
            self->step = 1;
            s32 level = self->caster->get_ability_mastery(5);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
            case 0:
                self->shot_total = 0;
                break;
            case 3:
            case 2:
            case 1:
                self->shot_total = 5;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                self->shot_total = 7;
                break;
            default:
                self->shot_total = 10;
                break;
            }
        case 1:
            s32 needle_count = self->shot_total;

            if (self->step_count < needle_count)
            {
                float delay = self->second_timer - g_frame_ticks;
                self->second_timer = delay;

                if (delay <= 0.0f)
                {
                    create_ice_needle(self);
                    self->step_count++;
                    self->second_timer = 5.0f;
                }
            }

            bool all_finished = 1;

            for (s32 index = 0; index < needle_count; index++)
            {
                BattleIceNeedleEffect* needle = (BattleIceNeedleEffect*)self->effects[index].effect;

                if (needle != 0)
                {
                    if (needle->is_finished != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[index].pool, self->effects[index].slot);
                        self->effects[index].effect = 0;

                        if (needle->has_broken != 0 && g_battle->status->phase < 6)
                        {
                            Battle388210Object2* hit_particles = (Battle388210Object2*)self->effects[10].effect;

                            if (hit_particles != 0)
                            {
                                hit_particles->func_slot5C(&needle->hit_position, 4);
                            }

                            Battle388210Object3* hit_place = (Battle388210Object3*)operator new(0x210, 140, D_3E89F8);

                            if (hit_place != 0)
                            {
                                hit_place = (Battle388210Object3*)func_004DD1F0(hit_place);
                            }

                            if (hit_place != 0)
                            {
                                FieldVec4A position = needle->position;
                                hit_place->func_slot20(&position);
                                void* sequencer = start_transform_sequencer((Battle3ACD10Object2*)hit_place,
                                                                            (void*)battle_get_indexed_entry(&self->data, 5), 1);

                                if (sequencer == 0)
                                {
                                    battle_show_debug_text(new (146, D_3E89F8) BattleDebugText, D_3E8A70);
                                }

                                if (sequencer != 0)
                                {
                                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
                                }
                            }
                        }
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if ((all_finished && self->step_count >= needle_count) || g_battle->status->phase >= 6)
            {
                self->step = 2;
            }

            break;
        case 2:
            if (!(self->step_delay < 120.0f))
            {
                self->step = 3;

                if (self->effects[10].effect != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[10].pool, self->effects[10].slot);
                    self->effects[10].effect = 0;
                }

                if (self->effects[11].effect != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[11].pool, self->effects[11].slot);
                    self->effects[11].effect = 0;
                }
            }

            self->step_delay += g_frame_ticks;
            break;
        case 3:
            if (self->unkd6_bits.overrides_silent_hit != 0)
            {
                self->unkd6_bits.slows_in_air = 1;
                self->file_index = 0;
                self->unkd6_bits.ignores_invincibility = 0;
            }

            break;
        default:
            self->step = 3;
            break;
        }

        if (self->unkd6_bits.overrides_silent_hit == 0)
        {
            float time = self->timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
