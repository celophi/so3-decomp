#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_element_palette.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/effects/counter_aura_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_object.h"

struct Battle3BC5C0Object4;
class BattleActor;
class LibTransform;

struct Battle293880Object2;
class Battle293B60Object3;
struct Battle293EA0Object;
class Battle294AA0Object2;
struct Battle3BADF0Object3;
class Battle3BBBB0Object;
struct Battle3BBF90Object4;
struct Battle3BBF90Object5;

extern u8 D_15EE90[];
extern u8 D_169410[];
extern u8 D_16943C[];
extern u8 D_169750[];
extern u8 D_16977C[];

u32 func_0010D570(s32 value0);

s32 func_0010DA50();

struct Battle292CD0Object
{
    u8 unk00[0x230];
    s8 unk250;
};

/**
 * @brief End poison.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void BattleActor::cure_poison(s32 quiet)
{
    float scale;

    if (quiet == 0)
    {
        if (character_flags(record) & 5 || is_out_of_battle((const BattleObjectB84*)this))
        {
            return;
        }
    }

    LibCharacterRecord* target2 = record;

    if (character_flags(target2) & 8)
    {
        if (quiet != 0)
        {
            scale = 0.0f;
        }
        else
        {
            scale = 30.0f;
            resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);
        }

        remove_character_flags(target2, 8);

        if (has_poison_tint != 0)
        {
            start_condition_tint(5, scale);
            has_poison_tint = 0;
        }
    }

    Battle292CD0Object* target = poison_effect;

    if (target != 0)
    {
        target->unk250 = 1;
        poison_effect = 0;
    }
}

/**
 * @brief Try to poison an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleActor::poison_actor(s32 force)
{
    float scale;

    if ((g_battle->app->is_invincible != 0 || unkc98 != 0) && force == 0)
    {
        return;
    }

    if (!is_status_immune((const BattleObjectB84*)this))
    {
        if (force == 0)
        {
            if (character_flags(record) & 0x25)
            {
                return;
            }

            if (is_actor_invincible() != 0 || is_out_of_battle((const BattleObjectB84*)this) || status_resistance > resident_random_below(0xFF))
            {
                return;
            }

            if (factor_flags & 0x4000)
            {
                return;
            }

            if (item_effect_flags & 4)
            {
                return;
            }
        }

        LibCharacterRecord* target4 = record;
        s32 result2 = character_flags(target4);

        if (!(result2 & 8) || force != 0)
        {
            if (force != 0)
            {
                scale = 1.0f;
            }
            else
            {
                scale = 30.0f;
                resident_sound_play_at(g_sound, 0x1EF, sound_emitter, 0, 0, 0x7F, 0);
            }

            LibCharacterRecord* target2 = record;
            add_character_flags(target2, 8);

            if (has_poison_tint == 0)
            {
                start_condition_tint(2, scale);
                has_poison_tint = 1;
            }

            if ((BattlePoisonEffect*)poison_effect == 0)
            {
                BattlePoisonEffect* target = new (6902, D_3E1B48) BattlePoisonEffect;

                if (target != 0)
                {
                    if (start_poison_effect((Battle3BBF90Object4*)target, (Battle3BBF90Object5*)this) != 0)
                    {
                        poison_effect = (Battle292CD0Object*)target;
                        return;
                    }

                    if (target != 0)
                    {
                        target->destroy();
                    }
                }
            }
        }
    }
}

/**
 * @brief End silence, with a sound if the actor had it.
 */
void BattleActor::cure_silence()
{
    s32 flags;
    s32 current_flags;
    LibCharacterRecord* record = this->record;
    s32 salt = record->checksum_salt;
    u32 encoded_flags = record->encoded_flags;

    if (record->flags_experience_checksum != (salt ^ (record->encoded_experience ^ (encoded_flags + salt))))
    {
        flags = 5;
    }
    else
    {
        flags = encoded_flags ^ 0x7DE3F7E3;
    }

    if (flags & 5 || is_out_of_battle((const BattleObjectB84*)this))
    {
        return;
    }

    LibCharacterRecord* current_record = this->record;
    s32 salt2 = current_record->checksum_salt;
    u32 encoded_flags2 = current_record->encoded_flags;

    if (current_record->flags_experience_checksum != (salt2 ^ (current_record->encoded_experience ^ (encoded_flags2 + salt2))))
    {
        current_flags = 5;
    }
    else
    {
        current_flags = encoded_flags2 ^ 0x7DE3F7E3;
    }

    if (current_flags & 0x40)
    {
        resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);
    }

    silence_timer = 0.0f;
    s32 salt3 = current_record->checksum_salt;
    encoded_flags = current_record->encoded_flags;

    if (current_record->flags_experience_checksum == (salt3 ^ (current_record->encoded_experience ^ (encoded_flags + salt3))))
    {
        current_record->encoded_flags = (encoded_flags ^ 0x7DE3F7E3) & ~0x40 ^ 0x7DE3F7E3;
        encoded_flags2 = current_record->checksum_salt;
        current_record->flags_experience_checksum = encoded_flags2 ^ (current_record->encoded_experience ^ (current_record->encoded_flags + encoded_flags2));
    }
}

