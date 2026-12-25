#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_element_palette.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/counter_aura_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_object.h"

struct Battle3BC5C0Object4;
class BattleActor;
struct ResidentSoundEmitter;

struct Battle293880Object2;
class Battle293B60Object3;
struct Battle293EA0Object;
class Battle294AA0Object2;
struct Battle3BADF0Object3;
class Battle3BBBB0Object;
struct Battle3BBF90Object4;
struct Battle3BBF90Object5;

extern u8 D_15EE90[];
extern u8 D_16F680[];
extern u8 D_16F6AC[];
extern u8 D_16F9C0[];
extern u8 D_16F9EC[];

u32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

struct Battle292CD0Object
{
    u8 unk00[0x250];
    s8 unk250;
};

/**
 * @brief End poison.
 * @param self Actor to cure.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void cure_poison(BattleActor* self, s32 quiet)
{
    float scale;

    if (quiet == 0)
    {
        if (character_flags(self->record) & 5 || is_out_of_battle((const BattleObjectB84*)self))
        {
            return;
        }
    }

    LibCharacterRecord* target2 = self->record;

    if (character_flags(target2) & 8)
    {
        if (quiet != 0)
        {
            scale = 0.0f;
        }
        else
        {
            scale = 30.0f;
            resident_sound_play_at(g_sound, 0x1B5, self->sound_emitter, 0, 0, 0x7F, 0);
        }

        remove_character_flags(target2, 8);

        if (self->unk544_bits.silent_hit != 0)
        {
            start_condition_tint((Battle280310Object4*)self, 5, scale);
            self->unk544_bits.silent_hit = 0;
        }
    }

    Battle292CD0Object* target = self->poison_effect;

    if (target != 0)
    {
        target->unk250 = 1;
        self->poison_effect = 0;
    }
}

struct Battle292EA0Object2
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4E8];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x12];
    u8 unk557;
    u8 unk558[0x94];
    s32 unk5ec;
    s32 unk5f0;
    u8 unk5f4[0x590];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x28];
    BattlePoisonEffect* unkbb0;
};

/**
 * @brief Try to poison an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void poison_actor(Battle292EA0Object2* self, s32 force)
{
    float scale;

    if (!is_status_immune((const BattleObjectB84*)self))
    {
        if (force == 0 && g_battle->status->tutorial_id <= 0)
        {
            if (character_flags(self->unkb84) & 0x25)
            {
                return;
            }

            if (is_actor_invincible((BattleActor*)self) != 0 || is_out_of_battle((const BattleObjectB84*)self) || self->unk557 > resident_random_below(0xFF))
            {
                return;
            }

            if (!(self->unk5f0 & 0x4000) && !(self->unk5ec & 4))
            {
                goto block_14;
            }
        }
        else
        {
        block_14:
            LibCharacterRecord* target4 = self->unkb84;
            s32 result2 = character_flags(target4);

            if (result2 & 8)
            {
                if (force != 0)
                {
                    goto block_20;
                }
            }
            else
            {
            block_20:

                if (force != 0)
                {
                    scale = 1.0f;
                }
                else
                {
                    scale = 30.0f;
                    resident_sound_play_at(g_sound, 0x229, self->unk58, 0, 0, 0x7F, 0);
                }

                LibCharacterRecord* target2 = self->unkb84;
                add_character_flags(target2, 8);

                if (self->unk544_bits.silent_hit == 0)
                {
                    start_condition_tint((Battle280310Object4*)self, 2, scale);
                    self->unk544_bits.silent_hit = 1;
                }

                if (self->unkbb0 == 0)
                {
                    BattlePoisonEffect* target = new (0) BattlePoisonEffect;

                    if (target != 0)
                    {
                        if (start_poison_effect((Battle3BBF90Object4*)target, (Battle3BBF90Object5*)self) != 0)
                        {
                            self->unkbb0 = target;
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
}

/**
 * @brief End silence, with a sound if the actor had it.
 * @param self Actor to cure.
 */
