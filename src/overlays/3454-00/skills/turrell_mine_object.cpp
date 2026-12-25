#include "overlays/3454-00/skills/turrell_mine_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"

/**
 * @brief Make the mine explode at its next update.
 * @param self Mine.
 */
void fade_out_turrell_mine(ConstantByteSetterOwnertext_002BF510* self)
{
    self->unk39d = 0x1;
}

class BattleActor;
class BattleEffect;
struct ResidentSoundEmitter;

struct Battle3ACB90Object2;

struct Battle2C3720Object3
{
    u8 unk00[0x78];
    void* unk78[11];
};

struct Battle2C3720Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

class Battle2C3720Object6
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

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

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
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

    func_003B2750((Battle3B2750Object11*)this);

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
                    s32 handle = play_sound(0x153, (s32)sound_emitter, -5000);

                    if ((s32*)sounds != 0)
                    {
                        *(s32*)sounds = handle;
                    }
                }
            }
            else
            {
                fall_speed += 0.75f;
            }

            this->position = place;
        }

        s32 side = battle_get_side((BattleActor*)target, unk338) & 0xFF;
        Battle2C3720Object3* party = (Battle2C3720Object3*)g_battle->app->characters;

        for (s32 i = 0; i < 0xB; i++)
        {
            void* other = party->unk78[i];

            if (other != 0 && (side & 0xFF) == battle_get_side((BattleActor*)other, unk338) && !battle_actor_is_down((BattleActor*)other) &&
                !is_out_of_battle((const BattleObjectB84*)other) && is_actor_in_cylinder(&place, (Battle3ACB90Object2*)other, 50.0f, 30.0f))
            {
                is_finished = 1;
            }
        }
    }
    else
    {
        Battle2C3720Object8 settings;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = ability_record;
        settings.unk04 = 4;
        settings.unk08 = 6;
        settings.unk0c = 5;
        FieldVec4A* position = &this->position;
        settings.unk10 = (s32)position;
        settings.unk24 = (s32)unk338;
        settings.unk28 = (s32)target;
        settings.unk2c = attack_kind;
        settings.unk30 = attack_index;
        settings.unk34 = 16.0f;
        BattleEffect* effect = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (effect != 0)
        {
            effect->power_rate = power_rate;
            add_attack_window((Battle3C8390Object2*)effect, (s32)4, (float)1.0f, (float)32.0f);

            if (allocate_sound_slots((Battle3B5AC0Object2*)&effect->unk290, (s32)1) != 0)
            {
                s32 handle = play_sound(440, (s32)effect->sound_emitter, 0);

                if ((s32*)effect->sounds != 0)
                {
                    *(s32*)effect->sounds = handle;
                }
            }
        }

        ((Battle2C3720Object6*)&unk290)->func_slot0C();
        return;
    }

    float time = timer;
    time += D_1B6688;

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

    float level = 1.0f + func_004CC690(phase);
    FieldVec4A color;
    color.x = level;
    level = ee_min(level, 1.5f);
    color.y = level;
    color.z = level;
    color.w = 1.0f;
    battle_effect_body_set_color((Battle270810Object6*)this, &color);
}
#pragma pop
