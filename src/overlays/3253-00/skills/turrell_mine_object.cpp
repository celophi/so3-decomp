#include "overlays/3253-00/skills/turrell_mine_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Make the mine explode at its next update.
 * @param self Mine.
 */
void fade_out_turrell_mine(ConstantByteSetterOwnertext_002BF510* self)
{
    self->unk39d = 0x1;
}

struct Battle3ACB90Object2;

/**
 * @brief Play a sound at an object.
 * @param sound Sound number.
 * @param source Object that makes the sound.
 * @param pitch Change of the pitch.
 * @return Handle of the sound.
 */
static inline s32 play_sound(s32 sound, s32 source, s32 pitch)
{
    return resident_sound_play_at(g_sound, sound, (ResidentSoundEmitter*)source, 0, 0, 0x7F, pitch);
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
    if (has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        return;
    }

    BattleEffect::update();
    update_effect_shape_lines((BattleEffectOwner*)&unk290);

    if (is_finished == 0)
    {
        FieldVec4A place = this->position;

        if (is_on_ground == 0)
        {
            place.y += fall_speed;
            float ground;
            battle_sample_ground_height(g_battle->app->stage_holder->stage, &place, (Battle265660Object3*)&ground);

            if (place.y >= ground)
            {
                place.y = ground;
                is_on_ground = 1;

                if (allocate_sound_slots((Battle3B5AC0Object2*)&unk290, (s32)1) != 0)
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

            if (other != 0 && side == get_actor_side(other) && !battle_actor_is_down(other) && !is_out_of_battle((const BattleObjectB84*)other) &&
                is_actor_in_cylinder(&place, (Battle3ACB90Object2*)other, 50.0f, 30.0f))
            {
                is_finished = 1;
            }
        }
    }
    else
    {
        BattleGeneralAttack* explosion = new (157, D_3E2BA0) BattleGeneralAttack;

        if (explosion != 0)
        {
            explosion->target = target;
            explosion->unk338 = unk338;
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
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, 1, 2);

                    if (slot >= 0)
                    {
                        explosion->hit_mode = 2;
                        explosion->unk290 = 2;
                        explosion->unk294 = slot;
                        has_failed = 0;
                        explosion->hit_interval = 16.0f;
                        add_attack_window((Battle3C8390Object2*)explosion, 4, 1.0f, 32.0f);

                        if (allocate_sound_slots((Battle3B5AC0Object2*)&explosion->unk290, 1) != 0)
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
            battle_show_debug_text(new (199, D_3E2BA0) BattleDebugText, D_3E2BC0);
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

    float level = 1.0f + func_004E70B0(phase);
    FieldVec4A color;
    color.x = level;
    level = ee_min(level, 1.5f);
    color.y = level;
    color.z = level;
    color.w = 1.0f;
    battle_effect_body_set_color((Battle270810Object6*)this, &color);
}
