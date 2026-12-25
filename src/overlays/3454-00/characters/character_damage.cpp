#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_condition.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_element_palette.h"
#include "overlays/3454-00/characters/character_equipment.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/counter_aura_hit_mark.h"
#include "overlays/3454-00/effects/common_battle_skill_effect.h"
#include "overlays/3454-00/effects/guard_mark_effect.h"
#include "overlays/3454-00/effects/guts_guard_effect.h"
#include "overlays/3454-00/effects/hit_mark_effect.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/enemies/lesser_eye.h"
#include "overlays/3454-00/interface/battle_kernel.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/damage_draw.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/hit_counter.h"
#include "overlays/3454-00/system/member_panels.h"

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
class BattlePlayerActor;

struct Battle1FDF60Object;
struct Battle21D680Object;
struct Battle234610Object4;
struct Battle234610Object5;
struct Battle234610Object6;
class Battle249560Object;
struct Battle24FE90Object;
struct Battle24FFF0Object;
struct Battle2510E0Object6;
struct Battle28FD00Object;
struct Battle292EA0Object2;
class Battle293600Object2;
struct Battle293880Object3;
class Battle293B60Object4;
struct Battle294160Object2;
class Battle294670Object2;
class Battle294AA0Object3;
struct Battle294E40Object2;
struct Battle294F80Object5;
struct Battle2955F0Object7;
struct Battle29D5B0Object6;
struct Battle29D5B0Object7;
class Battle29DC00Object6;
struct Battle29DC00Object7;
struct Battle29E210Object2;
struct Battle29E4C0Object;
struct Battle29E4C0Object2;
struct Battle29EAA0Object3;
struct Battle29EAA0Object4;
class Battle2AAB30Object4;
class Battle2ABE30Object5;
class Battle2AC310Object6;
struct Battle3A5F90Object2;
struct Battle3A5F90Object3;
struct Battle3A8F80Object10;
struct Battle3AA510Object2;
struct Battle3BF4A0Object3;
struct BattleObject6C4;
class BattleStatusPanel;

extern s32 D_3DCE10[];
extern u8 D_3DCE40[];
extern s32 D_3DCE60[];
extern u8 D_3DCE90[];

u32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct Battle294E40Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle294E40Object2* unk1c;
    s32 unk20;
};

struct Battle294E40Object2
{
    s32 unk00[1];
};

/**
 * @brief Destroy a pooled effect and stop the sounds it still plays.
 * @param self Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00294E40(Battle294E40Object* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15ED70;

        if (self->unk1c != 0)
        {
            for (s32 i = 0; i < self->unk20; i++)
            {
                s32 voice = self->unk1c->unk00[i];

                if (voice >= 0 && resident_sound_is_active(g_sound, voice) != 0)
                {
                    resident_sound_stop(g_sound, voice, 0);
                    self->unk1c->unk00[i] = -1;
                }
            }

            operator delete[](self->unk1c);
            self->unk1c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle294F80ObjectBits2c
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle294F80Object
{
    u8 unk00[0x18];
    Battle294F80Object5* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle294F80ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    BattleStatus* unk68;
};

struct Battle294F80Object3Bits543
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle294F80Object3
{
    u8 unk00[0x60];
    u8 unk60[1251];
    union
    {
    u8 unk543;
    Battle294F80Object3Bits543 unk543_bits;
    };
    u8 unk544[0xAC];
    s32 unk5f0;
    u8 unk5f4[0x590];
    LibCharacterRecord* unkb84;
};

class Battle294F80Object4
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

    virtual s32 func_slot68(s32 value0);

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
};

struct Battle294F80Object5
{
    u8 unk00[0x118];
    Battle294F80Object4* unk118;
};

/**
 * @brief Try to defeat an actor at once with the dark circle spell.
 *
 * The chance depends on the mastery of the spell, on the levels and on the intelligence of both actors.
 *
 * @param target Actor to defeat.
 * @param attacker Actor that cast the spell.
 * @return 1 if the target was defeated, otherwise 0.
 */
u8 try_dark_circle_defeat(Battle294F80Object3* target, Battle294F80Object4* attacker)
{
    if (((Battle294F80Object*)g_battle)->unk68->phase != 4)
    {
        return 0;
    }

    if (is_status_immune((const BattleObjectB84*)target))
    {
        return 0;
    }

    if (((Battle294F80Object*)g_battle)->unk2c_bits.bit6 != 0)
    {
        return 0;
    }

    if (target->unk5f0 & 0x100000)
    {
        return 0;
    }

    s32 chance = D_3DCE90[attacker->func_slot68(0xE) >= 0 ? attacker->func_slot68(0xE) : -attacker->func_slot68(0xE)] * 7 + 650;

    if (!((func_0010CF80() & 0xFFFF) < chance))
    {
        return 0;
    }

    const LibCharacterRecord* other = attacker->unkb84;
    const LibCharacterRecord* own = target->unkb84;

    if (lib_character_level(own) - lib_character_level(other) >= 5)
    {
        return 0;
    }

    s32 difference = character_intelligence(own) - character_intelligence(other);
    s32 limit;

    if (difference > 100)
    {
        limit = 0x2EE0;
    }
    else if (difference >= 0)
    {
        limit = 0x9C40;
    }
    else
    {
        limit = 0x10000;
    }

    if ((func_0010CF80() & 0xFFFF) > limit)
    {
        return 0;
    }

    if ((func_0010CF80() & 0xFFFF) > 0x1770)
    {
        return 0;
    }

    if (try_instant_defeat((BattleActor*)target, 1, 1.0f) != 0)
    {
        if (try_survive_defeat((BattleActor*)target) != 0)
        {
            return 0;
        }

        ((Battle294F80Object*)g_battle)->unk18->unk118 = attacker;

        if (battle_get_side((BattleActor*)attacker, 0) == 0)
        {
            BattleTrophies* trophies = (BattleTrophies*)(s32)((Battle294F80Object*)g_battle)->unk68->trophies;

            if (trophies != 0)
            {
                check_damage_trophies(trophies, 0x5F5E0FF, 0, 0, 0xE, (BattleActor*)attacker, (BattleActor*)target, (FieldVec4A*)target->unk60,
                                      target->unk543_bits.bit5 != 0);
            }
        }

        return 1;
    }

    return 0;
}

/**
 * @brief A plain actor has no mastery of any ability.
 * @return Always 0.
 */
s32 BattleActor::get_ability_mastery(s32)
{
    return 0;
}

struct Battle2952E0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1340];
    s32 unk5cc;
    u8 unk5d0[0x5B4];
    LibCharacterRecord* unkb84;
};

struct Battle2952E0Object5
{
    FieldVec4A unk00;
};

/**
 * @brief Read the status flags of a record.
 * @param record Record to read.
 * @return Status flags; defeated and petrified if the checksum is wrong.
 */
static inline s32 character_status(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/** @brief Draw a random number and check whether it reaches a limit. */
static inline u8 is_random_at_least(s32 limit)
{
    if ((u16)func_0010CF80() >= limit)
    {
        return true;
    }

    return false;
}

/**
 * @brief Decide whether an attack lands or is avoided.
 *
 * It always lands on a target that cannot act, has no fury or full fury, or is hit from behind. Otherwise hit and
 * agility decide.
 *
 * @param self Attacker.
 * @param target Actor that is attacked.
 * @param origin Place the attack comes from, or null for the attacker.
 * @return Nonzero if it lands.
 */
u8 does_attack_land(BattleActor* self, Battle2952E0Object4* target, Battle2952E0Object5* origin)
{
    FieldVec4A direction;
    FieldVec4A source;

    if (is_actor_invincible((BattleActor*)target) != 0)
    {
        return 1;
    }

    if (is_recovering_from_attack((const BattleObject6C4*)target))
    {
        return 1;
    }

    if (character_status(target->unkb84) & 0x26 || target->unk5cc & 0x1F)
    {
        return 1;
    }

    float fury = character_fury(target->unkb84);

    if (fury <= 0.0f || !(fury < 100.0f))
    {
        return 1;
    }

    func_004CCBE0(target->unk90, &direction);
    float facing = func_00142148(direction.z, direction.x);

    if (origin != 0)
    {
        source = origin->unk00;
    }
    else
    {
        source = self->position;
    }

    direction = target->unk60;
    float angle = func_00142148(direction.z - source.z, direction.x - source.x) - facing;

    if (!(angle < 3.1415927f))
    {
        angle -= 6.2831855f;
    }
    else if (angle <= -3.1415927f)
    {
        angle += 6.2831855f;
    }

    if (ee_abs(angle) <= 0.9599311f)
    {
        return 1;
    }

    if (self->is_on_ground == 0 && self->is_blocked == 0 && self->is_flying == 0)
    {
        return 1;
    }

    LibCharacterRecord* record = self->record;
    LibCharacterRecord* target_record = target->unkb84;
    s32 hit = character_hit(record);
    s32 hit_chance = character_agility(target_record) - hit;

    if (hit_chance <= 0x100)
    {
        hit_chance <<= 8;
    }
    else
    {
        hit_chance = 0x10000;
    }

    return is_random_at_least(hit_chance);
}

struct Battle2955F0Object7
{
    u8 unk00[0x118];
    BattleActor* unk118;
};

/**
 * @brief Apply fixed damage of an effect to an actor.
 * @param self Actor that owns the effect.
 * @param target Actor that is hit.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param origin Place to push away from, or null.
 * @param hit Place of the hit.
 * @param element Element of the hit.
 * @param index Attack index.
 */
void apply_effect_hit(BattleActor* self, BattleActor* target, s32 hp_damage, s32 mp_damage, FieldVec4A* origin, void* hit, s32 element, s32 index)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    bool state3;

    if (target == 0)
    {
        return;
    }

    if (battle_actor_is_down(self) || is_out_of_battle((const BattleObjectB84*)self))
    {
        return;
    }

    if (battle_actor_is_down(target) || is_out_of_battle((const BattleObjectB84*)target) || is_actor_invincible(target) != 0)
    {
        return;
    }

    vector = target->position;

    if (origin != 0)
    {
        vector.x -= origin->x;
        vector.y -= origin->y;
        vector.z -= origin->z;
    }
    else
    {
        vector.x = 2.0f;
        vector.y = 0.0f;
        vector.z = 2.0f;
    }

    func_004CF5E0(&vector);
    func_004CC2D0(func_00142148(vector.z, vector.x), &vector2);
    vector.y = 0.0f;
    s32 state4 = 0;
    vector.x = 8.0f * vector2.z;
    vector.z = 8.0f * vector2.w;
    vector.w = 1.0f;

    if (hp_damage > 0)
    {
        state4 |= 1;
    }

    if (mp_damage > 0)
    {
        state4 |= 2;
    }

    bool state9 = 0;

    if (hp_damage > 0 || mp_damage > 0)
    {
        float result = get_element_damage_rate(self, (Battle28FD00Object*)target, element);

        if (result == 10.0f && try_instant_defeat(target, 0, 1.0f) != 0)
        {
            if (try_survive_defeat(target) == 0)
            {
                state9 = 1;
            }
        }
        else
        {
            hp_damage *= result;
            mp_damage *= result;
        }
    }

    hp_damage += 0xBB;
    mp_damage += 0x43;

    if (hp_damage > 0x1875A)
    {
        hp_damage = 0x1875A;
    }

    if (mp_damage > 0x186E2)
    {
        mp_damage = 0x186E2;
    }

    if (hp_damage < -0x185E4)
    {
        hp_damage = -0x185E4;
    }

    if (mp_damage < -0x1865C)
    {
        mp_damage = -0x1865C;
    }

    hp_damage -= 0xBB;
    mp_damage -= 0x43;
    play_damage_voice(target, hp_damage);

    if (hp_damage > 0 || mp_damage > 0 || state9)
    {
        BattleTrophies* valuef02 = (BattleTrophies*)(s32)g_battle->status->trophies;

        if (self->is_enemy == 0 && battle_get_side(target, 0) != 0 && valuef02 != 0)
        {
            check_damage_trophies(valuef02, hp_damage, mp_damage, 1, index, self, target, (FieldVec4A*)(s32)&target->position,
                                  (target->unk543_bits.is_countered & 0xFF) != 0);
        }
    }

    if (!state9)
    {
        apply_damage(target, hp_damage, mp_damage, state4, 0, 0, (Battle29E210Object2*)hit, 1, 1);
    }

    if (self->get_tactical_skill_state(4) != 0 && (character_status_flags(target->record) & 1))
    {
        state3 = 1;
        target->unk541_bits.has_experience_bonus = 1;
    }
    else
    {
        state3 = 0;
    }

    if (state3 && self->is_player_controlled() != 0)
    {
        func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
    }

    if (character_status_flags(target->record) & 1)
    {
        LibCharacterRecord* record = self->record;
        set_character_fury(record, self->defeat_fury_bonus + (30.0f + character_fury(record)));
    }

    if (hp_damage >= 0 || mp_damage >= 0)
    {
        if (hp_damage > 0 || mp_damage > 0 || state9)
        {
            BattleTrophies* valuef0 = (BattleTrophies*)(s32)g_battle->status->trophies;

            if (self->is_enemy == 0)
            {
                if (battle_get_side(target, 0) == 0 && valuef0 != 0)
                {
                    count_damage_taken(valuef0, self, hp_damage, mp_damage, 0);
                }
            }
            else if (valuef0 != 0)
            {
                count_damage_taken(valuef0, target, hp_damage, mp_damage, 0);
            }

            ((Battle2955F0Object7*)g_battle->app)->unk118 = self;
        }

        target->unk543_bits.is_countered = 0;
    }
}

class Battle295C00Object2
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

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual s32 func_slotAC();

    u8 unk04[0x555];
    u8 unk559;
    u8 unk55a[0x3E];
    s16 unk598;
    u8 unk59a[0x5A];
    s32 unk5f4;
    u8 unk5f8[0x58C];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Pick one of two rates by kind. Both are nonzero, so the result is always true.
 * @param kind Kind to test.
 * @return Always true.
 */
static inline bool check_73(s32 kind)
{
    if (kind != 2)
    {
        return 0x10000;
    }

    return 0xB333;
}

/**
 * @brief Mark a target for bonus experience if the attacker's tactical skill 4 is on and the target is defeated.
 * @param self Attacker.
 * @param target Actor that was hit.
 * @return True if it was marked.
 */
