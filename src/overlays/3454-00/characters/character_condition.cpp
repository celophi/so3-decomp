#include "overlays/3454-00/characters/character_condition.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_equipment.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/hit_counter.h"

struct Battle3BC5C0Object4;
class BattleActor;
struct ResidentSoundEmitter;

class BattleEnemyActor;

struct Battle2440D0Object3;
struct Battle2A4430Object;
class Battle2A4430Object4;
class Battle2A4430Object6;
class Battle2A4430Object7;
struct Battle2A4660Object4;

extern u16 D_3DCBC0[];

s32 func_0010CF80();

struct Battle2A2D30Object2
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u8 unk06[0xE2];
    s32 unke8;
    u8 unkec[0x20];
    s32 unk10c;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Decode the luck of a character's equipment record.
 * @param equipment Record to read.
 * @return Luck, or 0 if the checksum is wrong.
 */
static inline s32 get_equipment_luck(const Battle2A2D30Object2* equipment)
{
    if (equipment->unke8 != (equipment->unk10c ^ (equipment->unk04 ^ (equipment->unk00 + equipment->unk02))))
    {
        return 0;
    }

    return equipment->unk04 ^ 0x7E93;
}

/**
 * @brief Return whether the tutorial keeps the enemies from being defeated.
 * @return 1 if it does, otherwise 0.
 */