void cure_silence(BattleActor* self)
{
    s32 flags;
    s32 current_flags;
    LibCharacterRecord* record = self->record;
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

    if (flags & 5 || is_out_of_battle((const BattleObjectB84*)self))
    {
        return;
    }

    LibCharacterRecord* current_record = self->record;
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
        resident_sound_play_at(g_sound, 0x1B5, self->sound_emitter, 0, 0, 0x7F, 0);
    }

    self->silence_timer = 0.0f;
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
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 * @param duration_rate Factor for the duration.
 */
void silence_actor(BattleActor* self, s32 force, float duration_rate)
{
    if (!is_status_immune((const BattleObjectB84*)self) && g_battle->unk2c_bits.is_versus == 0)
    {
        if (force == 0)
        {
            if (character_flags(self->record) & 0x25)
            {
                return;
            }

            if (is_actor_invincible(self) != 0 || is_out_of_battle((const BattleObjectB84*)self) || self->status_resistance > resident_random_below(0xFF))
            {
                return;
            }

            if (!(self->factor_flags & 0x40000) && !(self->item_effect_flags & 0x40))
            {
                goto block_15;
            }
        }
        else
        {
        block_15:

            if (self->silence_timer <= 0.0f || force != 0)
            {
                LibCharacterRecord* record = self->record;
                add_character_flags(record, 0x40);
                self->silence_timer = 900.0f * duration_rate;
                resident_sound_play_at(g_sound, 0x22B, (ResidentSoundEmitter*)(s32)self->sound_emitter, 0, 0, 0x7F, 0);
            }
        }
    }
}

/**
 * @brief End petrification and fade its tint out.
 * @param self Actor to cure.
 */
void cure_petrification(BattleActor* self)
{
    if (character_flags(self->record) & 1 || is_out_of_battle((const BattleObjectB84*)self))
    {
        return;
    }

    LibCharacterRecord* record = self->record;

    if (character_flags(record) & 4)
    {
        remove_character_flags(record, 4);
        resident_sound_play_at(g_sound, 0x1B5, self->sound_emitter, 0, 0, 0x7F, 0);

        if (self->unk544_bits.overrides_silent_hit != 0)
        {
            start_condition_tint((Battle280310Object4*)self, 3, 45.0f);
            self->unk544_bits.overrides_silent_hit = 0;
        }
    }
}

struct Battle293600ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle293600Object
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle293600ObjectBits2c unk2c_bits;
    };
};

class Battle293600Object2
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual s32 func_slot70(s32 value0);

    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4E8];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x12];
    u8 unk557;

    u8 get_unk557() const
    {
    return unk557;
    }

    u8 unk558[0x94];
    s32 unk5ec;
    s32 unk5f0;
    u8 unk5f4[0x590];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Try to petrify an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
void petrify_actor(Battle293600Object2* self, s32 force)
{
    float scale;

    if (!is_status_immune((const BattleObjectB84*)self) && ((Battle293600Object*)g_battle)->unk2c_bits.bit7 == 0)
    {
        if (force == 0)
        {
            if (character_flags(self->unkb84) & 1)
            {
                return;
            }

            if (is_actor_invincible((BattleActor*)self) != 0 || is_out_of_battle((const BattleObjectB84*)self) || self->get_unk557() > func_0010CAA0(0xFF))
            {
                return;
            }

            if ((self->func_slot70(7) == 0 || (func_0010CF80() & 0xFFFF) < 0x8000) && !(self->unk5f0 & 0x10000) && !(self->unk5ec & 0x10))
            {
                goto block_17;
            }
        }
        else
        {
        block_17:

            if (character_flags(self->unkb84) & 4)
            {
                if (force != 0)
                {
                    goto block_23;
                }
            }
            else
            {
            block_23:

                if (force != 0)
                {
                    scale = 1.0f;
                }
                else
                {
                    play_emitter_sound(self->unk58, 0x228, 0x7F, 0);
                    scale = 30.0f;
                }

                add_character_flags(self->unkb84, 4);

                if (self->unk544_bits.overrides_silent_hit == 0)
                {
                    start_condition_tint((Battle280310Object4*)self, 0, scale);
                    self->unk544_bits.overrides_silent_hit = 1;
                }

                battle_actor_set_state((Battle2A0720Object4*)self, 0x10);
            }
        }
    }
}