/**
 * @brief Try to silence an actor for some time.
 *
 * It never works in a versus battle.
 *
 * @param force Nonzero to skip the resistance.
 * @param duration_rate Factor for the duration.
 */
void BattleActor::silence_actor(s32 force, float duration_rate)
{
    if ((g_battle->app->is_invincible != 0 || ((BattleActor*)this)->unkc98 != 0) && force == 0)
    {
        return;
    }

    if (!is_status_immune((const BattleObjectB84*)this))
    {
        if (force == 0)
        {
            if (character_flags(this->record) & 0x25)
            {
                return;
            }

            if (is_actor_invincible() != 0 || is_out_of_battle((const BattleObjectB84*)this) || status_resistance > resident_random_below(0xFF))
            {
                return;
            }

            if (factor_flags & 0x40000)
            {
                return;
            }

            if (item_effect_flags & 0x40)
            {
                return;
            }
        }

        if (silence_timer <= 0.0f || force != 0)
        {
            LibCharacterRecord* record = this->record;
            add_character_flags(record, 0x40);
            silence_timer = 900.0f * duration_rate;
            resident_sound_play_at(g_sound, 0x1F1, (LibTransform*)(s32)sound_emitter, 0, 0, 0x7F, 0);
        }
    }
}

/**
 * @brief End petrification and fade its tint out.
 */
void BattleActor::cure_petrification()
{
    if (character_flags(this->record) & 1 || is_out_of_battle((const BattleObjectB84*)this))
    {
        return;
    }

    LibCharacterRecord* record = this->record;

    if (character_flags(record) & 4)
    {
        remove_character_flags(record, 4);
        resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);

        if (has_petrify_tint != 0)
        {
            start_condition_tint(3, 45.0f);
            has_petrify_tint = 0;
        }
    }
}

/**
 * @brief Try to petrify an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
void petrify_actor(BattleActor* self, s32 force)
{
    float scale;

    if ((g_battle->app->is_invincible != 0 || ((BattleActor*)self)->unkc98 != 0) && force == 0)
    {
        return;
    }

    if (!is_status_immune((const BattleObjectB84*)self))
    {
        if (force == 0)
        {
            if (character_flags(self->record) & 1)
            {
                return;
            }

            if (((BattleActor*)self)->is_actor_invincible() != 0 || is_out_of_battle((const BattleObjectB84*)self) || self->get_status_resistance() > func_0010D570(0xFF))
            {
                return;
            }

            if (self->get_tactical_skill_state(7) != 0 && (func_0010DA50() & 0xFFFF) >= 0x8000)
            {
                return;
            }

            if (self->factor_flags & 0x10000)
            {
                return;
            }

            if (self->item_effect_flags & 0x10)
            {
                return;
            }
        }

        if (!(character_flags(self->record) & 4) || force != 0)
        {
            if (force != 0)
            {
                scale = 1.0f;
            }
            else
            {
                count_incapacitation(g_battle->status->trophies, (BattleActor*)self);
                play_emitter_sound(self->sound_emitter, 0x1EE, 0x7F, 0);
                scale = 30.0f;
            }

            add_character_flags(self->record, 4);

            if (self->has_petrify_tint == 0)
            {
                ((BattleActor*)self)->start_condition_tint(0, scale);
                self->has_petrify_tint = 1;
            }

            battle_actor_set_state((Battle2A0720Object4*)self, 0x10);
        }
    }
}

struct Battle293880Object2
{
    u8 unk00[0x78];
    s8 unk78;
};

/**
 * @brief End freezing.
 * @param shatter Nonzero to break the ice.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void BattleActor::end_freeze(s32 shatter, s32 quiet)
{
    LibCharacterRecord* record = this->record;

    if (character_flags(this->record) & 0x20 && g_battle->status->phase <= 6)
    {
        if ((quiet == 0 && character_flags(this->record) & 5) || is_out_of_battle((const BattleObjectB84*)this))
        {
            return;
        }

        remove_character_flags(record, 0x20);

        if (shatter != 0)
        {
            resident_sound_play_at(g_sound, 0x1A8, sound_emitter, 0, 0, 0x80, 0xAF0);
            resident_sound_play_at(g_sound, 0x190, sound_emitter, 0, 0, 0x70, 0x1B58);

            if (has_freeze_tint != 0)
            {
                start_condition_tint(4, 1.0f);
                has_freeze_tint = 0;
            }
        }
        else if (quiet != 0)
        {
            if (has_freeze_tint != 0)
            {
                start_condition_tint(4, 1.0f);
                has_freeze_tint = 0;
            }
        }
        else
        {
            resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);

            if (has_freeze_tint != 0)
            {
                start_condition_tint(4, 45.0f);
                has_freeze_tint = 0;
            }
        }
    }

    Battle293880Object2* target = (Battle293880Object2*)freeze_effect;

    if (target != 0)
    {
        if (shatter != 0)
        {
            shatter_freeze_effect((Battle3BADF0Object3*)target);
        }
        else
        {
            target->unk78 = 1;
        }

        freeze_effect = 0;
    }

    freeze_timer = 0.0f;
}

class Battle293B60Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x38];
    s32 unk3c;
    u8 unk40[0x20];
    s32 unk60;
    u8 unk64[0x14];
    s8 unk78;
    s8 unk79;
};

void* func_00100E70(s32 size, s32 line, const char* file);

struct Battle293B60Object3Layout
{
    s32 unk00;
    u8 unk04[0x38];
    s32 unk3c;
    u8 unk40[0x20];
    s32 unk60;
    u8 unk64[0x14];
    s8 unk78;
    s8 unk79;
};

struct Battle293B60Object3LayoutInit : Battle293B60Object3Layout
{
    Battle293B60Object3LayoutInit()
    {
        func_0029A780((Battle293EA0Object*)this);
    }

    ~Battle293B60Object3LayoutInit();
};

struct Battle293B60Object3LayoutMade : Battle293B60Object3LayoutInit
{
    Battle293B60Object3LayoutMade()
    {
        unk00 = (s32)D_169750;
        unk3c = (s32)D_16977C;
        unk60 = 0;
        unk78 = 0;
        unk79 = 0;
    }
};

/**
 * @brief Try to freeze an actor.
 * @param force Nonzero to skip the resistance.
 */