static inline u8 is_enemy_defeat_blocked()
{
    BattleState* battle = g_battle;

    if (battle->status->tutorial_id > 0 && battle->unk2c_bits.is_tutorial != 0 && battle->status->unk08_bits.bit1 != 0)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Return whether the tutorial keeps the party from being defeated.
 * @return 1 if it does, otherwise 0.
 */
static inline u8 is_member_defeat_blocked()
{
    BattleState* battle = g_battle;

    if (battle->status->tutorial_id > 0 && battle->unk2c_bits.is_tutorial != 0 && battle->status->unk08_bits.bit4 != 0)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Add HP to a record.
 * @param record Record to change.
 * @param amount HP to add.
 */
static inline void recover_hp(LibCharacterRecord* record, s32 amount)
{
    s32 current = character_hp(record);
    lower_hp(record, amount + current);
}

/**
 * @brief Add MP to a record.
 * @param record Record to change.
 * @param amount MP to add.
 */
static inline void recover_mp(LibCharacterRecord* record, s32 amount)
{
    s32 current = character_mp(record);
    lower_mp(record, amount + current);
}

/**
 * @brief Give an actor without HP or MP the chance to stay in the battle.
 *
 * An accessory that revives is used up for it. Otherwise luck, fury and the equipment decide, and 1 HP and MP are
 * left.
 *
 * @param self Actor to test.
 * @return 1 if it survived, otherwise 0.
 */
s32 try_survive_defeat(BattleActor* self)
{
    LibCharacterRecord* record = self->record;

    if (character_hp(record) > 0 && character_mp(record) > 0)
    {
        return 0;
    }

    if (self->unk542_bits.ignores_gravity != 0)
    {
        return 0;
    }

    if (record->stat_limit_type == 1)
    {
        if (is_enemy_defeat_blocked())
        {
            if (character_hp(record) <= 0)
            {
                lower_hp(record, 1);
            }

            if (character_mp(record) <= 0)
            {
                lower_mp(record, 1);
            }
        }

        return 0;
    }

    if (is_member_defeat_blocked())
    {
        if (character_hp(record) <= 0)
        {
            lower_hp(record, 1);
        }

        if (character_mp(record) <= 0)
        {
            lower_mp(record, 1);
        }

        return 0;
    }

    bool revives = false;
    s32 effects = self->factor_flags3;

    if (effects & 0x78000)
    {
        revives = true;
    }

    if (revives)
    {
        s32 consumed = 0;

        if (effects & 0x8000)
        {
            consumed = try_break_factor_item((Battle2AC310Object6*)self, 0x83, 0, 0);
        }

        if (consumed == 0 && effects & 0x10000)
        {
            consumed = try_break_factor_item((Battle2AC310Object6*)self, 0x84, 0, 0);
        }

        if (consumed == 0 && effects & 0x20000)
        {
            consumed = try_break_factor_item((Battle2AC310Object6*)self, 0x85, 0, 0);
        }

        if (consumed == 0 && effects & 0x40000)
        {
            try_break_factor_item((Battle2AC310Object6*)self, 0x86, 0, 0);
        }
    }
    else
    {
        Battle2A2D30Object2* equipment = (Battle2A2D30Object2*)self->get_equipment();
        float bonus;

        if (equipment != 0)
        {
            bonus = get_equipment_luck(equipment) / 12.0f;
        }
        else
        {
            bonus = 0.0f;
        }

        bonus += self->survive_chance;
        float chance = bonus + (0.0625f * record->scaled_fury - 35.0f);

        if (g_battle->unk2c_bits.is_versus != 0)
        {
            chance += 20.0f;
        }

        if (!(chance < 140.0f))
        {
            chance = 140.0f;
        }

        if (chance <= 160.0f * func_0010C8E0())
        {
            return 0;
        }
    }

    if (revives)
    {
        LibCharacterRecord* current_record = self->record;
        s32 hp = 0.2f * character_max_hp(current_record);

        if (hp <= 0)
        {
            hp = 1;
        }

        recover_hp(current_record, hp);
        s32 mp = 0.2f * character_max_mp(current_record);

        if (mp <= 0)
        {
            mp = 1;
        }

        recover_mp(current_record, mp);
        func_00112400(D_1B65F8, 0x1A1, 0, 0, 0x7F, 0x40, 0);
    }
    else
    {
        if (character_hp(record) <= 0)
        {
            lower_hp(record, 1);
        }

        if (character_mp(record) <= 0)
        {
            lower_mp(record, 1);
        }

        func_00112400(D_1B65F8, 0x1A1, 0, 0, 0x7F, 0x40, 0);
        add_word_popup((s32)g_battle->app->word_popups, self, 0, 0, 0);

        if (self->get_equipment() != 0)
        {
            BattleTrophies* trophies = g_battle->status->trophies;

            if (trophies != 0)
            {
                count_fury_survival(trophies, self);
            }
        }
    }

    return 1;
}
#pragma pop

class Battle2A3F40Object2
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot68(void* value0, s32 value1);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
};

/**
 * @brief Recover the fury of an actor for this frame.
 *
 * It is faster below 90, slower while the actor is hurt or disabled, and stops while a delay runs or the actor's
 * status forbids it.
 *
 * @param self Actor to update.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void recover_fury(BattleActor* self)
{
    s32 level;

    if (!(self->fury_recovery_delay <= 0.0f) || !(self->aura_timer <= 0.0f))
    {
        return;
    }

    LibCharacterRecord* record = self->record;

    if (!(character_status_flags(record) & 0x27))
    {
        float fury = character_fury(record);
        float new_fury = fury;
        float step = (float)(u32)self->fury_recovery_rate / 256.0f;
        float ticks = g_battle->frame_step;
        float limit = 90.0f;

        for (s32 i = 0; i < (s32)ticks; i++)
        {
            if (new_fury >= limit)
            {
                new_fury += 0.5f * step;
            }
            else
            {
                new_fury += 2.0f * step;
            }
        }

        if (self->state == 0 && fury <= 99.0f && self->get_ability_level(0x98) != 0)
        {
            if (self->get_ability_level(0x98) >= 0)
            {
                level = self->get_ability_level(0x98);
            }
            else
            {
                level = -self->get_ability_level(0x98);
            }

            if ((resident_next_random_word() & 0xFF) < level + 5)
            {
                new_fury = 100.0f;
                self->add_ability_use(0x98);

                if (self->is_player_controlled() != 0)
                {
                    resident_sound_play(g_sound, 0xC, 0, 0, 0x7F, 0x40, 0);
                }

                Battle2A3F40Object2* effect = (Battle2A3F40Object2*)new (0) BattleCommonModelEffect;

                if (effect != 0)
                {
                    FieldVec4A position = self->position;
                    float height = self->height;
                    position.y -= 0.5f * height;

                    if (effect->func_slot68(&position, 0x21) == 0 && effect != 0)
                    {
                        effect->func_slot08(1);
                    }
                }
            }
        }

        switch (self->state)
        {
        case 0:
            set_character_fury(record, new_fury);
            break;
        case 7:
        case 6:
            set_character_fury(record, fury + 0.1f * (new_fury - fury));
            break;
        case 0x10:
            set_character_fury(record, fury + 0.5f * (new_fury - fury));
            break;
        }
    }
}

struct Battle2A4430Object8Bits540
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle2A4430Object8
{
    u8 unk00[0x524];
    s8 unk524;
    u8 unk525[0x1B];
    union
    {
    u8 unk540;
    Battle2A4430Object8Bits540 unk540_bits;
    };
    u8 unk541[0x65B];
    Battle2A4430Object7* unkb9c;
    u8 unkba0[0x4];
    Battle2A4430Object6* unkba4;
    s32 unkba8;
    s32 unkbac;
    s32 unkbb0;
    Battle2A4430Object4* unkbb4;
    Battle2A4430Object* unkbb8;
};

struct Battle2A4430Object
{
    u8 unk00[0x10];
    s32 unk10;
};

class Battle2A4430Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle2A4430Object4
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
};

class Battle2A4430Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle2A4430Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();
};

class Battle2A4430Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();
};

/**
 * @brief Change the step of a running sequencer.
 * @param effects Sequencer manager that holds it.
 * @param effect Sequencer to change, or null.
 * @param step Step to store.
 */
static inline void stop_effect(Battle26FA20Object5* effects, Battle2A4430Object* effect, s32 step)
{
    if (effect != 0)
    {
        s32 index = effect->unk10;

        if (index >= 0 && index <= 0x23)
        {
            effects->unka4[index] = step;
        }
    }
}

/**
 * @brief End the sequencer, the status effects and the aura of an actor.
 * @param actor Actor to change.
 */
void release_actor_effects(void* actor)
{
    Battle2A4430Object8* self = (Battle2A4430Object8*)actor;

    if (!battle_actor_is_down((BattleActor*)self) && !is_out_of_battle((const BattleObjectB84*)self))
    {
        self->unk524 = 0;
    }

    Battle2A4430Object* sequencer = self->unkbb8;

    if (sequencer != 0)
    {
        stop_effect((Battle26FA20Object5*)g_battle->app->sequencers, sequencer, 3);
        self->unkbb8 = 0;
    }

    s32 poison = self->unkbb0;

    if (poison != 0)
    {
        ((Battle2A4430Object3*)(poison + 0xD0))->func_slot0C();
        self->unkbb0 = 0;
    }

    Battle2A4430Object4* freeze = self->unkbb4;

    if (freeze != 0)
    {
        freeze->func_slot24();
        self->unkbb4 = 0;
    }

    self->unkbac = 0;
    s32 paralysis = self->unkba8;

    if (paralysis != 0)
    {
        ((Battle2A4430Object5*)(paralysis + 0xD0))->func_slot0C();
        self->unkba8 = 0;
    }

    Battle2A4430Object6* stun = self->unkba4;

    if (stun != 0)
    {
        stun->func_slot20();
        self->unkba4 = 0;
    }

    Battle2A4430Object7* aura = self->unkb9c;

    if (aura != 0)
    {
        aura->func_slot20();
        self->unkb9c = 0;
    }

    self->unk540_bits.bit4 = 1;
}

class Battle2A4580Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x9];
    u8 unk25;
};

