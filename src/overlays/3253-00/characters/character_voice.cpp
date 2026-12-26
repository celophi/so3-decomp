#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"

/**
 * @brief Play a voice sound of an actor that is up, if voices are on.
 * @param self Speaker.
 * @param sound Sound number.
 * @return Sound handle, or -1.
 */
s32 battle_enemy_play_voice(BattleEnemyActor* self, s32 sound)
{
    if (!battle_actor_is_down(self) && !is_out_of_battle((const BattleObjectB84*)self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = resident_sound_play_voice(g_sound, sound, self->sound_emitter, 0, 0x7F, 0);
        self->voice_handles[self->voice_index] = handle;
        self->voice_index ^= 1;
        return handle;
    }

    return -1;
}

/**
 * @brief Play a voice from loaded data for an actor in the battle, even a defeated one.
 * @param self Speaker.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_dying_voice(BattleActor* self, s32 data)
{
    if (!is_out_of_battle((const BattleObjectB84*)self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = resident_sound_bank_set_play_data((void*)g_battle->app->sound_bank_set, (u8*)data, self->sound_emitter, 0, 0x7F, 0, 1);
        self->voice_handles[self->voice_index] = handle;
        self->voice_index ^= 1;
        return handle;
    }

    return -1;
}

/**
 * @brief Play a voice from loaded data for an actor that can speak.
 * @param self Speaker.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_battle_end_voice(BattleActor* self, s32 data)
{
    if (!(character_flags(self->record) & 7) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = resident_sound_bank_set_play_data((void*)g_battle->app->sound_bank_set, (u8*)data, self->sound_emitter, 0, 0x7F, 0, 1);
        self->voice_handles[self->voice_index] = handle;
        self->voice_index ^= 1;
        return handle;
    }

    return -1;
}

/**
 * @brief Play the voice of a character that escapes.
 * @param self Speaker.
 */
void play_escape_voice(BattleActor* self)
{
    u32 salt;
    s32 flags;
    salt = self->record->checksum_salt;
    s32 encoded_flags = self->record->encoded_flags;

    if (self->record->flags_experience_checksum != (salt ^ (self->record->encoded_experience ^ (encoded_flags + salt))))
    {
        flags = 5;
    }
    else
    {
        flags = encoded_flags ^ 0x7DE3F7E3;
    }

    if (!(flags & 7) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        self->voice_handles[self->voice_index] = func_0041E6E0(self->sound_emitter, self->record->character_id);
        self->voice_index ^= 1;
    }
}

/**
 * @brief Play a line of the queue at the end of the battle.
 * @param self Speaker; it must be able to speak and still be in the battle.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_end_queue_line(BattleActor* self, void* data)
{
    if (!(character_flags(self->record) & 7) && !is_out_of_battle((const BattleObjectB84*)self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = func_0041E790(self->sound_emitter, data, 1);
        self->voice_handles[self->voice_index] = handle;
        self->voice_index ^= 1;
        return handle;
    }

    return -1;
}

/**
 * @brief Play a line of the queue at the start of the battle.
 * @param self Speaker; it must be able to speak.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_start_queue_line(BattleActor* self, void* data)
{
    if (!(character_flags(self->record) & 7) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = func_0041E960(self->sound_emitter, data, 1);
        self->voice_handles[self->voice_index] = handle;
        self->voice_index ^= 1;
        return handle;
    }

    return -1;
}

/**
 * @brief Play one of a character's four voices for an action that lures the enemies.
 * @param self Speaker.
 */
void func_002B21C0(BattlePlayerActor* self)
{
    if (!battle_actor_is_down(self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        self->voice_handles[self->voice_index] = func_0041E0D0(self->sound_emitter, self->record->character_id);
        self->voice_index ^= 1;
    }
}

/**
 * @brief Play what one character says to another.
 * @param self Speaker.
 * @param listener Character spoken to.
 */
void play_line_to_actor(BattleActor* self, BattleActor* listener)
{
    if (!battle_actor_is_down(self) && !is_out_of_battle((const BattleObjectB84*)self))
    {
        if (!self->record->stat_limit_type && (void*)self != (void*)listener && g_battle->settings->unk24_bits.bit4 != 0)
        {
            LibCharacterRecord* target = listener->record;

            if (target->stat_limit_type == 0)
            {
                self->voice_handles[self->voice_index] = func_0041E160(self->sound_emitter, self->record->character_id, target->character_id);
                self->voice_index ^= 1;
            }
        }
    }
}

/**
 * @brief Play the voice an actor's voice set has for an event.
 * @param self Speaker.
 * @param event Event number.
 * @param allows_character_lines Nonzero to let the lines of its character be used as well.
 */
void play_voice_set_line(BattleActor* self, s32 event, s32 allows_character_lines)
{
    if (!(character_flags(self->record) & 7))
    {
        s16 set = self->voice_set;

        if (set != -1 && g_battle->settings->unk24_bits.bit4 != 0)
        {
            self->voice_handles[self->voice_index] = func_0041EAD0(self->sound_emitter, set, event, allows_character_lines != 0);
            self->voice_index ^= 1;
        }
    }
}

/**
 * @brief Let a character say its line about a friend who was defeated, if it has one.
 * @param self Speaker.
 * @param defeated Defeated character.
 * @return 1 if a voice was played, otherwise 0.
 */
s32 play_defeat_reply_voice(BattleActor* self, BattleActor* defeated)
{
    if (!(character_flags(self->record) & 7) && !is_out_of_battle((const BattleObjectB84*)self) && (void*)self != (void*)defeated &&
        g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = func_0041E4B0(self->sound_emitter, self->record->character_id, defeated->record->character_id);

        if (handle != 0)
        {
            self->voice_handles[self->voice_index] = handle;
            self->voice_index ^= 1;
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Let a character react to a defeated friend with a line that fits everyone.
 * @param self Speaker.
 */
void play_general_reply_voice(BattleActor* self)
{
    if (!(character_flags(self->record) & 7) && !is_out_of_battle((const BattleObjectB84*)self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        self->voice_handles[self->voice_index] = func_0041E650(self->sound_emitter, self->record->character_id);
        self->voice_index ^= 1;
    }
}

struct Battle2AD5D0Object11Bits24
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle2AD5D0Object4
{
    u8 unk00[0x78];
    Battle2AD5D0Object7* unk78[11];
};

struct Battle2AD5D0Object7
{
    u8 unk00[0x718];
    float unk714;
    u8 unk718[0x468];
    Battle2AD5D0Object16* unkb84;
};

struct Battle2AD5D0Object16
{
    s16 unk00;
};

/** @brief Return the character number of an actor. */
static inline s32 character_id(const BattleEnemyActor* self)
{
    return self->record->character_id;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
// ASIDE s32 play_defeat_voice(BattleEnemyActor* self, s32 dry_run)
s32 play_defeat_voice(BattleEnemyActor* self, s32 dry_run);
#pragma pop

/**
 * @brief Play a voice from loaded data for a caster that is up.
 * @param self Speaker.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_cast_voice(BattleActor* self, s32 data)
{
    if (!battle_actor_is_down(self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 handle = resident_sound_bank_set_play_data((void*)g_battle->app->sound_bank_set, (u8*)data, self->sound_emitter, 0, 0x7F, 0, 1);
        self->voice_handles[self->voice_index] = handle;
        self->voice_index ^= 1;
        return handle;
    }

    return -1;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Play the voice of an actor that takes damage.
 * @param self Actor that was hit.
 * @param damage HP damage.
 */
void play_damage_voice(BattleActor* self, s32 damage)
{
    s32 motion = self->voice_id;

    if (!(character_flags(self->record) & 7) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        if (self->voice_set != -1)
        {
            LibCharacterRecord* status = self->record;
            self->voice_handles[self->voice_index] =
                func_0041FD10(self->sound_emitter, self->voice_set, damage, character_hp(status), character_max_hp(status));
            self->voice_index ^= 1;
            return;
        }

        if (motion >= 50)
        {
            if (motion == 0x4C || motion == 0x60 || motion == 0x4A || motion == g_battle->unk2f)
            {
                s32 voice;
                s32 hp = character_hp(self->record);
                s32 max_hp = character_max_hp(self->record);

                if (hp - damage < 0 || battle_actor_is_down(self))
                {
                    return;
                }

                if (((u32)func_0010DA50() & 0xFFFF) > 0x5208)
                {
                    return;
                }

                if ((hp >= (max_hp >> 2) && hp - damage < (max_hp >> 2)) || (hp >= (max_hp >> 3) && hp - damage < (max_hp >> 3)))
                {
                    if (((u32)func_0010DA50() & 0xFFFF) < 0xC350)
                    {
                        voice = 5;
                    }
                    else
                    {
                        voice = func_0010D570(3) + 3;
                    }
                }
                else if ((max_hp >> 4) < damage)
                {
                    if (((u32)func_0010DA50() & 0xFFFF) < 0xA7F8)
                    {
                        voice = 5;
                    }
                    else
                    {
                        voice = 4;
                    }
                }
                else
                {
                    if (((u32)func_0010DA50() & 0xFFFF) < 0x9470)
                    {
                        voice = 3;
                    }
                    else
                    {
                        voice = func_0010D570(2) + 3;
                    }
                }

                if (motion == 0x4C || motion == 0x60 || motion == 0x4A)
                {
                    voice += 6;
                }

                self->voice_handles[self->voice_index] = resident_sound_play_at(g_sound, voice, self->sound_emitter, (s32)7, (s32)0, (s32)0x7F, (s32)0);
                self->voice_index ^= 1;
            }
        }
    }
}
#pragma pop

struct Battle2AE230Object
{
    ResidentSoundEmitter* unk00;
};

/**
 * @brief Play the voice of an actor that attacks.
 * @param self Attacker.
 * @param strength Strength of the attack.
 */
void play_attack_voice(BattleActor* self, s32 strength)
{
    s32 result;
    s32 value55b = self->voice_id;

    if (!battle_actor_is_down(self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        s32 value584 = self->voice_set;

        if (value584 != -1)
        {
            self->voice_handles[self->voice_index] = func_0041FEB0(self->sound_emitter, value584, strength);
            self->voice_index ^= 1;
            return;
        }

        if (value55b >= 50)
        {
            if (value55b != 0x4C && value55b != 0x60 && value55b != 0x4A)
            {
                if (value55b == g_battle->unk2f)
                {
                    goto block_11;
                }
            }
            else
            {
            block_11:

                if (strength == 0)
                {
                    if ((resident_next_random_word() & 0xFFFF) < 0xA028)
                    {
                        result = resident_random_below(2);
                    }
                    else
                    {
                        result = resident_random_below(3);
                    }
                }
                else if ((resident_next_random_word() & 0xFFFF) < 0xA028)
                {
                    result = 2;
                }
                else
                {
                    result = resident_random_below(3);
                }

                if (value55b == 0x4C || value55b == 0x60 || value55b == 0x4A)
                {
                    result += 6;
                }

                Battle2AE230Object* target = (Battle2AE230Object*)&self->sound_emitter;
                self->voice_handles[self->voice_index] = resident_sound_play_at(g_sound, result, target->unk00, 7, 0, 0x7F, 0);
                self->voice_index ^= 1;
            }
        }
    }
}