static inline bool mark_down(Battle295C00Object2* self, BattleActor* target)
{
    if (self->func_slot70(4) != 0 && (character_status_flags(target->record) & CHARACTER_STATUS_DOWN))
    {
        target->unk541_bits.has_experience_bonus = 1;
        return true;
    }

    return false;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Apply the effect of a thrown item to an actor.
 * @param self Actor that used the item.
 * @param target Actor that is hit.
 * @param kind Kind of the item.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 * @param origin Place to push away from, or null.
 * @param center Center of the effect.
 */
void apply_item_hit(Battle295C00Object2* self, BattleActor* target, s32 kind, s32 damage, s32 mp_damage, FieldVec4A* origin, const FieldVec4A* center)
{
    if (target != 0 && !is_out_of_battle((const BattleObjectB84*)self))
    {
        if (battle_actor_is_down(target) || is_out_of_battle((const BattleObjectB84*)target) || is_actor_invincible(target))
        {
            return;
        }

        if (self->unk5f4 & 0x8000)
        {
            damage += damage / 10;
        }
        else if (self->unk5f4 & 0x4000)
        {
            damage += damage / 5;
        }
        else if (self->unk5f4 & 0x2000)
        {
            damage += damage / 3;
        }

        s32 state = g_battle->unk2c_bits.is_versus & 0xFF;
        bool hit = false;

        if (state != 0 && kind == 1)
        {
            kind = 8;
        }

        switch (kind)
        {
        case 1:
        case 2:
            s32 chance = kind == 2 ? 0xB333 : 0x10000;

            if ((s32)((u32)func_0010CF80() & 0xFFFF) <= chance)
            {
                stun_actor((Battle294AA0Object3*)target, 1, 0);
                play_sound(550, (s32)target->sound_emitter);
            }

            break;
        case 4:
        case 0x10:
        case 0x40:
        case 8:
            FieldVec4A vector;
            s32 motion;

            if (origin != 0)
            {
                vector = target->position;
                vector.x -= origin->x;
                vector.y -= origin->y;
                vector.z -= origin->z;
                func_004CF5E0(&vector);
                FieldVec4A turn;
                func_004CC2D0(func_00142148(vector.z, vector.x), &turn);
                vector.x = 8.0f * turn.z;
                vector.y = 0.0f;
                vector.z = 8.0f * turn.w;
                vector.w = 1.0f;
            }
            else
            {
                clear_vector((LibVector4*)&vector);
                vector.w = 1.0f;
                vector.y = -3.0f;
            }

            if (kind == 8 && state == 0)
            {
                damage /= 2;
                mp_damage /= 2;
                motion = 1;
                vector.y = -31.0f;
            }
            else
            {
                if (kind == 0x10)
                {
                    damage = damage * 7 / 10;
                    mp_damage = mp_damage * 7 / 10;
                }

                motion = 2;
            }

            s32 flags = 0;

            if (damage > 0)
            {
                flags |= 1;
            }

            if (mp_damage > 0)
            {
                flags |= 2;
            }

            if ((damage > 0 || mp_damage > 0) && self->unk559 == 0 && state == 0)
            {
                BattleTrophies* log = g_battle->status->trophies;

                if (log != 0)
                {
                    FieldVec4A* position = &target->position;
                    check_damage_trophies(log, damage, mp_damage, (s32)3, (u32)kind, (BattleActor*)self, target, position,
                                          (u8)((target->unk543_bits.is_countered & 0xFF) != 0));
                }
            }

            apply_damage(target, damage, mp_damage, flags, &vector, motion, 0, 0, 1);

            if (mark_down(self, target) && self->func_slotAC() != 0)
            {
                func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
            }

            if (character_status_flags(target->record) & CHARACTER_STATUS_DOWN)
            {
                LibCharacterRecord* record = self->unkb84;
                set_character_fury(record, self->unk598 + (30.0f + character_fury(record)));
            }

            if (damage >= 0 || mp_damage >= 0)
            {
                if (damage > 0 || mp_damage > 0)
                {
                    g_battle->app->result_actor = (BattleData_18_118*)self;
                }

                target->unk543_bits.is_countered = false;
            }

            play_sound(550, (s32)target->sound_emitter);
            hit = true;
            break;
        case 0x20:
            bool healed = false;

            if (damage != 0)
            {
                lose_hp(target, (-(damage / 3)), (s32)1, (s32)1, (s32)0);
                healed = true;
            }

            if (mp_damage != 0)
            {
                lose_mp(target, (-(mp_damage / 3)), (s32)1, (s32)1, (s32)0);
                healed = true;
            }

            if (healed)
            {
                play_sound(550, (s32)target->sound_emitter);
            }

            break;
        }

        if (battle_get_side(target, 0) == 0 && hit)
        {
            wear_protective_accessories((BattlePlayerActor*)target, 0, 0);
        }

        if (state != 0)
        {
            kind = 1;
        }

        create_element_hit_mark(self, kind, center);
    }
}
#pragma pop

/** How a skill pushes its target, which sound it plays and whether it has a special effect. */
struct Battle296390Motion
{
    float forward;
    float up;
    s16 sound;
    s16 effect;
};

/** Status bits that turn the damage of one element into HP or MP. */
struct Battle296390Absorption
{
    s32 hp;
    s32 mp;
};

extern Battle296390Absorption D_3DCE20[];

extern Battle296390Absorption D_3DCE70[];

struct Battle296390Files
{
    void* unk00;
    s32 unk04;
};

s32 func_00408200(s32 value0, s32 value1, s32 value2, void* object3, void* object4, s32 value5, s32 value6, void* object7, s32 value8, s32 value9, s32 value10);

/**
 * @brief Raise a damage value by up to a twelfth, small values by one now and then.
 * @param damage Damage to change.
 */
static inline void vary_damage(s32& damage)
{
    if (damage >= 12)
    {
        damage += func_0010CAA0(damage / 12 + func_0010CAA0(2) + 1);
    }
    else if (damage > 0 && ((u32)func_0010CF80() & 0xFFFF) < 0x6D61)
    {
        damage++;
    }
}

/**
 * @brief Limit both damage values to 99999 in either direction while they are shifted by two keys.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 * @param key Key of the HP damage.
 * @param mp_key Key of the MP damage.
 */
static inline void limit_damage(s32& damage, s32& mp_damage, s32 key, s32 mp_key)
{
    damage += key;
    mp_damage += mp_key;

    if (damage > 99999 + key)
    {
        damage = 99999 + key;
    }

    if (mp_damage > 99999 + mp_key)
    {
        mp_damage = 99999 + mp_key;
    }

    if (damage < -99999 + key)
    {
        damage = -99999 + key;
    }

    if (mp_damage < -99999 + mp_key)
    {
        mp_damage = -99999 + mp_key;
    }

    damage -= key;
    mp_damage -= mp_key;
}

/**
 * @brief Read how a skill pushes its target.
 * @param motion Result.
 * @param skill Skill number, from one.
 */
static inline void read_motion(Battle296390Motion& motion, const BattleState* game, s32 skill)
{
    if (skill > 0 && skill < 0x1E)
    {
        Battle296390Files files;
        set_indexed_data((CachedDescriptorF2520*)&files, (BattleIndexedDataBlock*)game->status->common_file);
        const s16* row = &((const s16*)battle_get_indexed_entry((BattleIndexedData*)&files, 14))[(skill - 1) * 4];
        motion.sound = *row++;
        motion.forward = *row++;
        motion.up = *row++;
        motion.effect = *(const u8*)row;
    }
}

/**
 * @brief Read what a skill costs.
 * @param skill Skill number.
 * @param actor Character that uses the skill.
 * @param cost Result.
 */
static inline void read_cost(s32 skill, BattleActor* actor, s32* cost)
{
    LibCharacterRecord* record = actor->record;
    func_004095C0(skill, record, (void*)actor->get_equipment(), 0, 0, 0, 0, cost, 0, 0, 0);
}

/**
 * @brief Scale the power of a hit by what the skill costs.
 * @param skill Skill number.
 * @param actor Character that uses the skill.
 * @param power Power out of 256.
 * @return New power.
 */
static inline s32 scale_by_cost(s32 skill, BattleActor* actor, s32 power)
{
    s32 cost;
    read_cost(skill, actor, &cost);
    return power * cost / 1024;
}

/**
 * @brief Report whether a hit on the character is a counter.
 * @param actor Character.
 * @return One or zero.
 */
static inline u8 is_countered(const BattleActor* actor)
{
    return actor->unk543_bits.is_countered;
}

/**
 * @brief Scale a damage value by a fraction of 256.
 * @param damage Damage to change.
 * @param power Fraction.
 */
static inline void scale_damage(s32& damage, s32 power)
{
    s32 whole = damage / 256 * power;
    whole += damage % 256 * power / 256;
    damage = whole;
}

/**
 * @brief Play a sound at a character.
 * @param number Sound number.
 * @param emitter Emitter of the character.
 * @param pitch Change of the pitch.
 */
static inline void play_sound(s32 number, ResidentSoundEmitter* emitter, s32 pitch)
{
    resident_sound_play_at(g_sound, number, emitter, 0, 0, 0x7F, pitch);
}

/**
 * @brief Play a sound at a character with a random pitch.
 * @param number Sound number.
 * @param actor Character.
 */
static inline void play_random_sound(s32 number, const BattleActor* actor)
{
    ResidentSoundEmitter* emitter = actor->sound_emitter;
    play_sound(number, emitter, random_from(-1300.0f, 400.0f));
}

/**
 * @brief Compute how long a status lasts.
 * @param level Skill level.
 * @return Ticks.
 */
static inline float status_ticks(s32 level)
{
    return 3600.0f + (level - 1) * 360;
}

/**
 * @brief Raise a timer to at least a number of ticks.
 * @param timer Timer.
 * @param ticks Ticks.
 */
static inline void extend_timer(float& timer, float ticks)
{
    if (timer <= ticks)
    {
        timer = ticks;
    }
}

/**
 * @brief Find which side flashes for a hit.
 * @param attacker Attacking character.
 * @param target Character that was hit.
 * @return Bit 0 and bit 1 for the two sides.
 */
static inline s32 flashing_sides(const BattleActor* attacker, const BattleActor* target)
{
    s32 sides = 0;

    if (!g_battle->unk2c_bits.is_versus)
    {
        u8 leader = g_battle->status->controlled_member;

        if (attacker->battle_slot == leader || leader == target->battle_slot)
        {
            sides = 1;
        }
    }
    else
    {
        if (attacker->controller == 0 || target->controller == 0)
        {
            sides = 1;
        }

        if (attacker->controller == 1 || target->controller == 1)
        {
            if (sides != 0)
            {
                sides = 3;
            }
            else
            {
                sides = 2;
            }
        }
    }

    return sides;
}

/**
 * @brief Flash the sides involved in a hit.
 * @param sides Bit 0 and bit 1 for the two sides.
 */
static inline void flash_sides(s32 sides)
{
    if (sides != 0)
    {
        if (sides < 3)
        {
            start_pad_motor_fade(g_battle->pads, (sides - 1), (s32)1, (s32)0xFF, (s32)0, (s32)10);
        }
        else
        {
            for (s32 i = 0; i < 2; i++)
            {
                start_pad_motor_fade(g_battle->pads, i, (s32)1, (s32)0xFF, (s32)0, (s32)10);
            }
        }
    }
}

/**
 * @brief Draw a value out of 255 and compare it with a chance.
 * @param chance Chance out of 255.
 * @return Whether the value is above the chance.
 */
static inline bool is_above(u8 chance)
{
    return func_0010CAA0(0xFF) > chance;
}

/**
 * @brief Draw whether a hit is a critical one.
 * @param target Character that was hit.
 * @return Two for a critical hit, otherwise zero.
 */
static inline s32 draw_critical(const BattleActor* target)
{
    u32 roll = func_0010CE00();
    // TODO: guessed, the limit only stays in a register as a signed local.
    s32 limit = 0x8000;

    if (roll > (u32)limit || is_above(target->unk567[0]))
    {
        return 0;
    }

    return 2;
}

/**
 * @brief Compute how far a hit pushes from the power and the resistance.
 * @param power Knockback power.
 * @param resistance Knockback resistance.
 * @return Scale from 0.2 to 3.
 */
static inline float knockback_scale(s32 power, s32 resistance)
{
    float scale = 0.028f * (power - resistance);

    if (scale < 0.2f)
    {
        scale = 0.2f;
    }
    else if (scale > 3.0f)
    {
        scale = 3.0f;
    }

    return scale;
}

/**
 * @brief Subtract the first three components.
 * @param vector Vector to change.
 * @param other Vector to subtract.
 */
static inline void subtract_position(FieldVec4A& vector, const FieldVec4A* other)
{
    vector.x -= other->x;
    vector.y -= other->y;
    vector.z -= other->z;
}

/**
 * @brief Mark a target that was knocked down.
 * @param attacker Attacking character.
 * @param target Character that was hit.
 * @return Whether the attacker's ability applies and the target is down.
 */
static inline bool mark_defeated(BattleActor* attacker, BattleActor* target)
{
    if (attacker->get_tactical_skill_state(4) != 0 && (read_character_flags(target->record) & CHARACTER_STATUS_DOWN))
    {
        target->unk541_bits.has_experience_bonus = 1;
        return true;
    }

    return false;
}

/**
 * @brief Apply a hit of a skill with its own power entry to a character.
 *
 * Draws the damage, scales it by the element, the power and the bonuses of both characters, and shows the reaction. Skills
 * that heal or change a status take effect here and return without a reaction.
 * @param attacker Character that used the skill.
 * @param target Character that was hit.
 * @param hit Point of the hit, or null.
 * @param skill Skill code, from the list of the symbology masteries.
 * @param origin Point the push comes from, or null.
 * @param power Power out of 256.
 * @param value Not used.
 * @param value2 Not used.
 */
void apply_skill_hit(BattleActor* attacker, BattleActor* target, const void* hit, s32 skill, const FieldVec4A* origin, s32 power, s32 unused, u8 unused2)
{
    s32 damage;
    u32 element;
    s32 mp_damage;
    Battle296390Motion motion;

    if (battle_get_side(target, 0) == 1)
    {
        if (battle_actor_is_down(target) || target->unk545 & 1)
        {
            return;
        }
    }
    else
    {
        s32 flags = read_character_flags(target->record);
        bool blocked = false;

        if ((flags & CHARACTER_STATUS_DOWN) && skill != 0x1B)
        {
            blocked = true;
        }
        else if ((flags & CHARACTER_STATUS_04) && skill != 0x14)
        {
            blocked = true;
        }

        if (blocked)
        {
            add_word_popup((s32)g_battle->app->word_popups, target, 1, 0, 0);
            return;
        }
    }

    if (is_actor_invincible(target) != 0 && target->brief_invincibility_timer <= 0.0f && skill != 3 && skill != 0x12)
    {
        target->battle_time = 0.0f;

        if (battle_get_side(target, 0) == 0)
        {
            wear_protective_accessories((BattlePlayerActor*)target, 1, 0);
        }

        return;
    }

    s32 level = attacker->get_ability_mastery(skill);

    if (level <= -1)
    {
        level = -level;
    }

    s32 result = 1;
    mp_damage = 0;

    if (func_00408200(skill, 1, level, attacker->record, &damage, 0, 0, &element, 0, 0, (s32)&mp_damage) == 0)
    {
        return;
    }

    vary_damage(damage);
    vary_damage(mp_damage);

    if (mp_damage > 0)
    {
        result |= 2;
    }

    read_motion(motion, g_battle, skill);

    float forward;
    float up;

    if (attacker->unk541_bits.touches_ground)
    {
        forward = attacker->knockback_forward;
        up = attacker->knockback_up;
    }
    else
    {
        forward = motion.forward;
        up = motion.up;
    }

    s32 effect = motion.effect;
    s32 sound = motion.sound;

    if (attacker->unk541_bits.ignores_gravity)
    {
        sound = attacker->hit_sound;
    }

    if (!is_status_immune((const BattleObjectB84*)target))
    {
        if (read_character_flags(target->record) & 0x20)
        {
            if ((element & 4) || ((u16)func_0010CF80() < 4000 && !(element & 2)))
            {
                end_freeze((Battle293880Object3*)target, 0, 0);
            }
        }
        else
        {
            bool afflicts = false;

            if (skill == 5 && (u16)func_0010CF80() < 6000)
            {
                afflicts = true;
            }

            if (skill == 9 && (u16)func_0010CF80() < 12000)
            {
                afflicts = true;
            }

            if (afflicts)
            {
                freeze_actor((Battle293B60Object4*)target, 0);
            }
        }
    }

    if (target->magic_guard_timer > 0.0f)
    {
        power /= 2;
    }

    if (power > 0x1000)
    {
        power = 0x1000;
    }

    if ((attacker->state == 10 || attacker->previous_state == 10) && attacker->func_slot7C() != 0)
    {
        power = scale_by_cost(skill, attacker, power);

        if (power > 0x1000)
        {
            power = 0x1000;
        }
    }

    bool absorbed = false;
    float rate = get_element_damage_rate(attacker, (Battle28FD00Object*)target, element);

    if (rate == 10.0f)
    {
        if (try_instant_defeat(target, 0, 1.0f) != 0)
        {
            if (attacker->is_enemy == 0)
            {
                BattleTrophies* numbers = g_battle->status->trophies;

                if (numbers != 0)
                {
                    FieldVec4A* position = &target->position;
                    check_damage_trophies(numbers, 99999999, 0, 0, skill, attacker, target, position, (u8)(is_countered(target) != 0));
                }
            }

            if (try_survive_defeat(target) == 0)
            {
                absorbed = true;
            }
        }
    }
    else
    {
        damage *= rate;
        mp_damage *= rate;
    }

    limit_damage(damage, mp_damage, 0x2AD, 0x3B7);
    scale_damage(damage, power);
    scale_damage(mp_damage, power);
    limit_damage(damage, mp_damage, 0x7E, 0x295);

    if (sound >= 0 && sound < 0x269)
    {
        play_random_sound(sound, target);
    }

    if (effect != 0)
    {
        switch (skill)
        {
        case 3:
        case 0x12:
        {
            s32 whole = damage * (character_max_hp(target->record) / 100);
            whole += damage * (character_max_hp(target->record) % 100) / 100;
            lose_hp(target, -whole, 1, 0, 0);
            play_line_to_actor(target, attacker);
            break;
        }
        case 0x13:
            cure_poison(target, 0);
            play_line_to_actor(target, attacker);
            break;
        case 0x14:
            if (!(read_character_flags(target->record) & CHARACTER_STATUS_DOWN) && !is_out_of_battle((const BattleObjectB84*)target))
            {
                LibCharacterRecord* record = target->record;

                if (character_status_flags(record) & CHARACTER_STATUS_04)
                {
                    remove_character_flags(record, CHARACTER_STATUS_04);
                    play_sound(0x1B5, target->sound_emitter, 0);

                    if (target->unk544_bits.overrides_silent_hit)
                    {
                        start_condition_tint((Battle280310Object4*)target, 3, 45.0f);
                        target->unk544_bits.overrides_silent_hit = 0;
                    }
                }
            }

            cure_paralysis(target, 0);
            cure_poison(target, 0);
            play_line_to_actor(target, attacker);
            break;
        case 0x15:
            if (target->attack_boost_timer <= status_ticks(level) || (u32)target->attack_boost < 0x180)
            {
                target->attack_boost_timer = status_ticks(level);
                target->attack_boost = 0x180;
            }

            break;
        case 0x16:
            extend_timer(target->defense_boost_timer, status_ticks(level));
            break;
        case 0x17:
            extend_timer(target->all_boost_timer, status_ticks(level));
            break;
        case 0x19:
        {
            s32 resistance = attacker->debuff_resistance;

            if (resistance <= func_0010CAA0(0xFF))
            {
                silence_actor(target, 1, (1.0f + 0.1f * ((level - 1) * 10)));
            }

            break;
        }
        case 0x1A:
            extend_timer(target->magic_guard_timer, status_ticks(level));
            break;
        case 0x1C:
        {
            s32 resistance = attacker->debuff_resistance;

            if (resistance <= func_0010CAA0(0xFF))
            {
                extend_timer(target->defense_down_timer, status_ticks(level));
            }

            break;
        }
        case 0x1B:
        {
            float amount = level - 1;
            amount = 0.1f + 0.045f * amount;

            if (amount > 0.5f)
            {
                amount = 0.5f;
            }

            revive_actor((Battle2AAB30Object4*)target, amount, amount);
            play_line_to_actor(target, attacker);
            break;
        }
        }

        if (battle_get_side(attacker, 0) == 0)
        {
            wear_equipment((Battle2ABE30Object5*)attacker, 0);
        }

        return;
    }

    if (attacker->record->stat_limit_type == 0)
    {
        fill_bonus_gauge(attacker, 2, 2);
    }

    bool special = false;
    bool damages = false;

    if (D_3DCE40[skill] != 0)
    {
        damages = true;
    }

    if (damages)
    {
        s32 flags = attacker->factor_flags2;

        if (element & 2)
        {
            if (flags & 0x80000)
            {
                damage += damage / 2;
                mp_damage += mp_damage / 2;
            }
            else if (flags & 0x40000)
            {
                damage += damage * 3 / 10;
                mp_damage += mp_damage * 3 / 10;
            }
        }

        if (element & 1)
        {
            if (flags & 0x800000)
            {
                damage += damage / 2;
                mp_damage += mp_damage / 2;
            }
            else if (flags & 0x400000)
            {
                damage += damage * 3 / 10;
                mp_damage += mp_damage * 3 / 10;
            }
        }

        if (element & 4)
        {
            if (flags & 0x200000)
            {
                damage += damage / 2;
                mp_damage += mp_damage / 2;
            }
            else if (flags & 0x100000)
            {
                damage += damage * 3 / 10;
                mp_damage += mp_damage * 3 / 10;
            }
        }

        if (element & 8)
        {
            if (flags & 0x2000000)
            {
                damage += damage / 2;
                mp_damage += mp_damage / 2;
            }
            else if (flags & 0x1000000)
            {
                damage += damage * 3 / 10;
                mp_damage += mp_damage * 3 / 10;
            }
        }

        limit_damage(damage, mp_damage, 0x29D, 0x6B);
        flags = target->item_effect_flags;

        if (flags & 2)
        {
            damage = damage / 2;
            mp_damage = mp_damage / 2;
        }
        else if (flags & 1)
        {
            damage = damage * 7 / 10;
            mp_damage = mp_damage * 7 / 10;
        }

        flags = target->factor_flags3;

        if (flags & 0x200000)
        {
            damage = damage / 10;
            mp_damage = mp_damage / 10;
        }
        else if (flags & 0x100000)
        {
            damage = damage / 10;
            mp_damage = mp_damage / 10;
        }
        else if (flags & 0x80000)
        {
            damage = damage / 5;
            mp_damage = mp_damage / 5;
        }

        if (damage > 0)
        {
            s32 chance = target->hp_damage_avoid_chance;

            if (chance > 0 && func_0010CAA0(0xFF) < chance)
            {
                damage = 0;
            }
        }

        if (mp_damage > 0)
        {
            s32 chance = target->mp_damage_avoid_chance;

            if (chance > 0 && func_0010CAA0(0xFF) < chance)
            {
                mp_damage = 0;
            }
        }
    }

    if (answer_hit_with_aura((Battle29DC00Object6*)target, (Battle29DC00Object7*)hit, attacker, damage, mp_damage, true) != 0)
    {
        special = true;
    }

    flash_sides(flashing_sides(attacker, target));
    s32 critical = draw_critical(target);

    s32 status = target->factor_flags3;
    s32 status2 = target->factor_flags4;

    if ((status & 0x80000000) || (status2 & 3))
    {
        damage = damage * 4 / 5;
        mp_damage = mp_damage * 4 / 5;
    }

    limit_damage(damage, mp_damage, 0x215, 0x193);

    if (critical != 0)
    {
        play_damage_voice(target, damage);
    }

    if (damages && !absorbed)
    {
        s32 ward = target->factor_flags3;

        if ((ward & 0x70000000) && damage > 0)
        {
            mp_damage = -damage;
            result |= 2;
        }

        if ((ward & 0xE000000) && damage > 0)
        {
            damage = -damage;
        }

        if (damage > 0 || mp_damage > 0)
        {
            s32 absorption = target->factor_flags3;

            for (s32 i = 0; i < 4; i++)
            {
                bool heals = false;
                bool restores = false;

                if (element & D_3DCE60[i])
                {
                    if (absorption & D_3DCE70[i].hp)
                    {
                        heals = true;
                    }

                    if (absorption & D_3DCE70[i].mp)
                    {
                        restores = true;
                    }
                }

                s32 amount = damage;

                if (heals && amount > 0)
                {
                    damage = amount / 20;

                    if (damage <= 0)
                    {
                        damage = 1;
                    }

                    damage = -damage;
                }

                if (restores && (mp_damage > 0 || amount > 0))
                {
                    s32 mp = 0;
                    s32 converted = 0;

                    if (mp_damage > 0)
                    {
                        mp = mp_damage / 10;

                        if (mp <= 0)
                        {
                            mp = 1;
                        }
                    }
                    else
                    {
                        converted = amount / 100;

                        if (amount > 0 && converted <= 0)
                        {
                            converted = 1;
                        }
                    }

                    if (converted < mp && !heals)
                    {
                        mp_damage = -mp;
                        result |= 2;
                    }
                    else
                    {
                        mp_damage = -converted;
                        result |= 2;
                    }
                }
            }
        }
    }

    attacker->record_damage_dealt(target, 0, skill, damage, mp_damage, special);
    target->record_damage_taken(attacker, 0, element, damage, mp_damage, 0);

    if (attacker->is_enemy == 0)
    {
        BattleTrophies* numbers = g_battle->status->trophies;

        if (numbers != 0)
        {
            FieldVec4A* position = &target->position;
            check_damage_trophies(numbers, damage, mp_damage, 0, skill, attacker, target, position, (u8)(is_countered(target) != 0));
        }
    }

    FieldVec4A push;

    if (origin != 0 && forward != 0.0f && up != 0.0f)
    {
        FieldVec4A heading;
        push = target->position;
        LibCharacterRecord* record = target->record;
        s32 strength = attacker->unk542_bits.ignores_invincibility ? (s32)attacker->knockback_power : 0x10;
        s32 resistance = attacker->unk542_bits.overrides_silent_hit ? (s32)attacker->knockback_resistance : character_knockback_resistance(record);
        float scale = knockback_scale(strength, resistance);
        scale *= 0.5f;
        forward *= scale;
        up *= 0.85f * scale;

        if (origin != 0)
        {
            subtract_position(push, origin);
        }
        else
        {
            subtract_position(push, &attacker->position);
        }

        func_004CF5E0(&push);
        func_004CC2D0(func_00142148(push.z, push.x), &heading);
        push.x = forward * heading.z;
        push.y = -up;
        push.z = forward * heading.w;
        push.w = 1.0f;
    }
    else
    {
        clear_vector((LibVector4*)&push);
        push.w = 1.0f;
    }

    if (damage > 0 || mp_damage > 0)
    {
        if (attacker->record->stat_limit_type == 0)
        {
            add_hits(g_battle->app->hit_counter, 1);
            BattleTrophies* numbers = g_battle->status->trophies;

            if (numbers != 0)
            {
                check_hit_trophies(numbers, g_battle->app->hit_counter->hit_count, target);
            }
        }

        g_battle->app->result_actor = (BattleData_18_118*)attacker;
    }

    if (power != 0 || damage != 0)
    {
        result |= 1;
    }

    if (mp_damage != 0)
    {
        result |= 2;
    }

    if (!absorbed)
    {
        apply_damage(target, damage, mp_damage, result, &push, critical, (Battle29E210Object2*)hit, 1, (u8)1);
    }

    target->unk543_bits.is_countered = 0;
    attacker->func_slot30((void*)hit);

    if (mark_defeated(attacker, target) && attacker->is_player_controlled() != 0)
    {
        func_00112400(D_1B65F8, 12, 0, 0, 0x7F, 0x40, 0);
    }

    if (read_character_flags(target->record) & CHARACTER_STATUS_DOWN)
    {
        set_character_fury(attacker->record, attacker->defeat_fury_bonus + (30.0f + character_fury(attacker->record)));
    }

    if (battle_get_side(attacker, 0) == 0)
    {
        wear_equipment((Battle2ABE30Object5*)attacker, 0);
    }
    else if (battle_get_side(target, 0) == 0)
    {
        wear_equipment((Battle2ABE30Object5*)target, 1);
        s32 flags = target->factor_flags3;
        s32 flags2 = target->factor_flags4;
        bool sent = false;

        if (flags & 0x1000)
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0x78, 0, 0);
        }

        if (!sent && (flags & 0x2000))
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0x251, 0, 0);
        }

        if (!sent && (flags & 0x4000))
        {
            try_break_factor_item((Battle2AC310Object6*)target, 0x79, 0, 0);
        }

        sent = false;

        if (flags & 0x80000000)
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0x87, 0, 0);
        }

        if (!sent && (flags2 & 1))
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0x88, 0, 0);
        }

        if (!sent && (flags2 & 2))
        {
            try_break_factor_item((Battle2AC310Object6*)target, 0x89, 0, 0);
        }

        sent = false;

        if (flags & 0x80000)
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0xC2, 0, 0);
        }

        if (!sent && (flags & 0x100000))
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0xC3, 0, 0);
        }

        if (!sent && (flags & 0x200000))
        {
            try_break_factor_item((Battle2AC310Object6*)target, 0xC4, 0, 0);
        }

        sent = false;

        if (flags & 0x2000000)
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0xC8, 0, 0);
        }

        if (!sent && (flags & 0x4000000))
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0xC9, 0, 0);
        }

        if (!sent && (flags & 0x8000000))
        {
            try_break_factor_item((Battle2AC310Object6*)target, 0xCA, 0, 0);
        }

        sent = false;

        if (flags & 0x10000000)
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0xCB, 0, 0);
        }

        if (!sent && (flags & 0x20000000))
        {
            sent = try_break_factor_item((Battle2AC310Object6*)target, 0xCC, 0, 0);
        }

        if (!sent && (flags & 0x40000000))
        {
            try_break_factor_item((Battle2AC310Object6*)target, 0xCD, 0, 0);
        }
    }
}