/** @brief Take an effect out of the effect manager, or delete it if it was never added. This happens only once. */
void BattlePooledEffect::release()
{
    Battle2A4580Object* self = (Battle2A4580Object*)this;

    if (self->unk25 == 0)
    {
        s32 slot = self->unk18;

        if (slot >= 0)
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk14, slot);
        }
        else
        {
            self->func_slot10();
        }

        self->unk25 = 1;
    }
}

void BattleTimedEmitter::release()
{
    if (is_released == 0)
    {
        s32 value18 = slot;

        if (value18 >= 0)
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, pool, value18);
        }
        else
        {
            destroy();
        }

        is_released = 1;
    }
}

struct Battle2A4660Object3Bits540
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle2A4660Object3Bits541
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle2A4660Object3Bits542
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A4660Object3Bits543
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle2A4660Object3Bits544
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle2A4660Object3Bits546
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle2A4660Object8
{
    Battle2A4660Object4* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    float unk10;
};

class Battle2A4660Object3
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

    virtual s32 func_slot6C(s32 value0);

    virtual s32 func_slot70(s32 value0);

    virtual void func_slot74();

    virtual void func_slot78(s32 value0);

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual u32 func_slot98();

    virtual s32 func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual s32 func_slotAC();

    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4C8];
    s8 unk524;
    u8 unk525[0x1B];
    union
    {
    u8 unk540;
    Battle2A4660Object3Bits540 unk540_bits;
    };
    union
    {
    u8 unk541;
    Battle2A4660Object3Bits541 unk541_bits;
    };
    union
    {
    u8 unk542;
    Battle2A4660Object3Bits542 unk542_bits;
    };
    union
    {
    u8 unk543;
    Battle2A4660Object3Bits543 unk543_bits;
    };
    union
    {
    u8 unk544;
    Battle2A4660Object3Bits544 unk544_bits;
    };
    u8 unk545[0x1];
    union
    {
    u8 unk546;
    Battle2A4660Object3Bits546 unk546_bits;
    };
    u8 unk547[0x11];
    u8 unk558;
    u8 unk559;
    u8 unk55a[0x4];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x9];
    u8 unk569;
    u8 unk56a;
    u8 unk56b[0x23];
    s16 unk58e;
    s16 unk590;
    u8 unk592[0x10];
    u16 unk5a2;
    u8 unk5a4[0x28];
    s32 unk5cc;
    s32 unk5d0;
    s32 unk5d4;
    s32 unk5d8;
    s32 unk5dc;
    s32 unk5e0;
    u8 unk5e4[0x8];
    s32 unk5ec;
    s32 unk5f0;
    u8 unk5f4[0x38];
    float unk62c[16];
    float unk66c;
    u8 unk670[0x3C];
    float unk6ac;
    float unk6b0;
    float unk6b4;
    float unk6b8;
    float unk6bc;
    float unk6c0;
    float unk6c4;
    float unk6c8;
    float unk6cc;
    float unk6d0;
    float unk6d4;
    float unk6d8;
    float unk6dc;
    float unk6e0;
    float unk6e4;
    float unk6e8;
    u8 unk6ec[0x10];
    float unk6fc;
    float unk700;
    float unk704;
    float unk708;
    float unk70c;
    float unk710;
    float unk714;
    float unk718;
    float unk71c;
    float unk720;
    float unk724;
    float unk728;
    float unk72c;
    float unk730;
    u8 unk734[0x40];
    s32 unk774;
    Battle2A4660Object8 unk778[0x20];
    u8 unk9f8[0x18C];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x1C];
    Battle3BC5C0Object4* unkba4;
};

