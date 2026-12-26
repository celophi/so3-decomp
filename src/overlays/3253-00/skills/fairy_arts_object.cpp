#include "overlays/3253-00/skills/fairy_arts_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class Battle2B2050Object;
class BattleEffect;
class LibTransform;

struct BattlePartSet;

struct Battle39EEB0Object;
struct Battle3B5870Object;

extern float D_3E1ED4[];
extern u8 D_3E2790[];
extern u8 D_3E2798[];
extern u8 D_3E27A8[];

/**
 * @brief Hit an actor. The step of the attack decides how far the actor is thrown.
 * @param self Fairy effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_fairy_arts(BattleFairyArtsEffect* self, void* origin, void* point, void* hit_actor)
{
    BattleActor* owner = (BattleActor*)self->unk338;
    owner->unk542_bits.overrides_silent_hit = 1;
    owner->knockback_resistance = (void*)0x20;
    s32 state = self->state;

    if (state == 9)
    {
        owner->unk541_bits.touches_ground = 1;
        owner->unk542_bits.silent_hit = 1;
        owner->knockback_forward = 15.0f;
        owner->knockback_up = 25.0f;
        owner->unk5c8 = 0xFF;
    }
    else if (state == 3)
    {
        owner->unk541_bits.touches_ground = 1;
        owner->unk542_bits.silent_hit = 1;
        owner->knockback_forward = 0.0f;
        owner->knockback_up = 45.0f;
        owner->unk5c8 = 0xFF;
    }

    check_attacker(owner, 504, (const char*)D_3E2790);
    check_attack_number(self->attack_kind, 505, (const char*)D_3E2790);
    check_attack_number(self->attack_index, 506, (const char*)D_3E2790);
    battle_apply_attack_hit(owner, hit_actor, point, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
    owner->unk541_bits.touches_ground = 0;
    owner->unk542_bits.overrides_silent_hit = 0;
    owner->unk542_bits.silent_hit = 0;
}

/** @brief Find the fairy in the model. */
void BattleFairyArtsEffect::on_model_created()
{
    fairy_node = (LibTransform*)func_004A1120(model, (const char*)D_3E27A8);
}

/**
 * @brief Create the effect on the ground below the fairy.
 * @param self Fairy effect.
 */
void create_fairy_arts_ring(BattleFairyArtsEffect* self)
{
    FieldVec4A position;

    if (g_battle->status->phase <= 5)
    {
        BattleRangeCircleModel* ring = new (432, (const char*)D_3E2790) BattleRangeCircleModel;

        if (ring != 0)
        {
            LibTransform* transform = self->fairy_node;

            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            LibTransform* fairy_node = self->fairy_node;
            position.x = fairy_node->transform.m[0][3];
            position.y = fairy_node->transform.m[1][3];
            position.z = fairy_node->transform.m[2][3];
            position.w = 1.0f;
            position.y = 0.0f;
            ring->set_translation_vector((LibVector4*)&position);
            ring->needs_placing = 1;
            *(float*)&ring->radius = 5.0f;
            ring->needs_placing = 1;
            ring->height = 7.0f;
            ring->color = 0x80000000;
            ring->side_count = 0x18;
            ring->ring_count = 7;
            ring->pulse_position = (u8)ring->ring_count - 1;
            bool is_registered = 0;
            ring->is_pulsing = 0;
            ring->unk938 = 0;

            if (ring->owner_slot08() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                if (slot >= 0)
                {
                    is_registered = 1;
                    ring->unk290 = 2;
                    ring->unk294 = slot;
                }
            }

            if (!is_registered)
            {
                ring->destroy();
                ring = 0;
                FlushCache(0);
            }
        }

        self->ground_ring = ring;

        if (ring == 0)
        {
            battle_show_debug_text(new (466, (const char*)D_3E2790) BattleDebugText, D_3E27C0);
        }
    }
}

/**
 * @brief Update the fairy.
 *
 * It appears on the ground, hits in four phases with different hit shapes and leaves again.
 *
 */