/** @brief A plain actor does not record the damage it takes. */
void BattleActor::record_damage_taken(void*, s32, s32, s32, s32, s32)
{
}

/**
 * @brief Enemies do not record the damage they deal.
 * @param self Attacker.
 */
void func_00298740(BattleEnemyActor* self)
{
}

/**
 * @brief Enemies have no slots for a long button press.
 * @param self Enemy to read.
 * @return Always 0.
 */
s32 func_00298750(BattleEnemyActor* self)
{
    return 0;
}

/** Slots of the effect that shows an ability at a point. */
class Battle298760Effect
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

    virtual s32 func_slot68(const void* value0, s32 value1);
};

/** Slots of the object shown for a missed hit. */
class Battle298760Miss
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
};

/** Settings of the skill a hit comes from. */
struct Battle298760Skill
{
    s32 element;
    s32 effects[2];
    u8 chances[2];
    u8 unk0e;
    u8 down_chance;
    u8 unk10;
    u8 critical_chance;
    u8 hit_chance;
    u8 unk13;
    u8 unk14[0x6];
    u16 hp_rate;
    s16 forward;
    s16 up;
    u8 unk20[0x32];
    u16 unk52;
    u8 unk54[0x12];
    u16 mp_rate;
    u8 silent;
    u8 shake;
    u8 unk6a;
    u8 unk6b;