struct Battle293880Object3
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4E8];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x18F];
    s32 unk6d4;
    u8 unk6d8[0x4AC];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x2C];
    Battle293880Object2* unkbb4;
};

struct Battle293880Object2
{
    u8 unk00[0x78];
    s8 unk78;
};

/**
 * @brief End freezing.
 * @param self Actor to thaw.
 * @param shatter Nonzero to break the ice.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void end_freeze(Battle293880Object3* self, s32 shatter, s32 quiet)
{
    LibCharacterRecord* record = self->unkb84;

    if (character_flags(self->unkb84) & 0x20 && g_battle->status->phase <= 6)
    {
        if ((quiet == 0 && character_flags(self->unkb84) & 5) || is_out_of_battle((const BattleObjectB84*)self))
        {
            return;
        }

        remove_character_flags(record, 0x20);

        if (shatter != 0)
        {
            resident_sound_play_at(g_sound, 0x1E2, self->unk58, 0, 0, 0x80, 0xAF0);
            resident_sound_play_at(g_sound, 0x1CA, self->unk58, 0, 0, 0x70, 0x1B58);

            if (self->unk544_bits.has_experience_bonus != 0)
            {
                start_condition_tint((Battle280310Object4*)self, 4, 1.0f);
                self->unk544_bits.has_experience_bonus = 0;
            }
        }
        else if (quiet != 0)
        {
            if (self->unk544_bits.has_experience_bonus != 0)
            {
                start_condition_tint((Battle280310Object4*)self, 4, 1.0f);
                self->unk544_bits.has_experience_bonus = 0;
            }
        }
        else
        {
            resident_sound_play_at(g_sound, 0x1B5, self->unk58, 0, 0, 0x7F, 0);

            if (self->unk544_bits.has_experience_bonus != 0)
            {
                start_condition_tint((Battle280310Object4*)self, 4, 45.0f);
                self->unk544_bits.has_experience_bonus = 0;
            }
        }
    }

    Battle293880Object2* target = self->unkbb4;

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

        self->unkbb4 = 0;
    }

    self->unk6d4 = 0;
}

struct Battle293B60ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle293B60Object
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle293B60ObjectBits2c unk2c_bits;
    };
};

class Battle293B60Object4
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual s32 func_slot70(s32 value0);

    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4E8];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x12];
    u8 unk557;
    u8 unk558[0x94];
    s32 unk5ec;
    s32 unk5f0;
    u8 unk5f4[0xE0];
    float unk6d4;
    u8 unk6d8[0x4AC];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x2C];
    Battle293B60Object3* unkbb4;
};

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

void* func_00100AC0(s32 value0, s32 value1);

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
    func_00293EA0((Battle293EA0Object*)this);
    }

    ~Battle293B60Object3LayoutInit();
};

struct Battle293B60Object3LayoutMade : Battle293B60Object3LayoutInit
{
    Battle293B60Object3LayoutMade()
    {
    unk00 = (s32)D_16F9C0;
    unk3c = (s32)D_16F9EC;
    unk60 = 0;
    unk78 = 0;
    unk79 = 0;
    }
};

/**
 * @brief Try to freeze an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
void freeze_actor(Battle293B60Object4* self, s32 force)
{

    if (!is_status_immune((const BattleObjectB84*)self) && (((Battle293B60Object*)g_battle)->unk2c_bits.bit7 == 0 || (u8)func_0010CF80() > 0x80u))
    {
        if (force == 0)
        {
            if (character_flags(self->unkb84) & 5 || is_out_of_battle((const BattleObjectB84*)self))
            {
                return;
            }

            if (is_actor_invincible((BattleActor*)self) != 0 || self->unk557 > func_0010CAA0(0xFF))
            {
                return;
            }

            goto block_14;
        }
        else
        {
        block_14:

            if (!(self->unk5f0 & 0x20000) && !(self->unk5ec & 0x20))
            {
                bool state = 0;

                if (self->func_slot70(7) != 0)
                {
                    state = 1;
                }

                if (force == 0 && state)
                {
                    if ((func_0010CF80() & 0xFFFF) < 0x8000)
                    {
                        goto block_22;
                    }
                }
                else
                {
                block_22:

                    if (force != 0 || self->unk6d4 <= 0.0f)
                    {
                        add_character_flags(self->unkb84, 0x20);
                        self->unk6d4 = 320.0f + 60.0f * func_0010C8E0();

                        if (force == 0)
                        {
                            if (state)
                            {
                                self->unk6d4 *= 0.5f;
                            }

                            play_emitter_sound(self->unk58, 0x1E1, 0x7F, 0);
                        }

                        if (self->unk544_bits.has_experience_bonus == 0)
                        {
                            start_condition_tint((Battle280310Object4*)self, 1, 30.0f);
                            self->unk544_bits.has_experience_bonus = 1;
                        }

                        battle_actor_set_state((Battle2A0720Object4*)self, 0x10);

                        if (self->unkbb4 == 0)
                        {
                            Battle293B60Object3* target = (Battle293B60Object3*)new (0) Battle293B60Object3LayoutMade;

                            if (target != 0)
                            {
                                if (start_freeze_effect((Battle3BBBB0Object*)target, (BattleActor*)self))
                                {
                                    self->unkbb4 = target;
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
    s8 unk2e;
    u8 unk2f[0x1];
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
void* func_00293EA0(Battle293EA0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EE90;
    self->unk1c = -1.0f;
    self->unk20 = 0;
    self->unk24 = 1.0f;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk2e = 0;
    self->unk2d = 0;
    self->unk3c = (s32)D_15EDA0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16F680;
    self->unk3c = (s32)D_16F6AC;
    self->unk44 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    self->unk2e = 0;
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
void* func_00293F60(Battle293F60Object* self, s16 free_memory)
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
 * @param self Actor to cure.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void cure_confusion(BattleActor* self, s32 quiet)
{
    LibCharacterRecord* record = self->record;

    if (quiet == 0)
    {
        if (character_flags(record) & 0x10 && g_battle->status->phase <= 6)
        {
            resident_sound_play_at(g_sound, 0x1B5, self->sound_emitter, 0, 0, 0x7F, 0);

            if (character_flags(self->record) & 5 || is_out_of_battle((const BattleObjectB84*)self))
            {
                return;
            }
        }
    }

    Battle293FB0Object* effect = self->confusion_effect;

    if (effect != 0 && g_battle->status->phase <= 4)
    {
        effect->func_slot28();
        self->confusion_effect = 0;
    }

    self->confusion_timer = 0.0f;
    remove_character_flags(record, 0x10);
}

void BattleTimedEmitter::stop()
{
    is_ending = 1;
}

struct Battle294160Object2
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4FB];
    u8 unk557;
    u8 unk558[0x98];
    s32 unk5f0;
    u8 unk5f4[0xDC];
    float unk6d0;
    u8 unk6d4[0x4B0];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x24];
    BattleConfusionEffect* unkbac;
};

/**
 * @brief Try to confuse an actor.
 * @param self Actor to change.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void confuse_actor(Battle294160Object2* self)
{
    if (is_status_immune((const BattleObjectB84*)self))
    {
        return;
    }

    if (character_flags(self->unkb84) & 0x25 || is_out_of_battle((const BattleObjectB84*)self))
    {
        return;
    }

    if (is_actor_invincible((BattleActor*)self) != 0 || self->unk557 > resident_random_below(0xFF))
    {
        return;
    }

    if (!(self->unk5f0 & 0x80000) && self->unk6d0 <= 0.0f)
    {
        add_character_flags(self->unkb84, 0x10);

        if (g_battle->unk2c_bits.is_versus != 0)
        {
            self->unk6d0 = 320.0f;
        }
        else
        {
            self->unk6d0 = 480.0f;
        }

        self->unk6d0 += 60.0f * resident_random_fraction();
        resident_sound_play_at(g_sound, 0x22A, self->unk58, 0, 0, 0x7F, 0);

        if (self->unkbac == 0 && g_battle->status->phase <= 4)
        {
            BattleConfusionEffect* target = new (0) BattleConfusionEffect;

            if (target != 0)
            {
                if (start_confusion_effect(target, (BattleActor*)self) != 0)
                {
                    self->unkbac = target;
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
    u8 unk00[0x24C];
    s8 unk24c;
};

/**
 * @brief End paralysis.
 * @param self Actor to cure.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void cure_paralysis(BattleActor* self, s32 quiet)
{
    LibCharacterRecord* target2;
    Battle2944F0Object* target;

    if ((quiet == 0 && character_flags(self->record) & 5) || is_out_of_battle((const BattleObjectB84*)self))
    {
        return;
    }

    target2 = self->record;

    if (quiet == 0)
    {
        if (character_flags(target2) & 2)
        {
            resident_sound_play_at(g_sound, 0x1B5, self->sound_emitter, 0, 0, 0x7F, 0);
        }
    }

    target = self->paralysis_effect;

    if (target != 0)
    {
        target->unk24c = 1;
        self->paralysis_effect = 0;
    }

    *(s32*)&self->paralysis_timer = 0;
    remove_character_flags(target2, 2);
}

class Battle294670Object2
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual s32 func_slot70(s32 value0);

    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4FB];
    u8 unk557;
    u8 unk558[0x94];
    s32 unk5ec;
    s32 unk5f0;
    u8 unk5f4[0xD8];
    float unk6cc;
    u8 unk6d0[0x4B4];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x20];
    BattleParalysisEffect* unkba8;
};

/**
 * @brief Try to paralyze an actor.
 * @param self Actor to change.
 * @param force True to skip the resistance.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void paralyze_actor(Battle294670Object2* self, bool force)
{
    if (g_battle->status->tutorial_id > 0)
    {
        force = true;
    }

    if (!force && (character_flags(self->unkb84) & 0x25 || is_out_of_battle((const BattleObjectB84*)self)))
    {
        return;
    }

    if (is_status_immune((const BattleObjectB84*)self))
    {
        return;
    }

    if (!force)
    {
        if (character_flags(self->unkb84) & 0x25)
        {
            return;
        }

        if (is_actor_invincible((BattleActor*)self) != 0 || is_out_of_battle((const BattleObjectB84*)self) || self->unk557 > resident_random_below(0xFF))
        {
            return;
        }

        if (self->unk5f0 & 0x8000)
        {
            return;
        }

        if (self->unk5ec & 8)
        {
            return;
        }
    }

    if (self->unk6cc <= 0.0f || force)
    {
        LibCharacterRecord* target2 = self->unkb84;
        add_character_flags(target2, 2);

        if (g_battle->unk2c_bits.is_versus != 0)
        {
            self->unk6cc = 400.0f;
        }
        else
        {
            self->unk6cc = 900.0f;
        }

        self->unk6cc += 60.0f * resident_random_fraction();

        if (self->func_slot70(7) != 0)
        {
            self->unk6cc *= 0.5f;
        }

        if (!force || g_battle->status->tutorial_id > 0)
        {
            resident_sound_play_at(g_sound, 0x227, self->unk58, 0, 0, 0x7F, 0);
        }

        battle_actor_set_state((Battle2A0720Object4*)self, 0x10);

        if (self->unkba8 == 0)
        {
            BattleParalysisEffect* target = new (0) BattleParalysisEffect;

            if (target != 0)
            {
                if (start_paralysis_effect(target, self) != 0)
                {
                    self->unkba8 = target;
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
 * @param self Actor to change.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void end_stun(BattleActor* self, s32 quiet)
{
    if (quiet == 0 && self->disable_flags & 1 && g_battle->status->phase < 7)
    {
        if (character_flags(self->record) & 5 || !!is_out_of_battle((const BattleObjectB84*)self))
        {
            return;
        }

        resident_sound_play_at(g_sound, 0x1B5, self->sound_emitter, 0, 0, 0x7F, 0);
    }

    void* valueba4 = (void*)(s32)self->stun_effect;

    if (valueba4 != 0)
    {
        end_stun_effect((Battle3BC5C0Object4*)valueba4);
        self->stun_effect = 0;
    }

    self->stun_timer = 0.0f;
    self->disable_flags &= ~1;
}

class Battle294AA0Object3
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual s32 func_slot70(s32 value0);

    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x54C];
    s16 unk5a8;
    u8 unk5aa[0x22];
    s32 unk5cc;
    u8 unk5d0[0x20];
    s32 unk5f0;
    u8 unk5f4[0xBC];
    float unk6b0;
    u8 unk6b4[0x4];
    float unk6b8;
    u8 unk6bc[0x4C8];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x1C];
    Battle294AA0Object2* unkba4;
};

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
    Battle294AA0Object3* unk28;
    s32 unk2c;
    s8 unk30;
};

void* func_00100AC0(s32 value0, s32 value1);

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
    Battle294AA0Object3* unk28;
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
    Battle294AA0Object2LayoutMade(Battle294AA0Object3* self)
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15BE60;
    unk0e = 0;
    unk0f = 0;
    unk10 = 0;
    unk00 = (s32)D_15ED70;
    unk14 = -1;
    unk18 = -1;
    unk1c = 0;
    unk20 = 0;
    unk25 = 0;
    unk00 = (s32)D_16FAD0;
    unk28 = self;
    unk2c = 0;
    unk30 = 0;
    }
};

/**
 * @brief Try to stun an actor.
 * @param self Actor to change.
 * @param force True to skip the resistance.
 * @param scripted True if a script asks for it.
 */
