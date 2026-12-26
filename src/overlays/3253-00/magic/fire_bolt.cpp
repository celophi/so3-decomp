#include "overlays/3253-00/magic/fire_bolt.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;

float func_004E7600(void* object0, void* object1);

struct Battle38D680Object2Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle38D680Object2
{
    s16 unk00;
    u8 unk02[0x12];
    s8 unk14;
    s8 unk15;
    u8 unk16[0x32];
    s32 unk48;
    u8 unk4c[0x8];
    BattleActor* unk54;
    u8 unk58_old[0x4];
    void* unk58;
    u8 unk5c[0x76];
    union
    {
        u8 unkd6;
        Battle38D680Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleMagicScriptEffect unke0[4];
};

class Battle38D680Object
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

struct Battle38D680Object7
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Shoot one to four bolts by the level of the spell. They leave the hand of the caster in different directions.
 * @param self Spell script.
 */
void create_fire_bolts(BattleMagicScript* self)
{
    s32 shape_entry = battle_get_indexed_entry(&self->data, 1);
    s32 shape_size = battle_get_indexed_entry(&self->data, 2) - shape_entry;
    Battle38D680Object* hand = (Battle38D680Object*)self->caster->control_joint2;

    if (hand == 0)
    {
        func_115C20(201, D_3E8DC8, 0x18A88, 0, 0, 0, 0);
    }

    if (hand->unk61 == 0)
    {
        hand->func_slot60();
    }

    FieldVec4A hand_position;
    hand_position.x = hand->unk9c;
    hand_position.y = hand->unkac;
    hand_position.z = hand->unkbc;
    hand_position.w = 1.0f;
    u8 made_count = 0;
    s32 level = self->caster->get_ability_mastery(1);

    if (level < 0)
    {
        level = -level;
    }

    s32 count;

    switch (level)
    {
    case 0:
        count = 0;
        break;
    case 2:
    case 1:
        count = 1;
        break;
    case 5:
    case 4:
    case 3:
        count = 2;
        break;
    case 8:
    case 7:
    case 6:
        count = 3;
        break;
    default:
        count = 4;
        break;
    }

    self->step_count = count;
    void* target_actor = self->targets[0];

    for (s32 index = 0; index < count; index++)
    {
        BattleFireBoltEffect* bolt = new (245, D_3E8DC8) BattleFireBoltEffect;

        if (bolt != 0)
        {
            bolt->target = target_actor;
            bolt->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*bolt).link_owner();
            bolt->attack_kind = 0;
            bolt->attack_index = 1;

            if (count == 1 || index == 3)
            {
                bolt->rotation = ((Battle38D680Object7*)self->caster->sound_emitter)->unk30;
            }
            else
            {
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                FieldVec4A direction;
                func_004E7600(&((Battle38D680Object7*)self->caster->sound_emitter)->unk30, &direction);

                if (index <= 1)
                {
                    float angle = battle_get_angle_between(&angles, &direction, (u8)0);

                    if (index == 0)
                    {
                        angle += 0.43633232f;
                    }
                    else
                    {
                        angle -= 0.43633232f;
                    }

                    FieldVec4A sine_cosine;
                    func_004E6CF0(angle, &sine_cosine);
                    direction.x = sine_cosine.z;
                    direction.z = sine_cosine.w;
                }
                else
                {
                    direction.y -= func_004E70B0(0.43633232f);
                }

                func_004EA000(&direction);
                func_004E9850(&angles, &direction, 0.0f);
                func_004E8EE0(&bolt->rotation, &angles);
            }

            FieldVec4A position = hand_position;
            FieldVec4A facing;
            func_004E7600(((u8*)&self->caster->rotation), &facing);
            position.x += 20.0f * facing.x;
            position.z += 20.0f * facing.z;
            bolt->position = position;
            s32 shape_data = battle_copy_aligned(shape_entry, shape_size);
            bool has_failed = true;

            if (bolt->load((void*)battle_get_indexed_entry(&self->data, 0), shape_data, 1) & 0xFF)
            {
                s32 sequence_data = battle_get_indexed_entry(&self->data, 4);
                bolt->explosion_data = battle_get_indexed_entry(&self->data, 2);
                bolt->explosion_sequence = sequence_data;
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bolt, 1, 2);

                if (slot >= 0)
                {
                    self->effects[index].slot = slot;
                    self->effects[index].pool = 2;
                    has_failed = false;
                    made_count++;
                }
            }

            if (has_failed)
            {
                bolt->destroy();
                bolt = 0;
                FlushCache(0);
            }
        }