void BattleFairyArtsEffect::update()
{
    float ground;
    FieldVec4A position;
    FieldVec4A hit_position;
    FieldVec4A hit_position2;
    FieldVec4A hit_position3;
    FieldVec4A hit_position4;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    LibTransform* node = fairy_node;

    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    LibTransform* node2 = fairy_node;
    BattleState* battle = g_battle;
    position.x = node2->transform.m[0][3];
    position.y = node2->transform.m[1][3];
    position.z = node2->transform.m[2][3];
    position.w = 1.0f;
    battle_sample_ground_height(battle->app->stage_holder->stage, &position, (Battle265660Object3*)&ground);
    position = this->position;
    position.y = ground;
    this->position = position;
    func_003AD2A0((Battle3B2750Object11*)this);
    update_effect_shape_lines((BattleEffectOwner*)&unk290);
    u8 step = state;
    float time = timer;

    switch (step)
    {
    case 0:
        if (is_canceled != 0)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
        else if (!(time < 70.0f))
        {
            state = 1;
            create_fairy_arts_ring(this);
        }

        break;
    case 1:
        if (ground_ring != 0)
        {
            float level = 100.0f * (0.1f * (time - 70.0f));
            level = ee_min(level, 100.0f);
            BattleRangeCircleModel* effect = ground_ring;
            *(float*)&effect->radius = level;
            effect->needs_placing = 1;
        }

        if (!(time < 80.0f))
        {
            state = 2;
        }

        break;
    case 2:
        if (!(time < 98.0f))
        {
            state = 3;
            hit_interval = 20.0f;
        }

        break;
    case 3:
        hit_position = this->position;
        test_effect_hit((Battle3B5870Object*)&unk290, &hit_position, 0xF, 0x20);

        if (!(time < 110.0f))
        {
            state = 4;
        }

        break;
    case 4:
        if (!(time < 112.0f))
        {
            state = 5;
        }

        break;
    case 5:
        if (ground_ring != 0)
        {
            float level = 100.0f * (1.0f - 0.1f * (time - 112.0f));
            level = ee_max(level, 0.0f);
            BattleRangeCircleModel* effect = ground_ring;
            *(float*)&effect->radius = level;
            effect->needs_placing = 1;
        }

        if (!(time < 122.0f))
        {
            state = 6;
            BattleRangeCircleModel* ring = ground_ring;

            if (ring != 0)
            {
                static_cast<BattleModelSettings&>(*ring).release();
                ground_ring = 0;
            }
        }

        break;
    case 6:
        if (!(time < 258.0f))
        {
            state = 7;
            LibTransform* impact_node = (LibTransform*)func_004A1120(model, D_3E27D8);

            if (impact_node != 0)
            {
                if (!impact_node->matrix_ready)
                {
                    impact_node->update_transform_matrix();
                }

                hit_position2.x = impact_node->transform.m[0][3];
                hit_position2.y = impact_node->transform.m[1][3];
                hit_position2.z = impact_node->transform.m[2][3];
                hit_position2.w = 1.0f;
            }
            else
            {
                hit_position2 = this->position;
                hit_position2.y -= 120.0f;
            }

            test_effect_hit((Battle3B5870Object*)&unk290, &hit_position2, 0xF, 4);
        }

        break;
    case 7:
        if (!(time < 315.0f))
        {
            state = 8;
            LibTransform* impact_node = (LibTransform*)func_004A1120(model, D_3E27E8);

            if (impact_node != 0)
            {
                if (!impact_node->matrix_ready)
                {
                    impact_node->update_transform_matrix();
                }

                hit_position3.x = impact_node->transform.m[0][3];
                hit_position3.y = impact_node->transform.m[1][3];
                hit_position3.z = impact_node->transform.m[2][3];
                hit_position3.w = 1.0f;
            }
            else
            {
                hit_position3 = this->position;
                hit_position3.y -= 50.0f;
            }

            test_effect_hit((Battle3B5870Object*)&unk290, &hit_position3, 0xF, 8);
        }

        break;
    case 8:
        if (!(time < 366.0f))
        {
            state = 9;
            hit_interval = 10.0f;
        }

        break;
    case 9:
        hit_position4 = this->position;
        hit_position4.y -= 150.0f;
        test_effect_hit((Battle3B5870Object*)&unk290, &hit_position4, 0xF, 0x10);

        if (!(time < 420.0f))
        {
            state = 10;
        }

        break;
    case 10:
        if (!(time < 555.0f))
        {
            state = 11;
            create_fairy_arts_ring(this);
        }

        break;
    case 11:
        if (ground_ring != 0)
        {
            float level = 150.0f * (0.1f * (time - 555.0f));
            level = ee_min(level, 150.0f);
            BattleRangeCircleModel* effect = ground_ring;
            *(float*)&effect->radius = level;
            effect->needs_placing = 1;
        }

        if (!(time < 565.0f))
        {
            state = 12;
        }

        break;
    case 12:
        if (!(time < 590.0f))
        {
            state = 13;
        }

        break;
    case 13:
        if (ground_ring != 0)
        {
            float level = 150.0f * (1.0f - 0.1f * (time - 590.0f));
            level = ee_max(level, 0.0f);
            BattleRangeCircleModel* effect = ground_ring;
            *(float*)&effect->radius = level;
            effect->needs_placing = 1;
        }

        if (!(time < 600.0f))
        {
            state = 14;
            BattleRangeCircleModel* ring2 = ground_ring;

            if (ring2 != 0)
            {
                static_cast<BattleModelSettings&>(*ring2).release();
                ground_ring = 0;
            }
        }

        break;
    case 14:
        if (battle_part_is_finished(&part_set))
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }

        break;
    }

    if (is_canceled != 0)
    {
        s32 kind = unk36d;

        switch (kind)
        {
        case 0:
        case 1:
        case 2:
            kind = (u8)(kind * 2);

            if (time >= D_3E1ED0[kind])
            {
                if (unk36d == 0)
                {
                    vu0_move_against_xyzw(&this->position, &this->position, &direction, 71.0f);
                }

                state = 10;
                unk36d = 100;
                skip_motion_movement(&part_set);
                time = D_3E1ED4[(u8)kind];
                battle_set_part_frame(&part_set, time);
                time -= D_1B66B4;
            }

            break;
        }
    }

    time += D_1B66B4;
    timer = time;
}

/** @brief Destroy the fairy and release its effect on the ground. */
BattleFairyArtsEffect::~BattleFairyArtsEffect()
{
    if (ground_ring != 0)
    {
        static_cast<BattleModelSettings&>(*ground_ring).release();
    }
}

/**
 * @brief Stop the ability and let the fairy leave at its next exit time.
 * @param self Peppita.
 */
void stop_fairy_arts(BattlePeppitaActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleFairyArtsEffect* effect = (BattleFairyArtsEffect*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded)
            {
                s32 i = 0;
                effect->is_canceled = 1;
                sequencer = 0;
            loop_6:

                if (!!(effect->timer <= ((float*)D_3E1ED0)[(s32)sequencer]))
                {
                    effect->unk36d = i;
                }
                else
                {
                    i++;
                    sequencer = (u8*)sequencer + 2;

                    if (i >= 3)
                    {
                        effect->unk36d = 100;
                    }
                    else
                    {
                        goto loop_6;
                    }
                }
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}
