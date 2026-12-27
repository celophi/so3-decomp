#include "overlays/3253-00/skills/turrell_mine_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/camera_context.h"

/**
 * @brief Make the mine explode at its next update.
 * @param self Mine.
 */
void fade_out_turrell_mine(ConstantByteSetterOwnertext_002BF510* self)
{
    self->unk39d = 0x1;
}

/**
 * @brief Play a sound at an object.
 * @param sound Sound number.
 * @param source Object that makes the sound.
 * @param pitch Change of the pitch.
 * @return Handle of the sound.
 */
static inline s32 play_sound(s32 sound, s32 source, s32 pitch)
{
    return resident_sound_play_at(g_sound, sound, (LibTransform*)source, 0, 0, 0x7F, pitch);
}

/**
 * @brief Test whether a number is odd.
 * @param number Number to test.
 * @return Whether it is odd.
 */
static inline bool is_odd(u8 number)
{
    return number & 1;
}

/**
 * @brief Update a mine.
 *
 * It falls to the ground and blinks faster and faster. It explodes after four seconds, or as soon as an opponent comes close.
 *
 */
void BattleTurrellMine::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        return;
    }

    BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();

    if (is_finished == 0)
    {
        FieldVec4A place = this->position;

        if (is_on_ground == 0)
        {
            place.y += fall_speed;
            float ground;
            g_battle->app->stage_holder->stage->sample_ground_height(&place, (Battle265660Object3*)&ground);

            if (place.y >= ground)
            {
                place.y = ground;
                is_on_ground = 1;

                if (((BattleEffectOwner*)(&pool))->allocate_sound_slots((s32)1) != 0)
                {
                    s32 handle = play_sound(0x121, (s32)sound_emitter, -5000);

                    set_effect_sound(*this, 0, handle);
                }
            }
            else
            {
                fall_speed += 0.75f;
            }

            this->position = place;
        }

        u8 side = get_actor_side((BattleActor*)target);
        BattleCharacterManager* party = g_battle->app->characters;

        for (s32 i = 0; i < 11; i++)
        {
            BattleActor* other = party->actors[i];

            if (other != 0 && side == get_actor_side(other) && !other->is_down() && !is_out_of_battle((const BattleObjectB84*)other) &&
                is_actor_in_cylinder(&place, (BattleActor*)other, 50.0f, 30.0f))
            {
                is_finished = 1;
            }
        }
    }
    else
    {
        BattleGeneralAttack* explosion = new (157, g_turrell_mine_object_cpp_name) BattleGeneralAttack;

        if (explosion != 0)
        {
            explosion->target = target;
            explosion->attacker = attacker;
            static_cast<BattleEffectOwner&>(*explosion).link_owner();
            set_effect_origin(explosion, attack_kind, attack_index);
            FieldVec4A place = position;
            explosion->position = place;
            BattleIndexedData* record = ability_record;
            s32 shape_data = battle_get_indexed_entry(record, 5);
            shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(record, 6) - shape_data);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (explosion->load((void*)battle_get_indexed_entry(record, 4), battle_get_indexed_entry(record, 6), shape_data, 1) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(explosion, 1, 2);

                    if (slot >= 0)
                    {
                        explosion->hit_mode = 2;
                        explosion->pool = 2;
                        explosion->slot = slot;
                        has_failed = 0;
                        explosion->hit_interval = 16.0f;
                        explosion->add_window(4, 1.0f, 32.0f);

                        if (((BattleEffectOwner*)(&explosion->pool))->allocate_sound_slots(1) != 0)
                        {
                            s32 handle = play_sound(382, (s32)explosion->sound_emitter, 0);
                            set_effect_sound(*explosion, 0, handle);
                        }
                    }
                }
            }

            if (has_failed)
            {
                explosion->destroy();
                explosion = 0;
                FlushCache(0);
            }
        }

        if (explosion == 0)
        {
            battle_show_debug_text(new (199, g_turrell_mine_object_cpp_name) BattleDebugText, g_turrell_mine_explode_text);
        }

        static_cast<BattleEffectOwner&>(*this).release();
        return;
    }

    float time = timer;
    time += g_frame_ticks;

    if (time >= 60.0f)
    {
        time -= 60.0f;
        state++;
    }

    timer = time;
    float phase;

    switch (state)
    {
    case 0:
        phase = 0.0f;
        break;
    case 1:
        phase = 0.05235988f * time;
        break;
    case 2:
        phase = 0.10471976f * time;
        break;
    case 3:
        phase = 0.20943952f * time;
        break;
    default:
        is_finished = 1;
        return;
    }

    if (is_odd((u32)(0.31830987f * phase)))
    {
        phase -= 3.1415927f;
    }

    float level = 1.0f + lib_sine_degree9(phase);
    FieldVec4A color;
    color.x = level;
    level = ee_min(level, 1.5f);
    color.y = level;
    color.z = level;
    color.w = 1.0f;
    battle_effect_body_set_color((Battle270810Object6*)this, &color);
}