void BattleActor::freeze_actor(s32 force)
{
    if (g_battle->app->is_invincible != 0 || unkc98 != 0)
    {
        return;
    }

    if (!is_status_immune((const BattleObjectB84*)this))
    {
        if (force == 0)
        {
            if (character_flags(record) & 5 || is_out_of_battle((const BattleObjectB84*)this))
            {
                return;
            }

            if (is_actor_invincible() != 0 || status_resistance > func_0010D570(0xFF))
            {
                return;
            }
        }

        if (!(factor_flags & 0x20000) && !(item_effect_flags & 0x20))
        {
            bool state = 0;

            if (get_tactical_skill_state(7) != 0)
            {
                state = 1;
            }

            if (force != 0 || !state || (func_0010DA50() & 0xFFFF) < 0x8000)
            {
                if (force != 0 || freeze_timer <= 0.0f)
                {
                    add_character_flags(record, 0x20);
                    freeze_timer = 320.0f + 60.0f * func_0010D3B0();

                    if (force == 0)
                    {
                        if (state)
                        {
                            freeze_timer *= 0.5f;
                        }

                        play_emitter_sound(sound_emitter, 0x1A7, 0x7F, 0);
                    }

                    if (has_freeze_tint == 0)
                    {
                        start_condition_tint(1, 30.0f);
                        has_freeze_tint = 1;
                    }

                    battle_actor_set_state((Battle2A0720Object4*)this, 0x10);

                    if ((Battle293B60Object3*)freeze_effect == 0)
                    {
                        Battle293B60Object3* target = (Battle293B60Object3*)new (6703, D_3E1B48) Battle293B60Object3LayoutMade;

                        if (target != 0)
                        {
                            if (start_freeze_effect((Battle3BBBB0Object*)target, this))
                            {
                                freeze_effect = target;
                                return;
                            }

                            if (target != 0)
                            {
                                target->func_slot10();
                            }
                        }
                    }
                }
            }
        }
    }
}

struct Battle293EA0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0x8];
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x3];
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c[0x11];
    s8 unk5d;
};