struct Battle2A4660Object4Bits541
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle2A4660Object4
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4E5];
    union
    {
    u8 unk541;
    Battle2A4660Object4Bits541 unk541_bits;
    };
    u8 unk542[0x642];
    LibCharacterRecord* unkb84;
};

struct Battle2A4660Object5
{
    u8 unk00[0x26];
    u8 unk26[18];
    s32 unk38;
    u8 unk3c[0x68];
    u16 unka4;
    u16 unka6;
};

u16 func_00457470(u16 value0, void* object1, s32 value2);

/**
 * @brief Lower a timer that is still running, stopping at zero.
 * @param timer Timer, changed in place.
 * @param step Time since the last frame.
 */
static inline void count_down(float& timer, float step)
{
    if (timer > 0.0f)
    {
        timer -= step;
        timer = ee_max(timer, 0.0f);
    }
}

/**
 * @brief Mark a target that this hit has downed, when the skill effect 4 is active.
 * @param self Character that hit.
 * @param target Character that was hit.
 * @return True when the target was marked.
 */
static inline bool mark_downed_target(Battle2A4660Object3* self, Battle2A4660Object4* target)
{
    if (self->func_slot70(4) != 0 && (character_status_flags(target->unkb84) & 1))
    {
        target->unk541_bits.bit3 = 1;
        return true;
    }

    return false;
}

/**
 * @brief End the effect that unk6b0 times and remove its object.
 * @param self Character.
 * @param quiet True to skip the sound and the check that the character can still act.
 */
static inline void finish_stun(Battle2A4660Object3* self, bool quiet)
{
    if (!quiet && (self->unk5cc & 1) && g_battle->status->phase < 7)
    {
        if ((character_status_flags(self->unkb84) & 5) || is_out_of_battle((BattleObjectB84*)self))
        {
            return;
        }

        play_emitter_sound(self->unk58, 0x1B5, 0x7F, 0);
    }

    if (self->unkba4 != 0)
    {
        end_stun_effect(self->unkba4);
        self->unkba4 = 0;
    }

    self->unk6b0 = 0.0f;
    self->unk5cc &= ~1;
}

/**
 * @brief End the status that unk6d8 times and clear its flag, unless the character is down.
 * @param self Character.
 */
static inline void finish_silence(Battle2A4660Object3* self)
{
    if (!(character_status_flags(self->unkb84) & 5) && !is_out_of_battle((BattleObjectB84*)self))
    {
        LibCharacterRecord* record = self->unkb84;

        if (character_status_flags(record) & 0x40)
        {
            play_emitter_sound(self->unk58, 0x1B5, 0x7F, 0);
        }

        self->unk6d8 = 0.0f;
        remove_character_flags(record, 0x40);
    }
}

/**
 * @brief Decode the experience earned in this battle.
 * @param battle Battle data.
 * @return Earned experience.
 */
static inline s32 get_earned_experience(const BattleState* battle)
{
    return (battle->status->encoded_experience ^ battle->status->experience_key) - 0xEB2;
}

/**
 * @brief Store the experience earned in this battle, limited, under a fresh random key.
 * @param battle Battle data.
 * @param value Experience.
 */
static inline void set_earned_experience(BattleState* battle, s32 value)
{
    value += 0xEB2;

    if (value > 0x98A531)
    {
        value = 0x98A531;
    }
    else if (value < 0xEB2)
    {
        value = 0xEB2;
    }

    s32 key = (func_0010CF80() & 0xFFFF) + (((u32)func_0010CF80() % 0x18) << 16);
    battle->status->encoded_experience = value ^ key;
    battle->status->experience_key = key;
}

/**
 * @brief Decode the money earned in this battle after checking its copy.
 * @param battle Battle state.
 * @return Earned money, or a small random value for a failed check.
 */
static inline s32 get_earned_money(const BattleStatus* battle)
{
    s32 encoded = battle->encoded_money;

    if (encoded == (battle->money_check ^ 0xF3CA49))
    {
        return (encoded ^ 0xC843D) - 0x22D1;
    }

    return func_0010CF80() & 0x3F;
}

/**
 * @brief Store the money earned in this battle, limited, with its check copy.
 * @param battle Battle data.
 * @param value Money.
 */
static inline void set_earned_money(BattleState* battle, s32 value)
{
    value += 0x22D1;

    if (value > 0x98B950)
    {
        value = 0x98B950;
    }
    else if (value < 0x22D1)
    {
        value = 0x22D1;
    }

    value ^= 0xC843D;
    battle->status->encoded_money = value;
    battle->status->money_check = value ^ 0xF3CA49;
}

/**
 * @brief Decode the saved count at unk38 after validating the checksum.
 * @param record Saved record.
 * @return Count, or zero for an invalid checksum.
 */