    /**
     * @brief Get the chance of one of the effects.
     * @param index Effect.
     * @return Chance out of 255, or zero outside the array.
     */
    s32 get_chance(s32 index) const
    {
    if (index < 0 || index >= 2)
    {
        return 0;
    }

    return chances[index];
    }

    /**
     * @brief Get the bits of one of the effects.
     * @param index Effect.
     * @return Bits, or zero outside the array.
     */
    s32 get_effects(s32 index) const
    {
    if (index < 0 || index >= 2)
    {
        return 0;
    }

    return effects[index];
    }
};

/** Hit that repeats a moment later. */
struct Battle298760Echo
{
    BattleActor* target;
    s32 damage;
    s32 mp_damage;
    s32 sound;
    float delay;
};

/**
 * @brief Play the sound of a hit at a varied pitch.
 * @param target Character that was hit.
 * @param sound Sound.
 */
static inline void play_varied_sound(BattleActor* target, s32 sound)
{
    s32 emitter = (s32)target->sound_emitter;
    resident_sound_play_at(g_sound, sound, (ResidentSoundEmitter*)emitter, 0, 0, 0x7F, (s32)random_from(-1500.0f, 500.0f));
}

/**
 * @brief Compute the rate of a skill with its details.
 * @param self Actor.
 * @param code Skill.
 * @param rate Rate, 1024 for one.
 * @return Whether there is one.
 */
static inline s32 find_skill_rate(BattleActor* self, s32 code, s32* rate)
{
    LibCharacterRecord* record = self->record;
    return func_004095C0(code, (void*)record, (void*)self->get_equipment(), 0, 0, 0, 0, (void*)rate, 0, 0, 0);
}

/**
 * @brief Drop the damage of a hit a character is protected from.
 * @param damage Damage.
 * @param chance Chance of the protection out of 255.
 */
static inline void protect(s32& damage, s32 chance)
{
    if (chance > 0 && func_0010CAA0(0xFF) < chance)
    {
        damage = 0;
    }
}

/**
 * @brief Draw whether a random value out of 255 is above a resistance.
 * @param resistance Resistance.
 * @param bonus Added to the resistance.
 * @return Whether it is.
 */
static inline bool is_draw_above(u8 resistance, s32 bonus)
{
    return func_0010CAA0(0xFF) > resistance + bonus;
}

/**
 * @brief Show the name of an ability that takes effect, with a sound for the player's characters.
 * @param self Actor with the ability.
 * @param ability Ability.
 */
static inline void announce_ability(BattleActor* self, s32 ability)
{
    self->add_ability_use(ability);

    if (self->is_player_controlled() != 0)
    {
        func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
    }
}

/**
 * @brief Draw a random value between two limits from the inline sequence.
 * @param low Lower limit.
 * @param high Upper limit.
 * @return Random value.
 */
static inline float battle_random_between(float low, float high)
{
    return low + battle_random_below(ee_abs(high - low));
}

/**
 * @brief Whether an actor is the one the player controls.
 * @param actor Actor.
 * @return Whether it is.
 */
static inline bool is_leader(const BattleActor* actor)
{
    u8 index = actor->battle_slot;
    return g_battle->status->controlled_member == index;
}

/**
 * @brief Play a sound of a missed hit at a varied volume and pitch.
 * @param target Character that was missed.
 * @param sound Sound.
 */
static inline void play_miss_sound(BattleActor* target, s32 sound)
{
    s32 emitter = (s32)target->sound_emitter;
    resident_sound_play_at(g_sound, sound, (ResidentSoundEmitter*)emitter, 0, 0, (s32)battle_random_between(96.0f, 127.0f),
                           (s32)battle_random_between(-700.0f, 500.0f));
}

/**
 * @brief Find the side a missed hit is shown for.
 * @param self Attacking character.
 * @param target Character that was missed.
 * @return One or two, or zero for none.
 */
static inline s32 missed_side(const BattleActor* self, const BattleActor* target)
{
    s32 side = 0;

    if (!g_battle->unk2c_bits.is_versus)
    {
        u8 leader = g_battle->status->controlled_member;

        if (self->battle_slot == leader || leader == target->battle_slot)
        {
            side = 1;
        }
    }
    else if (self->controller == 0 || target->controller == 0)
    {
        side = 1;
    }
    else if (self->controller == 1 || target->controller == 1)
    {
        side = 2;
    }

    return side;
}

/**
 * @brief Shake the view.
 * @param view View.
 * @param x First component of the strength.
 * @param y Second component of the strength.
 * @param z Third component of the strength.
 * @param amount First amount of the shake.
 * @param amount2 Second amount of the shake.
 */
static inline void shake_view(void* view, float x, float y, float z, float amount, float amount2)
{
    FieldVec4A strength;
    const FieldVec4A* place = &strength;
    strength.x = x;
    strength.y = y;
    strength.z = z;
    strength.w = 1.0f;
    start_battle_camera_shake_at(view, (void*)place, (Battle249560Object*)0, amount, amount2);
}

/**
 * @brief Wake a sleeping character.
 * @param target Character that was hit.
 */
static inline void wake_up(BattleActor* target)
{
    if ((target->disable_flags & 1) && g_battle->status->phase < 7)
    {
        if ((character_status_flags(target->record) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04)) || is_out_of_battle((const BattleObjectB84*)target))
        {
            return;
        }

        play_emitter_sound(target->sound_emitter, 0x1B5, 0x7F, 0);
    }

    if (target->stun_effect != 0)
    {
        end_stun_effect(target->stun_effect);
        target->stun_effect = 0;
    }

    target->stun_timer = 0.0f;
    target->disable_flags &= ~1;
}

/**
 * @brief Remember a hit that repeats later.
 * @param self Attacking character.
 * @param target Character that was hit.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 * @param sound Sound.
 * @param delay Delay.
 */
static inline void push_echo(BattleActor* self, BattleActor* target, s32 damage, s32 mp_damage, s32 sound, float delay)
{
    s32 head = self->delayed_damage_head;

    if (((head + 1) & 0x1F) != self->delayed_damage_tail)
    {
        Battle298760Echo* echo = &((Battle298760Echo*)self->delayed_damage)[head];
        echo->target = target;
        echo->damage = damage;
        echo->mp_damage = mp_damage;
        echo->delay = delay;
        echo->sound = sound;
        head++;

        if (head >= 0x20)
        {
            head = 0;
        }

        self->delayed_damage_head = head;
    }
}

/**
 * @brief Set whether a character's next damage number is a counter.
 * @param actor Actor.
 * @param value New value.
 */
static inline void set_countered(BattleActor* actor, u8 value)
{
    actor->unk543_bits.is_countered = value;
}

/**
 * @brief Compute the rate of a skill an actor uses.
 * @param self Actor.
 * @param code Skill.
 * @param rate Rate, 1024 for one.
 * @return Whether there is one.
 */
static inline s32 get_skill_rate(BattleActor* self, s32 code, s32* rate)
{
    return find_skill_rate(self, code, rate);
}

/**
 * @brief Drop the damage a character is protected from.
 * @param target Character that was hit.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 */
static inline void protect_from_hit(const BattleActor* target, s32& damage, s32& mp_damage)
{
    if (damage > 0)
    {
        protect(damage, target->hp_damage_avoid_chance);
    }

    if (mp_damage > 0)
    {
        protect(mp_damage, target->mp_damage_avoid_chance);
    }
}

/**
 * @brief Draw whether a character resists the reaction to a hit.
 * @param target Character that was hit.
 * @param hit_chance Chance of the reaction.
 * @param bonus Added to the resistance.
 * @param kind Kind of reaction.
 * @param knock Kind that was resisted.
 * @param reaction Kind of reaction it shows.
 * @param resisted Whether it resisted.
 */
static inline void draw_reaction(const BattleActor* target, u32 hit_chance, s32 bonus, s32 kind, s32& knock, s32& reaction, bool& resisted)
{
    if (func_0010CE00() > hit_chance || is_draw_above(target->unk567[0], bonus))
    {
        knock = kind;
        resisted = true;
    }
    else
    {
        reaction = kind;
    }
}

/**
 * @brief Apply a hit of an attack to a character.
 *
 * Checks for a guard and a miss, draws the abilities that change the hit, and applies the damage, the status effects, the push
 * and the reaction. Hits of kind 0 go to apply_skill_hit.
 * @param self Attacking character.
 * @param target Character that was hit.
 * @param hit Point of the hit, or null.
 * @param kind Kind of attack, 0 for a skill with its own power entry.
 * @param index Attack, or the skill code for kind 0.
 * @param origin Point the push comes from, or null for the attacker's position.
 * @param power Power out of 256.
 * @param skill Only passed on for kind 0.
 * @param value2 Only passed on for kind 0.
 */
