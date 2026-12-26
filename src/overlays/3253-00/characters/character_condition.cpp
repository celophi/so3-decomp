#include "overlays/3253-00/characters/character_condition.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_equipment.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/bonus_announcement.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/hit_counter.h"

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

extern u16 D_3DCBC0_old[];

s32 func_0010DA50();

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
            bonus = get_equipment_luck(equipment) / 15.0f;
        }
        else
        {
            bonus = 0.0f;
        }

        bonus += self->survive_chance;
        float chance = bonus + (0.0625f * record->scaled_fury - 0.0625f);

        if (!(chance < 40.0f))
        {
            chance = 40.0f;
        }

        if (chance <= 160.0f * func_0010D3B0())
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
        func_00112FE0(D_1B6624, 0x167, 0, 0, 0x7F, 0x40, 0);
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

        func_00112FE0(D_1B6624, 0x167, 0, 0, 0x7F, 0x40, 0);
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

        if (self->state == 0 && fury <= 99.0f && self->get_ability_level(0x82) != 0)
        {
            if (self->get_ability_level(0x82) >= 0)
            {
                level = self->get_ability_level(0x82);
            }
            else
            {
                level = -self->get_ability_level(0x82);
            }

            if ((resident_next_random_word() & 0xFF) < level + 5)
            {
                new_fury = 100.0f;
                self->add_ability_use(0x82);

                if (self->is_player_controlled() != 0)
                {
                    resident_sound_play(g_sound, 0xC, 0, 0, 0x7F, 0x40, 0);
                }

                Battle2A3F40Object2* effect = (Battle2A3F40Object2*)new (1468, D_3E1B48) BattleCommonModelEffect;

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

// ASIDE void BattleTimedEmitter::release()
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

    u8 unk04[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4C4];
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
    u8 flag545;

    u8 flag546;

    u8 flag547;

    u8 flag548;

    u8 flag549;

    u8 flag54a;

    u8 flag54b;

    u8 flag54c;

    u8 flag54d;

    u8 flag54e;

    u8 flag54f;

    u8 flag550;
    u8 unk547[0xF];
    u8 unk558;
    u8 unk559;
    u8 unk55a[0x4];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x9];
    u8 unk569;
    u8 unk56a;
    u8 unk56b[0x22];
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
    u8 unk9f8[0x188];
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
    u8 unk00[0x22];
    u8 unk26[18];
    s32 unk38;
    u8 unk3c[0x68];
    u16 unka4;
    u16 unka6;
};

u16 func_0046BB80(u16 value0, void* object1, s32 value2);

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

    s32 key = (func_0010DA50() & 0xFFFF) + (((u32)func_0010DA50() % 0x18) << 16);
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

    return func_0010DA50() & 0x3F;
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

    if (checksum != (func_0046BB80(record->unka6, (void*)record->unk26, end - record->unk26) & 0xFFFF))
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

    if (checksum == (func_0046BB80(record->unka6, (void*)record->unk26, end - record->unk26) & 0xFFFF))
    {
        count = clamp_biased(count, 99999);
        record->unk38 = count ^ 0x7CE3C7F7;
        record->unka6 = func_0010DA50();
        end = (const u8*)&record->unka4;
        record->unka4 = func_0046BB80(record->unka6, (void*)record->unk26, end - record->unk26);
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

// ASIDE void update_actor_conditions(Battle2A4660Object3* self)
void update_actor_conditions(Battle2A4660Object3* self);
