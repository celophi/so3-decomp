#include "overlays/3253-00/magic/ray.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/magic/ray_object.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle383520Object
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
 * @brief Shoot the bullet from the hand of the caster to a place high above the first target.
 * @param self Spell script.
 */
void create_ray_bullet(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A goal;
    BattleRayBullet* bullet = new (251, D_3E86A0) BattleRayBullet;

    if (bullet != 0)
    {
        BattleActor* target = (BattleActor*)self->targets[0];
        bullet->target = target;
        bullet->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*bullet).link_owner();
        bullet->attack_kind = 0;
        bullet->attack_index = 11;
        bool has_failed;
        Battle383520Object* joint = (Battle383520Object*)self->caster->control_joint2;

        if (joint == 0)
        {
            func_115C20(262, D_3E86A0, 0x18A88, 0, 0, 0, 0);
        }

        if (joint->unk61 == 0)
        {
            joint->func_slot60();
        }

        has_failed = true;
        position.x = joint->unk9c;
        position.y = joint->unkac;
        position.z = joint->unkbc;
        position.w = 1.0f;
        bullet->position = position;
        goal = target->position;
        goal.y = -1200.0f;
        bullet->rotation = self->caster->rotation;
        bullet->goal = goal;

        if (bullet->load((void*)battle_get_indexed_entry(&self->data, 5), battle_get_indexed_entry(&self->data, 6), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bullet, 1, 2);

            if (slot >= 0)
            {
                self->effects[1].slot = slot;
                self->effects[1].pool = 2;
                has_failed = false;
            }
        }

        if (has_failed)
        {
            bullet->destroy();
            bullet = 0;
            FlushCache(0);
        }
    }

    self->effects[1].effect = bullet;

    if (bullet == 0)
    {
        battle_show_debug_text(new (302, D_3E86A0) BattleDebugText, D_3E86A8);
    }
}

/**
 * @brief Run the spell Ray: shoot the bullet, open the circle in the sky and the one on the ground when it has arrived, and end after them.
 * @param self Spell script.
 */
void update_ray_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            if (self->unkd6_bits.has_experience_bonus == 0)
            {
                create_magic_start_rings(self, 2.5f);
            }
            else
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            create_ray_bullet(self);
            self->step = 1;
            break;
        case 1:
        {
            u8 is_bullet_gone = false;
            BattleMagicScriptEffect* slot = &self->effects[1];

            if (slot->effect != 0)
            {
                if (slot->effect->is_finished != 0)
                {
                    release_slot(slot);

                    if (g_battle->status->phase <= 4)
                    {
                        is_bullet_gone = true;
                    }
                    else
                    {
                        self->step = 3;
                    }
                }
            }
            else
            {
                is_bullet_gone = 1;
            }

            if (is_bullet_gone)
            {
                self->step = 2;
                bool was_added = false;
                BattleRaySkyCircle* sky_circle = new (112, D_3E86A0) BattleRaySkyCircle;

                if (sky_circle != 0)
                {
                    sky_circle->target = self->targets[0];
                    sky_circle->unk338 = self->caster;
                    static_cast<BattleEffectOwner&>(*sky_circle).link_owner();
                    sky_circle->attack_kind = 0;
                    sky_circle->attack_index = 11;
                    sky_circle->unk458[0] = 0;
                    sky_circle->laser_texture = battle_get_indexed_entry(&self->data, 7);
                    s32 shape_data = battle_get_indexed_entry(&self->data, 1);
                    shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&self->data, 2) - shape_data);
                    bool has_failed = true;

                    if (sky_circle->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 2), shape_data, 1) & 0xFF)
                    {
                        s32 slot_index = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, sky_circle, 1, 2);

                        if (slot_index >= 0)
                        {
                            sky_circle->hit_mode = 2;
                            self->effects[0].slot = slot_index;
                            self->effects[0].pool = 2;
                            has_failed = false;
                            was_added = true;
                            start_effect_sequencer((BattleGeneralAttack*)sky_circle, (void*)battle_get_indexed_entry(&self->data, 8), 0);
                        }
                    }

                    if (has_failed)
                    {
                        sky_circle->destroy();
                        sky_circle = 0;
                        FlushCache(0);
                    }
                }

                self->effects[0].effect = sky_circle;

                if (sky_circle == 0)
                {
                    battle_show_debug_text(new (150, D_3E86A0) BattleDebugText, D_3E86C0);
                }

                if (was_added)
                {
                    BattleEffect* ground_circle = new (158, D_3E86A0) BattleEffect;

                    if (ground_circle != 0)
                    {
                        BattleActor* target = (BattleActor*)self->targets[0];
                        ground_circle->target = target;
                        ground_circle->unk338 = self->caster;
                        static_cast<BattleEffectOwner&>(*ground_circle).link_owner();
                        ground_circle->attack_kind = 0;
                        ground_circle->attack_index = 11;
                        ground_circle->unk458[0] = 0;
                        FieldVec4A place = target->position;
                        place.y = get_ground_height(&place) - 30.0f;
                        ground_circle->position = place;
                        bool has_failed = true;

                        if (ground_circle->load((void*)battle_get_indexed_entry(&self->data, 3), battle_get_indexed_entry(&self->data, 4), 0, 0) & 0xFF)
                        {
                            s32 slot_index = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ground_circle, 1, 2);

                            if (slot_index >= 0)
                            {
                                ground_circle->ends_itself = 1;
                                ground_circle->waits_for_particles = 1;
                                ground_circle->unk298 = 3;
                                ground_circle->unk29c = 5.0f;
                                ground_circle->unk290 = 2;
                                ground_circle->unk294 = slot_index;
                                has_failed = false;
                                start_effect_sequencer((BattleGeneralAttack*)ground_circle, (void*)battle_get_indexed_entry(&self->data, 9), 0);
                            }
                        }

                        if (has_failed)
                        {
                            ground_circle->destroy();
                            ground_circle = 0;
                            FlushCache(0);
                        }
                    }

                    if (ground_circle == 0)
                    {
                        battle_show_debug_text(new (194, D_3E86A0) BattleDebugText, D_3E86D0);
                    }
                }
            }

            break;
        }
        case 2:
        {
            BattleMagicScriptEffect* slot = &self->effects[0];

            if (slot->effect != 0)
            {
                if (slot->effect->is_finished != 0)
                {
                    release_slot(slot);
                    self->step = 3;
                }
            }
            else
            {
                self->step = 3;
            }

            break;
        }
        case 3:
            if (self->unkd6_bits.overrides_silent_hit != 0)
            {
                self->second_timer += g_frame_ticks;

                if (!(self->second_timer < 45.0f))
                {
                    self->unkd6_bits.slows_in_air = 1;
                    self->file_index = 0;
                    self->unkd6_bits.ignores_invincibility = 0;
                }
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

            if (!(time < 150.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