void battle_apply_attack_hit(BattleActor* self, BattleActor* target, const FieldVec4A* hit, s32 kind, s32 index, const FieldVec4A* origin, s32 power,
                             Battle298760Skill* skill, u8 unused)
{
    if (g_battle->status->phase == 4 && target != 0)
    {
        self->last_hp_damage = 0;
        self->last_mp_damage = 0;
        target->last_hp_damage = 0;
        target->last_mp_damage = 0;

        if (index <= -1 || index >= 200)
        {
            return;
        }

        if (kind <= -1 || kind >= 5)
        {
            return;
        }

        self->record_action_time(target, kind, index);

        if (battle_actor_is_down(self) || is_out_of_battle((const BattleObjectB84*)self) || is_out_of_battle((const BattleObjectB84*)target))
        {
            return;
        }

        if (kind == 0)
        {
            apply_skill_hit(self, target, hit, index, (const FieldVec4A*)((const void*)origin), power, (s32)((void*)skill), unused);
            return;
        }

        target->battle_time = 0.0f;

        if (target->unk545_bits.ignores_invincibility || battle_actor_is_down(target))
        {
            return;
        }

        skill = 0;
        s32 level = 0;
        bool heavy = false;
        u8 flashes = false;
        bool blocked = false;

        if (power > 0x1000)
        {
            power = 0x1000;
        }

        bool counter = false;

        if (kind == 1)
        {
            skill = (Battle298760Skill*)self->action_data[index];

            if ((index >= 6 && index <= 11) || skill->unk6a != 0)
            {
                heavy = true;
                flashes = heavy;
            }

            if (self->get_equipment() != 0 && (index == 0xD || index == 0xC))
            {
                counter = true;

                if (self->get_chain_bonus() > 0x10)
                {
                    power += (self->get_chain_bonus() - 0x10) * 16;
                }

                if (self->func_slot7C() != 0)
                {
                    heavy = true;
                    flashes = heavy;
                    s32 code = index == 0xD ? 0x82 : 0x81;
                    s32 rate;

                    if (get_skill_rate(self, code, &rate) != 0)
                    {
                        power = power * rate / 1024;
                    }
                }
            }
            else
            {
                self->reset_chain();
            }
        }
        else if (kind == 2 && self->get_equipment() != 0)
        {
            s32 code = index;
            index = func_0040AE00(self->record->character_id, index);

            if (index == -1)
            {
                return;
            }

            index -= 8;
            origin = 0;
            skill = (Battle298760Skill*)self->action_data[index];
            self->attack_hit_sound = skill->unk52;
            s32 mastery = self->get_ability_level(code);

            if (mastery < 0)
            {
                mastery = -mastery;
            }

            level = mastery;

            if (self->func_slot7C() != 0)
            {
                heavy = true;
                flashes = heavy;
                s32 rate;

                if (get_skill_rate(self, code, &rate) != 0)
                {
                    power = power * rate / 1024;
                }
            }

            if (code == 0x42 || code == 0x45 || code == 0x50 || code == 0x5C || code == 0x56 || code == 0x32)
            {
                blocked = true;
            }
        }

        if ((character_status_flags(target->record) & (CHARACTER_STATUS_02 | CHARACTER_STATUS_04 | CHARACTER_STATUS_20)) || (target->disable_flags & 0x1F))
        {
            heavy = true;
        }

        s32 element = 0;

        if (skill != 0)
        {
            element |= skill->element;
        }

        element |= self->attack_elements;

        if (self->get_equipment() != 0)
        {
            element |= ((LibCharacterEquipment*)self->get_equipment())->attack_element_mask;
        }

        if (power > 0x1000)
        {
            power = 0x1000;
        }

        bool knocks_down = false;
        bool critical = false;
        u8 silent = false;

        if (power > 0x1000)
        {
            power = 0x1000;
        }

        s32 hp_rate;
        s32 mp_rate;
        s32 critical_chance;
        s32 hit_chance;
        s32 down_chance;
        s32 sound;
        float recovery;
        float shake;
        s32 extra;

        if (skill != 0)
        {
            hp_rate = power * skill->hp_rate / 1024;
            mp_rate = power * skill->mp_rate / 1024;
            down_chance = skill->down_chance;
            critical_chance = skill->critical_chance;
            hit_chance = skill->hit_chance;
            sound = self->attack_hit_sound;
            recovery = (s32)skill->unk13;
            silent = skill->silent;
            critical_chance *= 129;
            hit_chance *= 129;
            shake = skill->shake;
            extra = skill->unk6b;
        }
        else
        {
            hit_chance = 0x7FFF;
            hp_rate = 0x400;
            sound = -1;
            mp_rate = 0;
            shake = 0.0f;
            down_chance = 0;
            recovery = 15.0f;
            critical_chance = 0x400;
            extra = 0;
        }

        if (self->unk543_bits.overrides_silent_hit)
        {
            silent = self->unk543_bits.silent_hit;
        }

        if (is_actor_invincible(target) != 0 && !target->unk546_bits.ignores_invincibility)
        {
            if (battle_get_side(target, 0) == 0)
            {
                wear_protective_accessories((BattlePlayerActor*)target, 1, 0);
            }

            return;
        }

        if (self->unk541_bits.ignores_gravity)
        {
            sound = self->hit_sound;
        }

        if (self->critical_bonus + character_critical_rate(self->record) > func_0010CAA0(0x240))
        {
            critical = true;
        }

        if (!blocked && (self->get_chain_flags() & 1))
        {
            announce_ability(self, 0x85);
            Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
            // TODO: The second pointer is a guess, it only changes the stack layout
            Battle298760Effect* shown = effect;

            if (effect != 0)
            {
                FieldVec4A point;

                if (hit != 0)
                {
                    point = *hit;
                }
                else
                {
                    point = target->position;
                    float height = target->height;
                    point.y -= 0.5f * height;
                }

                if (effect->func_slot68(&point, 0x29) == 0 && shown != 0)
                {
                    effect->func_slot08(1);
                }
            }

            critical = true;
        }

        if (self->unk542_bits.silent_hit)
        {
            down_chance = self->unk5c8;
        }

        if (func_0010CAA0(0xFF) < down_chance)
        {
            knocks_down = true;
        }

        u8 hits = does_attack_land(self, (Battle2952E0Object4*)target, (Battle2952E0Object5*)((const void*)origin));
        s32 damage = 0;
        s32 mp_damage = 0;
        s32 result = 0;

        if (hp_rate != 0)
        {
            result |= 1;
        }

        if (mp_rate != 0)
        {
            result |= 2;
        }

        if (g_battle->unk2c_bits.is_versus)
        {
            if ((u16)(u32)func_0010CF80() < 0x709)
            {
                critical = true;
            }

            if ((u16)(u32)func_0010CF80() < 0x515)
            {
                hits = false;
            }

            critical_chance += 0xB54;
        }

        if (hits)
        {
            if (critical)
            {
                hp_rate = hp_rate * 4 / 3;
                mp_rate = mp_rate * 4 / 3;
            }

            if (!blocked && (self->get_chain_flags() & 0x20))
            {
                announce_ability(self, 0x8A);
                Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                Battle298760Effect* shown = effect;

                if (effect != 0 && effect->func_slot68(hit, 0x25) == 0 && shown != 0)
                {
                    effect->func_slot08(1);
                }

                s32 bonus = ABS(self->get_ability_level(0x8A)) * 2 + 0x1E;
                hp_rate += 0x1A;
                hp_rate += hp_rate * bonus / 64;
            }

            if (!blocked && (self->get_chain_flags() & 0x40))
            {
                announce_ability(self, 0x8B);
                Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                Battle298760Effect* shown = effect;

                if (effect != 0 && effect->func_slot68(hit, 0x27) == 0 && shown != 0)
                {
                    effect->func_slot08(1);
                }

                s32 bonus = ABS(self->get_ability_level(0x8B)) * 2 + 0x1E;
                mp_rate += 0x1A;
                mp_rate += mp_rate * bonus / 64;
            }

            if (!blocked && (self->get_chain_flags() & 0x200))
            {
                announce_ability(self, 0x8E);
                Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                Battle298760Effect* shown = effect;

                if (effect != 0 && effect->func_slot68(hit, 0x33) == 0 && shown != 0)
                {
                    effect->func_slot08(1);
                }

                s32 bonus = ABS(self->get_ability_level(0x8E)) * 2 + 0x11;
                hp_rate += 0x1A;
                mp_rate += 0x1A;
                hp_rate += hp_rate * bonus / 64;
                mp_rate += mp_rate * bonus / 64;
            }

            if (self->func_slotC0() != 0 && self->is_ability_active() != 0)
            {
                s32 second = self->get_active_ability();

                if (second == 0x1E || second == 0x21 || second == 0x22 || second == 0x25)
                {
                    Battle298760Skill* second_skill = (Battle298760Skill*)self->action_data[second - 12];

                    if (second_skill != 0)
                    {
                        hp_rate = hp_rate * second_skill->hp_rate / 1024;
                        mp_rate += 0x100;
                        mp_rate = mp_rate * second_skill->mp_rate / 1024;
                        element |= second_skill->element;
                    }

                    if (self->func_slot7C() != 0)
                    {
                        s32 rate;

                        if (get_skill_rate(self, second, &rate) != 0)
                        {
                            hp_rate = hp_rate * rate / 1024;
                            mp_rate = mp_rate * rate / 1024;
                        }
                    }

                    s32 mastery = self->get_ability_level(second);

                    if (mastery < 0)
                    {
                        mastery = -mastery;
                    }

                    level = mastery;
                }
            }

            self->unk543_bits.slows_in_air = 1;

            if (battle_get_side(self, 0) == 0 && (target->disable_flags & 1))
            {
                play_emitter_sound(target->sound_emitter, 0x181, 0x7F, 0);
                s32 sides = flashing_sides(self, target);

                if (sides != 0)
                {
                    BattleStatus* state = g_battle->status;
                    state->hit_stop_time = 8.0f;
                    g_battle->status->requested_pause_flags |= 0x10;
                    shake_view(g_battle->app->camera, 10.0f, 17.5f, 10.0f, 15.0f, 0.8f);

                    if (sides < 3)
                    {
                        start_pad_motor_fade(g_battle->pads, (sides - 1), 1, 0xFF, 0, 30);
                        start_pad_motor_fade(g_battle->pads, (sides - 1), 0, 0xFF, 0, 7);
                    }
                    else
                    {
                        for (s32 i = 0; i < 2; i++)
                        {
                            start_pad_motor_fade(g_battle->pads, i, 1, 0xFF, 0, 30);
                            start_pad_motor_fade(g_battle->pads, i, 0, 0xFF, 0, 7);
                        }
                    }
                }

                hp_rate *= 2;
                mp_rate *= 2;
            }

            calculate_damage(self, target, (Battle29D5B0Object6*)&damage, (Battle29D5B0Object7*)&mp_damage, hp_rate, mp_rate, 1, 0);

            if (kind == 1 && index >= 0x12)
            {
                s32 guards = target->factor_flags2;
                s32 guards2 = target->factor_flags3;

                if (self->enemy_kind == 1)
                {
                    if ((guards & 0x8000000) && (u16)(u32)func_0010CF80() < 0x8000)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                    else if ((guards & 0x4000000) && (u16)(u32)func_0010CF80() < 0x4CCC)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                }
                else if (self->enemy_kind == 2)
                {
                    if ((guards & 0x20000000) && (u16)(u32)func_0010CF80() < 0x8000)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                    else if ((guards & 0x10000000) && (u16)(u32)func_0010CF80() < 0x4CCC)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                }
                else if (self->enemy_kind == 3)
                {
                    if ((guards & 0x80000000) && (u16)(u32)func_0010CF80() < 0x8000)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                    else if ((guards & 0x40000000) && (u16)(u32)func_0010CF80() < 0x4CCC)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                }
                else if (self->enemy_kind == 4)
                {
                    if ((guards2 & 2) && (u16)(u32)func_0010CF80() < 0x8000)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                    else if ((guards2 & 1) && (u16)(u32)func_0010CF80() < 0x4CCC)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                }
                else if (self->enemy_kind == 5)
                {
                    if ((guards2 & 8) && (u16)(u32)func_0010CF80() < 0x8000)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                    else if ((guards2 & 4) && (u16)(u32)func_0010CF80() < 0x4CCC)
                    {
                        damage = 0;
                        mp_damage = 0;
                    }
                }
            }

            bool absorbed = false;
            bool defeated = false;

            if (damage > 0)
            {
                damage += damage * level / 20;

                if (self->get_tactical_skill_state(3) != 0)
                {
                    damage = damage * 13 / 10;
                }

                s32 chance = self->get_ability_level(0x96);

                if (chance != 0 && damage > 0 && ((u32)func_0010CF80() & 0xFF) < chance * 10)
                {
                    if (func_0010CAA0(character_max_hp(self->record)) < character_hp(self->record))
                    {
                        announce_ability(self, 0x96);
                        Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                        Battle298760Effect* shown = effect;

                        if (effect != 0)
                        {
                            FieldVec4A point = self->position;
                            float height = self->height;
                            point.y -= 0.5f * height;

                            if (effect->func_slot68(&point, 0x2B) == 0 && shown != 0)
                            {
                                effect->func_slot08(1);
                            }
                        }

                        damage = damage * 15 / 10;
                    }
                }
            }

            if (mp_damage > 0)
            {
                mp_damage += mp_damage * level / 20;
                s32 chance = self->get_ability_level(0x97);

                if (chance != 0 && mp_damage > 0 && ((u32)func_0010CF80() & 0xFF) < chance * 10)
                {
                    if (func_0010CAA0(character_max_mp(self->record)) < character_mp(self->record))
                    {
                        announce_ability(self, 0x97);
                        Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                        Battle298760Effect* shown = effect;

                        if (effect != 0)
                        {
                            FieldVec4A point = self->position;
                            float height = self->height;
                            point.y -= 0.5f * height;

                            if (effect->func_slot68(&point, 0x2D) == 0 && shown != 0)
                            {
                                effect->func_slot08(1);
                            }
                        }

                        mp_damage = mp_damage * 12 / 10;
                    }
                }
            }

            if (damage > 0 || mp_damage > 0)
            {
                float rate = get_element_damage_rate(self, (Battle28FD00Object*)target, element);

                if (rate == 10.0f)
                {
                    absorbed = true;
                }
                else
                {
                    damage *= rate;
                    mp_damage *= rate;
                }

                s32 ward = target->factor_flags3;
                s32 ward2 = target->factor_flags4;

                if (ward & 0x1800000)
                {
                    damage = damage / 10;
                    mp_damage = mp_damage / 10;
                }
                else if (ward & 0x400000)
                {
                    damage = damage / 5;
                    mp_damage = mp_damage / 5;
                }
                else if ((ward & 0x80000000) || (ward2 & 3))
                {
                    damage = damage * 4 / 5;
                    mp_damage = mp_damage * 4 / 5;
                }
            }

            limit_damage(damage, mp_damage, 0xF4, 0x32D);

            if ((self->factor_flags & 0x100) &&
                (target->record->character_id == 0x26 || target->record->character_id == 0x116 || target->record->character_id == 0x117 ||
                 target->record->character_id == 0x118 || target->record->character_id == 0x119 || target->record->character_id == 0x241))
            {
                if (!is_status_immune((const BattleObjectB84*)self) && (u16)(u32)func_0010CF80() < 0x4A38)
                {
                    try_instant_defeat(target, 1, 1.0f);
                    defeated = true;
                }
            }

            u8 guarded = false;

            if (answer_hit_with_aura((Battle29DC00Object6*)target, (Battle29DC00Object7*)hit, self, damage, mp_damage, heavy) != 0)
            {
                critical = false;
                guarded = true;
            }

            if (battle_get_side(target, 0) == 0)
            {
                BattleTrophies* numbers = g_battle->status->trophies;

                if (numbers != 0)
                {
                    count_guard(numbers, (bool)guarded, self);
                }
            }

            bool reacts = true;
            s32 reaction;
            wake_up(target);

            if (character_status_flags(target->record) & CHARACTER_STATUS_20)
            {
                bool freezes = false;

                if (self->factor_flags & 0x8000000)
                {
                    freezes = true;
                }

                if (skill != 0)
                {
                    for (s32 i = 0; i < 2; i++)
                    {
                        if (skill->get_effects(i) & 0x20)
                        {
                            freezes = true;
                        }
                    }
                }

                if (!silent && !freezes && !(element & 4) && !(element & 2))
                {
                    end_freeze((Battle293880Object3*)target, 1, 0);
                    bool shatters = true;

                    if (g_battle->unk2c_bits.bit6)
                    {
                        if ((u8)(u32)func_0010CF80() < 0x8C)
                        {
                            shatters = false;
                        }
                    }

                    if (!absorbed && !is_status_immune((const BattleObjectB84*)target) && is_actor_invincible(target) == 0 &&
                        !(target->factor_flags & 0x100000) && shatters)
                    {
                        try_instant_defeat(target, 1, 1.0f);

                        if (try_survive_defeat(target) == 0)
                        {
                            defeated = true;
                        }

                        if (self->is_enemy == 0)
                        {
                            BattleTrophies* numbers = g_battle->status->trophies;

                            if (numbers != 0)
                            {
                                check_damage_trophies((BattleTrophies*)(Battle234610Object4*)numbers, 99999999, 0, kind, index,
                                                      (BattleActor*)(Battle234610Object5*)self, (BattleActor*)(Battle234610Object6*)target,
                                                      (FieldVec4A*)(s32)&target->position, ((target->unk543_bits.is_countered & 0xFF) != 0));
                            }
                        }
                    }
                }

                if (!battle_actor_is_down(target) && ((element & 4) || (u16)(u32)func_0010CF80() < 0x2000))
                {
                    end_freeze((Battle293880Object3*)target, 0, 0);
                }
            }

            if ((u16)(u32)func_0010CF80() < 0x2EE0)
            {
                cure_confusion(target, 0);
            }

            if (guarded)
            {
                damage = 0;
                mp_damage = 0;
                reacts = false;

                if (!silent)
                {
                    self->attack_recovery_timer = recovery;
                }
            }
            else
            {
                if (absorbed && try_instant_defeat(target, 0, 1.0f) != 0)
                {
                    if (self->is_enemy == 0)
                    {
                        BattleTrophies* numbers = g_battle->status->trophies;

                        if (numbers != 0)
                        {
                            check_damage_trophies((BattleTrophies*)(Battle234610Object4*)numbers, 99999999, 0, kind, index,
                                                  (BattleActor*)(Battle234610Object5*)self, (BattleActor*)(Battle234610Object6*)target,
                                                  (FieldVec4A*)(s32)&target->position, ((target->unk543_bits.is_countered & 0xFF) != 0));
                        }
                    }

                    if (try_survive_defeat(target) == 0)
                    {
                        defeated = true;
                    }
                }

                if ((damage > 0 || mp_damage > 0) && !defeated)
                {
                    s32 absorption = target->factor_flags3;

                    for (s32 i = 0; i < 4; i++)
                    {
                        bool heals = false;
                        bool restores = false;

                        if (element & D_3DCE10[i])
                        {
                            if (absorption & D_3DCE20[i].hp)
                            {
                                heals = true;
                            }

                            if (absorption & D_3DCE20[i].mp)
                            {
                                restores = true;
                            }
                        }

                        s32 amount = damage;

                        if (heals && amount > 0)
                        {
                            damage = amount / 20;

                            if (damage <= 0)
                            {
                                damage = 1;
                            }

                            damage = -damage;
                        }

                        if (restores && (mp_damage > 0 || amount > 0))
                        {
                            s32 mp = 0;
                            s32 converted = 0;

                            if (mp_damage > 0)
                            {
                                mp = mp_damage / 10;

                                if (mp <= 0)
                                {
                                    mp = 1;
                                }
                            }
                            else
                            {
                                converted = amount / 100;

                                if (amount > 0 && converted <= 0)
                                {
                                    converted = 1;
                                }
                            }

                            if (converted < mp && !heals)
                            {
                                mp_damage = -mp;
                            }
                            else if (heals)
                            {
                                mp_damage = converted;
                            }
                            else
                            {
                                mp_damage = -converted;
                            }
                        }
                    }

                    if (!is_status_immune((const BattleObjectB84*)target))
                    {
                        if (skill != 0)
                        {
                            for (s32 i = 0; i < 2; i++)
                            {
                                if (func_0010CAA0(0xFF) < skill->get_chance(i))
                                {
                                    s32 effects = skill->get_effects(i);

                                    if ((effects & 1) && try_instant_defeat(target, 0, 1.0f) != 0)
                                    {
                                        if (self->is_enemy == 0)
                                        {
                                            BattleTrophies* numbers = g_battle->status->trophies;

                                            if (numbers != 0)
                                            {
                                                check_damage_trophies((BattleTrophies*)(Battle234610Object4*)numbers, 99999999, 0, kind, index,
                                                                      (BattleActor*)(Battle234610Object5*)self, (BattleActor*)(Battle234610Object6*)target,
                                                                      (FieldVec4A*)(s32)&target->position, ((target->unk543_bits.is_countered & 0xFF) != 0));
                                            }
                                        }

                                        if (try_survive_defeat(target) == 0)
                                        {
                                            defeated = true;
                                        }
                                    }

                                    if (effects & 2)
                                    {
                                        paralyze_actor((Battle294670Object2*)target, 0);
                                    }

                                    if (effects & 4)
                                    {
                                        petrify_actor((Battle293600Object2*)target, 0);
                                    }

                                    if (effects & 8)
                                    {
                                        poison_actor((Battle292EA0Object2*)target, 0);
                                    }

                                    if (effects & 0x10)
                                    {
                                        confuse_actor((Battle294160Object2*)target);
                                    }

                                    if (effects & 0x20)
                                    {
                                        freeze_actor((Battle293B60Object4*)target, 0);
                                    }

                                    if (effects & 0x40)
                                    {
                                        silence_actor(target, 0, 1.0f);
                                    }

                                    if (effects & 0x80000000)
                                    {
                                        if (!g_battle->unk2c_bits.is_versus || ((u32)func_0010CF80() & 0xFF) < 0x41)
                                        {
                                            play_emitter_sound(target->sound_emitter, 0x1C1, 0x7F, 0x1FB8);
                                            battle_actor_use_fury(target, 50.0f);
                                        }
                                    }
                                }
                            }
                        }

                        s32 gifts = self->factor_flags;

                        if (gifts & 0x800000)
                        {
                            poison_actor((Battle292EA0Object2*)target, 0);
                        }

                        if (gifts & 0x1000000)
                        {
                            paralyze_actor((Battle294670Object2*)target, 0);
                        }

                        if (gifts & 0x2000000)
                        {
                            petrify_actor((Battle293600Object2*)target, 0);
                        }

                        if (gifts & 0x4000000)
                        {
                            confuse_actor((Battle294160Object2*)target);
                        }

                        if (gifts & 0x8000000)
                        {
                            freeze_actor((Battle293B60Object4*)target, 0);
                        }

                        if (gifts & 0x10000000)
                        {
                            silence_actor(target, 0, 1.0f);
                        }
                    }
                }
            }

            s32 knock = 0;

            if (damage > 0 || mp_damage > 0)
            {
                protect_from_hit(target, damage, mp_damage);

                if (kind == 1 && self->echo_count > 0 && !counter)
                {
                    for (s32 i = 0; i < self->echo_count; i++)
                    {
                        s32 echo_damage;
                        s32 echo_mp_damage;
                        float delay;

                        if (i == 0)
                        {
                            echo_damage = damage / 2;
                            echo_mp_damage = mp_damage / 2;
                            delay = 0.8f * shake;
                        }
                        else if (i == 1)
                        {
                            echo_damage = damage / 4;
                            echo_mp_damage = mp_damage / 4;
                            delay = 0.5f * shake;
                        }
                        else
                        {
                            echo_damage = damage / 8;
                            echo_mp_damage = mp_damage / 8;
                            delay = 0.1f * shake;
                        }

                        push_echo(self, target, echo_damage, echo_mp_damage, sound, delay);
                    }
                }

                if (!blocked && (self->get_chain_flags() & 4))
                {
                    announce_ability(self, 0x87);
                    Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                    Battle298760Effect* shown = effect;

                    if (effect != 0 && effect->func_slot68(hit, 0x39) == 0 && shown != 0)
                    {
                        effect->func_slot08(1);
                    }

                    if (target->hesitation_timer <= 1800.0f)
                    {
                        target->hesitation_timer = 1800.0f;
                    }
                }

                if (!blocked && (self->get_chain_flags() & 8))
                {
                    announce_ability(self, 0x88);
                    Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                    Battle298760Effect* shown = effect;

                    if (effect != 0 && effect->func_slot68(hit, 0x35) == 0 && shown != 0)
                    {
                        effect->func_slot08(1);
                    }

                    battle_actor_use_fury(target, 50.0f);
                }

                if (self->record->stat_limit_type == 0)
                {
                    s32 type;

                    if (kind == 1)
                    {
                        if (flashes)
                        {
                            type = 1;
                        }
                        else
                        {
                            type = 0;
                        }
                    }
                    else if (kind == 2)
                    {
                        type = 3;
                    }

                    fill_bonus_gauge(self, 4, type);
                }

                if (self->fury_recovery_delay < 15.0f && !silent)
                {
                    self->fury_recovery_delay = 15.0f;
                }

                bool resisted = false;

                if (knocks_down)
                {
                    draw_reaction(target, hit_chance, 0x1E, 1, knock, reaction, resisted);
                }
                else
                {
                    draw_reaction(target, hit_chance, 0, 2, knock, reaction, resisted);
                }

                if (resisted)
                {
                    reaction = 0;
                }

                if (target->get_ability_level(0x8F) != 0 && damage <= character_hp(target->record) / 15)
                {
                    announce_ability(target, 0x8F);
                    reaction = 0;
                }
            }
            else if (guarded)
            {
                reaction = 3;
            }
            else
            {
                reaction = 0;
            }

            if ((!guarded || heavy) && sound > 0 && sound < 0x269)
            {
                play_varied_sound(target, sound);
            }

            if ((damage > 0 || mp_damage > 0) && reaction != 3)
            {
                play_damage_voice(target, damage);
            }

            limit_damage(damage, mp_damage, 0x228, 0x67);

            if (!counter && target != 0 && target->record != 0)
            {
                start_added_attack(self, target, (s32)((const void*)hit), kind, index, damage, mp_damage);
            }

            self->record_damage_dealt(target, kind, index, damage, mp_damage, guarded);
            target->record_damage_taken(self, (s32)skill, element, damage, mp_damage, kind);

            if (self->is_enemy == 0)
            {
                BattleTrophies* numbers = g_battle->status->trophies;

                if (numbers != 0)
                {
                    check_damage_trophies((BattleTrophies*)(Battle234610Object4*)numbers, damage, mp_damage, kind, index,
                                          (BattleActor*)(Battle234610Object5*)self, (BattleActor*)(Battle234610Object6*)target,
                                          (FieldVec4A*)(s32)&target->position, ((target->unk543_bits.is_countered & 0xFF) != 0));
                }
            }

            FieldVec4A push = target->position;
            float forward;
            float up;

            if (self->unk541_bits.touches_ground)
            {
                forward = self->knockback_forward;
                up = self->knockback_up;
            }
            else if (skill != 0)
            {
                forward = skill->forward;
                up = skill->up;
            }
            else
            {
                forward = 6.0f;
                up = 2.5f;
            }

            LibCharacterRecord* record = self->record;
            LibCharacterRecord* target_record = target->record;
            s32 strength = self->unk542_bits.ignores_invincibility ? (s32)self->knockback_power : character_knockback_power(record);
            s32 resistance = self->unk542_bits.overrides_silent_hit ? (s32)self->knockback_resistance : character_knockback_resistance(target_record);
            float scale = knockback_scale(strength, resistance);
            scale *= 0.5f;
            forward *= scale;
            up *= 0.85f * scale;

            if (origin != 0)
            {
                subtract_position(push, origin);
            }
            else
            {
                subtract_position(push, &self->position);
            }

            func_004CF5E0(&push);
            FieldVec4A heading;
            func_004CC2D0(func_00142148(push.z, push.x), &heading);
            push.x = forward * heading.z;
            push.y = -up;
            push.z = forward * heading.w;
            push.w = 1.0f;

            if (guarded)
            {
                clear_vector((LibVector4*)&heading);
                heading.w = 1.0f;
            }
            else
            {
                heading = push;
            }

            if (damage > 0 || mp_damage > 0)
            {
                if (knock != 0 && target->state == 6 && target->knockback_kind == 1)
                {
                    reaction = knock;
                }

                if (self->record->stat_limit_type == 0)
                {
                    if (reaction == 1 && push.y <= -15.0f)
                    {
                        add_combo_hits((Battle1FDF60Object*)g_battle->app->hit_counter, 1);
                    }
                    else
                    {
                        add_hits(g_battle->app->hit_counter, 1);
                    }

                    BattleTrophies* numbers = g_battle->status->trophies;

                    if (numbers != 0)
                    {
                        check_hit_trophies(numbers, g_battle->app->hit_counter->hit_count, target);
                    }
                }

                s32 sides = flashing_sides(self, target);

                if (reaction != 0 && sides != 0)
                {
                    bool flashed = false;

                    if (flashes)
                    {
                        if (sides < 3)
                        {
                            start_pad_motor_fade(g_battle->pads, (sides - 1), 1, 0xFA, 0, 15);
                        }
                        else
                        {
                            for (s32 i = 0; i < 2; i++)
                            {
                                start_pad_motor_fade(g_battle->pads, i, 1, 0xFA, 0, 15);
                            }
                        }

                        flashed = true;
                    }

                    if (!(shake <= 0.0f))
                    {
                        g_battle->status->hit_stop_time = shake;
                        g_battle->status->requested_pause_flags |= 0x10;

                        if (!(shake < 4.0f))
                        {
                            shake_view(g_battle->app->camera, 4.5f, 10.5f, 4.5f, 9.0f, 0.9f);

                            if (!flashed)
                            {
                                if (sides < 3)
                                {
                                    start_pad_motor_fade(g_battle->pads, (sides - 1), 1, 0xDC, 0, 9);
                                }
                                else
                                {
                                    for (s32 i = 0; i < 2; i++)
                                    {
                                        start_pad_motor_fade(g_battle->pads, i, 1, 0xDC, 0, 9);
                                    }
                                }
                            }
                        }
                    }
                }

                s32 healing = target->get_ability_level(0x99);

                if (damage > 0 && healing != 0)
                {
                    s32 rate;

                    if (healing >= 0)
                    {
                        rate = healing;
                    }
                    else
                    {
                        rate = -healing;
                    }

                    if (((u32)func_0010CF80() & 0xFF) < rate * 2 + 10)
                    {
                        lose_hp(target, (-(character_max_hp(target->record) / 5)), 1, 0, 0);
                        announce_ability(target, 0x99);
                        Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                        Battle298760Effect* shown = effect;

                        if (effect != 0)
                        {
                            FieldVec4A point = target->position;
                            float height = target->height;
                            point.y -= 0.5f * height;

                            if (effect->func_slot68(&point, 0x37) == 0 && shown != 0)
                            {
                                effect->func_slot08(1);
                            }
                        }
                    }
                }

                s32 revenge = target->get_ability_level(0x9A);

                if (revenge != 0)
                {
                    s32 rate;

                    if (revenge >= 0)
                    {
                        rate = revenge;
                    }
                    else
                    {
                        rate = -revenge;
                    }

                    if (((u32)func_0010CF80() & 0xFF) < rate * 2 + 8)
                    {
                        announce_ability(target, 0x9A);
                        BattleCommonSkillEffect* effect = new (0) BattleCommonSkillEffect;

                        if (effect != 0 && start_common_skill_effect((Battle3BF4A0Object3*)effect, target) == 0)
                        {
                            delete effect;
                        }
                    }
                }
            }

            if (hp_rate != 0 || damage != 0)
            {
                result |= 1;
            }

            if (mp_rate != 0 || mp_damage != 0)
            {
                result |= 2;
            }

            if (!defeated)
            {
                if (reaction != 0)
                {
                    apply_damage(target, damage, mp_damage, result, &heading, reaction, (Battle29E210Object2*)((const void*)hit), 1, reacts);
                }
                else
                {
                    apply_damage(target, damage, mp_damage, result, (FieldVec4A*)0, reaction, (Battle29E210Object2*)((const void*)hit), 1, reacts);
                }
            }

            set_countered(target, 0);

            if (damage > 0 || mp_damage > 0)
            {
                g_battle->app->result_actor = (BattleData_18_118*)self;
            }

            self->func_slot30((void*)hit);

            if (extra >= 0x40)
            {
                self->func_slot34(extra, target, hit);
            }

            if (mark_defeated(self, target) && self->is_player_controlled() != 0)
            {
                func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
            }

            if (character_status_flags(target->record) & CHARACTER_STATUS_DOWN)
            {
                set_character_fury(self->record, self->defeat_fury_bonus + (30.0f + character_fury(self->record)));
            }

            if (!blocked && (damage > 0 || mp_damage > 0) && (self->get_chain_flags() & 0x10))
            {
                target->item_thief = self;
            }

            if (guarded && !silent)
            {
                battle_actor_set_state((Battle2A0720Object4*)((void*)self), 6);
                func_004CF5E0(&push);
                push.y = 0.0f;
                push.x *= -30.0f;
                push.z *= -30.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&push, 2, 1);
                play_damage_voice(self, 0);
            }

            if (critical)
            {
                if (func_0010CE00() <= critical_chance && (damage > 0 || mp_damage > 0))
                {
                    stun_actor((Battle294AA0Object3*)target, 0, 0);
                }

                play_emitter_sound(target->sound_emitter, 0x181, 0x7F, 0);
                s32 sides = flashing_sides(self, target);

                if (sides != 0)
                {
                    BattleStatus* state = g_battle->status;
                    state->hit_stop_time = 8.0f;
                    g_battle->status->requested_pause_flags |= 0x10;
                    shake_view(g_battle->app->camera, 10.0f, 17.5f, 10.0f, 15.0f, 0.8f);

                    if (sides < 3)
                    {
                        start_pad_motor_fade(g_battle->pads, (sides - 1), 1, 0xFF, 0, 30);
                        start_pad_motor_fade(g_battle->pads, (sides - 1), 0, 0xFF, 0, 7);
                    }
                    else
                    {
                        for (s32 i = 0; i < 2; i++)
                        {
                            start_pad_motor_fade(g_battle->pads, i, 1, 0xFF, 0, 30);
                            start_pad_motor_fade(g_battle->pads, i, 0, 0xFF, 0, 7);
                        }
                    }

                    if (is_leader(target))
                    {
                        clear_full_bonus_gauge((s32)self);
                    }
                }
            }
            else if (damage > 0 || mp_damage > 0)
            {
                if (!blocked && (self->get_chain_flags() & 2))
                {
                    announce_ability(self, 0x86);
                    Battle298760Effect* effect = (Battle298760Effect*)new (0) BattleCommonModelEffect;
                    Battle298760Effect* shown = effect;

                    if (effect != 0 && effect->func_slot68(hit, 0x31) == 0 && shown != 0)
                    {
                        effect->func_slot08(1);
                    }

                    stun_actor((Battle294AA0Object3*)target, 0, 0);
                }
            }
        }
        else
        {
            play_miss_sound(target, 0x19F);
            play_miss_sound(target, 0x1A0);

            if (self->miss_effect_timer <= 0.0f)
            {
                void* memory = func_00100AC0((s32)0x70, (s32)0);

                if (memory != 0)
                {
                    memory = (void*)func_003AA510((Battle3AA510Object2*)memory, target, (s32)hit);
                }

                Battle298760Miss* miss = (Battle298760Miss*)memory;

                if (miss != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, miss, 1, 0);

                    if (slot >= 0)
                    {
                        miss->unk14 = 0;
                        miss->unk18 = slot;
                    }
                    else if (miss != 0)
                    {
                        miss->func_slot10();
                    }
                }

                self->miss_effect_timer = 40.0f;

                if (missed_side(self, target) != 0)
                {
                    if (g_battle->status->hit_stop_time < 6.0f)
                    {
                        g_battle->status->hit_stop_time = 6.0f;
                    }

                    g_battle->status->requested_pause_flags |= 0x10;
                }
            }

            calculate_damage(self, target, (Battle29D5B0Object6*)&damage, (Battle29D5B0Object7*)&mp_damage, hp_rate, mp_rate, 1, 0);
            start_counter_attack(target, (s32)((void*)self), damage, mp_damage);
            FieldVec4A push = target->position;
            float forward;
            float up;

            if (self->unk541_bits.touches_ground)
            {
                forward = self->knockback_forward;
                up = self->knockback_up;
            }
            else if (skill != 0)
            {
                forward = skill->forward;
                up = skill->up;
            }
            else
            {
                forward = 6.0f;
                up = 2.5f;
            }

            LibCharacterRecord* record = self->record;
            LibCharacterRecord* target_record = target->record;
            s32 strength = self->unk542_bits.ignores_invincibility ? (s32)self->knockback_power : character_knockback_power(record);
            s32 resistance = self->unk542_bits.overrides_silent_hit ? (s32)self->knockback_resistance : character_knockback_resistance(target_record);
            float scale = knockback_scale(strength, resistance);
            scale *= 0.25f;
            forward *= scale;
            up *= 0.85f * scale;

            if (origin != 0)
            {
                subtract_position(push, origin);
            }
            else
            {
                subtract_position(push, &self->position);
            }

            func_004CF5E0(&push);
            FieldVec4A heading;
            func_004CC2D0(func_00142148(push.z, push.x), &heading);
            push.x = forward * heading.z;
            push.y = -up;
            push.z = forward * heading.w;
            push.w = 1.0f;

            if (func_0010CE00() > hit_chance || is_draw_above(target->unk567[0], 0))
            {
                apply_damage(target, 0, 0, result, (FieldVec4A*)0, 0, (Battle29E210Object2*)((const void*)hit), 1, 0);
            }
            else
            {
                apply_damage(target, 0, 0, result, &push, 3, (Battle29E210Object2*)((const void*)hit), 1, 0);
            }

            set_countered(target, 0);
            g_battle->app->result_actor = (BattleData_18_118*)self;
            self->attack_recovery_timer = recovery;
        }

        if (battle_get_side(self, 0) == 0)
        {
            wear_equipment((Battle2ABE30Object5*)self, 0);
        }
        else if (battle_get_side(target, 0) == 0)
        {
            wear_protective_accessories((BattlePlayerActor*)target, 0, 0);
        }
    }
}

