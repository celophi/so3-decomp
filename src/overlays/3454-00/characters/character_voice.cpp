#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"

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
        self->voice_handles[self->voice_index] = func_0042F160(self->sound_emitter, self->record->character_id);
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
        s32 handle = func_0042F210(self->sound_emitter, data, 1);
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
        s32 handle = func_0042F3E0(self->sound_emitter, data, 1);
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
void func_002AD1C0(BattlePlayerActor* self)
{
    if (!battle_actor_is_down(self) && g_battle->settings->unk24_bits.bit4 != 0)
    {
        self->voice_handles[self->voice_index] = func_0042EB50(self->sound_emitter, self->record->character_id);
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
    if (!g_battle->unk2c_bits.is_versus && !battle_actor_is_down(self) && !is_out_of_battle((const BattleObjectB84*)self))
    {
        if (!self->record->stat_limit_type && (void*)self != (void*)listener && g_battle->settings->unk24_bits.bit4 != 0)
        {
            LibCharacterRecord* target = listener->record;

            if (target->stat_limit_type == 0)
            {
                self->voice_handles[self->voice_index] = func_0042EBE0(self->sound_emitter, self->record->character_id, target->character_id);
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
            self->voice_handles[self->voice_index] = func_0042F550(self->sound_emitter, set, event, allows_character_lines != 0);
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
    if (!g_battle->unk2c_bits.is_versus)
    {
        if (!(character_flags(self->record) & 7) && !is_out_of_battle((const BattleObjectB84*)self) && (void*)self != (void*)defeated &&
            g_battle->settings->unk24_bits.bit4 != 0)
        {
            s32 handle = func_0042EF30(self->sound_emitter, self->record->character_id, defeated->record->character_id);

            if (handle != 0)
            {
                self->voice_handles[self->voice_index] = handle;
                self->voice_index ^= 1;
                return 1;
            }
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
    if (!g_battle->unk2c_bits.is_versus)
    {
        if (!(character_flags(self->record) & 7) && !is_out_of_battle((const BattleObjectB84*)self) && g_battle->settings->unk24_bits.bit4 != 0)
        {
            self->voice_handles[self->voice_index] = func_0042F0D0(self->sound_emitter, self->record->character_id);
            self->voice_index ^= 1;
        }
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
    u8 unk00[0x714];
    float unk714;
    u8 unk718[0x46C];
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
/**
 * @brief Play the voice of a defeated actor, and let its friends react.
 * @param self Defeated actor.
 * @param dry_run Nonzero to only look the voice up.
 * @return Sound handle, or -1.
 */
s32 play_defeat_voice(BattleEnemyActor* self, s32 dry_run)
{
    s32 result = -1;

    if (self->voice_set != -1)
    {
        if (g_battle->settings->unk24_bits.bit4 != 0)
        {
            result = func_00430AA0(self->sound_emitter, self->voice_set);
            self->voice_handles[self->voice_index] = result;
            self->voice_index ^= 1;
        }

        if (g_battle->unk2c_bits.is_versus != 0)
        {
            return result;
        }

        s32 affinities[2];
        Battle2AD5D0Object7* partners[2];
        s32 count = 0;
        s32 id = self->record->character_id;
        BattleData_4* save = g_battle->settings;

        affinities[1] = 0;
        partners[1] = 0;
        affinities[0] = 0;
        partners[0] = 0;
        Battle2AD5D0Object4* party = (Battle2AD5D0Object4*)g_battle->app->characters;

        for (s32 i = 0; i < 0xB; i++)
        {
            Battle2AD5D0Object7* target = party->unk78[i];

            if (target != 0 && battle_get_side((BattleActor*)target, 0) == 0 && !battle_actor_is_down((BattleActor*)target) &&
                !is_out_of_battle((const BattleObjectB84*)target))
            {
                s32 other = target->unkb84->unk00;

                if (other != id)
                {
                    affinities[count] = func_00457980(save, id, other);
                    partners[count] = target;
                    count++;
                }
            }
        }

        for (s32 i = 0; i < count - 1; i++)
        {
            s32 highest = affinities[i];
            s32 index = i;

            for (s32 j = i + 1; j < count; j++)
            {
                if (affinities[j] > highest)
                {
                    highest = affinities[j];
                    index = j;
                }
            }

            if (index != i)
            {
                Battle2AD5D0Object7* partner = partners[index];
                partners[index] = partners[i];
                partners[i] = partner;
                affinities[index] = affinities[i];
                affinities[i] = highest;
            }
        }

        bool angered = false;

        for (s32 i = 0; i < count; i++)
        {
            if (affinities[i] > 10 && func_0010CAA0(0x1180) <= affinities[i] * 60)
            {
                play_general_reply_voice((BattleActor*)partners[i]);
                Battle2AD5D0Object7* partner = partners[i];
                float duration = 1800.0f + func_00457980(g_battle->settings, character_id(self), partner->unkb84->unk00) * 40;

                if (partner->unk714 <= duration)
                {
                    partner->unk714 = duration;
                }

                BattleTrophies* effects = g_battle->status->trophies;

                if (effects != 0)
                {
                    count_anger(effects, (BattleActor*)partner);
                }

                angered = true;
            }
        }

        if (angered)
        {
            return result;
        }

        for (s32 i = 0; i < count; i++)
        {
            if (play_defeat_reply_voice((BattleActor*)partners[i], self))
            {
                return result;
            }
        }
    }
    else if (self->voice_id >= 50 && g_battle->settings->unk24_bits.bit4 != 0)
    {
        if (!is_status_immune((const BattleObjectB84*)self) && ((u32)func_0010CF80() & 0xFFFF) > 0x5208)
        {
            return -1;
        }

        s32 variants = 1;
        s32 voice = -1;
        s32 id = self->record->character_id;
        s32 motion = self->voice_id;

        switch (motion)
        {
        case 0x4E:
            if (id == 0x1FA)
            {
                voice = 0x1596;
            }
            else
            {
                variants = 2;
            }

            break;
        case 90:
            if (id == 0x21E)
            {
                variants = 2;
            }
            else
            {
                voice = 0x15A3;
            }

            break;
        case 0x59:
            if (id == 0x204)
            {
                voice = 0x15FE;
            }
            else
            {
                voice = 0x15FF;
            }

            break;
        case 50:
        case 0x5B:
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 100:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
            variants = 3;
            break;
        case 0x35:
            if (id == 0x207)
            {
                voice = 0x1676;
            }
            else
            {
                voice = 0x1675;
            }

            break;
        case 0x36:
            if (id == 0x208 || id == 0x20A)
            {
                voice = 0x1679;
            }
            else
            {
                voice = 0x1678;
            }

            break;
        case 0x37:
            if (id == 0x209 || id == 0x20B || id == 0x23C)
            {
                voice = 0x167C;
            }
            else
            {
                voice = 0x167B;
            }

            break;
        case 0x5D:
            if (id == 0x206 || id == 0x210)
            {
                voice = 0x1680;
            }
            else
            {
                voice = 0x167F;
            }

            break;
        }

        if (voice == -1)
        {
            voice = D_3DCA6C[motion] + func_0010CC40(0, variants);
        }

        if (voice > 10)
        {
            if (dry_run != 0)
            {
                return voice;
            }

            if (func_00102D00(D_1B65E8) != 0)
            {
                s32 handle = func_00111C50(D_1B65F8, voice, self->sound_emitter, 0, 0x7F, 0);
                self->voice_handles[self->voice_index] = handle;
                self->voice_index ^= 1;
                return handle;
            }
        }
    }

    return -1;
}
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
                func_00430B00(self->sound_emitter, self->voice_set, damage, character_hp(status), character_max_hp(status));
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

                if (((u32)func_0010CF80() & 0xFFFF) > 0x5208)
                {
                    return;
                }

                if ((hp >= (max_hp >> 2) && hp - damage < (max_hp >> 2)) || (hp >= (max_hp >> 3) && hp - damage < (max_hp >> 3)))
                {
                    if (((u32)func_0010CF80() & 0xFFFF) < 0xC738)
                    {
                        voice = 5;
                    }
                    else
                    {
                        voice = func_0010CAA0(3) + 3;
                    }
                }
                else if ((max_hp >> 4) < damage)
                {
                    if (((u32)func_0010CF80() & 0xFFFF) < 0xA7F8)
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
                    if (((u32)func_0010CF80() & 0xFFFF) < 0x9470)
                    {
                        voice = 3;
                    }
                    else
                    {
                        voice = func_0010CAA0(2) + 3;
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
            self->voice_handles[self->voice_index] = func_00430CA0(self->sound_emitter, value584, strength);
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