/**
 * @brief Construct the ice effect of a frozen actor: a timed emitter that owns an image model.
 * @param self Object to construct.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0029A780(Battle293EA0Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EE90;
    self->unk1c = -1.0f;
    self->unk20 = 0;
    self->unk24 = 1.0f;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk2d = 0;
    self->unk3c = (s32)D_15EDA0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_169410;
    self->unk3c = (s32)D_16943C;
    self->unk44 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    self->unk2d = 0;
    self->unk5d = 0;
    return self;
}

struct Battle293F60Object
{
    u8 unk00[0xC];
    s32 unk0c;
};

/**
 * @brief Destroy the image model part of an effect.
 * @param self Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0029A830(Battle293F60Object* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_15EDA0;

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle293FB0Object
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

/**
 * @brief End confusion.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void BattleActor::cure_confusion(s32 quiet)
{
    LibCharacterRecord* record = this->record;

    if (quiet == 0)
    {
        if (character_flags(record) & 0x10 && g_battle->status->phase <= 6)
        {
            resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);

            if (character_flags(this->record) & 5 || is_out_of_battle((const BattleObjectB84*)this))
            {
                return;
            }
        }
    }

    Battle293FB0Object* effect = confusion_effect;

    if (effect != 0 && g_battle->status->phase <= 4)
    {
        effect->func_slot28();
        confusion_effect = 0;
    }

    confusion_timer = 0.0f;
    remove_character_flags(record, 0x10);
}

void BattleTimedEmitter::stop()
{
    is_ending = 1;
}

/**
 * @brief Try to confuse an actor.
 * @param self Actor to change.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleActor::confuse_actor()
{
    if (g_battle->app->is_invincible != 0 || ((BattleActor*)this)->unkc98 != 0)
    {
        return;
    }

    if (is_status_immune((const BattleObjectB84*)this))
    {
        return;
    }

    if (character_flags(record) & 0x25 || is_out_of_battle((const BattleObjectB84*)this))
    {
        return;
    }

    if (is_actor_invincible() != 0 || status_resistance > resident_random_below(0xFF))
    {
        return;
    }

    if (!(factor_flags & 0x80000) && confusion_timer <= 0.0f)
    {
        add_character_flags(record, 0x10);

        confusion_timer = 480.0f + 60.0f * resident_random_fraction();
        resident_sound_play_at(g_sound, 0x1F0, sound_emitter, 0, 0, 0x7F, 0);

        if ((BattleConfusionEffect*)confusion_effect == 0 && g_battle->status->phase <= 4)
        {
            BattleConfusionEffect* target = new (6623, D_3E1B48) BattleConfusionEffect;

            if (target != 0)
            {
                if (start_confusion_effect(target, (BattleActor*)this) != 0)
                {
                    confusion_effect = (Battle293FB0Object*)target;
                    return;
                }

                if (target != 0)
                {
                    target->destroy();
                }
            }
        }
    }
}

struct Battle2944F0Object
{
    u8 unk00[0x22C];
    s8 unk24c;
};

/**
 * @brief End paralysis.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void BattleActor::cure_paralysis(s32 quiet)
{
    LibCharacterRecord* target2;
    Battle2944F0Object* target;

    if ((quiet == 0 && character_flags(record) & 5) || is_out_of_battle((const BattleObjectB84*)this))
    {
        return;
    }

    target2 = record;

    if (quiet == 0)
    {
        if (character_flags(target2) & 2)
        {
            resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);
        }
    }

    target = paralysis_effect;

    if (target != 0)
    {
        target->unk24c = 1;
        paralysis_effect = 0;
    }

    *(s32*)&paralysis_timer = 0;
    remove_character_flags(target2, 2);
}

/**
 * @brief Try to paralyze an actor.
 * @param self Actor to change.
 * @param force True to skip the resistance.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleActor::paralyze_actor(bool force)
{
    if ((g_battle->app->is_invincible != 0 || unkc98 != 0) && !force)
    {
        return;
    }

    if (!force && (character_flags(record) & 0x25 || is_out_of_battle((const BattleObjectB84*)this)))
    {
        return;
    }

    if (is_status_immune((const BattleObjectB84*)this))
    {
        return;
    }

    if (!force)
    {
        if (character_flags(record) & 0x25)
        {
            return;
        }

        if (is_actor_invincible() != 0 || is_out_of_battle((const BattleObjectB84*)this) || status_resistance > resident_random_below(0xFF))
        {
            return;
        }

        if (factor_flags & 0x8000)
        {
            return;
        }

        if (item_effect_flags & 8)
        {
            return;
        }
    }

    if (paralysis_timer <= 0.0f || force)
    {
        LibCharacterRecord* target2 = record;
        add_character_flags(target2, 2);

        paralysis_timer = 900.0f + 60.0f * resident_random_fraction();

        if (get_tactical_skill_state(7) != 0)
        {
            paralysis_timer *= 0.5f;
        }

        if (!force)
        {
            resident_sound_play_at(g_sound, 0x1ED, sound_emitter, 0, 0, 0x7F, 0);
        }

        battle_actor_set_state((Battle2A0720Object4*)this, 0x10);

        if ((BattleParalysisEffect*)paralysis_effect == 0)
        {
            BattleParalysisEffect* target = new (6567, D_3E1B48) BattleParalysisEffect;

            if (target != 0)
            {
                if (start_paralysis_effect(target, this) != 0)
                {
                    paralysis_effect = (Battle2944F0Object*)target;
                    return;
                }

                if (target != 0)
                {
                    target->destroy();
                }
            }
        }
    }
}

/**
 * @brief End stunning.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void BattleActor::end_stun(s32 quiet)
{
    if (quiet == 0 && disable_flags & 1 && g_battle->status->phase < 7)
    {
        if (character_flags(record) & 5 || !!is_out_of_battle((const BattleObjectB84*)this))
        {
            return;
        }

        resident_sound_play_at(g_sound, 0x17B, sound_emitter, 0, 0, 0x7F, 0);
    }

    void* valueba4 = (void*)(s32)stun_effect;

    if (valueba4 != 0)
    {
        end_stun_effect((Battle3BC5C0Object4*)valueba4);
        stun_effect = 0;
    }

    stun_timer = 0.0f;
    disable_flags &= ~1;
}

class Battle294AA0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0x2];
    BattleActor* unk28;
    s32 unk2c;
    s8 unk30;
};

void* func_00100E70(s32 size, s32 line, const char* file);

struct Battle294AA0Object2Layout
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0x2];
    BattleActor* unk28;
    s32 unk2c;
    s8 unk30;
};

struct Battle294AA0Object2LayoutInit : Battle294AA0Object2Layout
{
    Battle294AA0Object2LayoutInit()
    {
    }

    ~Battle294AA0Object2LayoutInit();
};

struct Battle294AA0Object2LayoutMade : Battle294AA0Object2LayoutInit
{
    Battle294AA0Object2LayoutMade(BattleActor* self)
    {
        unk00 = (s32)D_1575F0;
        unk00 = (s32)D_157600;
        unk04 = 0;
        unk08 = 0;
        unk00 = (s32)D_157610;
        unk0e = 0;
        unk0f = 0;
        unk10 = 0;
        unk00 = (s32)D_15ED70;
        unk14 = -1;
        unk18 = -1;
        unk1c = 0;
        unk20 = 0;
        unk00 = (s32)D_169860;
        unk28 = self;
        unk30 = 0;
    }
};

/**
 * @brief Try to stun an actor.
 * @param force True to skip the resistance.
 * @param scripted True if a script asks for it.
 */