void stun_actor(Battle294AA0Object3* self, bool force, bool scripted)
{
    s32 value5f0;
    Battle294AA0Object2* target;

    if (g_battle->status->tutorial_id > 0)
    {
        force = true;
    }

    if (character_status_flags(self->unkb84) & 0x25 || is_out_of_battle((const BattleObjectB84*)self))
    {
        return;
    }

    if (!self->unk6b8 || *(s16*)self->unkb84 != 0x205)
    {
        value5f0 = self->unk5f0;

        if ((scripted || force || (!(value5f0 & 0x400) && (self->unk5a8 <= func_0010CAA0(0xFF)))) && self->unk6b0 <= 0.0f)
        {
            set_character_fury(self->unkb84, 0.0f);
            self->unk5cc |= 1;
            self->unk6b0 = 250.0f + 60.0f * func_0010C8E0();

            if (!scripted)
            {
                if (self->func_slot70(7) != 0)
                {
                    self->unk6b0 *= 0.5f;
                }
                else if (!force && value5f0 & 0x800)
                {
                    self->unk6b0 *= 0.5f;
                }
                else if (value5f0 & 0x1000)
                {
                    self->unk6b0 *= 0.5f;
                }
                else if (value5f0 & 0x2000)
                {
                    self->unk6b0 *= 0.667f;
                }
            }

            resident_sound_play_at(g_sound, (s32)0x22C, (ResidentSoundEmitter*)((u32)self->unk58), (s32)0, (s32)0, (s32)0x6C, (s32)0);
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0x10);

            if (self->unkba4 == 0)
            {
                target = (Battle294AA0Object2*)new (0) Battle294AA0Object2LayoutMade(self);

                if (target != 0)
                {
                    if (target->func_slot1C() != 0)
                    {
                        self->unkba4 = target;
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