/**
 * @brief Empty hook that is called after an attack with an extra effect has hit.
 * @param self Attacker.
 */
void func_0029D440(BattlePlayerActor* self)
{
}

/**
 * @brief Enemies have no active ability number.
 * @return Always 0.
 */
s32 BattleActor::get_active_ability()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies never run an ability of the party.
 * @return Always 0.
 */
s32 BattleActor::is_ability_active()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies never have an object of an ability placed.
 * @return Always 0.
 */
s32 BattleActor::func_slotC0()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies get no special effects from chained attacks.
 * @return Always 0.
 */
s32 BattleActor::get_chain_flags()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/** @brief Enemies have no chain to reset. */
void BattleActor::reset_chain()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
}

/**
 * @brief Enemies always have the plain damage factor of a chain.
 * @return 16, which stands for one.
 */
s32 BattleActor::get_chain_bonus()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 16;
}

/** @brief A plain actor does not record how long its actions take. */
void BattleActor::record_action_time(BattleActor*, s32, s32)
{
}

struct Battle29D5B0Object3
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u8 unk06[0xE2];
    s32 unke8;
    u8 unkec[0x20];
    s32 unk10c;
};

struct Battle29D5B0Object6
{
    s32 unk00;
};

struct Battle29D5B0Object7
{
    s32 unk00;
};