void BattleActor::stun_actor(bool force, bool scripted)
{
    s32 value5f0;
    Battle294AA0Object2* target;

    if (g_battle->app->is_invincible != 0 || ((BattleActor*)this)->unkc98 != 0)
    {
        return;
    }

    if (character_status_flags(record) & 0x25 || is_out_of_battle((const BattleObjectB84*)this))
    {
        return;
    }

    value5f0 = factor_flags;

    if ((scripted || force || (!(value5f0 & 0x400) && (stun_resistance <= func_0010D570(0xFF)))) && stun_timer <= 0.0f)
    {
        if (((BattleActor*)this)->unkc9b == 0)
        {
            set_character_fury(record, 0.0f);
        }

        disable_flags |= 1;
        stun_timer = 250.0f + 60.0f * func_0010D3B0();

        if (!scripted)
        {
            if (get_tactical_skill_state(7) != 0)
            {
                stun_timer *= 0.5f;
            }
            else if (!force && value5f0 & 0x800)
            {
                stun_timer *= 0.5f;
            }
            else if (value5f0 & 0x1000)
            {
                stun_timer *= 0.5f;
            }
            else if (value5f0 & 0x2000)
            {
                stun_timer *= 0.667f;
            }
        }

        resident_sound_play_at(g_sound, (s32)0x1F2, (LibTransform*)((u32)(s32)sound_emitter), (s32)0, (s32)0, (s32)0x6C, (s32)0);
        battle_actor_set_state((Battle2A0720Object4*)this, (u8)0x10);

        if ((Battle294AA0Object2*)stun_effect == 0)
        {
            target = (Battle294AA0Object2*)new (6502, D_3E1B48) Battle294AA0Object2LayoutMade(this);

            if (target != 0)
            {
                if (target->func_slot1C() != 0)
                {
                    stun_effect = (Battle3BC5C0Object4*)target;
                    return;
                }

                if (target != 0)
                {
                    target->func_slot10();
                }
            }
        }
    }
}