static inline s32 get_defeated_count(const Battle2A4660Object5* record)
{
    s32 checksum = record->unka4;
    const u8* end = (const u8*)&record->unka4;

    if (checksum != (func_00457470(record->unka6, (void*)record->unk26, end - record->unk26) & 0xFFFF))
    {
        return 0;
    }

    return record->unk38 ^ 0x7CE3C7F7;
}

/**
 * @brief Store the saved count at unk38, limited to 99999, under a fresh checksum.
 * @param record Saved record.
 * @param count Count.
 */
static inline void set_defeated_count(Battle2A4660Object5* record, s32 count)
{
    s32 checksum = record->unka4;
    const u8* end = (const u8*)&record->unka4;

    if (checksum == (func_00457470(record->unka6, (void*)record->unk26, end - record->unk26) & 0xFFFF))
    {
        count = clamp_biased(count, 99999);
        record->unk38 = count ^ 0x7CE3C7F7;
        record->unka6 = func_0010CF80();
        end = (const u8*)&record->unka4;
        record->unka4 = func_00457470(record->unka6, (void*)record->unk26, end - record->unk26);
    }
}

/**
 * @brief Limit a value from above, with a bias added during the comparison.
 * @param value Value to limit.
 * @param bias Bias.
 * @param high Highest allowed value.
 * @return Limited value.
 */
static inline s32 store_biased(s32 value, s32 bias, s32 high)
{
    value += bias;

    if (value > high + bias)
    {
        value = high + bias;
    }

    value -= bias;
    return value;
}

/**
 * @brief Store how many times party members went down in this battle, limited to 0xFFE1.
 * @param battle Battle data.
 * @param count Count.
 */
static inline void set_down_count(BattleState* battle, s32 count)
{
    if (count > 0xFFE1)
    {
        count = 0xFFE1;
    }
    else if (count < 0)
    {
        count = 0;
    }

    battle->status->down_count = count;
}

/**
 * @brief Set all four components of a vector to one value.
 * @param out Vector to set.
 * @param value Value for each component.
 * @return Copy of the vector.
 */
static inline FieldVec4A assign_value(FieldVec4A& out, float value)
{
    FieldVec4A all(value);
    out = all;
    return all;
}

/**
 * @brief Scale an amount of money by a rate with eight fraction bits, before the shift.
 * @param value Amount.
 * @param rate Rate, 0x100 for one.
 * @return Scaled amount.
 */
static inline u32 scale_money(u32 value, u32 rate)
{
    return value * rate;
}

/**
 * @brief Apply everything that changes an actor over time.
 *
 * This covers regeneration, poison and delayed damage, the boosted stats, all timers, and the rewards once the actor
 * is defeated.
 *
 * @param self Actor to update.
 */