/**
 * @brief Multiply a value by a factor in 1/256 without a large product.
 * @param value Value to scale.
 * @param factor Factor, 0x100 for one.
 * @return Scaled value.
 */
static inline s32 scale_by_fixed(s32 value, s32 factor)
{
    s32 scaled = value / 0x100 * factor;
    scaled += value % 0x100 * factor / 0x100;
    return scaled;
}

/**
 * @brief Calculate the HP and MP damage of a hit.
 *
 * Attack minus defense is scaled by the factors. A random part is added, and luck can raise it for the party.
 *
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param hp_damage Receives the HP damage, or null.
 * @param mp_damage Receives the MP damage, or null.
 * @param hp_factor HP factor in 1/256, or fixed damage.
 * @param mp_factor MP factor in 1/256, or fixed damage.
 * @param uses_stats Nonzero to use attack and defense, zero to take the factors as damage.
 * @param unused Not used.
 */
void calculate_damage(BattleActor* self, BattleActor* target, Battle29D5B0Object6* hp_damage, Battle29D5B0Object7* mp_damage, s32 hp_factor, s32 mp_factor,
                      s32 uses_stats, s32 unused)
{
    s32 hp = 0;
    s32 mp = 0;

    if (is_actor_invincible(target) == 0)
    {
        LibCharacterRecord* record = target->record;
        s32 attack;

        if (uses_stats != 0)
        {
            mp = character_defense(record);

            if (target->get_tactical_skill_state(3) != 0)
            {
                mp = mp * 7 / 10;
            }

            if (target->get_tactical_skill_state(7) != 0)
            {
                mp = mp * 8 / 10;
            }

            if (battle_get_side(target, 0) == 1)
            {
                u16 factor = g_battle->status->enemy_defense_rate;

                if (factor != 0x100)
                {
                    mp = scale_by_fixed(mp, factor);
                }
            }

            s32 limit = (self->is_enemy == 0 ? 0x27E3 : 0x18773) - 0xD4;

            if (mp > limit)
            {
                mp = limit;
            }
            else if (mp < 0)
            {
                mp = 0;
            }

            attack = character_attack(self->record);
            attack = scale_by_fixed(attack, self->attack_rate);

            if (self->is_enemy == 1)
            {
                s16 bonus = g_battle->status->enemy_attack_bonus;

                if (bonus != 0)
                {
                    attack += bonus * attack / 0x100;
                }
            }

            limit = (self->is_enemy == 0 ? 0x296E : 0x188FE) - 0x25F;

            if (attack > limit)
            {
                attack = limit;
            }
            else if (attack < 0)
            {
                attack = 0;
            }
        }
        else
        {
            attack = 0;
        }

        if (mp < 0)
        {
            mp = 0;
        }

        if (attack < 0)
        {
            attack = 0;
        }

        s32 difference = attack - mp;

        if (uses_stats != 0)
        {
            hp = scale_by_fixed(difference, hp_factor);
            mp = scale_by_fixed(difference, mp_factor);
        }
        else
        {
            hp = hp_factor;
            mp = mp_factor;
        }

        if (uses_stats != 0 && hp <= 0)
        {
            if (difference > 0 && hp_factor > 0)
            {
                hp = 1;
            }
            else
            {
                hp = 0;
            }
        }

        hp += 0x3E1;

        if (hp > 0x18A80)
        {
            hp = 0x18A80;
        }

        hp -= 0x3E1;

        if (uses_stats != 0)
        {
            if (mp <= 0)
            {
                if (difference > 0 && mp_factor > 0)
                {
                    mp = 1;
                }
                else
                {
                    mp = 0;
                }
            }
            else if (difference == mp && mp_factor >= 0x1A)
            {
                mp++;
            }
        }

        mp += 0x18E;

        if (mp > 0x1882D)
        {
            mp = 0x1882D;
        }

        mp -= 0x18E;

        for (s32 i = 0; i < 2; i++)
        {
            s32 base_damage;

            if (i == 0)
            {
                base_damage = hp;
            }
            else
            {
                base_damage = mp;
            }

            s32 extra = 0;

            if (base_damage >= 10)
            {
                extra = func_0010CAA0(base_damage / 10 + func_0010CAA0(2) + 1);

                if (self->record->stat_limit_type == 0)
                {
                    Battle29D5B0Object3* equipment = (Battle29D5B0Object3*)self->get_equipment();

                    if (equipment != 0)
                    {
                        s32 luck;

                        if (equipment->unke8 != (equipment->unk10c ^ (equipment->unk04 ^ (equipment->unk00 + equipment->unk02))))
                        {
                            luck = 0;
                        }
                        else
                        {
                            luck = equipment->unk04 ^ 0x7E93;
                        }

                        if (luck < 2)
                        {
                            luck = 2;
                        }

                        if (func_0010CAA0(0x15F) <= luck)
                        {
                            s32 spread = base_damage / 0x20 / 2;

                            if (spread <= 0)
                            {
                                spread = 1;
                            }

                            extra += spread + func_0010CAA0(spread + 1);
                        }
                    }
                }
            }
            else if (base_damage > 0 && (func_0010CF80() & 0xFFFF) <= 0x4E20)
            {
                extra = 1;
            }

            if (i == 0)
            {
                hp += extra;
            }
            else if (extra >= 2)
            {
                mp += extra * 20 / 0x20;
            }
            else
            {
                mp += extra;
            }
        }
    }

    hp += 110;
    mp += 0x13E;

    if (hp > 0x1870D)
    {
        hp = 0x1870D;
    }

    if (mp > 0x187DD)
    {
        mp = 0x187DD;
    }

    hp -= 110;
    mp -= 0x13E;

    if (hp_damage != 0)
    {
        hp_damage->unk00 = hp;
    }

    if (mp_damage != 0)
    {
        mp_damage->unk00 = mp;
    }
}

struct Battle29DC00Object6Bits541
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

class Battle29DC00Object6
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
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x4D1];
    union
    {
    u8 unk541;
    Battle29DC00Object6Bits541 unk541_bits;
    };
    u8 unk542[0x11];
    u8 unk553;
    u8 unk554[0x4];
    u8 unk558;
    u8 unk559;
    u8 unk55a[0x3A];
    s16 unk594;
    u8 unk596[0x126];
    float unk6bc;
    u8 unk6c0[0x8];
    float unk6c8;
    u8 unk6cc[0x4B8];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x14];
    Battle3A8F80Object10* unkb9c;
};

struct Battle29DC00Object7
{
    FieldVec4A unk00;
};

struct Battle29DC00ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle29DC00Object
{
    s32 unk00;
    u8 unk04[0x14];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle29DC00ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    BattleStatus* unk68;
};

struct Battle29DC00Object2Bits126
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

class Battle29DC00Object2
{
public:
    virtual float func_slot08(s32 value0);

    u8 unk04[0x122];
    union
    {
    u8 unk126;
    Battle29DC00Object2Bits126 unk126_bits;
    };
};

struct Battle29DC00Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle29DC00Object4
{
    float unk00;
};

void* func_00100AC0(s32 value0, s32 value1);

void* func_0024FFF0(Battle24FFF0Object* self);

/**
 * @brief Let the aura of an actor with full fury answer a hit.
 *
 * A light hit is stopped and the attacker is struck back by the aura. A heavy hit breaks through and costs the actor
 * fury.
 *
 * @param self Actor that was hit.
 * @param hit Place of the hit, or null.
 * @param attacker Actor that hit it.
 * @param damage HP damage of the hit.
 * @param mp_damage MP damage of the hit.
 * @param heavy True if the hit breaks the aura.
 * @return 1 if the aura stopped the hit, otherwise 0.
 */