        self->effects[index].effect = (BattleEffect*)bolt;

        if (bolt == 0)
        {
            battle_show_debug_text(new (315, D_3E8DC8) BattleDebugText, D_3E8DE0);
        }
    }

    if (!(made_count & 0xFF))
    {
        self->step = 3;
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (324, D_3E8DC8) BattleDebugText, D_3E8E00);
    }
}

struct Battle38DB70Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};
class Battle38DB70Object4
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

/**
 * @brief Set how one edge of the wave grows and how its alpha changes.
 * @param shape Edge to set.
 * @param size Growth per second at the start.
 * @param half_size Change of the growth per second.
 */
static inline void set_shape(Battle38DB70Object5* shape, const FieldVec4A& size, const FieldVec4A& half_size)
{
    shape->unk00 = size;
    vu0_scale_xyz(&shape->unk10, &half_size, 0.5f);
    shape->unk30 = -500.0f;
    shape->unk34 = -300.0f;
    shape->unk34 *= 0.5f;
}

/**
 * @brief Run the spell Fire Bolt: shoot the bolts with a wave at the hand of the caster and end when all bolts are gone.
 * @param self Spell script.
 */
void update_fire_bolt_spell(BattleMagicScript* self)
{
    bool all_finished;
    s32 bolt_count;
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A size;
    FieldVec4A growth;
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            self->step = 1;
            create_magic_start_rings(self, 1.0f);
            create_fire_bolts(self);
            break;
        case 1:
            if (status->phase >= 6)
            {
                self->step = 2;
            }
            else if (!(self->timer < 12.0f))
            {
                BattleShockWaveModel* wave = new (89, D_3E8DC8) BattleShockWaveModel;

                if (wave != 0)
                {
                    set_shared_texture((Battle39B040Object2*)wave, 0x12, -1);
                    func_004E7600(&((Battle38D680Object7*)self->caster->sound_emitter)->unk30, &direction);
                    wave->facing = direction;
                    Battle38DB70Object4* hand = (Battle38DB70Object4*)self->caster->control_joint2;

                    if (hand == 0)
                    {
                        func_115C20(99, D_3E8DC8, 0x18A88, 0, 0, 0, 0);
                    }

                    if (hand->unk61 == 0)
                    {
                        hand->func_slot60();
                    }

                    position.x = hand->unk9c;
                    position.y = hand->unkac;
                    position.z = hand->unkbc;
                    position.w = 1.0f;
                    position.x += 20.0f * direction.x;
                    position.z += 20.0f * direction.z;
                    wave->set_translation_vector((LibVector4*)&position);
                    set_ring_shape((Battle3AE210Object*)wave, 0x804060FF, 0x804060FF, 80.0f, 40.0f, 0.0f);
                    wave->unk298 = 0;
                    wave->unk29c = 0;
                    clear_vector((LibVector4*)&size);
                    size.x = size.y = 500.0f;
                    clear_vector((LibVector4*)&growth);
                    growth.x = growth.y = 200.0f;
                    Battle38DB70Object5* start_shape = (Battle38DB70Object5*)&wave->outer_velocity;
                    set_shape(start_shape, size, growth);
                    Battle38DB70Object5* end_shape = (Battle38DB70Object5*)&wave->inner_velocity;
                    set_shape(end_shape, size, growth);
                    bool was_added = 0;

                    if (wave->owner_slot08() != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 0, 2);

                        if (slot >= 0)
                        {
                            was_added = 1;
                            wave->unk290 = 2;
                            wave->unk294 = slot;
                        }
                    }

                    if (!was_added)
                    {
                        wave->destroy();
                        wave = 0;
                        FlushCache(0);
                    }
                }

                if (wave == 0)
                {
                    battle_show_debug_text(new (135, D_3E8DC8) BattleDebugText, D_3E8E50);
                }

                self->step = 2;
            }

            break;
        case 2:
            bolt_count = self->step_count;
            all_finished = 1;
            s32 index = 0;

            while (index < bolt_count)
            {
                BattleFireBoltEffect* bolt = (BattleFireBoltEffect*)self->effects[index].effect;

                if (bolt != 0)
                {
                    if (bolt->is_finished == 0)
                    {
                        all_finished = 0;
                    }
                    else
                    {
                        s32 bolt_slot = self->effects[index].slot;
                        battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), self->effects[index].pool, bolt_slot);
                        self->effects[index].effect = 0;
                    }
                }

                index++;
            }

            if (all_finished)
            {
                self->step = 3;
            }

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
            float time = self->timer + g_frame_ticks;
            self->timer = time;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }
        }
    }
}