void update_actor_conditions(Battle2A4660Object3* self)
{
    LibCharacterRecord* record = self->unkb84;
    bool is_down = false;
    float step = g_battle->frame_step;

    if (character_status_flags(record) & 1)
    {
        is_down = true;
    }

    if (g_battle->status->phase == 4)
    {
        self->unk542_bits.bit7 = 1;

        if (!is_down && !(character_status_flags(record) & 4))
        {
            if (self->unk55e == 0 && self->func_slot6C(0x92) != 0 && character_hp(record) < character_max_hp(record))
            {
                s32 skills = self->unk5f0;
                float timer = self->unk71c;
                float rate = step;

                if (skills & 4)
                {
                    rate *= 1.5f;
                }
                else if (skills & 2)
                {
                    rate *= 1.3f;
                }

                timer += rate;

                if (!(timer < 240.0f))
                {
                    if (self->unk58e < 8)
                    {
                        self->func_slot78(0x92);
                        self->unk58e++;
                    }

                    if (self->func_slotAC() != 0)
                    {
                        resident_sound_play(g_sound, 0xC, 0, 0, 0x7F, 0x40, 0);
                    }

                    s32 magnitude = self->func_slot6C(0x92) >= 0 ? self->func_slot6C(0x92) : -self->func_slot6C(0x92);
                    s32 level = magnitude - 1;

                    if (level <= -1)
                    {
                        level = 0;
                    }

                    if (level >= 10)
                    {
                        level = 9;
                    }

                    s32 points = D_3DCBC0[level];

                    if (skills & 4)
                    {
                        points *= 4;
                    }
                    else if (skills & 2)
                    {
                        points *= 3;
                    }
                    else if (skills & 1)
                    {
                        points *= 2;
                    }

                    lose_hp((BattleActor*)self, -points, 1, 0, 0);
                    timer = 0.0f;
                }

                self->unk71c = timer;
            }

            if (character_status_flags(record) & 8)
            {
                float timer = self->unk6e8 + step;

                if (!(timer < 180.0f))
                {
                    s32 points = character_max_hp(record) / 24;

                    if (self->func_slot70(7) != 0)
                    {
                        points /= 2;
                    }

                    if (points <= 0)
                    {
                        points = 1;
                    }

                    lose_hp((BattleActor*)self, points, 1, 0, 1);
                    timer = 0.0f;
                }

                self->unk6e8 = timer;
            }

            if (battle_get_side((BattleActor*)self, 0) == 0 && !(g_battle->status->hp_loss_timer < 30.0f))
            {
                lose_hp((BattleActor*)self, 1, 0, 0, 1);
            }

            if ((self->unk5f0 & 8) && !(g_battle->status->mp_loss_timer < 30.0f))
            {
                lose_mp((BattleActor*)self, 1, 0, 0, 1);
            }

            if (!(g_battle->status->mp_recovery_timer < 300.0f) && (self->unk5f0 & 0x200))
            {
                s32 points = self->unk5a2 * character_max_mp(record) / 100;

                if (points <= 0)
                {
                    points = 1;
                }

                lose_mp((BattleActor*)self, -points, 0, 0, 0);
            }

            s32 index = self->unk774;
            Battle2A4660Object4* delayed_target = self->unk778[index].unk00;

            if (delayed_target != 0)
            {
                if (self->unk778[index].unk04 != 0)
                {
                    lose_hp((BattleActor*)delayed_target, self->unk778[index].unk04, 1, 0, 0);
                }

                if (self->unk778[index].unk08 != 0)
                {
                    lose_mp((BattleActor*)delayed_target, self->unk778[index].unk08, 1, 0, 0);
                }

                if (self->func_slotAC() != 0)
                {
                    if (g_battle->status->hit_stop_time < self->unk778[index].unk10)
                    {
                        g_battle->status->hit_stop_time = self->unk778[index].unk10;
                        g_battle->status->requested_pause_flags |= 0x10;
                    }
                }

                s32 sound = self->unk778[index].unk0c;

                if (sound >= 0)
                {
                    ResidentSoundEmitter* emitter = delayed_target->unk58;
                    play_emitter_sound(emitter, sound, 0x7F, (s32)(-1500.0f + ee_abs(2000.0f) * func_0010C8E0()));
                }

                if (mark_downed_target(self, delayed_target) && self->func_slotAC() != 0)
                {
                    resident_sound_play(g_sound, 0xC, 0, 0, 0x7F, 0x40, 0);
                }

                add_hits(g_battle->app->hit_counter, 1);

                if (g_battle->status->trophies != 0)
                {
                    check_hit_trophies(g_battle->status->trophies, g_battle->app->hit_counter->hit_count, (BattleActor*)delayed_target);
                }

                self->unk778[index].unk00 = 0;
                index++;

                if (index >= 0x20)
                {
                    index = 0;
                }

                self->unk774 = index;
            }
        }

        s32 attack = self->unk5d0 + character_base_attack(record);
        s32 defense = self->unk5d4 + character_base_defense(record);
        s32 agility = self->unk5d8 + character_base_agility(record);
        s32 hit = self->unk5dc + character_base_hit(record);
        s32 intelligence = self->unk5e0 + character_base_intelligence(record);

        if (self->unk559 == 1)
        {
            if (g_battle->status->party_effects & 0x800)
            {
                attack *= 3;
                agility += agility / 3;
                hit += 300;
                self->unk543_bits.bit7 = 1;
            }
            else
            {
                self->unk543_bits.bit7 = 0;
            }

            if (self->unk544_bits.bit0 != self->unk543_bits.bit7)
            {
                s32 max_hp = character_max_hp(record);

                if (max_hp < 0)
                {
                    max_hp = 1;
                }

                float ratio = (float)character_hp(record) / (float)max_hp;

                if (self->unk543_bits.bit7)
                {
                    max_hp = character_base_hp(record) * 2 + 1000;
                }
                else
                {
                    max_hp = character_base_hp(record);
                }

                max_hp = store_biased(max_hp, 0x1B, 99999999);
                raise_max_hp(record, max_hp);
                lower_hp(record, (s32)((float)max_hp * ratio));
                s32 max_mp = character_max_mp(record);
                ratio = (float)character_mp(record) / (float)max_mp;

                if (self->unk543_bits.bit7)
                {
                    max_mp = character_base_mp(record) * 2 + 100;
                }
                else
                {
                    max_mp = character_base_mp(record);
                }

                max_mp = store_biased(max_mp, 0xC1, 99999999);
                raise_max_mp(record, max_mp);
                lower_mp(record, (s32)((float)max_mp * ratio));
            }

            self->unk544_bits.bit0 = self->unk543_bits.bit7;
        }

        count_down(self->unk6fc, step);
        count_down(self->unk700, step);
        count_down(self->unk704, step);
        count_down(self->unk708, step);
        count_down(self->unk70c, step);
        count_down(self->unk710, step);
        count_down(self->unk714, step);
        count_down(self->unk718, step);

        if (self->unk6fc > 0.0f)
        {
            s32 scaled = attack / 256 * self->unk590;
            scaled += attack % 256 * self->unk590 / 256;
            attack = scaled;
        }
        else if (self->unk704 > 0.0f)
        {
            attack += attack / 5;
        }

        if (self->unk714 > 0.0f || (self->unk5f0 & 0x60000000))
        {
            attack *= 2;
        }

        if (self->unk5f0 & 0x20000000)
        {
            defense /= 2;
        }
        else if (self->unk5f0 & 0x40000000)
        {
            defense = defense * 2 / 3;
        }

        if (self->unk700 > 0.0f)
        {
            defense += defense / 2;
        }
        else if (self->unk704 > 0.0f)
        {
            defense += defense / 5;
        }

        if (self->unk704 > 0.0f)
        {
            agility += 65;
            hit += 50;
        }

        if (self->unk70c > 0.0f)
        {
            defense /= 2;
        }

        if (self->unk5ec & 0x400)
        {
            defense = defense * 7 / 10;
        }

        if (self->unk5ec & 0x200)
        {
            attack += attack * 3 / 5;
        }
        else if (self->unk5ec & 0x100)
        {
            attack += attack * 2 / 5;
        }
        else if (self->unk5ec & 0x80)
        {
            attack += attack / 5;
        }

        raise_effective_attack(record, attack);
        raise_attack(record, attack);
        raise_effective_defense(record, defense);
        raise_defense(record, defense);
        raise_effective_agility(record, agility);
        raise_agility(record, agility);
        raise_effective_hit(record, hit);
        raise_hit(record, hit);
        raise_effective_intelligence(record, intelligence);
        raise_intelligence(record, intelligence);

        s32 chance = self->unk56a;

        if (self->func_slot6C(0x95) != 0)
        {
            chance /= 2;
        }

        if (self->unk5f0 & 0x80)
        {
            chance = 0;
        }
        else if (self->unk5f0 & 0x40)
        {
            chance /= 2;
        }
        else if (self->unk5f0 & 0x20)
        {
            chance = chance * 2 / 3;
        }

        if (chance < 10)
        {
            chance = 10;
        }

        if (chance > 0xFF)
        {
            chance = 0xFF;
        }

        self->unk569 = chance;
        float timer;

        if (!is_down && !(character_status_flags(record) & 4))
        {
            timer = self->unk6b0;

            if (timer > 0.0f)
            {
                timer -= step;

                if (timer <= 0.0f)
                {
                    finish_stun(self, false);
                }
            }

            self->unk6b0 = timer;
            timer = self->unk6cc;

            if (timer > 0.0f)
            {
                timer -= step;

                if (timer <= 0.0f)
                {
                    cure_paralysis((BattleActor*)self, 0);
                }
            }

            self->unk6cc = timer;
            timer = self->unk6d0;

            if (timer > 0.0f && !(character_status_flags(record) & 4))
            {
                float damage_timer = self->unk6e4 + step;

                if (!(damage_timer < 100.0f))
                {
                    s32 points = character_max_hp(self->unkb84) / 45;

                    if (points <= 0)
                    {
                        points = 1;
                    }

                    lose_hp((BattleActor*)self, points, 1, 0, 1);
                    points = character_max_mp(self->unkb84) / 90;

                    if (points <= 0)
                    {
                        points = 1;
                    }

                    lose_mp((BattleActor*)self, points, 1, 0, 1);
                    damage_timer = 0.0f;
                }

                self->unk6e4 = damage_timer;
                timer -= step;

                if (timer <= 0.0f)
                {
                    cure_confusion((BattleActor*)self, 0);
                }
            }

            self->unk6d0 = timer;
            timer = self->unk6d4;

            if (timer > 0.0f)
            {
                timer -= step;

                if (timer <= 0.0f)
                {
                    end_freeze((Battle293880Object3*)self, 0, 0);
                }
            }

            self->unk6d4 = timer;
            timer = self->unk6d8;

            if (timer > 0.0f)
            {
                timer -= step;

                if (timer <= 0.0f)
                {
                    finish_silence(self);
                }
            }

            self->unk6d8 = timer;
        }

        if (!is_down)
        {
            timer = self->unk6ac;

            if (timer > 0.0f)
            {
                timer -= step;
                timer = ee_max(timer, 0.0f);
            }

            self->unk6ac = timer;
            timer = self->unk6bc;

            if (timer > 0.0f)
            {
                timer -= step;
                timer = ee_max(timer, 0.0f);
            }

            self->unk6bc = timer;
        }

        timer = self->unk6b4;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }
        else
        {
            self->unk546_bits.bit1 = 0;
        }

        self->unk6b4 = timer;
        timer = self->unk6b8;

        if (timer > 0.0f && timer <= 661485.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk6b8 = timer;
        timer = self->unk6dc;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk6dc = timer;
        timer = self->unk6e0;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk6e0 = timer;
        timer = self->unk6c0;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk6c0 = timer;
        timer = self->unk6c4;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk6c4 = timer;
        timer = self->unk6c8;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk6c8 = timer;
        timer = self->unk720;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk720 = timer;
        timer = self->unk724;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk724 = timer;
        timer = self->unk728;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk728 = timer;
        timer = self->unk72c;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);

            if (timer <= 0.0f && !is_status_immune((BattleObjectB84*)self))
            {
                try_instant_defeat((BattleActor*)self, 1, 1.0f);
            }
        }

        self->unk72c = timer;
        timer = self->unk730;

        if (timer > 0.0f)
        {
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk730 = timer;
        timer = self->unk710;
        float scale = 1.0f;

        if (timer > 0.0f)
        {
            scale *= 0.25f;
            timer -= step;
            timer = ee_max(timer, 0.0f);
        }

        self->unk710 = timer;
        self->unk66c = scale;

        float* hit_timer = self->unk62c;

        for (s32 i = 0; i < 11; hit_timer++, i++)
        {
            if (*hit_timer > 0.0f)
            {
                *hit_timer -= step;

                if (*hit_timer <= 0.0f)
                {
                    *hit_timer = 0.0f;
                }
            }
        }

        if (!is_down)
        {
            s32 flags = self->unk5cc;

            if (self->unk542_bits.bit4)
            {
                self->unk542_bits.bit4 = 0;
            }
            else
            {
                flags &= ~2;
            }

            if (self->unk542_bits.bit6)
            {
                self->unk542_bits.bit6 = 0;
            }
            else
            {
                flags &= ~4;
            }

            self->unk5cc = flags;
        }
        else
        {
            self->unk5cc &= ~6;
        }

        self->unk542_bits.bit7 = 0;
    }

    if (!self->unk541_bits.bit1 && (character_status_flags(record) & 1))
    {
        self->unk541_bits.bit1 = 1;
        self->unk524 = 0;
        self->unk72c = 0.0f;
        self->unk730 = 0.0f;
        self->unk724 = 0.0f;
        self->unk728 = 0.0f;
        self->unk714 = 0.0f;
        self->unk6fc = 0.0f;
        self->unk700 = 0.0f;
        self->unk704 = 0.0f;
        self->unk708 = 0.0f;
        self->unk70c = 0.0f;
        self->unk710 = 0.0f;
        self->unk6dc = 0.0f;
        self->unk6b4 = 0.0f;
        self->unk6b8 = 0.0f;
        self->unk6e0 = 0.0f;
        self->unk546_bits.bit1 = 0;

        if (self->unk6b0 > 0.0f)
        {
            finish_stun(self, true);
            self->unk6b0 = 0.0f;
        }

        if (record->stat_limit_type == 1)
        {
            if (!self->unk540_bits.bit5)
            {
                cure_poison((BattleActor*)self, 1);
                finish_silence(self);
                cure_paralysis((BattleActor*)self, 1);
                cure_confusion((BattleActor*)self, 1);
                end_freeze((Battle293880Object3*)self, 0, 1);
                self->unk5cc = 0;
                battle_actor_set_state((Battle2A0720Object4*)self, 6);
                battle_actor_set_state((Battle2A0720Object4*)self, 8);

                if (is_status_immune((BattleObjectB84*)self))
                {
                    g_battle->dying_boss_count++;
                    g_battle->pending_boss_file_count++;
                }

                if (self->func_slot9C() == 0)
                {
                    s32 experience = character_experience(record);

                    if (g_battle->status->party_effects & 0x800)
                    {
                        experience += 300;
                    }

                    s32 rate = g_battle->status->experience_rate;

                    if (self->unk541_bits.bit3)
                    {
                        rate += 0xCCD;
                    }

                    if (rate != 0x2000)
                    {
                        s32 scaled = experience / 8192 * rate;
                        scaled += experience % 8192 * rate / 8192;
                        experience = scaled;
                    }

                    experience = store_biased(experience, 0x1D8A, 999999999);
                    set_earned_experience(g_battle, experience + get_earned_experience(g_battle));
                    s32 money;

                    u16 money_rate = (u16)g_battle->status->money_rate;

                    if (money_rate == 0x100)
                    {
                        money = self->func_slot98();
                    }
                    else
                    {
                        money = scale_money(self->func_slot98() >> 8, money_rate);
                        u16 low_money_rate = (u16)g_battle->status->money_rate;
                        money += scale_money(self->func_slot98() & 0xFF, low_money_rate) >> 8;
                    }

                    set_earned_money(g_battle, money + get_earned_money(g_battle->status));
                    Battle2A4660Object5* counts = (Battle2A4660Object5*)g_battle->settings;
                    set_defeated_count(counts, get_defeated_count(counts) + 1);

                    if (g_battle->status->trophies != 0)
                    {
                        count_defeated_enemy(g_battle->status->trophies, (BattleActor*)self);
                    }
                }
            }
        }
        else
        {
            play_defeat_voice((BattleEnemyActor*)self, 0);
            self->unk5cc &= ~0x10;
            set_down_count(g_battle, g_battle->status->down_count + 1);

            if (g_battle->status->trophies != 0)
            {
                count_incapacitation(g_battle->status->trophies, (BattleActor*)self);
            }

            FieldVec4A push;
            // TODO: The game copies the vector twice here; the unused copy this returns is a guess.
            assign_value(push, 1.0f);
            battle_actor_set_state((Battle2A0720Object4*)self, 6);
            self->unk55f = 8;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&push, 1, 1);

            s32 leader = g_battle->status->controlled_member;

            if (self->unk558 == leader)
            {
                clear_full_bonus_gauge((s32)self);
            }
        }
    }
}