s32 answer_hit_with_aura(Battle29DC00Object6* self, Battle29DC00Object7* hit, BattleActor* attacker, s32 damage, s32 mp_damage, bool heavy)
{
    FieldVec4A position;
    Battle29DC00Object9 fade_settings;
    FieldVec4A shake_strength;
    float stop_time;
    float aura_time = self->unk6bc;

    if (!(0.0625f * self->unkb84->scaled_fury < 100.0f) && self->unk541_bits.bit4 != 0)
    {
        u8 result_kind = 0;

        if (aura_time <= 0.0f && !heavy)
        {
            aura_time = 15.0f;
            result_kind = 1;
            battle_actor_use_fury(attacker, 30.0f);
        }

        if (hit != 0)
        {
            position = hit->unk00;
        }
        else
        {
            position = self->unk60;
            position.y -= 100.0f;
            position.x += 50.0f;
        }

        s32 viewers = 0;

        if (((Battle29DC00Object*)g_battle)->unk2c_bits.bit7 == 0)
        {
            u8 controlled_slot = ((Battle29DC00Object*)g_battle)->unk68->controlled_member;

            if (self->unk558 == controlled_slot || controlled_slot == attacker->battle_slot)
            {
                viewers = 1;
            }
        }
        else
        {
            u8 controller = self->unk553;

            if (controller == 0 || attacker->controller == 0)
            {
                viewers = 1;
            }

            if (controller == 1 || attacker->controller == 1)
            {
                if (viewers != 0)
                {
                    viewers = 3;
                }
                else
                {
                    viewers = 2;
                }
            }
        }

        Battle29DC00Object2* fade = 0;
        bool shows_flash = 0;

        if (heavy)
        {
            battle_actor_use_fury((BattleActor*)self, 50.0f + attacker->aura_break_fury_damage + self->unk594);
            result_kind = 2;
            play_emitter_sound(self->unk58, 0x19E, 0x34, -0x1F40);
            play_emitter_sound(self->unk58, 0x1E2, 120, 0x16A8);

            if (((Battle29DC00Object*)g_battle)->unk2c_bits.bit7 == 0)
            {
                if (self->unk6c8 < 120.0f)
                {
                    self->unk6c8 = 120.0f;
                }
            }
            else if (self->unk6c8 < 20.0f)
            {
                self->unk6c8 = 20.0f;
            }

            if (battle_get_side(attacker, 0) == 0)
            {
                BattleTrophies* trophies = (BattleTrophies*)(s32)((Battle29DC00Object*)g_battle)->unk68->trophies;

                if (trophies != 0)
                {
                    count_guard_break(trophies, (BattleActor*)self);
                }
            }

            if (viewers != 0)
            {
                shows_flash = 1;
                Battle29DC00Object2* new_fade = (Battle29DC00Object2*)func_00100AC0(0x130, 0);

                if (new_fade != 0)
                {
                    new_fade = (Battle29DC00Object2*)(s32)func_0024FFF0((Battle24FFF0Object*)new_fade);
                }

                fade = new_fade;

                if (new_fade != 0)
                {
                    fade_settings.unk10 = 0;
                    fade_settings.unk00 = 2;
                    fade_settings.unk1c = 0;
                    fade_settings.unk20 = 0;
                    fade_settings.unk04 = 0x2058FF;
                    fade_settings.unk0c = 0;
                    fade_settings.unk08 = 0x30FFFFFF;
                    fade_settings.unk14 = 2.0f;
                    fade_settings.unk18 = 12.0f;
                }
            }
        }

        show_guts_guard(self->unkb9c, &position, attacker, result_kind, damage, mp_damage);

        if ((result_kind & 0xFF) == 1 && self->unk559 == 0 && self->func_slot70(5) > 0)
        {
            BattleTrophies* trophies2 = (BattleTrophies*)(s32)((Battle29DC00Object*)g_battle)->unk68->trophies;

            if (trophies2 != 0)
            {
                check_aura_trophy(trophies2, attacker, (BattleActor*)self);
            }
        }

        if (!heavy)
        {
            play_emitter_sound(self->unk58, 0x19E, 0x7F, 0);

            if (viewers != 0)
            {
                shows_flash = 1;

                if (viewers <= 2)
                {
                    start_pad_motor_fade(g_battle->pads, viewers - 1, 0, 0xFF, 0, 0xF);
                }
                else
                {
                    for (s32 i = 0; i < 2; i++)
                    {
                        start_pad_motor_fade(g_battle->pads, i, 0, 0xFF, 0, 0xF);
                    }
                }

                Battle29DC00Object2* new_fade2 = (Battle29DC00Object2*)func_00100AC0(0x130, 0);

                if (new_fade2 != 0)
                {
                    new_fade2 = (Battle29DC00Object2*)(s32)func_0024FFF0((Battle24FFF0Object*)new_fade2);
                }

                fade = new_fade2;

                if (new_fade2 != 0)
                {
                    fade_settings.unk10 = 0;
                    fade_settings.unk00 = 2;
                    fade_settings.unk1c = 0;
                    fade_settings.unk20 = 0;
                    fade_settings.unk04 = 0x34E8FF;
                    fade_settings.unk0c = 0;
                    fade_settings.unk08 = 0x30FFFFFF;
                    fade_settings.unk14 = 2.0f;
                    fade_settings.unk18 = 12.0f;
                }
            }
        }

        if (shows_flash)
        {
            if (heavy)
            {
                stop_time = 12.0f;
            }
            else
            {
                stop_time = 8.0f;
            }

            BattleStatus* status = ((Battle29DC00Object*)g_battle)->unk68;
            Battle29DC00Object4* stop_timer = (Battle29DC00Object4*)&status->hit_stop_time;

            if (stop_timer->unk00 < stop_time)
            {
                stop_timer->unk00 = stop_time;
                BattleStatus* status2 = ((Battle29DC00Object*)g_battle)->unk68;
                status2->requested_pause_flags |= 0x10;
            }

            void* camera = ((Battle29DC00Object*)g_battle)->unk18->camera;
            shake_strength.x = 20.0f;
            shake_strength.z = 20.0f;
            shake_strength.y = 8.0f;
            shake_strength.w = 1.0f;
            start_battle_camera_shake_at(camera, &shake_strength, 0, stop_time, 0.75f);

            if (fade != 0)
            {
                if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFF05F, 4) != 0)
                {
                    fade->unk126_bits.bit3 = 1;
                    ((LibUpdateList*)g_renderer)->insert_node_after(g_renderer, fade, -1);
                }
                else if (fade != 0)
                {
                    fade->func_slot08(1);
                }
            }
        }
    }

    self->unk6bc = aura_time;

    if (!(aura_time <= 0.0f) && !heavy)
    {
        return 1;
    }

    return 0;
}

struct Battle29E210Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Take HP and MP from an actor and make it react.
 * @param self Actor that was hit.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param flags 1 for HP damage, 2 for MP damage.
 * @param velocity Knockback velocity, or null.
 * @param reaction Kind of the reaction, 0 for none.
 * @param hit Place of the hit, or null.
 * @param shows_effect Nonzero to show the hit effect.
 * @param shows_number Nonzero to apply the amounts and show them.
 */
void apply_damage(BattleActor* self, s32 hp_damage, s32 mp_damage, s32 flags, FieldVec4A* velocity, s32 reaction, Battle29E210Object2* hit, s32 shows_effect,
                  u8 shows_number)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    BattleData_18_108* target = g_battle->app->tutorial;

    if (target != 0 && target->unk16 == 7)
    {
        target->unk16 = 0;
    }

    if (flags & 1)
    {
        if (shows_effect != 0)
        {
            if (hit != 0)
            {
                vector = hit->unk00;
            }
            else
            {
                vector = self->position;
                vector.y -= 0.5f * self->height;
            }

            show_hit_mark((Battle3A5F90Object2*)g_battle->app->hit_marks, (Battle3A5F90Object3*)&vector, 0);
        }

        if (shows_number != 0)
        {
            lose_hp(self, hp_damage, 1, 0, 0);
        }
    }

    if (flags & 2)
    {
        if (shows_effect != 0)
        {
            if (hit != 0)
            {
                vector2 = hit->unk00;
            }
            else
            {
                vector2 = self->position;
                vector2.y -= 0.5f * self->height;
            }

            show_hit_mark((Battle3A5F90Object2*)g_battle->app->hit_marks, (Battle3A5F90Object3*)&vector2, 1);
        }

        if (shows_number != 0)
        {
            lose_mp(self, mp_damage, 1, 0, 0);
        }
    }

    if (is_actor_invincible(self) == 0)
    {
        if (self->is_enemy != 1)
        {
            if (!(character_flags(self->record) & 4))
            {
                goto block_26;
            }
        }
        else
        {
        block_26:

            if (reaction == 3)
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 7);
            }
            else if (reaction != 0)
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 6);
            }
        }

        if (velocity != 0)
        {
            if (g_battle->unk2c_bits.is_versus != 0)
            {
                velocity->x *= 1.1f;
                velocity->z *= 1.1f;
            }

            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)velocity, reaction, 1);
        }
    }
}

struct Battle29E4C0Object
{
    u8 unk00[0x78];
    Battle29E4C0Object2* unk78;
};

struct Battle29E4C0Object2
{
    u8 unk00[0x6B8];
    float unk6b8;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Take MP from an actor, or give MP back for a negative amount.
 * @param self Actor to change.
 * @param amount MP to take.
 * @param shows_number Nonzero to show the number.
 * @param skips_record Nonzero to leave out the battle records.
 * @param is_indirect Nonzero if no hit caused it.
 */
void lose_mp(BattleActor* self, s32 amount, s32 shows_number, s32 skips_record, s32 is_indirect)
{
    s32 result = amount;

    if (is_actor_invincible(self) != 0 && self->brief_invincibility_timer <= 0.0f && result > 0)
    {
        if (self->unk546 & 1)
        {
            result = resident_random_below(2);
        }
        else
        {
            result = 0;
        }
    }

    LibCharacterRecord* target2 = self->record;

    if (result > 0 && self->get_tactical_skill_state(6) == 2)
    {
        s32 state3 = result * 0xD;

        if (character_hp(target2) - state3 <= 0)
        {
            s32 state = state3;
            state3 = character_hp(target2) - 1;
            result = (state - state3) / 0xD;

            if (result <= 0)
            {
                result = 1;
            }
        }
        else
        {
            result = 0;
        }

        lose_hp(self, state3, shows_number, skips_record, is_indirect);
    }

    const LibCharacterRecord* status = target2;

    if (self->unk541_bits.overrides_silent_hit != 0 || character_status_flags(status) & 1)
    {
        return;
    }

    lower_mp(target2, character_mp(target2) - result);

    if (result >= 0 && self->is_enemy == 0 && skips_record == 0)
    {
        BattleTrophies* valuef0 = g_battle->status->trophies;

        if (valuef0 != 0)
        {
            count_damage_taken(valuef0, self, 0, result, is_indirect != 0);
        }
    }

    if (result > 0)
    {
        try_survive_defeat(self);

        if (g_battle->status->unk09_bits.has_shown_final_hit == 0 && battle_check_outcome((Battle21D680Object*)g_battle->app->kernel))
        {
            Battle29E4C0Object* target3 = (Battle29E4C0Object*)self->owner;
            s32 state5 = 0;

            do
            {
                Battle29E4C0Object2* target = target3->unk78;

                if (target != 0 && !battle_actor_is_down((BattleActor*)target) && !is_out_of_battle((const BattleObjectB84*)target) && target->unk6b8 < 3316.8f)
                {
                    target->unk6b8 = 3316.8f;
                }

                state5++;
                target3 = (Battle29E4C0Object*)((u8*)target3 + 4);
            } while (state5 < 0xB);

            g_battle->status->unk09_bits.has_shown_final_hit = 1;
        }
    }

    if (shows_number != 0)
    {
        if (result >= 0)
        {
            add_damage_number((Battle2510E0Object6*)g_battle->app->damage_numbers, (BattleLesserEyeActor*)self, result, 1);
        }
        else
        {
            add_damage_number((Battle2510E0Object6*)g_battle->app->damage_numbers, (BattleLesserEyeActor*)self, -result, 3);
        }
    }

    self->last_mp_damage = result;

    if (self->is_enemy == 0 && result > 0)
    {
        shake_member_panel((BattleStatusPanel*)g_battle->app->member_panels, self);
    }
}
#pragma pop

struct Battle29EAA0Object4
{
    u8 unk00[0x78];
    Battle29EAA0Object3* unk78[1];
};

struct Battle29EAA0Object3
{
    u8 unk00[0x6B8];
    float unk6b8;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Take HP from an actor, or give HP back for a negative amount.
 * @param self Actor to change.
 * @param amount HP to take.
 * @param shows_number Nonzero to show the number.
 * @param skips_record Nonzero to leave out the battle records.
 * @param is_indirect Nonzero if no hit caused it.
 */
void lose_hp(BattleActor* self, s32 amount, s32 shows_number, s32 skips_record, s32 is_indirect)
{
    s32 state;
    s32 result = amount;

    if (is_actor_invincible(self) != 0 && self->brief_invincibility_timer <= 0.0f && result > 0)
    {
        if (self->unk546 & 1)
        {
            result = func_0010CAA0(4);
        }
        else
        {
            result = 0;
        }
    }

    LibCharacterRecord* target2 = self->record;

    if (result > 0 && self->get_tactical_skill_state(6) == 1)
    {
        s32 state5 = result / 7;

        if (state5 <= 0)
        {
            state5 = 1;
        }

        if (character_mp(target2) - state5 <= 0)
        {
            s32 state2 = state5;
            state5 = character_mp(target2) - 1;
            result = (state2 - state5) * 7;

            if (result <= 0)
            {
                result = 1;
            }
        }
        else
        {
            result = 0;
        }

        lose_mp(self, state5, shows_number, skips_record, is_indirect);
    }

    const LibCharacterRecord* status = target2;

    if (self->unk541_bits.overrides_silent_hit != 0 || character_status_flags(status) & 1)
    {
        return;
    }

    lower_hp(target2, character_hp(target2) - result);

    if (result >= 0 && self->is_enemy == 0 && skips_record == 0)
    {
        BattleTrophies* valuef0 = g_battle->status->trophies;

        if (valuef0 != 0)
        {
            count_damage_taken(valuef0, self, result, 0, is_indirect != 0);
        }
    }

    if (result > 0)
    {
        try_survive_defeat(self);

        if (g_battle->status->unk09_bits.has_shown_final_hit == 0 && battle_check_outcome((Battle21D680Object*)g_battle->app->kernel))
        {
            Battle29EAA0Object4* party = (Battle29EAA0Object4*)self->owner;

            for (s32 i = 0; i < 0xB; i++)
            {
                Battle29EAA0Object3* target = party->unk78[i];

                if (target != 0 && !battle_actor_is_down((BattleActor*)target) && !is_out_of_battle((const BattleObjectB84*)target) && target->unk6b8 < 3316.8f)
                {
                    target->unk6b8 = 3316.8f;
                }
            }

            g_battle->status->unk09_bits.has_shown_final_hit = 1;
        }
    }

    if (shows_number != 0)
    {
        if (result >= 0)
        {
            add_damage_number((Battle2510E0Object6*)g_battle->app->damage_numbers, (BattleLesserEyeActor*)self, result, 0);
        }
        else
        {
            state = -result;
            add_damage_number((Battle2510E0Object6*)g_battle->app->damage_numbers, (BattleLesserEyeActor*)self, state, 2);

            if (self->get_equipment() != 0)
            {
                BattleTrophies* valuef02 = g_battle->status->trophies;

                if (valuef02 != 0)
                {
                    check_recovery_trophies(valuef02, state, self);
                }
            }
        }
    }

    if (self->is_enemy == 0 && result > 0)
    {
        s32 total = result + 0x1E4;

        if (total <= 0x18883)
        {
            BattleState* battle = g_battle;
            total = total + battle->status->party_damage_taken - 0x1E4;

            if (total > 0x1315475)
            {
                total = 0x1315475;
            }
            else if (total < 0)
            {
                total = 0;
            }

            battle->status->party_damage_taken = total;
        }

        shake_member_panel((BattleStatusPanel*)g_battle->app->member_panels, self);
    }

    result -= 0x3D6;

    if (result > 0x18A75)
    {
        result = 0x18A75;
    }

    self->last_hp_damage = result + 0x3D6;
}
