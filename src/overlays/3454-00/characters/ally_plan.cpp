#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"

class BattleActor;

class BattlePlayerActor;

struct Battle281870Object2;
struct Battle281870Object3;
struct Battle281D40Object2;
struct Battle281D40Object4;
struct Battle282100Object3;
struct Battle282100Object5;
struct Battle282100Object6;
struct Battle282100Object8;
struct Battle282100Object9;
class Battle2822A0Object4;
struct Battle282A00Object2;
struct Battle282A00Object3;
struct Battle282A00Object5;
struct Battle282A00Object6;
struct Battle282A00Object7;
class Battle282A00Object8;
struct Battle2837D0Object;
class Battle2837D0Object2;
struct Battle284220Skill;
struct Battle284220Target;
struct Battle285480Skill;
struct Battle285480Target;

extern u8 D_3DD012[];
extern u8 D_3DD0A0[];
extern s32 D_3DD0C0[];
extern float D_3DD0FC[];
extern float D_3DD140[];

u32 func_0010CAA0(s32 value0);

float func_004CCBE0(void* object0, void* object1);

struct Battle281870ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle281870ObjectBits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 3;
};

struct Battle281870Object
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle281870ObjectBits2c unk2c_bits;
    };
    union
    {
    u8 unk2d;
    Battle281870ObjectBits2d unk2d_bits;
    };
};

struct Battle281870Object2
{
    u8 unk00[0x78];
    Battle281870Object3* unk78[0xB];
};

struct Battle281870Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x2F];
    u8 unk553;
    u8 unk554[0xA];
    u8 unk55e;
    u8 unk55f[0x6D];
    s32 unk5cc;
    u8 unk5d0[0x5B8];
    Battle281870Object3* unkb88;
    u8 unkb8c[0x146];
    u8 unkcd2;
};

struct Battle281870Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x2934];
    Battle281870Object3* unk2e58;
    u8 unk2e5c[0x57];
    u8 unk2eb3;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle281870Object4* self, Battle281870Object3* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Find what the first standing controlled actor is aiming at.
 * @param actors Actor table.
 * @return Its target, or zero.
 */
static inline Battle281870Object3* find_controlled_target(Battle281870Object2* actors)
{
    for (s32 i = 0; i < 0xB; i++)
    {
        Battle281870Object3* actor = actors->unk78[i];

        if (actor != 0 && (battle_get_side((BattleActor*)actor, 0) & 0xFF) == 0 && actor->unkcd2 != 0)
        {
            return actor->unkb88;
        }
    }

    return 0;
}

/**
 * @brief Find an opponent for a character that the computer controls.
 *
 * It takes the nearest one, or the target of the controlled character when the strategy asks for it.
 *
 * @param self Character.
 * @param keeps_target Nonzero to keep the last target while it is near, and to store the new one.
 * @return Opponent, or null.
 */
Battle281870Object3* find_ally_target(Battle281870Object4* self, s32 keeps_target)
{
    Battle281870Object2* actors = (Battle281870Object2*)((Battle281870Object*)g_battle)->unk18->characters;
    Battle281870Object3* target = 0;
    float nearest = 1e30f;

    if (self->unk2e58 != 0 && keeps_target != 0)
    {
        if (battle_actor_is_down((BattleActor*)self->unk2e58) || is_out_of_battle((const BattleObjectB84*)self->unk2e58))
        {
            self->unk2e58 = 0;
        }
        else
        {
            if (get_gap(self, self->unk2e58) < 3000.0f)
            {
                return self->unk2e58;
            }

            self->unk2e58 = 0;
        }
    }

    if (self->unk2eb3 != 0)
    {
        target = find_controlled_target((Battle281870Object2*)((Battle281870Object*)g_battle)->unk18->characters);
    }

    s32 preferred_controller = -1;
    s32 count = 0;

    if (((Battle281870Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            Battle281870Object3* actor = actors->unk78[i];

            if (actor != 0 && (void*)actor != (void*)self && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                actor->unk553 != 2)
            {
                count++;
            }
        }
    }

    if (count != 0)
    {
        if (((Battle281870Object*)g_battle)->unk2d_bits.bit3 == 1)
        {
            preferred_controller = 0;
        }
        else if (func_0010CAA0(100) < 0x32)
        {
            preferred_controller = 0;
        }
        else
        {
            preferred_controller = 1;
        }
    }

    if (target == 0)
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            Battle281870Object3* actor = actors->unk78[i];
            float gap = get_gap(self, actor);

            if (actor != 0 && (battle_get_side((BattleActor*)actor, self) & 0xFF) == 1 && !battle_actor_is_down((BattleActor*)actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                s32 action = actor->unk55e;

                if (((action == 5 || action == 0xC || action == 0xD || action == 0xA) && (void*)actor->unkb88 != (void*)self) || action == 4 || action == 0 ||
                    action == 7 || action == 6 || action == 0xB || action == 9 || (actor->unk5cc & 0x1F))
                {
                    if (gap < nearest)
                    {
                        nearest = gap;
                        target = actor;
                    }

                    if (preferred_controller >= 0 && preferred_controller == actor->unk553)
                    {
                        target = actor;
                        break;
                    }
                }
            }
        }
    }

    if (keeps_target != 0)
    {
        self->unk2e58 = target;
    }

    return target;
}

struct Battle281D40Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x660];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x70];
    Battle281D40Object2* unkbf8[36];
    u8 unkc88[0x2230];
    u8 unk2eb8;
};

struct Battle281D40Object2
{
    u8 unk00[0x18];
    u16 unk18;
};

struct Battle284220SkillFlags
{
    u8 flags[12];
};

extern Battle284220SkillFlags D_3DCFB0[];

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle281D40Object4* self, BattleActor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->position;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->radius;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Find out whether a character should change its distance to reach the height of its target.
 * @param self Character.
 * @param target Target actor, or null.
 * @return 0 if the distance is right, 1 if the fitting attack has a longer reach, 2 if it has a shorter one.
 */
s32 compare_attack_range(Battle281D40Object4* self, BattleActor* target)
{
    if (self->unk2eb8 == 0)
    {
        return 0;
    }

    if (target == 0)
    {
        self->unk2eb8 = 0;

        return 0;
    }

    float gap = get_gap(self, target);
    s32 character = self->unkb84->character_id - 1;
    void* stage = g_battle->app->stage_holder->stage;
    float ground;
    FieldVec4A position = target->position;
    bool found = battle_sample_ground_height((BattleStage*)stage, &position, (Battle265660Object3*)&ground);

    if (!found)
    {
        ground = 0.0f;
    }

    float height = target->position.y - ground;
    u8 height_flags = 4;

    if (height < -300.0f && height < -600.0f)
    {
        height_flags = 1;
    }

    if (height < -200.0f && height > -350.0f)
    {
        height_flags = 3;
    }

    if (height > -200.0f)
    {
        height_flags = 2;
    }

    if (height > -140.0f)
    {
        height_flags = 6;
    }

    s32 fitting_step = 0;
    s32 reaching_step;

    for (s32 i = 0; i < 2; i++)
    {
        s32 first_action = i != 0 ? 6 : 0;

        reaching_step = 0;

        for (s32 j = first_action; j < first_action + 3; j++)
        {
            Battle281D40Object2* skill = self->unkbf8[j];

            if (skill != 0 && !(skill->unk18 * 8 < gap) && !(D_3DCFB0[character].flags[j] & 8))
            {
                reaching_step = j - first_action;
                goto found_first;
            }
        }
    }

found_first:
    for (s32 i = 0; i < 2; i++)
    {
        s32 first_action = i != 0 ? 6 : 0;

        for (s32 j = first_action; j < first_action + 3; j++)
        {
            Battle281D40Object2* skill = self->unkbf8[j];

            if (skill != 0 && !(skill->unk18 * 8 < gap))
            {
                u8 flags = D_3DCFB0[character].flags[j];

                if (!(flags & 8) && (flags & height_flags))
                {
                    fitting_step = j - first_action;
                    goto found_best;
                }
            }
        }
    }

found_best:
    if (fitting_step == reaching_step)
    {
        self->unk2eb8 = 0;

        return 0;
    }

    return reaching_step < fitting_step ? 1 : 2;
}

struct Battle282100Object3
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle282100Object5
{
    u8 unk00[0xB84];
    Battle282100Object8* unkb84;
};

struct Battle282100Object8
{
    s16 unk00;
};

struct Battle282100Object6
{
    u8 unk00[0xB84];
    Battle282100Object9* unkb84;
};

struct Battle282100Object9
{
    s16 unk00;
};

/**
 * @brief List the actors of the own side that are still in the battle.
 * @param self Actor whose side counts.
 * @param members Receives the actors.
 * @return Number of actors.
 */
static inline s32 collect_actors(Battle282100Object6* self, Battle282100Object5** members)
{
    s32 i;
    Battle282100Object3* characters = (Battle282100Object3*)g_battle->app->characters;
    s32 count = 0;

    for (i = 0; i < 11; i++)
    {
        Battle282100Object5* actor = (Battle282100Object5*)characters->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, self) == 0 && !is_out_of_battle((const BattleObjectB84*)actor))
        {
            members[count++] = actor;
        }
    }

    return count;
}

/**
 * @brief Sort actors by their relationship with a character.
 * @param self Character.
 * @param members Actors to sort.
 * @param count Number of actors.
 * @param settings System settings that hold the relationships.
 */
static inline void sort_actors(Battle282100Object6* self, Battle282100Object5** members, s32 count, void* settings)
{
    for (s32 first_index = 0; first_index < count; first_index++)
    {
        for (s32 second_index = 1; second_index < count; second_index++)
        {
            s32 first_relationship = func_00457980(settings, members[first_index]->unkb84->unk00, self->unkb84->unk00);
            s32 second_relationship = func_00457980(settings, members[second_index]->unkb84->unk00, self->unkb84->unk00);

            if (first_relationship < second_relationship)
            {
                Battle282100Object5* member = members[first_index];
                members[first_index] = members[second_index];
                members[second_index] = member;
            }
        }
    }
}

/**
 * @brief List the members of the own side, sorted by their relationship with a character.
 * @param self Character.
 * @param members Receives the actors, up to 11.
 * @return Number of actors.
 */
s32 list_party_by_relationship(Battle282100Object6* self, Battle282100Object5** members)
{
    s32 count;
    void* settings;
    settings = (void*)func_00101440(func_00101290(func_0010D8E0()), 1);
    count = collect_actors(self, members);

    if (count == 0)
    {
        return 0;
    }

    sort_actors(self, members, count, settings);

    return count;
}

class Battle2822A0Object4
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

    virtual void func_slot6C();

    virtual void func_slot70();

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

    virtual void* func_slotA0();

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x2295];
    s8 unk2e1d;
    u8 unk2e1e[0x26];
    s8 unk2e44;
    s8 unk2e45;
    u8 unk2e46[0x2];
    BattleActor* unk2e48;
    BattleActor* unk2e4c;
    u8 unk2e50[0x30];
    s32 unk2e80;
    float unk2e84;
    u8 unk2e88[0x21];
    u8 unk2ea9;
    u8 unk2eaa;
};

s32 func_00408200(s32 value0, s32 value1, s32 value2, void* object3, void* object4, s32 value5, s32 value6, void* object7, s32 value8, s32 value9, s32 value10);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Whether an item can be used now.
 * @param self Actor.
 * @param item Item.
 * @param reason Receives the reason when it can't.
 * @return Non-zero when it can.
 */
static inline s32 can_use_item(Battle2822A0Object4* self, s32 item, s32* reason)
{
    if (item == 17)
    {
        return 0;
    }

    s32 skill = func_0040AF10(self->unkb84->character_id, item);
    s32 state = func_00408EA0(self->func_slotA0(), self->unkb84->character_id, skill, 0, 0, 0, 0, 0);

    if (can_pay_ability_points((BattleActor*)self, item, 0, 0) != 0 && can_pay_ability_fury((BattleActor*)self, item, reason) != 0)
    {
        return state == 1;
    }

    return 0;
}

/**
 * @brief Read the character record of an actor.
 * @param self Actor.
 * @return Character record.
 */
static inline LibCharacterRecord* get_record(Battle2822A0Object4* self)
{
    return self->unkb84;
}

/**
 * @brief Plan the attack spell whose damage comes closest to the HP a target has left.
 * @param self Character.
 * @param target Opponent, or null.
 * @return 1 if one was planned.
 */
s32 plan_attack_spell(Battle2822A0Object4* self, BattleActor* target)
{
    if (target == 0)
    {
        return 0;
    }

    if (is_actor_invincible(target) != 0 && self->unk2ea9 >= 6)
    {
        return 0;
    }

    LibCharacterRecord* record = get_record(self);
    s32 mp = character_mp(record);

    if (mp < character_max_mp(record) / 10)
    {
        return 0;
    }

    if ((character_flags(self->unkb84) & 0x40) != 0 || func_00290C00((BattlePlayerActor*)self))
    {
        return 0;
    }

    if ((battle_get_side((BattleActor*)self, 0) & 0xFF) == (battle_get_side(target, self) & 0xFF))
    {
        return 0;
    }

    s32 damage;
    s32 element;
    s32 reason;
    s32 damages[29];
    damages[0] = 0;

    const FieldVec4A* position = &target->position;
    s32 count = 0;

    for (s32 i = 1; i < 29; i++)
    {
        damages[i] = 0;

        if (D_3DD0A0[i] == 0)
        {
            continue;
        }

        if (can_use_item(self, i, &reason) == 0)
        {
            continue;
        }

        if (i == 7 && position->y < -120.0f)
        {
            continue;
        }

        s32 level = self->func_slot68(i);

        if (level <= -1)
        {
            level = -level;
        }

        if (func_00408200(i, 1, level, self->unkb84, &damage, 0, 0, &element, 0, 0, 0) != 0)
        {
            damage *= D_3DD0C0[i];

            float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, element);

            if (damage_rate == 10.0f)
            {
                if (!is_status_immune((const BattleObjectB84*)target) && target->defeat_resistance < 0x80)
                {
                    damage = 10000000;
                }
            }
            else
            {
                damage *= damage_rate;
            }

            count++;
            damages[i] = damage;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    s32 best = 0;
    s32 smallest_difference = 100000000;

    for (s32 i = 1; i < 29; i++)
    {
        if (damages[i] == 0)
        {
            continue;
        }

        s32 difference =
            damages[i] - character_hp(target->record) >= 0 ? damages[i] - character_hp(target->record) : -(damages[i] - character_hp(target->record));

        if (difference < smallest_difference && damages[i] > 0)
        {
            smallest_difference = difference;
            best = i;
        }
    }

    if (best == 0)
    {
        return 0;
    }

    self->unk2e84 = D_3DD140[best];
    self->unk2e80 = best;
    self->unk2e44 = 11;
    self->unk2e45 = 0;
    self->unk2e48 = target;

    if (self->unk2e84 == 0.0f && self->unk2eaa >= 3)
    {
        self->unk2e1d = 2;
        self->unk2e4c = self->unk2e48;
    }

    return 1;
}
#pragma pop

class Battle282A00Object8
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

    virtual void func_slot70();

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

    virtual s32 func_slotA0();

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x2295];
    s8 unk2e1d;
    u8 unk2e1e[0x12];
    float unk2e30;
    u8 unk2e34[0x10];
    s8 unk2e44;
    s8 unk2e45;
    u8 unk2e46[0x2];
    Battle282A00Object5* unk2e48;
    Battle282A00Object5* unk2e4c;
    u8 unk2e50[0x2C];
    float unk2e7c;
    s32 unk2e80;
    float unk2e84;
    u8 unk2e88[0xF];
    s8 unk2e97;
    u8 unk2e98[0x4];
    Battle282A00Object5* unk2e9c;
    Battle282A00Object5* unk2ea0;
    Battle282A00Object5* unk2ea4;
    u8 unk2ea8[0x2];
    u8 unk2eaa;
};

struct Battle282A00Object2
{
    u8 unk00[0x78];
    Battle282A00Object3* unk78[11];
};

struct Battle282A00Object3
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

struct Battle282A00Object5
{
    u8 unk00[0x556];
    u8 unk556;
    u8 unk557[0x1A5];
    float unk6fc;
    float unk700;
    float unk704;
    float unk708;
    float unk70c;
    float unk710;
    u8 unk714[0x470];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x230F];
    u8 unk2e97;
    u8 unk2e98;
    u8 unk2e99;
    u8 unk2e9a;
};

struct Battle282A00Object6
{
    u8 unk00[0x8C];
    Battle282A00Object7* unk8c[4];
    u8 unk9c[0x54];
    s32 unkf0;
};

struct Battle282A00Object7
{
    u8 unk00[0x54];
    BattleActor* unk54;
    u8 unk58[0x7D];
    u8 unkd5;
};

/**
 * @brief Whether a character knows a skill and can pay for it.
 * @param self Actor.
 * @param skill Skill.
 * @return Whether the skill can be used.
 */
static inline bool can_use_skill(Battle282A00Object8* self, s32 skill)
{
    float scale;
    s32 ability = func_0040AF10(self->unkb84->character_id, skill);
    s32 state = func_00408EA0((void*)self->func_slotA0(), self->unkb84->character_id, ability, 0, 0, 0, 0, 0);

    if (can_pay_ability_points((BattleActor*)self, skill, 0, 0) != 0 && can_pay_ability_fury((BattleActor*)self, skill, &scale) != 0)
    {
        return state == 1;
    }

    return false;
}

/**
 * @brief Choose the skill to use next and its target.
 * @param self Actor.
 * @param skill Skill.
 * @param target Target.
 */
static inline void choose_skill(Battle282A00Object8* self, s32 skill, Battle282A00Object5* target)
{
    self->unk2e80 = skill;
    self->unk2e44 = 0xB;
    self->unk2e45 = 0;
    self->unk2e48 = target;

    if (self->unk2eaa >= 3)
    {
        self->unk2e1d = 2;
        self->unk2e4c = self->unk2e48;
    }
}

/**
 * @brief Get a character's record.
 * @param actor Character.
 * @return Character record.
 */
static inline LibCharacterRecord* get_record(Battle282A00Object8* actor)
{
    return actor->unkb84;
}

/**
 * @brief Whether a character's MP is below a fraction of its maximum.
 * @param record Character record.
 * @param divisor Divisor of the maximum.
 * @return Whether the MP is lower.
 */
static inline bool is_mp_below(LibCharacterRecord* record, s32 divisor)
{
    s32 mp = character_mp(record);
    return mp < character_max_mp(record) / divisor;
}

/**
 * @brief Get the next effect in use.
 * @param pool Effects.
 * @return Effect, or null after the last one.
 */
static inline Battle282A00Object7* next_effect(Battle282A00Object6* pool)
{
    Battle282A00Object7* effect;

    do
    {
        s32 index = pool->unkf0;

        if (index >= 4)
        {
            return 0;
        }

        pool->unkf0 = index + 1;
        effect = pool->unk8c[index];
    } while (effect == 0);

    return effect;
}

/**
 * @brief Whether a skill's effect is already running for the player's side.
 * @param pool Effects.
 * @param skill Skill.
 * @return Whether the effect is running.
 */
static inline bool has_effect(Battle282A00Object6* pool, s32 skill)
{
    pool->unkf0 = 0;

    while (true)
    {
        Battle282A00Object7* effect = next_effect(pool);

        if (effect != 0)
        {
            if (effect->unk54 == 0 || battle_get_side(effect->unk54, 0) != 0 || effect->unkd5 != skill)
            {
                continue;
            }

            return true;
        }

        return false;
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Plan a spell that strengthens the own side or weakens an opponent.
 *
 * The spells against opponents are used only when their average level is higher.
 *
 * @param self Character.
 * @return 1 if one was planned.
 */
s32 plan_support_spell(Battle282A00Object8* self)
{
    if (is_mp_below(get_record(self), 10))
    {
        return 0;
    }

    if (character_flags(self->unkb84) & 0x40 || func_00290C00((BattlePlayerActor*)self))
    {
        return 0;
    }

    Battle282A00Object2* characters = (Battle282A00Object2*)g_battle->app->characters;
    bool can_boost_attack = false;
    bool can_boost_defense = false;
    bool can_boost_all = false;
    bool can_slow = false;
    bool can_silence = false;
    bool can_guard_magic = false;
    bool can_lower_defense = false;

    if (can_use_skill(self, 0x15))
    {
        can_boost_attack = true;
    }

    if (can_use_skill(self, 0x16))
    {
        can_boost_defense = true;
    }

    if (can_use_skill(self, 0x17))
    {
        can_boost_all = true;
    }

    if (can_use_skill(self, 0x18))
    {
        can_slow = true;
    }

    if (can_use_skill(self, 0x19))
    {
        can_silence = true;
    }

    if (can_use_skill(self, 0x1A))
    {
        can_guard_magic = true;
    }

    if (can_use_skill(self, 0x1C))
    {
        can_lower_defense = true;
    }

    s32 own_level = 0;
    s32 own_count = 0;
    s32 enemy_level = 0;
    s32 enemy_count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        Battle282A00Object3* actor = characters->unk78[i];

        if (actor != 0)
        {
            if (battle_get_side((BattleActor*)actor, self) == 0)
            {
                own_level += lib_character_level(actor->unkb84);
                own_count++;
            }
            else
            {
                enemy_level += lib_character_level(actor->unkb84);
                enemy_count++;
            }
        }
    }

    if (own_count != 0)
    {
        own_level /= own_count;
    }

    if (enemy_count != 0)
    {
        enemy_level /= enemy_count;
    }

    Battle282A00Object5* members[11];
    s32 count = list_party_by_relationship((Battle282100Object6*)self, (Battle282100Object5**)members);
    self->unk2e84 = 0.0f;

    if (self->unk2e7c == 0.0f && self->unk2e30 == 0.0f)
    {
        if (can_boost_attack)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle282A00Object5* member = members[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member) && member->unk2e97 != 0 && member->unk6fc == 0.0f)
                {
                    choose_skill(self, 0x15, member);
                    return 1;
                }
            }
        }

        if (can_boost_defense)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle282A00Object5* member = members[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member) && member->unk2e98 != 0 && member->unk700 == 0.0f)
                {
                    choose_skill(self, 0x16, member);
                    return 1;
                }
            }
        }

        if (can_boost_all)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle282A00Object5* member = members[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member) && member->unk2e99 != 0 && member->unk704 == 0.0f)
                {
                    choose_skill(self, 0x17, member);
                    return 1;
                }
            }
        }

        if (can_slow && self->unk2e9c != 0 && !has_effect((Battle282A00Object6*)g_battle->app->magic, 0x18))
        {
            Battle282A00Object5* target = self->unk2e9c;

            if (target != 0 && battle_get_side((BattleActor*)target, self) == 1 && !battle_actor_is_down((BattleActor*)target) &&
                !is_out_of_battle((const BattleObjectB84*)target) && own_level < enemy_level && target->unk710 == 0.0f && target->unk556 <= 0x80)
            {
                choose_skill(self, 0x18, target);
                return 1;
            }

            self->unk2e9c = 0;
        }

        if (can_silence && self->unk2ea0 != 0)
        {
            Battle282A00Object5* target = self->unk2ea0;

            if (target != 0 && battle_get_side((BattleActor*)target, self) == 1 && !battle_actor_is_down((BattleActor*)target) &&
                !is_out_of_battle((const BattleObjectB84*)target) && !(character_flags(target->unkb84) & 0x40) && target->unk556 <= 0x80 &&
                own_level + 5 < enemy_level)
            {
                choose_skill(self, 0x19, target);
                return 1;
            }

            self->unk2ea0 = 0;
        }

        if (can_guard_magic)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle282A00Object5* member = members[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member) && member->unk2e9a != 0 && member->unk708 == 0.0f)
                {
                    self->unk2e80 = 0x1A;
                    self->unk2e44 = 0xB;
                    self->unk2e45 = 0;
                    self->unk2e48 = member;
                    self->unk2e97 = 0;

                    if (self->unk2eaa >= 3)
                    {
                        self->unk2e1d = 2;
                        self->unk2e4c = self->unk2e48;
                    }

                    return 1;
                }
            }
        }

        if (can_lower_defense && self->unk2ea4 != 0)
        {
            Battle282A00Object5* target = self->unk2ea4;

            if (target != 0 && battle_get_side((BattleActor*)target, self) == 1 && !battle_actor_is_down((BattleActor*)target) &&
                !is_out_of_battle((const BattleObjectB84*)target) && own_level + 5 < enemy_level && target->unk70c == 0.0f)
            {
                choose_skill(self, 0x1C, target);
                return 1;
            }

            self->unk2ea4 = 0;
        }
    }

    return 0;
}
#pragma pop

class Battle2837D0Object2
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

    virtual void func_slot70();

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

    virtual s32 func_slotA0();

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x2295];
    s8 unk2e1d;
    u8 unk2e1e[0x26];
    s8 unk2e44;
    s8 unk2e45;
    u8 unk2e46[0x2];
    Battle2837D0Object* unk2e48;
    Battle2837D0Object* unk2e4c;
    u8 unk2e50[0x2C];
    float unk2e7c;
    s32 unk2e80;
    float unk2e84;
    u8 unk2e88[0x22];
    u8 unk2eaa;
};

struct Battle2837D0Object
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x230E];
    u8 unk2e96;
};

/**
 * @brief Whether a character knows a skill and can pay for it.
 * @param self Actor.
 * @param skill Skill.
 * @return Whether the skill can be used.
 */
static inline bool can_use_skill(Battle2837D0Object2* self, s32 skill)
{
    float scale;
    s32 ability = func_0040AF10(self->unkb84->character_id, skill);
    s32 state = func_00408EA0((void*)self->func_slotA0(), self->unkb84->character_id, ability, 0, 0, 0, 0, 0);

    if (can_pay_ability_points((BattleActor*)self, skill, 0, 0) != 0 && can_pay_ability_fury((BattleActor*)self, skill, &scale) != 0)
    {
        return state == 1;
    }

    return false;
}

/**
 * @brief Get a character's record.
 * @param actor Character.
 * @return Character record.
 */
static inline LibCharacterRecord* get_record(Battle2837D0Object* actor)
{
    return actor->unkb84;
}

/**
 * @brief Whether a character's HP is below a fraction of its maximum.
 * @param record Character record.
 * @param divisor Divisor of the maximum.
 * @return Whether the HP is lower.
 */
static inline bool is_hp_below(LibCharacterRecord* record, s32 divisor)
{
    s32 hp = character_hp(record);
    return hp < character_max_hp(record) / divisor;
}

/**
 * @brief Choose the skill to use next and its target.
 * @param self Actor.
 * @param skill Skill.
 * @param target Target.
 */
static inline void choose_skill(Battle2837D0Object2* self, s32 skill, Battle2837D0Object* target)
{
    self->unk2e80 = skill;
    self->unk2e44 = 0xB;
    self->unk2e45 = 0;
    self->unk2e48 = target;

    if (self->unk2eaa >= 3)
    {
        self->unk2e1d = 2;
        self->unk2e4c = self->unk2e48;
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Plan a spell that heals, cures or revives a member of the own side.
 * @param self Character.
 * @return 1 if one was planned.
 */
s32 plan_healing_spell(Battle2837D0Object2* self)
{
    if (character_flags(self->unkb84) & 0x40 || func_00290C00((BattlePlayerActor*)self))
    {
        return 0;
    }

    bool can_heal = false;
    bool can_heal_all = false;
    bool can_cure_poison = false;
    bool can_cure_all = false;
    bool can_revive = false;

    if (can_use_skill(self, 3))
    {
        can_heal = true;
    }

    if (can_use_skill(self, 0x12))
    {
        can_heal_all = true;
    }

    if (can_use_skill(self, 0x13))
    {
        can_cure_poison = true;
    }

    if (can_use_skill(self, 0x14))
    {
        can_cure_all = true;
    }

    if (can_use_skill(self, 0x1B))
    {
        can_revive = true;
    }

    Battle2837D0Object* members[11];
    s32 count = list_party_by_relationship((Battle282100Object6*)self, (Battle282100Object5**)members);
    self->unk2e84 = 0.0f;

    if (self->unk2e7c == 0.0f)
    {
        if (can_heal || can_heal_all)
        {
            s32 hurt_count = 0;
            Battle2837D0Object* hurt = 0;

            for (s32 i = 0; i < count; i++)
            {
                Battle2837D0Object* member = members[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member))
                {
                    if (is_hp_below(get_record(member), 3) || (member->unk2e96 != 0 && is_hp_below(get_record(member), 2)))
                    {
                        hurt_count++;

                        if (hurt == 0)
                        {
                            hurt = member;
                        }
                    }
                }
            }

            if (hurt != 0)
            {
                if (can_heal && (hurt_count >= 2 || !can_heal_all))
                {
                    choose_skill(self, 3, hurt);
                    return 1;
                }

                if (can_heal_all)
                {
                    choose_skill(self, 0x12, hurt);
                    return 1;
                }
            }
        }

        if (can_cure_poison)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle2837D0Object* member = members[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member) && character_flags(member->unkb84) & 8)
                {
                    choose_skill(self, 0x13, member);
                    return 1;
                }
            }
        }

        if (can_cure_all)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle2837D0Object* member = members[i];

                if (member != 0)
                {
                    if (character_flags(get_record(member)) & 0xE && !(character_flags(get_record(member)) & 1))
                    {
                        choose_skill(self, 0x14, member);
                        return 1;
                    }
                }
            }
        }

        if (can_revive)
        {
            for (s32 i = 0; i < count; i++)
            {
                Battle2837D0Object* member = members[i];

                if (member != 0 && character_flags(member->unkb84) & 1)
                {
                    choose_skill(self, 0x1B, member);
                    return 1;
                }
            }
        }
    }

    return 0;
}
#pragma pop

struct Battle284220ReachEntry
{
    float unk00;
    u8 unk04[0x10];
};

struct Battle284220Reach
{
    Battle284220ReachEntry entries[11];
};

class Battle284220Actor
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

    virtual void func_slot70();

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

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x1];
    u8 unk568;
    u8 unk569[0x1EF];
    float unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x64];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    u8 unkabc[0x4];
    s32 unkac0;
    u8 unkac4[0x2C];
    u8 unkaf0[16];
    u8 unkb00[132];
    LibCharacterRecord* unkb84;
    Battle284220Target* unkb88;
    u8 unkb8c[0x6C];
    Battle284220Skill* unkbf8[54];
    s8 unkcd0;
    u8 unkcd1[0x9];
    u8 unkcda;
    u8 unkcdb[0x5];
    s8 unkce0;
    u8 unkce1[0x77];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[36];
    Battle284220Reach unke1c[36];
    u8 unk2d0c[0x8];
    float unk2d14[11];
    float unk2d40[36];
    float unk2dd0;
    u8 unk2dd4[0x38];
    s32 unk2e0c;
    u8 unk2e10[0x12];
    s8 unk2e22;
    s8 unk2e23;
    s8 unk2e24;
    u8 unk2e25[0x20];
    u8 unk2e45;
    u8 unk2e46[0x2];
    Battle284220Target* unk2e48;
    u8 unk2e4c[0x5D];
    u8 unk2ea9;
    u8 unk2eaa[0x6];
    u8 unk2eb0;
    u8 unk2eb1;
    u8 unk2eb2;
    u8 unk2eb3[0x4];
    u8 unk2eb7;
    s8 unk2eb8;
};

struct Battle284220Target
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle284220Skill
{
    s32 unk00;
    u8 unk04[0x10];
    u16 unk14;
    u16 unk16;
    u16 unk18;
};

struct Battle284220Actors
{
    u8 unk00[0x78];
    Battle284220Target* unk78[11];
};

struct Battle284220Ground
{
    u8 unk00[0x78];
    void* unk78;
};

struct Battle284220Scene
{
    u8 unk00[0x6C];
    Battle284220Ground* unk6c;
    Battle284220Actors* unk70;
};

struct Battle284220Battle
{
    u8 unk00[0x18];
    Battle284220Scene* unk18;
};

s32 func_00408200(s32 value0, s32 value1, s32 value2, void* value3, void* value4, s32 value5, s32 value6, void* value7, s32 value8, s32 value9, s32 value10);

/**
 * @brief Get a character's record.
 * @param actor Character.
 * @return Character record.
 */
static inline LibCharacterRecord* get_record(Battle284220Actor* actor)
{
    return actor->unkb84;
}

/**
 * @brief Whether an actor acts whatever its fury is.
 * @param self Actor.
 * @return Whether it does.
 */
static inline bool ignores_fury(Battle284220Actor* self)
{
    return self->unk2eb0 == 0;
}

/**
 * @brief Slot of an actor in the scene's list.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle284220Target* actor)
{
    Battle284220Target** current = ((Battle284220Battle*)g_battle)->unk18->unk70->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle284220Actor* self, Battle284220Target* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Whether an ability slot is one of the far ones.
 * @param slot Ability slot.
 * @return Whether it is.
 */
static inline bool is_far_slot(s32 slot)
{
    if (slot >= 2)
    {
        return true;
    }

    return false;
}

/**
 * @brief Time until a skill connects, with the walk into its range.
 * @param self Attacker.
 * @param index Skill slot.
 * @param gap Distance to the target.
 * @return Time.
 */
static inline float skill_time(Battle284220Actor* self, s32 index, float gap)
{
    Battle284220Skill* skill = self->unkbf8[index];

    if (skill == 0)
    {
        return 2.0f;
    }

    float high = skill->unk16 * 8;

    if (high < gap)
    {
        return self->unk2d40[index] + (gap - high) / self->unk2dd0;
    }

    float low = skill->unk14 * 8;

    if (!(low <= gap))
    {
        return self->unk2d40[index] + (low - gap) / self->unk2dd0;
    }

    return self->unk2d40[index];
}

/**
 * @brief Whether a skill connects in time.
 * @param self Attacker.
 * @param index Skill slot.
 * @param used Part of the time already used, in percent.
 * @param gap Distance to the target.
 * @return Whether it does.
 */
static inline bool is_fast_enough(Battle284220Actor* self, s32 index, float used, float gap)
{
    return used + 90.0f * skill_time(self, index, gap) < 100.0f;
}

/**
 * @brief Whether the ability in a slot can be paid for.
 * @param self Actor.
 * @param slot Ability slot.
 * @param scale Receives the damage scale, may be null.
 * @return Non-zero when it can be used.
 */
static inline s32 can_pay_slot(Battle284220Actor* self, s32 slot, float* scale)
{
    s32 cost;
    s32 cost2;

    if (scale != 0)
    {
        *scale = 0.0f;
    }

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->unkd8c[slot];

    if (ability <= 0 || ability > 0x8E)
    {
        return 0;
    }

    if (func_004095C0(ability, (void*)get_record(self), self->unkd58, 0, 0, 0, &cost, 0, &cost2, 0, 0) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, (Battle290620Object2*)scale, cost, 1.0f);
    }

    return 0;
}

/**
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle284220Actor* self)
{
    FieldVec4A direction;
    vu0_difference_xyz(&direction, &self->unkaf0, &self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(direction.z, direction.x);
}

/**
 * @brief Point an actor at its destination and start its movement.
 * @param self Actor.
 */
static inline void start_moving(Battle284220Actor* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, (s32)1);
}

/**
 * @brief Clear an actor's waiting time.
 * @param self Actor.
 */
static inline void clear_waiting(Battle284220Actor* self)
{
    self->unk2e0c = 0;
    self->unk2e23 = 0;
    self->unk2e24 = 0;
}

/**
 * @brief Start an ability or attack that connects before the target can act.
 * @param self Character.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param target_fury Fury of the target.
 * @return 1 if something started.
 */
s32 start_fast_attack(Battle284220Actor* self, s32 attack_kind, Battle284220Target* target, float target_fury)
{
    if (self->unk2eb0 != 0 && !(self->unk2eb0 == 1 && !(character_fury(self->unkb84) <= 25.0f)) &&
        !(self->unk2eb0 == 2 && !(character_fury(self->unkb84) <= 50.0f)))
    {
        return 0;
    }

    if (func_00290C00((BattlePlayerActor*)self))
    {
        return 0;
    }

    if (target == 0)
    {
        return 0;
    }

    if (is_actor_invincible((BattleActor*)target) != 0 && self->unk2ea9 >= 6)
    {
        return 0;
    }

    s32 index = find_actor(target);

    if (index < 0 || index > 11)
    {
        return 0;
    }

    float gap = get_gap(self, target);
    self->unk2e22 = 0;
    s32 character = self->unkb84->character_id - 1;
    s32 count = 0;
    s32 skills[4];
    s32 slots[4];
    float ground;
    u8 ranges[4];
    void* ground_map = ((Battle284220Battle*)g_battle)->unk18->unk6c->unk78;
    FieldVec4A position = target->unk60;

    bool found = battle_sample_ground_height((BattleStage*)ground_map, &position, (Battle265660Object3*)&ground);

    if (!found)
    {
        ground = 0.0f;
    }

    float height = target->unk60.y - ground;
    u8 height_flags = 4;

    if (height < -300.0f && height < -600.0f)
    {
        height_flags = 1;
    }

    if (height < -200.0f && !(height <= -350.0f))
    {
        height_flags = 3;
    }

    if (!(height <= -200.0f))
    {
        height_flags = 2;

        if (func_0010CAA0(100) < 30)
        {
            height_flags |= 4;
        }
    }

    if (!(height <= -140.0f))
    {
        height_flags = 6;
    }

    for (s32 slot = 0; slot < 4; slot++)
    {
        if (self->unkd8c[slot] <= 0 || self->unkd8c[slot] > 0x9A)
        {
            continue;
        }

        if (!(slot & 1))
        {
            if (!(gap < 500.0f))
            {
                continue;
            }
        }
        else if (gap < 500.0f)
        {
            continue;
        }

        u8 slot_range = is_far_slot(slot);
        s32 ability = self->unkd8c[slot];

        if (ability == 0x82 || ability == 0x81)
        {
            if (func_0010CAA0(100) < 50 && !(character_hp(self->unkb84) <= 50.0f))
            {
                s32 dash_ability = select_dash_attack((Battle276030Object*)self, slot, (Battle276030Object2*)target, 1, 0);

                if (dash_ability == 0x82)
                {
                    if (!(gap <= 100.0f) || self->unkd8c[slot] != dash_ability)
                    {
                        continue;
                    }

                    dash_ability = 0xD;
                }

                if (dash_ability == 0x81)
                {
                    if (!(gap <= 250.0f) || self->unkd8c[slot] != dash_ability)
                    {
                        continue;
                    }

                    dash_ability = 0xC;
                }

                if (dash_ability != 0)
                {
                    skills[count] = dash_ability;
                    slots[count] = slot;
                    ranges[count++] = slot_range;
                }
            }
        }
        else if (ability <= 0x80)
        {
            s32 action;

            if (ability < 0x1E)
            {
                action = ability + 0x11;
            }
            else
            {
                action = func_0040AE00(self->unkb84->character_id, ability) - 8;
            }

            if (action < 0)
            {
                continue;
            }

            if (self->unkd8c[slot] >= 0x1E)
            {
                u8 step_flags = D_3DD012[self->unkd8c[slot]];

                if (self->unk2ea9 >= 5 && step_flags == 0 && !(height_flags & 4))
                {
                    continue;
                }

                u32 elements = self->unk568;

                if (self->unkbf8[action] != 0)
                {
                    if (slot_range != attack_kind)
                    {
                        continue;
                    }

                    elements |= self->unkbf8[action]->unk00;
                    float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, elements);

                    if (attack_kind == 1 || is_fast_enough(self, action, target_fury, gap))
                    {
                        if (can_pay_slot(self, slot, 0) != 0 && can_pay_slot_cost((Battle275CA0Object*)self, slot, 0, 0) != 0 && !(damage_rate <= 0.0f))
                        {
                            skills[count] = action;
                            slots[count] = slot;
                            ranges[count++] = slot_range;
                        }
                    }
                }
            }
            else if (self->unkd8c[slot] > 0 && self->unkd8c[slot] < 0x1E)
            {
                s32 power;
                s32 element;

                if (func_00408200(self->unkd8c[slot], (s32)1, (s32)1, (void*)(get_record(self)), (void*)&power, (s32)0, (s32)0, (void*)&element, (s32)0, (s32)0,
                                  (s32)0) != 0)
                {
                    float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, (u32)element);

                    if (attack_kind == 1 || is_fast_enough(self, action, target_fury, gap))
                    {
                        if (can_pay_slot(self, slot, 0) != 0 && can_pay_slot_cost((Battle275CA0Object*)self, slot, 0, 0) != 0 && !(damage_rate <= 0.0f))
                        {
                            skills[count] = action;
                            slots[count] = slot;
                            ranges[count++] = slot_range;
                        }
                    }
                }
            }
        }
    }

    s32 current;
    s32 maximum;

    if (self->unkb84->character_id == 2 || self->unkb84->character_id == 9)
    {
        current = character_mp(self->unkb84);
        maximum = character_max_mp(self->unkb84);
    }
    else
    {
        current = character_hp(self->unkb84);
        maximum = character_max_hp(self->unkb84);
    }

    if (maximum == 1)
    {
        maximum = 1;
    }

    s32 ability_chance = current * 50 / maximum + 10;

    ability_chance = ee_movz(ability_chance, 60, (u8)(ability_chance < 60));

    if (ignores_fury(self))
    {
        ability_chance += 15;
    }

    if (self->unk2eb2 == 0 && ability_chance < 25)
    {
        ability_chance = 25;
    }

    if (count > 0 && func_0010CAA0(100) < ability_chance && self->unk2eb1 == 0 && self->unk2eb7 == 0 && self->unkcda == 0 &&
        (self->unk2eb2 == 0 || current >= maximum / 5))
    {
        s32 choice = func_0010CAA0(count);
        self->unkce0 = slots[choice];

        if (ranges[choice] != 0)
        {
            self->unkcd0 = 0;
        }
        else
        {
            self->unkcd0 = 1;
        }

        if (self->unkb84->character_id == 2 && skills[choice] >= 0x12)
        {
            float distance = get_gap(self, self->unk2e48);
            float max_distance = D_3DD0FC[skills[choice]];
            self->unkb88 = target;

            if (!(max_distance <= 0.0f) && !(distance <= max_distance))
            {
                FieldVec4A destination;
                self->unk758 = max_distance;

                if (find_reachable_place((BattleActor*)self, &destination, (s32)1))
                {
                    self->unka30 = destination;
                }

                start_moving(self);
                self->unk55f = 10;
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)self, (s32)10);
                self->func_slot104();
            }
        }
        else
        {
            func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unk2e48, skills[choice]);
        }

        clear_waiting(self);
        return 1;
    }

    s32 first = attack_kind != 0 ? 6 : 0;

    for (s32 i = first; i < first + 3; i++)
    {
        Battle284220Skill* action = self->unkbf8[i];

        if (action == 0 || action->unk18 * 8 < gap)
        {
            continue;
        }

        u8 step_flags = D_3DCFB0[character].flags[i];
        u32 elements = self->unk568;

        if (step_flags & 8)
        {
            continue;
        }

        if (!(step_flags & height_flags) && self->unk2ea9 >= 3)
        {
            self->unk2eb8 = 1;
            break;
        }

        if (attack_kind == 1 || is_fast_enough(self, i, target_fury, gap))
        {
            elements |= action->unk00;
            float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, elements);

            if (can_pay_attack_fury((Battle290590Object3*)self, i, 0, 0, 1.0f) != 0 && !(damage_rate <= 0.0f))
            {
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)target, i);
                clear_waiting(self);
                return 1;
            }
        }

        break;
    }

    return 0;
}

struct Battle285480ReachEntry
{
    float unk00;
    u8 unk04[0x10];
};

struct Battle285480Reach
{
    Battle285480ReachEntry entries[11];
};

class Battle285480Actor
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

    virtual void func_slot70();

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

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x1];
    u8 unk568;
    u8 unk569[0x1EF];
    float unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x64];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    u8 unkabc[0x4];
    s32 unkac0;
    u8 unkac4[0x2C];
    u8 unkaf0[16];
    u8 unkb00[132];
    LibCharacterRecord* unkb84;
    Battle285480Target* unkb88;
    u8 unkb8c[0x6C];
    Battle285480Skill* unkbf8[54];
    s8 unkcd0;
    u8 unkcd1[0x9];
    u8 unkcda;
    u8 unkcdb[0x5];
    s8 unkce0;
    u8 unkce1[0x77];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[36];
    Battle285480Reach unke1c[36];
    u8 unk2d0c[0x8];
    float unk2d14[11];
    float unk2d40[36];
    float unk2dd0;
    u8 unk2dd4[0x38];
    s32 unk2e0c;
    u8 unk2e10[0x12];
    s8 unk2e22;
    s8 unk2e23;
    s8 unk2e24;
    u8 unk2e25[0x20];
    u8 unk2e45;
    u8 unk2e46[0x2];
    Battle285480Target* unk2e48;
    u8 unk2e4c[0x5D];
    u8 unk2ea9;
    u8 unk2eaa[0x6];
    u8 unk2eb0;
    u8 unk2eb1;
    u8 unk2eb2;
    u8 unk2eb3[0x4];
    u8 unk2eb7;
    s8 unk2eb8;
};

struct Battle285480Target
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle285480Skill
{
    s32 unk00;
    u8 unk04[0x10];
    u16 unk14;
    u16 unk16;
    u16 unk18;
};

struct Battle285480Actors
{
    u8 unk00[0x78];
    Battle285480Target* unk78[11];
};

struct Battle285480Ground
{
    u8 unk00[0x78];
    void* unk78;
};

struct Battle285480Scene
{
    u8 unk00[0x6C];
    Battle285480Ground* unk6c;
    Battle285480Actors* unk70;
};

struct Battle285480Battle
{
    u8 unk00[0x18];
    Battle285480Scene* unk18;
};

s32 func_00408200(s32 value0, s32 value1, s32 value2, void* value3, void* value4, s32 value5, s32 value6, void* value7, s32 value8, s32 value9, s32 value10);

/**
 * @brief Get a character's record.
 * @param actor Character.
 * @return Character record.
 */
static inline LibCharacterRecord* get_record(Battle285480Actor* actor)
{
    return actor->unkb84;
}

/**
 * @brief Whether an actor acts whatever its fury is.
 * @param self Actor.
 * @return Whether it does.
 */
static inline bool ignores_fury(Battle285480Actor* self)
{
    return self->unk2eb0 == 0;
}

/**
 * @brief Slot of an actor in the scene's list.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle285480Target* actor)
{
    Battle285480Target** current = ((Battle285480Battle*)g_battle)->unk18->unk70->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle285480Actor* self, Battle285480Target* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Time until a skill connects, with the walk into its range.
 * @param self Attacker.
 * @param index Skill slot.
 * @param gap Distance to the target.
 * @return Time.
 */
static inline float skill_time(Battle285480Actor* self, s32 index, float gap)
{
    Battle285480Skill* skill = self->unkbf8[index];

    if (skill == 0)
    {
        return 2.0f;
    }

    float high = skill->unk16 * 8;

    if (high < gap)
    {
        return self->unk2d40[index] + (gap - high) / self->unk2dd0;
    }

    float low = skill->unk14 * 8;

    if (!(low <= gap))
    {
        return self->unk2d40[index] + (low - gap) / self->unk2dd0;
    }

    return self->unk2d40[index];
}

/**
 * @brief Whether a skill connects before a target acts.
 * @param self Attacker.
 * @param index Skill slot.
 * @param target Slot of the target.
 * @param gap Distance to the target.
 * @return Whether it does.
 */
static inline bool is_fast_enough(Battle285480Actor* self, s32 index, s32 target, float gap)
{
    return self->unk2d14[target] + skill_time(self, index, gap) < self->unke1c[self->unk2e45].entries[target].unk00;
}

/**
 * @brief Whether the ability in a slot can be paid for.
 * @param self Actor.
 * @param slot Ability slot.
 * @param scale Receives the damage scale, may be null.
 * @return Non-zero when it can be used.
 */
static inline s32 can_pay_slot(Battle285480Actor* self, s32 slot, float* scale)
{
    s32 cost;
    s32 cost2;

    if (scale != 0)
    {
        *scale = 0.0f;
    }

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->unkd8c[slot];

    if (ability <= 0 || ability > 0x8E)
    {
        return 0;
    }

    if (func_004095C0(ability, (void*)get_record(self), self->unkd58, 0, 0, 0, &cost, 0, &cost2, 0, 0) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, (Battle290620Object2*)scale, cost, 1.0f);
    }

    return 0;
}

/**
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle285480Actor* self)
{
    FieldVec4A direction;
    vu0_difference_xyz(&direction, &self->unkaf0, &self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(direction.z, direction.x);
}

/**
 * @brief Point an actor at its destination and start its movement.
 * @param self Actor.
 */
static inline void start_moving(Battle285480Actor* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, 1);
}

/**
 * @brief Clear an actor's waiting time.
 * @param self Actor.
 */
static inline void clear_waiting(Battle285480Actor* self)
{
    self->unk2e0c = 0;
    self->unk2e23 = 0;
    self->unk2e24 = 0;
}

/**
 * @brief Start an ability or attack on a target.
 *
 * It chooses an ability at random when the HP or MP allow it, and the first attack in reach otherwise.
 *
 * @param self Character.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param must_be_fast Whether it has to connect before the attack of the target.
 * @return 1 if something started.
 */
s32 start_planned_attack(Battle285480Actor* self, s32 attack_kind, Battle285480Target* target, bool must_be_fast)
{
    if (self->unk2eb0 != 0 && !(self->unk2eb0 == 1 && !(character_fury(self->unkb84) <= 25.0f)) &&
        !(self->unk2eb0 == 2 && !(character_fury(self->unkb84) <= 50.0f)))
    {
        return 0;
    }

    if (func_00290C00((BattlePlayerActor*)self))
    {
        return 0;
    }

    if (target == 0)
    {
        return 0;
    }

    if (is_actor_invincible((BattleActor*)target) != 0 && self->unk2ea9 >= 6)
    {
        return 0;
    }

    s32 index = find_actor(target);

    if (index < 0 || index > 11)
    {
        return 0;
    }

    float gap = get_gap(self, target);
    self->unk2e22 = 0;
    s32 character = self->unkb84->character_id - 1;
    s32 count = 0;
    s32 skills[4];
    s32 slots[4];
    u8 ranges[4];
    float ground;
    Battle285480Battle* battle = ((Battle285480Battle*)g_battle);
    void* ground_map = battle->unk18->unk6c->unk78;
    FieldVec4A position = target->unk60;

    bool found = battle_sample_ground_height((BattleStage*)ground_map, &position, (Battle265660Object3*)&ground);

    if (!found)
    {
        ground = 0.0f;
    }

    float height = target->unk60.y - ground;
    u8 height_flags = 4;

    if (height < -300.0f && height < -600.0f)
    {
        height_flags = 1;
    }

    if (height < -200.0f && !(height <= -350.0f))
    {
        height_flags = 3;
    }

    if (!(height <= -200.0f))
    {
        height_flags = 2;

        if (func_0010CAA0(100) < 30)
        {
            height_flags |= 4;
        }
    }

    if (!(height <= -140.0f))
    {
        height_flags = 6;
    }

    for (s32 slot = 0; slot < 4; slot++)
    {
        if (self->unkd8c[slot] <= 0 || self->unkd8c[slot] > 0x9A)
        {
            continue;
        }

        if (!(slot & 1))
        {
            if (!(gap < 500.0f))
            {
                continue;
            }
        }
        else if (gap < 500.0f)
        {
            continue;
        }

        u8 slot_range = is_far_slot(slot);
        s32 ability = self->unkd8c[slot];

        if (ability == 0x82 || ability == 0x81)
        {
            if (func_0010CAA0(100) < 50 && !(character_hp(self->unkb84) <= 50.0f))
            {
                s32 dash_ability = select_dash_attack((Battle276030Object*)self, slot, (Battle276030Object2*)target, 1, 0);

                if (dash_ability == 0x82)
                {
                    if (!(gap <= 100.0f) || self->unkd8c[slot] != dash_ability)
                    {
                        continue;
                    }

                    dash_ability = 0xD;
                }

                if (dash_ability == 0x81)
                {
                    if (!(gap <= 300.0f) || self->unkd8c[slot] != dash_ability)
                    {
                        continue;
                    }

                    dash_ability = 0xC;
                }

                if (dash_ability != 0)
                {
                    skills[count] = dash_ability;
                    slots[count] = slot;
                    ranges[count++] = slot_range;
                }
            }
        }
        else if (ability <= 0x80)
        {
            s32 action;

            if (ability < 0x1E)
            {
                action = ability + 0x11;
            }
            else
            {
                action = func_0040AE00(self->unkb84->character_id, ability) - 8;
            }

            if (action < 0)
            {
                continue;
            }

            if (self->unkd8c[slot] >= 0x1E)
            {
                u8 step_flags = D_3DD012[self->unkd8c[slot]];

                if (self->unk2ea9 >= 5 && step_flags == 0 && !(height_flags & 4))
                {
                    continue;
                }

                u32 elements = self->unk568;

                if (self->unkbf8[action] != 0)
                {
                    elements |= self->unkbf8[action]->unk00;
                    float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, elements);

                    if (slot_range == attack_kind && (!must_be_fast || is_fast_enough(self, action, index, gap) || func_0010CAA0(100) < 20))
                    {
                        if (can_pay_slot(self, slot, 0) != 0 && can_pay_slot_cost((Battle275CA0Object*)self, slot, 0, 0) != 0 && !(damage_rate <= 0.0f))
                        {
                            skills[count] = action;
                            slots[count] = slot;
                            ranges[count++] = slot_range;
                        }
                    }
                }
            }
            else if (self->unkd8c[slot] > 0 && self->unkd8c[slot] < 0x1E)
            {
                s32 power;
                s32 element;

                if (func_00408200(self->unkd8c[slot], 1, 1, get_record(self), &power, 0, 0, &element, 0, 0, 0) != 0)
                {
                    float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, element);

                    if (slot_range == attack_kind && (!must_be_fast || is_fast_enough(self, action, index, gap)))
                    {
                        if (can_pay_slot(self, slot, 0) != 0 && can_pay_slot_cost((Battle275CA0Object*)self, slot, 0, 0) != 0 && !(damage_rate <= 0.0f))
                        {
                            skills[count] = action;
                            slots[count] = slot;
                            ranges[count++] = slot_range;
                        }
                    }
                }
            }
        }
    }

    s32 current;
    s32 maximum;

    if (self->unkb84->character_id == 2 || self->unkb84->character_id == 9)
    {
        current = character_mp(self->unkb84);
        maximum = character_max_mp(self->unkb84);
    }
    else
    {
        current = character_hp(self->unkb84);
        maximum = character_max_hp(self->unkb84);
    }

    if (maximum == 1)
    {
        maximum = 1;
    }

    s32 ability_chance = current * 50 / maximum + 10;

    ability_chance = ee_movz(ability_chance, 60, (u8)(ability_chance < 60));

    if (ignores_fury(self))
    {
        ability_chance += 15;
    }

    if (self->unk2eb2 == 0 && ability_chance < 25)
    {
        ability_chance = 25;
    }

    if (count > 0 && func_0010CAA0(100) < ability_chance && self->unk2eb1 == 0 && self->unk2eb7 == 0 && self->unkcda == 0 &&
        (self->unk2eb2 == 0 || current > maximum / 5))
    {
        s32 choice = func_0010CAA0(count);
        self->unkce0 = slots[choice];

        if (ranges[choice] != 0)
        {
            self->unkcd0 = 0;
        }
        else
        {
            self->unkcd0 = 1;
        }

        if (self->unkb84->character_id == 2 && skills[choice] >= 0x12)
        {
            float distance = get_gap(self, self->unk2e48);
            float max_distance = D_3DD0FC[skills[choice]];
            self->unkb88 = target;

            if (!(max_distance <= 0.0f) && !(distance <= max_distance))
            {
                FieldVec4A destination;
                self->unk758 = max_distance;

                if (find_reachable_place((BattleActor*)self, &destination, 1))
                {
                    self->unka30 = destination;
                }

                start_moving(self);
                self->unk55f = 10;
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 10);
                self->func_slot104();
            }
        }
        else
        {
            func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unk2e48, skills[choice]);
        }

        clear_waiting(self);
        return 1;
    }

    s32 first = attack_kind != 0 ? 6 : 0;

    for (s32 i = first; i < first + 3; i++)
    {
        Battle285480Skill* action = self->unkbf8[i];

        if (action == 0 || action->unk18 * 8 < gap)
        {
            continue;
        }

        u8 step_flags = D_3DCFB0[character].flags[i];
        u32 elements = self->unk568;

        if (step_flags & 8)
        {
            continue;
        }

        if (!(step_flags & height_flags) && self->unk2ea9 >= 4)
        {
            self->unk2eb8 = 1;
            break;
        }

        elements |= action->unk00;
        float damage_rate = get_element_damage_rate(self, (Battle28FD00Object*)target, elements);

        if (can_pay_attack_fury((Battle290590Object3*)self, i, 0, 0, 1.0f) != 0 && !(damage_rate <= 0.0f))
        {
            func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)target, i);
            clear_waiting(self);
            return 1;
        }

        break;
    }

    return 0;
}

struct Battle286650Object
{
    u8 unk00[0x556];
    u8 unk556;
    u8 unk557[0x62D];
    LibCharacterRecord* unkb84;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Remember which support ability would help after a hit that did little damage.
 * @param self Character that attacked.
 * @param target Actor that was hit.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void record_failed_player_hit(BattlePlayerActor* self, Battle286650Object* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    if (is_ignored == 0 && (hp_damage > 0 || mp_damage > 0))
    {
        self->unk2e22 = 1;
        self->is_chain_decided = 0;
        s32 result2 = character_max_hp(target->unkb84);

        if (hp_damage < result2 / 30)
        {
            self->wants_attack_boost = 1;
        }

        if (!(self->attack_boost_timer <= 0.0f) && target->unk556 <= 0x80)
        {
            s32 result3 = character_max_hp(target->unkb84);

            if (hp_damage < result3 / 30)
            {
                self->defense_down_target = target;
            }
        }

        s32 result = character_max_hp(target->unkb84);
        s32 state = result / 0x19;

        if (hp_damage < state)
        {
            self->wants_all_boost = 1;
        }
    }
}
#pragma pop

/**
 * @brief Reset the parts of the plan that end when the state of a character changes.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattlePlayerActor::reset_plan_on_state_change(u8 new_state, u8 previous_state)
{
    if ((u32)(previous_state - 1) <= 1 || previous_state == 3)
    {
        is_walking_to_evade = 0;
    }

    if (previous_state >= 5 && new_state == 0)
    {
        is_plan_running = 0;
        is_following_up = 0;
        is_recovering_fury = 0;
    }

    if (new_state == 5 || new_state == 10 || new_state == 12 || new_state == 13)
    {
        action_time = 0.0f;
    }

    if (new_state == 6 || new_state == 7)
    {
        is_plan_running = 0;
        is_recovering_fury = 0;
    }
}

/**
 * @brief Remember the shortest time the current action needed, and end the plan.
 * @param unused Unused.
 * @param records_time Nonzero to remember the time.
 */
void BattlePlayerActor::record_action_time(BattleActor* unused, s32 records_time, s32)
{
    if (records_time)
    {
        s32 action = this->action;

        if (action >= 0 && action < 36)
        {
            float previous = unk2d40[action];
            float time = action_time;

            if (!(previous <= time) || previous == 0.0f)
            {
                unk2d40[action] = time;
            }
        }
    }

    is_following_up = 0;
    is_plan_running = 0;
    is_recovering_fury = 0;
    hit_streak = 0;
}

struct Battle286A30Object19
{
    u8 unk00[0x55E];
    u8 unk55e;
    u8 unk55f[0x2];
    u8 unk561;
    u8 unk562[0x622];
    LibCharacterRecord* unkb84;
};

struct Battle286A30Team
{
    u8 unk00[0x78];
    Battle286A30Object19* unk78[11];
};

/** What an actor has learned about one attack against one opponent. */
struct Battle286A30Memory
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
    u8 unk10;
    u8 unk11;
    u8 unk12;
};

struct Battle286A30Object18
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x290];
    Battle286A30Memory unke18[36][11];
    u8 unk2d08[0xC];
    float unk2d14[11];
    u8 unk2d40[0x9C];
    s32 unk2ddc[11];
    s32 unk2e08;
    u8 unk2e0c[0x4];
    s32 unk2e10;
    s32 unk2e14;
    u8 unk2e18[0x2];
    u8 unk2e1a;
    u8 unk2e1b[0x1];
    s8 unk2e1c;
    u8 unk2e1d[0x1];
    u8 unk2e1e;
    u8 unk2e1f[0x1];
    u8 unk2e20;
    u8 unk2e21[0x2F];
    u8 unk2e50;
    u8 unk2e51;
    u8 unk2e52[0x2];
    Battle286A30Object19* unk2e54;
    u8 unk2e58[0x20];
    float unk2e78;
    u8 unk2e7c[0x1A];
    s8 unk2e96;
    u8 unk2e97[0x1];
    s8 unk2e98;
    s8 unk2e99;
    s8 unk2e9a;
};

/**
 * @brief Find an actor's slot in the battle.
 * @param actor Actor.
 * @return Slot, or -1 when the actor is not in the list.
 */
static inline s32 find_slot(const Battle286A30Object19* actor)
{
    Battle286A30Object19** actors = ((Battle286A30Team*)g_battle->app->characters)->unk78;

    for (s32 i = 0; i < 11; i++)
    {
        if (actors[i] == actor)
        {
            return i;
        }
    }

    return -1;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Remember what an attacker did to a character, for the plans it makes later.
 *
 * It adjusts how likely a dodge is against this attack, and notes which support spells would help.
 *
 * @param self Character that was hit.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_blocked Nonzero if the hit was blocked.
 * TODO: My guess is that is_blocked separates magic from other hits, because it chooses between magic guard and defense.
 */
void record_player_damage(Battle286A30Object18* self, Battle286A30Object19* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_blocked)
{
    if (attacker == 0)
    {
        return;
    }

    s32 slot = find_slot(attacker);

    if (slot >= 11 && slot < 0)
    {
        return;
    }

    self->unk2ddc[slot] += hp_damage + mp_damage * 10;

    if (self->unk2e10 < hp_damage && hp_damage < character_max_hp(self->unkb84) * 2 / 3)
    {
        self->unk2e10 = hp_damage;
    }

    if (self->unk2e14 < mp_damage && mp_damage < character_max_mp(self->unkb84) * 2 / 3)
    {
        self->unk2e14 = mp_damage;
    }

    if (hp_damage > 0 || mp_damage > 0)
    {
        if (hp_damage > character_max_hp(self->unkb84) / 10)
        {
            self->unk2e96 = 1;
        }

        if (is_blocked == 0)
        {
            if (hp_damage > character_max_hp(attacker->unkb84) / 10 || mp_damage > character_max_mp(attacker->unkb84) / 10)
            {
                self->unk2e9a = 1;
            }
        }
        else
        {
            if (hp_damage > character_max_hp(attacker->unkb84) / 10 || mp_damage > character_max_mp(attacker->unkb84) / 10)
            {
                self->unk2e98 = 1;
            }

            if (hp_damage > character_max_hp(attacker->unkb84) / 15 || mp_damage > character_max_mp(attacker->unkb84) / 15)
            {
                self->unk2e99 = 1;
            }
        }

        if (self->unk2e78 < 2.0f)
        {
            self->unk2e08++;
        }
        else
        {
            self->unk2e08 = 1;
        }

        self->unk2e78 = 0.0f;
        s32 attacker_state = attacker->unk55e;

        if (self->unk2e1a != 0 && ((self->unk2e50 == 2 || self->unk2e50 == 3) || self->unk2e20 != 0) && attacker == self->unk2e54 && self->unk2e1e != 0)
        {
            if (self->unke18[self->unk2e51][slot].unk10 < 12)
            {
                self->unke18[self->unk2e51][slot].unk10++;
            }

            self->unke18[self->unk2e51][slot].unk0c += 0.3f;
            self->unke18[self->unk2e51][slot].unk00 += 100.0f;
        }
        else if (attacker_state == 5 || attacker_state == 0xC || attacker_state == 0xD || attacker_state == 0xA)
        {
            self->unke18[self->unk2e51][slot].unk00 += 100.0f;
        }

        if (self->unk2e50 == 2 && self->unk2e1a != 0 && self->unke18[self->unk2e51][slot].unk10 > 4)
        {
            self->unke18[self->unk2e51][slot].unk11 -= 10;

            if (self->unke18[self->unk2e51][slot].unk11 < 0)
            {
                self->unke18[self->unk2e51][slot].unk11 = 0;
            }
        }

        if (self->unk2e50 == 3 && self->unk2e1a != 0 && self->unke18[self->unk2e51][slot].unk10 > 4)
        {
            self->unke18[self->unk2e51][slot].unk12 -= 10;

            if (self->unke18[self->unk2e51][slot].unk12 < 0)
            {
                self->unke18[self->unk2e51][slot].unk12 = 0;
            }
        }

        if (self->unk2e50 == 4 && self->unk2e1a != 0 && self->unke18[self->unk2e51][slot].unk10 < 8)
        {
            self->unke18[self->unk2e51][slot].unk11 += 10;

            if (self->unke18[self->unk2e51][slot].unk11 > 100)
            {
                self->unke18[self->unk2e51][slot].unk11 = 100;
            }
        }

        if (self->unk2e50 == 5 && self->unk2e1a != 0 && self->unke18[self->unk2e51][slot].unk10 < 8)
        {
            self->unke18[self->unk2e51][slot].unk12 += 10;

            if (self->unke18[self->unk2e51][slot].unk12 > 100)
            {
                self->unke18[self->unk2e51][slot].unk12 = 100;
            }
        }

        if (attacker_state == 5 || attacker_state == 0xC || attacker_state == 0xD || attacker_state == 0xC)
        {
            s32 attacker_action = attacker->unk561;

            if (attacker_action < 0 || attacker_action >= 0x24)
            {
                return;
            }

            float distance = self->unk2d14[slot];

            if (!(self->unke18[attacker_action][slot].unk04 <= distance))
            {
                self->unke18[attacker_action][slot].unk04 = distance;
            }

            if (self->unk2ddc[slot] >= self->unke18[attacker_action][slot].unk08)
            {
                self->unke18[attacker_action][slot].unk08 = self->unk2ddc[slot];
            }
        }
    }

    self->unk2e20 = 0;
    self->unk2e1a = 0;
    self->unk2e1c = 0;
}
#pragma pop

struct Battle287720Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x660];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x230F];
    s8 unk2e97;
    s8 unk2e98;
    s8 unk2e99;
    s8 unk2e9a;
};

struct Battle287720Entry
{
    u8 unk00[0x10];
    u8 unk10;
    u8 unk11[0x3];
};

class Battle287720Object11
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

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88(s32 motion, const FieldVec4A* speed);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x480];
    float unk520;
    u8 unk524[0x3A];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x3];
    s8 unk563;
    u8 unk564[0x2];
    s8 unk566;
    u8 unk567[0x1F1];
    float unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x64];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    u8 unkabc[0x4];
    s32 unkac0;
    u8 unkac4[0x2C];
    FieldVec4A unkaf0;
    FieldVec4A unkb00;
    u8 unkb10[0x78];
    Battle287720Object* unkb88;
    u8 unkb8c[0x28C];
    Battle287720Entry unke18[36][11];
    u8 unk2d08[0x110];
    u8 unk2e18;
    u8 unk2e19[0x1];
    u8 unk2e1a;
    u8 unk2e1b[0x3];
    u8 unk2e1e;
    u8 unk2e1f;
    u8 unk2e20[0x24];
    u8 unk2e44;
    u8 unk2e45;
    u8 unk2e46[0x2];
    Battle287720Object* unk2e48;
    u8 unk2e4c[0x4];
    u8 unk2e50;
    u8 unk2e51;
    u8 unk2e52[0x2];
    Battle287720Object* unk2e54;
    u8 unk2e58[0x1C];
    s32 unk2e74;
    u8 unk2e78[0x4];
    float unk2e7c;
    s32 unk2e80;
    float unk2e84;
    u8 unk2e88[0x21];
    u8 unk2ea9;
    u8 unk2eaa;
};

struct Battle287720Actors
{
    u8 unk00[0x78];
    Battle287720Object* unk78[11];
};

struct Battle287720Scene
{
    u8 unk00[0x6C];
    BattleStageHolder* unk6c;
    Battle287720Actors* unk70;
};

struct Battle287720Game
{
    u8 unk00[0x18];
    Battle287720Scene* unk18;
};

struct Battle287720Range
{
    float unk00;
    float unk04;
};

extern Battle287720Range D_3DCF40[];

/**
 * @brief Slot of an actor in the scene's list.
 * @param actors Actors of the scene.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle287720Actors* actors, Battle287720Object* actor)
{
    Battle287720Object** current = actors->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Difference of two vectors.
 * @param vector Vector to subtract from.
 * @param other Vector to subtract.
 * @return Difference in x, y and z; w keeps the first vector's value.
 */
static inline FieldDelta make_delta_287720(const FieldVec4A& vector, const FieldVec4A& other)
{
    FieldDelta result = vector;
    float x = result.x;
    result.x = x - other.x;
    result.y -= other.y;
    result.z -= other.z;
    return result;
}

/**
 * @brief Turn the actor along its last move.
 * @param self Actor to turn.
 */
static inline void set_heading(Battle287720Object11* self, FieldVec4A* from, FieldVec4A* to)
{
    FieldVec4A heading;

    vu0_difference_xyz(&heading, from, to);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(heading.z, heading.x);
}

/**
 * @brief Start moving to the end of the path.
 * @param self Actor.
 */
static inline void start_moving(Battle287720Object11* self)
{
    set_heading(self, &self->unkaf0, &self->unkb00);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, (u8)1);
}

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle287720Object11* self, Battle287720Object* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Whether the actor's action is the long retreat.
 * @param self Actor to check.
 * @return Whether it is.
 */
static inline bool is_long_retreat(Battle287720Object11* self)
{
    return self->unk2e44 == 0xE;
}

/**
 * @brief Distance to keep, in multiples of a radius.
 * @param radius Radius of the opponent.
 * @param range Number of radii.
 * @return Distance.
 */
static inline float range_distance(float radius, float range)
{
    return range * radius;
}

/**
 * @brief Start what a character that the computer controls has planned.
 * @param self Character.
 * @return 1 if there was a plan to handle.
 */
s32 start_ally_plan(Battle287720Object11* self)
{
    if (self->unk2e44 == 0)
    {
        return 0;
    }

    s32 is_running = self->unk2e1a;
    s32 state = self->unk55e;

    if (is_running != 0)
    {
        self->unk2e44 = 0;
        return 0;
    }

    if (self->unk2e44 != 0xC)
    {
        if (self->unk2e48 == 0)
        {
            return 0;
        }

        if (state == 1 && self->unk2e18 == 0 && is_running == 0)
        {
            self->unk55f = 0;
            self->func_slot28();
            return 1;
        }
    }

    if (state != 0)
    {
        return 0;
    }

    Battle287720Actors* actors = (Battle287720Actors*)g_battle->app->characters;
    s32 slot = 0;
    Battle287720Object* target = self->unk2e48;

    if (target != 0)
    {
        slot = find_actor(actors, target);

        if (slot >= 11 || slot < 0)
        {
            return 0;
        }
    }

    Battle287720Entry* entry = &self->unke18[self->unk2e45][slot];
    bool started = false;

    switch (self->unk2e44)
    {
    case 1:
        started = true;
        break;
    case 2:
    case 3:
    case 0xE:
        if (self->unk2e1e == 0)
        {
            s32 dodge_level = entry->unk10;
            dodge_level = ee_movz(dodge_level, 12, dodge_level < 12);
            u8 order[4];
            float height;
            FieldDelta offset;
            FieldVec4A position;
            FieldDelta direction;
            const FieldVec4A* origin = &self->unk60;
            float distance = range_distance(self->unk2e48->unk520, D_3DCF40[dodge_level].unk00);
            const FieldVec4A* center = &self->unk2e48->unk60;

            if (is_long_retreat(self) && distance < 400.0f)
            {
                distance = 400.0f;
            }

            offset = make_delta_287720(*origin, *center);
            func_004CF5E0(&offset);
            offset.x *= distance;
            offset.z *= distance;
            *(FieldVec4A*)&direction = *(FieldVec4A*)&offset;
            self->unk2e1e = 1;

            if (!(D_3DCF40[dodge_level].unk04 <= 0.5f) || self->unk2e1f != 0)
            {
                if (func_0010CAA0(100) < 50)
                {
                    order[0] = 0;
                    order[1] = 1;
                    order[2] = 2;
                }
                else
                {
                    order[1] = 0;
                    order[0] = 1;
                    order[2] = 2;
                }
            }
            else
            {
                order[2] = 1;
                order[1] = 0;
                order[0] = 2;
            }

            order[3] = 3;
            bool is_moving_away = false;
            bool has_place = false;

            for (s32 attempt = 0; attempt < 3; attempt++)
            {
                for (s32 i = 0; i < 4; i++)
                {
                    if (self->unk2e44 != 0xE && i == 3)
                    {
                        continue;
                    }

                    switch (order[i])
                    {
                    case 0:
                        is_moving_away = false;
                        offset.x = -direction.z;
                        offset.z = direction.x;
                        offset.y = direction.y;
                        break;
                    case 1:
                        is_moving_away = false;
                        offset.x = direction.z;
                        offset.z = direction.x;
                        offset.y = direction.y;
                        break;
                    case 2:
                        is_moving_away = true;
                        *(FieldVec4A*)&offset = *(FieldVec4A*)&direction;
                        break;
                    case 3:
                        offset.x = -direction.x;
                        offset.z = -direction.z;
                        offset.y = -direction.y;
                        break;
                    }

                    self->unkb88 = 0;
                    position.x = origin->x + offset.x;
                    position.y = origin->y;
                    position.z = origin->z + offset.z;
                    position.w = 1.0f;
                    BattleState* battle = g_battle;
                    BattleStageHolder* stage = battle->app->stage_holder;

                    if (stage != 0)
                    {
                        void* ground = stage->stage;

                        if (ground != 0 && battle_sample_ground_height((BattleStage*)ground, &position, (Battle265660Object3*)&height))
                        {
                            position.y = height;
                        }
                    }

                    self->unka30 = position;

                    if (find_reachable_place((BattleActor*)self, &position, (s32)1))
                    {
                        has_place = true;
                        break;
                    }
                }

                if (has_place || self->unk2e44 != 0xE)
                {
                    break;
                }

                distance *= 0.5f;

                if (distance < 100.0f)
                {
                    break;
                }

                offset = make_delta_287720(*origin, *center);
                func_004CF5E0(&offset);
                offset.x *= distance;
                offset.z *= distance;
                // TODO: This hides the direction the loop reads, so the shorter distance is never used; it looks like a bug in the original.
                FieldVec4A direction = *(FieldVec4A*)&offset;
            }

            if (find_reachable_place((BattleActor*)self, &position, (s32)1))
            {
                FieldVec4A heading;
                s32 motion = 0;

                if ((dodge_level == 0 || self->unk2e44 == 0xE) && self->unk2ea9 >= 2 && self->unk2eaa >= 3)
                {
                    FieldVec4A facing;
                    FieldVec4A side;
                    func_004CCBE0(&self->unk90, &facing);
                    func_004CF5E0(&facing);
                    heading = *(FieldVec4A*)&offset;
                    func_004CF5E0(&heading);
                    float dot = heading.x * facing.x + heading.y * facing.y + heading.z * facing.z;
                    vu0_cross_xyz_unit_w(&side, &facing, &heading);

                    if (dot < -0.7f)
                    {
                        motion = 0xC;
                    }
                    else if (dot > -0.7f && dot < 0.7f)
                    {
                        if (side.y < 0.0f)
                        {
                            motion = 0xD;
                        }
                        else
                        {
                            motion = 0xE;
                        }
                    }
                }

                if (motion != 0)
                {
                    FieldVec4A speed = heading;
                    speed.x *= 22.0f;
                    speed.y = -7.5f;
                    speed.z *= 22.0f;
                    self->func_slot88(motion, &speed);
                }
                else
                {
                    if (is_moving_away)
                    {
                        self->unk2e1f = 0;
                    }

                    start_moving(self);
                    self->unk55f = 0;
                }

                self->unk2e18 = 1;
                started = true;
                self->unk2e74 = 0;
            }
        }

        break;
    case 7:
        if (battle_get_side((BattleActor*)self->unk2e48, self) != 0 &&
            start_planned_attack((Battle285480Actor*)self, 0, (Battle285480Target*)self->unk2e48, 0) != 0)
        {
            started = true;
        }

        break;
    case 4:
    case 5:
        if (battle_get_side((BattleActor*)self->unk2e48, self) != 0)
        {
            if (start_planned_attack((Battle285480Actor*)self, 0, (Battle285480Target*)self->unk2e48, 1) != 0)
            {
                started = true;
            }
            else if (start_planned_attack((Battle285480Actor*)self, 0, (Battle285480Target*)self->unk2e48, 0) != 0)
            {
                started = true;
            }
        }

        break;
    case 6:
        if (func_0010CAA0(100) < 70)
        {
            if (battle_get_side((BattleActor*)self->unk2e48, self) != 0)
            {
                if (start_planned_attack((Battle285480Actor*)self, 0, (Battle285480Target*)self->unk2e48, 0) == 0)
                {
                    if (start_planned_attack((Battle285480Actor*)self, 1, (Battle285480Target*)self->unk2e48, 0) != 0)
                    {
                        started = true;
                    }
                }
                else
                {
                    started = true;
                }
            }
            else if (start_planned_attack((Battle285480Actor*)self, 1, (Battle285480Target*)self->unk2e48, 0) == 0)
            {
                if (start_planned_attack((Battle285480Actor*)self, 0, (Battle285480Target*)self->unk2e48, 0) != 0)
                {
                    started = true;
                }
            }
            else
            {
                started = true;
            }
        }

        break;
    case 8:
        if (battle_get_side((BattleActor*)self->unk2e48, self) != 0 &&
            start_planned_attack((Battle285480Actor*)self, 1, (Battle285480Target*)self->unk2e48, 0) != 0)
        {
            started = true;
        }

        break;
    case 9:
        if (battle_get_side((BattleActor*)self->unk2e48, self) != 0 &&
            start_fast_attack((Battle284220Actor*)self, (s32)0, (Battle284220Target*)self->unk2e48, (0.0625f * self->unk2e48->unkb84->scaled_fury)) != 0)
        {
            started = true;
        }

        break;
    case 0xB:
    {
        clear_vector((LibVector4*)&self->unka30);
        self->unkb88 = self->unk2e48;
        self->unk563 = self->unk2e80;
        self->unk2e7c = 5.0f;
        float gap = get_gap(self, self->unk2e48);

        if (self->unk2e84 > 0.0f && gap > self->unk2e84)
        {
            FieldVec4A place;
            self->unk758 = self->unk2e84;

            if (find_reachable_place((BattleActor*)self, &place, (s32)1))
            {
                self->unka30 = place;
            }

            start_moving(self);
            self->unk55f = 0xB;
        }
        else
        {
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0xB);
        }

        started = true;

        switch (self->unk2e80)
        {
        case 0x16:
            self->unk2e48->unk2e98 = 0;
            break;
        case 0x15:
            self->unk2e48->unk2e97 = 0;
            break;
        case 0x17:
            self->unk2e48->unk2e99 = 0;
            break;
        case 0x1A:
            self->unk2e48->unk2e9a = 0;
            break;
        }

        break;
    }
    case 0xD:
        if (self->unk2e1e == 0)
        {
            float height;
            FieldDelta offset;
            FieldVec4A position;
            FieldVec4A direction;
            const FieldVec4A* origin = &self->unk60;

            float distance = 500.0f;
            offset = make_delta_287720(self->unk2e48->unk60, self->unk60);
            func_004CF5E0(&offset);
            offset.x *= distance;
            offset.z *= distance;
            direction = *(FieldVec4A*)&offset;
            self->unk2e1e = 1;
            self->unkb88 = 0;
            position.x = origin->x + offset.x;
            position.y = origin->y;
            position.z = origin->z + offset.z;
            position.w = 1.0f;
            BattleState* battle = g_battle;
            BattleStageHolder* stage = battle->app->stage_holder;

            if (stage != 0)
            {
                void* ground = stage->stage;

                if (ground != 0 && battle_sample_ground_height((BattleStage*)ground, &position, (Battle265660Object3*)&height))
                {
                    position.y = height;
                }
            }

            self->unka30 = position;

            if (find_reachable_place((BattleActor*)self, &position, (s32)1))
            {
                start_moving(self);
                self->unk55f = 0;
                self->unk2e18 = 1;
                started = true;
                self->unk2e74 = 0;
            }
        }

        break;
    }

    if (started)
    {
        self->unk2e1a = 1;
        self->unk2e50 = self->unk2e44;
        self->unk2e51 = self->unk2e45;
        self->unk2e54 = self->unk2e48;
    }

    return 1;
}

/** What a character controlled by the game does next. */
enum BattlePlan
{
    BATTLE_PLAN_NONE = 0,
    BATTLE_PLAN_GUARD = 1,
    BATTLE_PLAN_DODGE_HEAVY = 2,
    BATTLE_PLAN_DODGE_LIGHT = 3,
    BATTLE_PLAN_PUNISH_HEAVY = 4,
    BATTLE_PLAN_PUNISH_LIGHT = 5,
    BATTLE_PLAN_ATTACK = 6,
    BATTLE_PLAN_LIGHT_ATTACK = 7,
    BATTLE_PLAN_HEAVY_ATTACK = 8,
    BATTLE_PLAN_APPROACH = 9,
    BATTLE_PLAN_GUARD_SKILL = 10,
    BATTLE_PLAN_USE_SKILL = 11,
    BATTLE_PLAN_WAIT = 12,
    BATTLE_PLAN_BACK_OFF = 13,
    BATTLE_PLAN_RETREAT = 14
};

struct Battle2884C0Skill
{
    u8 unk00[0x6A];
    u8 is_heavy;
};

struct Battle2884C0Entry
{
    float range;
    float hit_time;
    s32 priority;
    u8 unk0c[0x5];
    u8 heavy_dodge_bonus;
    u8 light_dodge_bonus;
    u8 unk13[0x1];
};

struct Battle2884C0EntryRow
{
    Battle2884C0Entry entries[11];
};

struct Battle2884C0Actor
{
    u8 unk00[0x60];
    FieldVec4A position;
    u8 unk70[0x30];
    FieldVec4A velocity;
    u8 unkb0[0x470];
    float radius;
    u8 unk524[0x1D];
    BattleFlagBits unk541;
    u8 unk542[0x3];
    BattleFlagBits unk545;
    u8 unk546[0xD];
    u8 controller;
    u8 unk554[0x2];
    u8 unk556;
    u8 unk557[0x2];
    u8 unk559;
    u8 unk55a[0x4];
    u8 state;
    u8 unk55f[0x2];
    u8 action;
    u8 unk562[0xA];
    u8 unk56c;
    u8 unk56d;
    u8 unk56e[0x5E];
    s32 statuses;
    u8 unk5d0[0x140];
    float unk710;
    u8 unk714[0x470];
    LibCharacterRecord* record;
    Battle2884C0Actor* target;
    u8 unkb8c[0x6C];
    Battle2884C0Skill* skills[36];
    u8 unkc88[0x4A];
    u8 unkcd2;
    u8 unkcd3[0x5];
    u8 unkcd8;
    u8 unkcd9;
    u8 unkcda;
    u8 unkcdb[0x1];
    u8 unkcdc;
    u8 unkcdd;
    u8 unkcde[0x5];
    u8 unkce3;
    u8 unkce4[0x134];
    Battle2884C0EntryRow threats[36];
    u8 seen_states[12];
    float state_times[47];
    float speed;
    float time;
    float hold_time;
    float still_times[11];
    s32 unk2e08;
    s32 unk2e0c;
    s32 low_hp;
    s32 low_mp;
    u8 moving;
    u8 speed_known;
    u8 acting;
    u8 unk2e1b[0x1];
    u8 unk2e1c;
    u8 mode;
    u8 evading;
    u8 follow_up;
    u8 following_up;
    u8 unk2e21[0x1];
    u8 unk2e22;
    u8 holds;
    u8 hold_decided;
    u8 gave_up_recovery;
    u8 unk2e26[0x2];
    float cooldowns[5];
    float sight_range;
    float mode_time;
    u8 plan;
    u8 plan_action;
    u8 unk2e46[0x2];
    Battle2884C0Actor* plan_target;
    Battle2884C0Actor* unk2e4c;
    u8 unk2e50[0x10];
    FieldVec4A last_position;
    float idle_time;
    u8 unk2e74[0x8];
    float unk2e7c;
    u8 unk2e80[0x8];
    u8 reacts_to_light;
    u8 reacts_to_heavy;
    u8 dodges;
    u8 punishes;
    u8 follows_up;
    u8 attacks;
    s16 light_dodge_chance;
    s16 heavy_dodge_chance;
    s16 approach_chance;
    s16 attack_chance;
    u8 unk2e96[0x6];
    Battle2884C0Actor* fast_enemy;
    Battle2884C0Actor* unk2ea0;
    u8 unk2ea4[0x4];
    u8 unk2ea8;
    u8 unk2ea9;
    u8 unk2eaa;
    u8 unk2eab[0x1];
    s16 hold_chance;
    s16 react_chance;
    u8 fury_policy;
    u8 unk2eb1;
    u8 unk2eb2;
    u8 unk2eb3[0x1];
    u8 unk2eb4;
    u8 unk2eb5;
    u8 unk2eb6;
    u8 unk2eb7;
    u8 unk2eb8;
    u8 unk2eb9[0x1F];
    float enemy_speed;
    u8 unk2edc[0x35];
    u8 enemy_speed_known;
    u8 unk2f12[0x6];
    u8 unk2f18;
};

struct Battle2884C0Actors
{
    u8 unk00[0x78];
    Battle2884C0Actor* unk78[11];
};

struct Battle2884C0Scene
{
    u8 unk00[0x70];
    Battle2884C0Actors* unk70;
};

struct Battle2884C0Battle
{
    u8 unk00[0x18];
    Battle2884C0Scene* unk18;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle2884C0Actor* self, Battle2884C0Actor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->position;
    const FieldVec4A* position = &other->position;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->radius;
    float own_radius = self->radius;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Set an actor's restart flag.
 * @param actor Actor.
 * @param restarted New value.
 * @return Previous value.
 */
static inline u8 set_restarted(Battle2884C0Actor* actor, u8 restarted)
{
    u8 previous = actor->unk545.ignores_gravity;
    actor->unk545.ignores_gravity = restarted;
    return previous;
}

/**
 * @brief Get a skill of an actor.
 * @param actor Actor.
 * @param index Skill slot.
 * @return Skill, or null when the slot is empty.
 */
static inline Battle2884C0Skill* get_skill(Battle2884C0Actor* actor, s32 index)
{
    Battle2884C0Skill** skills = actor->skills;
    return skills[index];
}

/**
 * @brief Limit a chance to 0 through 100 percent.
 * @param chance Chance.
 * @return Limited chance.
 */
static inline s32 limit_chance(s32 chance)
{
    chance = ee_movz(chance, 100, (u8)(chance < 100));
    chance = ee_movn(chance, 0, (u8)(chance < 0));
    return chance;
}

/**
 * @brief Speed an actor moves at.
 * @param actor Actor.
 * @return Speed, or zero before it has been measured.
 */
static inline float get_speed(const Battle2884C0Actor* actor)
{
    if (actor->enemy_speed_known != 0)
    {
        return actor->enemy_speed;
    }

    return 0.0f;
}

/**
 * @brief Roll a chance.
 * @param chance Chance in percent.
 * @return Whether it came up.
 */
static inline bool roll_chance(const s16& chance)
{
    if (func_0010CAA0(100) < chance)
    {
        return true;
    }

    return false;
}

/**
 * @brief Whether a character's HP is above a fraction of its maximum.
 * @param record Character record.
 * @param divisor Divisor of the maximum.
 * @return Whether the HP is higher.
 */
static inline bool is_hp_above(LibCharacterRecord* record, s32 divisor)
{
    s32 hp = character_hp(record);
    return character_max_hp(record) / divisor < hp;
}

/**
 * @brief Decide once whether an actor holds a button, and for how long.
 * @param self Actor.
 * @param buttons Buttons of the attack.
 */
static inline void decide_hold(Battle2884C0Actor* self, const u8& buttons)
{
    if (self->hold_decided == 0)
    {
        self->hold_decided = 1;
        self->holds = roll_chance(self->hold_chance);

        if (self->holds != 0 && (buttons & 0x30) && self->hold_time == 0.0f)
        {
            self->hold_time = 0.5f + 0.6f * self->hold_chance;

            if (self->fury_policy == 1)
            {
                self->hold_time *= 0.8f;
            }

            if (self->fury_policy == 2)
            {
                self->hold_time *= 0.5f;
            }
        }
    }
}

/**
 * @brief Plan what an actor does next.
 * @param self Actor.
 * @param kind BATTLE_PLAN_ value.
 * @param action Action it reacts to.
 * @param target Target.
 */
static inline void set_plan(Battle2884C0Actor* self, s32 kind, s32 action, Battle2884C0Actor* target)
{
    self->plan = kind;
    self->plan_action = action;
    self->plan_target = target;
}

/**
 * @brief Plan what an actor does next and end its pause if it stands still.
 * @param self Actor.
 * @param kind BATTLE_PLAN_ value.
 * @param target Target.
 */
static inline void start_plan(Battle2884C0Actor* self, s32 kind, Battle2884C0Actor* target)
{
    set_plan(self, kind, 0, target);

    if (self->state == 0)
    {
        self->acting = 0;
    }
}

/**
 * @brief Plan a retreat and end the pause of an actor that stands still.
 * @param self Actor.
 * @param kind BATTLE_PLAN_ value.
 * @param target Target.
 */
static inline void start_retreat(Battle2884C0Actor* self, s32 kind, Battle2884C0Actor* target)
{
    set_plan(self, kind, 0, target);

    if (self->state == 0)
    {
        self->acting = 0;
        self->evading = 0;
    }
}

/**
 * @brief Decide what a party member the player doesn't control does next.
 *
 * Follows the attacks of the other side and plans a guard, a dodge or a counterattack for the most important one that can still
 * hit. Without such an attack it plans an attack, an approach or a skill, or a retreat to recover.
 * @param self Character.
 */
void plan_ally_action(Battle2884C0Actor* self)
{
    if (D_1B6690 == 0.0f)
    {
        return;
    }

    if (self->low_hp == 0)
    {
        self->low_hp = character_max_hp(self->record) / 8;
        self->low_mp = character_max_mp(self->record) / 16;
    }

    Battle2884C0Actors* actors = (Battle2884C0Actors*)g_battle->app->characters;
    s32 side = self->unk559 == 0 ? 1 : 0;
    float fury = character_fury(self->record);
    s32 attackers = 0;
    self->plan = BATTLE_PLAN_NONE;
    self->plan_target = 0;
    self->time += D_1B6690;
    self->mode_time += D_1B6690;
    s32 priority = 0;

    if (self->speed_known == 0 && self->state == 1)
    {
        const FieldVec4A* position = &self->position;
        float distance = vector_distance(&self->last_position, position);

        if (!(distance <= 2.0f))
        {
            self->speed = distance / D_1B6690;
            self->speed_known = 1;
        }
    }

    for (s32 i = 0; i < 5; i++)
    {
        if (!(self->cooldowns[i] <= 0.0f))
        {
            self->cooldowns[i] -= D_1B6690;
            self->cooldowns[i] = ee_max(self->cooldowns[i], 0.0f);
        }
    }

    if (!(self->hold_time <= 0.0f))
    {
        self->hold_time -= D_1B6690;
        self->hold_time = ee_max(self->hold_time, 0.0f);
    }

    self->last_position = self->position;
    float own_fury = character_fury(self->record);

    if (self->state == 0)
    {
        self->idle_time += D_1B6690;

        if (self->acting != 0 && ((self->evading != 0 && !(self->idle_time <= 10.0f)) || (self->evading == 0 && !(self->idle_time <= 0.2f)) ||
                                  (self->unk2e1c != 0 && !(self->idle_time <= 0.2f) && !(own_fury < 80.0f))))
        {
            self->acting = 0;
            self->unk2e1c = 0;
        }
    }
    else
    {
        self->idle_time = 0.0f;
    }

    if (self->unkcd2 == 0 && self->unk2ea8 < 5)
    {
        if (self->record->character_id == 3 && (self->state == 2 || self->state == 3) && self->unkcd9 != 0 && func_0010CAA0(100) < 30 && !(own_fury <= 50.0f) &&
            self->unk2ea9 >= 3)
        {
            self->target = (Battle2884C0Actor*)find_ally_target((Battle281870Object4*)self, 1);

            if (self->target != 0)
            {
                self->unkce3 |= self->unkcdd;
            }
        }

        if (self->state == 5 || self->state == 0xA)
        {
            if (!(self->hold_time <= 0.0f))
            {
                if (self->unkcd9 != 0)
                {
                    self->unkce3 |= self->unkcdd;
                }
                else if (self->unkcd8 != 0)
                {
                    self->unkce3 |= self->unkcdc;
                }
            }

            if (self->unk2e22 != 0 &&
                (self->fury_policy == 0 || (self->fury_policy == 1 && !(own_fury <= 25.0f)) || (self->fury_policy == 2 && !(own_fury <= 60.0f))))
            {
                if (self->unkcd9 != 0 && (self->unkcd8 == 0 || func_0010CAA0(100) < 15))
                {
                    decide_hold(self, self->unkcdd);

                    if (self->holds != 0)
                    {
                        self->unk2e0c++;
                        self->holds = 0;

                        if (self->target != 0)
                        {
                            self->unkce3 |= self->unkcdd;
                        }

                        self->unk2e22 = 0;
                    }
                }
                else if (self->unkcd8 != 0)
                {
                    if (self->unk2eb7 == 0 && self->unk2eb1 == 0 && self->unkcda == 0 && (self->unk2eb2 == 0 || is_hp_above(self->record, 5)))
                    {
                        decide_hold(self, self->unkcdc);

                        if (self->holds != 0)
                        {
                            self->holds = 0;
                            self->unk2e0c = 0;

                            if (self->target != 0)
                            {
                                self->unkce3 |= self->unkcdc;
                            }

                            self->unk2e22 = 0;
                        }
                    }
                }
                else
                {
                    self->hold_time = 0.0f;
                    self->holds = 0;
                    self->hold_decided = 0;
                }
            }
        }
    }

    if (!(self->unk2e7c <= 0.0f))
    {
        self->unk2e7c -= D_1B6690;
        self->unk2e7c = ee_max(self->unk2e7c, 0.0f);
    }

    Battle2884C0Actor* nearest = 0;
    float nearest_gap = 1e30f;
    s32 hp_step = character_max_hp(self->record) / 20;
    // TODO: the MP margin is taken from the HP, looks like an original bug.
    s32 mp_step = character_max_hp(self->record) / 20;
    s32 cautious = 0;

    switch (self->mode)
    {
    case 0:
        if (self->unk2eaa >= 2 && (self->record->character_id == 2 || self->record->character_id == 9 || self->unk2ea8 > 0) &&
            (character_hp(self->record) < self->low_hp + hp_step || character_mp(self->record) < self->low_mp + mp_step))
        {
            if (self->gave_up_recovery == 0)
            {
                self->mode = 1;
                self->mode_time = 0.0f;
            }

            break;
        }

        self->gave_up_recovery = 0;

        for (s32 i = 0; i < 11; i++)
        {
            Battle2884C0Actor* enemy = actors->unk78[i];

            if (enemy == 0 || battle_get_side((BattleActor*)enemy, self) != side || battle_actor_is_down((BattleActor*)enemy) ||
                is_out_of_battle((const BattleObjectB84*)enemy))
            {
                continue;
            }

            if (cautious != 0 && enemy->controller == 2 && func_0010CAA0(100) < 98)
            {
                continue;
            }

            if (enemy->unk2f18 != 0 && enemy->unk556 <= 0x80 && !(character_status_flags(enemy->record) & CHARACTER_STATUS_40))
            {
                self->unk2ea0 = enemy;
            }

            if (!(get_speed(enemy) < 666.0f) && enemy->unk556 <= 0x80 && enemy->unk710 == 0.0f)
            {
                self->fast_enemy = enemy;
            }

            s32 state = enemy->state;
            float gap = get_gap(self, enemy);

            if (state != self->seen_states[i] || set_restarted(enemy, false))
            {
                self->seen_states[i] = state;

                if (state == 0)
                {
                    self->evading = 0;
                    self->acting = 0;
                    self->unk2e1c = 0;
                }

                if (state == 0 || state == 1)
                {
                    self->still_times[i] = 0.0f;
                }

                self->state_times[i] = 0.0f;
            }
            else
            {
                self->state_times[i] += D_1B6690;
            }

            if (enemy->target == self && !(nearest_gap <= gap) && gap < 1000.0f)
            {
                nearest_gap = gap;
                nearest = enemy;
            }

            if ((state == 5 || state == 0xC || state == 0xD || state == 0xA) && enemy->target == self)
            {
                s32 action = enemy->action;

                if (action < 0 || action >= 36)
                {
                    continue;
                }

                attackers++;
                Battle2884C0Skill* skill = get_skill(enemy, action);
                u8 kind = 0;

                if (skill != 0)
                {
                    kind = skill->is_heavy;
                }

                if (self->acting != 0)
                {
                    if (self->state == 0 && self->follow_up != 0 && self->evading != 0 && self->moving == 0)
                    {
                        if ((self->follow_up & 0xFF) == 1)
                        {
                            self->plan = BATTLE_PLAN_LIGHT_ATTACK;
                        }

                        if (self->follow_up == 2)
                        {
                            self->plan = BATTLE_PLAN_HEAVY_ATTACK;
                        }

                        if (self->follow_up == 3)
                        {
                            self->plan = BATTLE_PLAN_APPROACH;
                        }

                        self->plan_action = action;
                        self->plan_target = enemy;
                        self->follow_up = 0;
                        self->following_up = 1;
                        self->acting = 0;
                        self->unk2e1c = 0;
                    }

                    continue;
                }

                if (gap < self->threats[action].entries[i].range)
                {
                    float remaining = self->threats[action].entries[i].hit_time - self->state_times[i];

                    if (kind == 0)
                    {
                        if (self->reacts_to_light != 0 && self->cooldowns[4] == 0.0f)
                        {
                            self->cooldowns[4] = 0.5f;

                            if (func_0010CAA0(100) < self->react_chance)
                            {
                                if ((!(fury + 66.0f * remaining < 100.0f) || !(fury < 100.0f)) && self->unk541.slows_in_air != 0)
                                {
                                    if (priority < self->threats[action].entries[i].priority)
                                    {
                                        priority = self->threats[action].entries[i].priority;
                                        set_plan(self, BATTLE_PLAN_GUARD, action, enemy);
                                    }
                                }
                                else if (priority == 0 && self->plan == BATTLE_PLAN_NONE)
                                {
                                    // TODO: the clamped chance isn't used, looks like an original bug.
                                    s32 chance = limit_chance(self->light_dodge_chance + self->threats[action].entries[i].light_dodge_bonus - 50);

                                    if (func_0010CAA0(100) < self->light_dodge_chance &&
                                        self->state_times[i] < self->threats[action].entries[i].hit_time - 0.4f)
                                    {
                                        priority = self->threats[action].entries[i].priority;
                                        set_plan(self, BATTLE_PLAN_DODGE_LIGHT, action, enemy);
                                    }
                                    else
                                    {
                                        priority = self->threats[action].entries[i].priority;
                                        set_plan(self, BATTLE_PLAN_PUNISH_LIGHT, action, enemy);
                                    }
                                }
                            }
                        }
                    }
                    else if (self->reacts_to_heavy != 0 && self->cooldowns[4] == 0.0f)
                    {
                        self->cooldowns[4] = 0.5f;

                        if (func_0010CAA0(100) < self->react_chance)
                        {
                            s32 chance = limit_chance(self->heavy_dodge_chance + self->threats[action].entries[i].heavy_dodge_bonus - 50);

                            if (self->dodges && func_0010CAA0(100) < chance && self->state_times[i] < self->threats[action].entries[i].hit_time - 0.4f)
                            {
                                if (priority < self->threats[action].entries[i].priority)
                                {
                                    priority = self->threats[action].entries[i].priority;
                                    set_plan(self, BATTLE_PLAN_DODGE_HEAVY, action, enemy);

                                    if (self->follows_up != 0 && func_0010CAA0(100) < self->hold_chance)
                                    {
                                        if (func_0010CAA0(100) < 10)
                                        {
                                            self->follow_up = 2;
                                        }
                                        else
                                        {
                                            self->follow_up = 1;
                                        }
                                    }
                                }
                            }
                            else if (self->punishes != 0 && func_0010CAA0(100) < self->hold_chance)
                            {
                                if (priority < self->threats[action].entries[i].priority)
                                {
                                    priority = self->threats[action].entries[i].priority;
                                    set_plan(self, BATTLE_PLAN_PUNISH_HEAVY, action, enemy);
                                }
                            }
                        }
                    }
                }
            }
            else if (gap <= self->sight_range && priority == 0 && self->plan == BATTLE_PLAN_NONE && self->record->character_id != 2 &&
                     self->record->character_id != 9)
            {
                if (self->attacks != 0)
                {
                    if (state == 6)
                    {
                        if (enemy->unk56c == 2)
                        {
                            if (!(vector_length(&enemy->velocity) <= 5.0f))
                            {
                                set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
                            }
                        }
                        else if (self->unk56d == 0)
                        {
                            set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
                        }
                    }
                    else if (state == 7)
                    {
                        if (!(vector_length(&enemy->velocity) <= 3.0f))
                        {
                            set_plan(self, BATTLE_PLAN_LIGHT_ATTACK, 0, enemy);
                        }
                    }
                    else if (state == 9 || state == 0xB)
                    {
                        set_plan(self, BATTLE_PLAN_HEAVY_ATTACK, 0, enemy);
                    }
                    else if (enemy->statuses & 0x1F)
                    {
                        set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
                    }
                }

                if (state == 0 && self->cooldowns[0] == 0.0f)
                {
                    self->cooldowns[0] = 0.1f;

                    if (func_0010CAA0(100) < self->approach_chance)
                    {
                        set_plan(self, BATTLE_PLAN_APPROACH, 0, enemy);
                    }
                }
            }
        }

        break;
    case 1:
        if (character_hp(self->record) >= self->low_hp + hp_step && character_mp(self->record) >= self->low_mp + mp_step)
        {
            self->mode = 0;
            self->mode_time = 0.0f;
        }
        else if (!(self->mode_time <= 60.0f))
        {
            self->mode = 0;
            self->gave_up_recovery = 1;
            self->mode_time = 0.0f;
        }
        else
        {
            Battle2884C0Actor* target = 0;
            float target_gap = 1e30f;

            for (s32 i = 0; i < 11; i++)
            {
                Battle2884C0Actor* enemy = actors->unk78[i];

                if (enemy == 0 || battle_get_side((BattleActor*)enemy, self) != side || battle_actor_is_down((BattleActor*)enemy) ||
                    is_out_of_battle((const BattleObjectB84*)enemy))
                {
                    continue;
                }

                float gap = get_gap(self, enemy);

                if (!(target_gap <= gap) && gap < 1200.0f)
                {
                    target_gap = gap;
                    target = enemy;
                }
            }

            if (target != 0)
            {
                start_retreat(self, BATTLE_PLAN_RETREAT, target);
            }
        }

        break;
    case 2:
    {
        Battle2884C0Actor* target = 0;
        float target_gap = 1e30f;

        for (s32 i = 0; i < 11; i++)
        {
            Battle2884C0Actor* enemy = actors->unk78[i];

            if (enemy == 0 || battle_get_side((BattleActor*)enemy, self) != side || battle_actor_is_down((BattleActor*)enemy) ||
                is_out_of_battle((const BattleObjectB84*)enemy))
            {
                continue;
            }

            float gap = get_gap(self, enemy);

            if (!(target_gap <= gap) && gap < 800.0f)
            {
                target_gap = gap;
                target = enemy;
            }
        }

        if (target != 0 && self->mode_time < 30.0f)
        {
            start_retreat(self, BATTLE_PLAN_RETREAT, target);
        }
        else
        {
            self->mode = 0;
            priority = 1;
            self->plan = BATTLE_PLAN_USE_SKILL;
            self->plan_action = 0;
            self->plan_target = self->unk2e4c;
        }

        break;
    }
    }

    if (self->mode == 0)
    {
        if (nearest != 0 && self->unk2e08 > 5 && own_fury < 80.0f)
        {
            set_plan(self, BATTLE_PLAN_LIGHT_ATTACK, 0, nearest);
        }

        if (priority == 0 && self->unk2eb4 != 0 && self->unk2eb7 == 0 && plan_healing_spell((Battle2837D0Object2*)self) != 0)
        {
            priority = 1;
        }

        if (priority == 0 && self->unk2eb5 != 0 && self->unk2eb7 == 0 && plan_support_spell((Battle282A00Object8*)self) != 0)
        {
            priority = 1;
        }

        if (priority == 0 &&
            (own_fury < 20.0f || (own_fury < 30.0f && self->plan == BATTLE_PLAN_NONE) || (own_fury <= 40.0f && self->fury_policy == 1) ||
             (own_fury <= 50.0f && self->fury_policy == 2)) &&
            self->unk2eaa >= 3)
        {
            if (nearest != 0)
            {
                if (get_gap(self, nearest) < 800.0f)
                {
                    set_plan(self, BATTLE_PLAN_RETREAT, 0, nearest);
                    self->unk2e1c = 1;
                }
            }
            else
            {
                set_plan(self, BATTLE_PLAN_NONE, 0, 0);
            }
        }

        if (priority == 0 && (self->record->character_id == 2 || self->record->character_id == 9) && self->unk2eaa >= 2 && nearest != 0 &&
            get_gap(self, nearest) < 1200.0f)
        {
            set_plan(self, BATTLE_PLAN_RETREAT, 0, nearest);
        }

        if (self->unk2eb8 != 0)
        {
            Battle2884C0Actor* target = (Battle2884C0Actor*)find_ally_target((Battle281870Object4*)self, 0);

            if (target != 0)
            {
                switch (compare_attack_range((Battle281D40Object4*)self, (BattleActor*)target))
                {
                case 1:
                    start_retreat(self, BATTLE_PLAN_RETREAT, target);
                    break;
                case 2:
                    start_retreat(self, BATTLE_PLAN_BACK_OFF, target);
                    break;
                }
            }
        }

        if (priority == 0 && self->plan == BATTLE_PLAN_NONE && self->cooldowns[1] == 0.0f)
        {
            self->cooldowns[1] = 0.08f;

            if (!(own_fury <= 40.0f))
            {
                Battle2884C0Actor* target = (Battle2884C0Actor*)find_ally_target((Battle281870Object4*)self, 1);

                if (target != 0)
                {
                    if (func_0010CAA0(100) < self->attack_chance)
                    {
                        if (func_0010CAA0(100) < 50 && self->unk2eb6 != 0 && self->unk2eb7 == 0 &&
                            plan_attack_spell((Battle2822A0Object4*)self, (BattleActor*)target) != 0)
                        {
                            priority = 1;
                        }

                        if (priority == 0)
                        {
                            if (!(character_fury(target->record) <= 80.0f) && func_0010CAA0(100) < 95)
                            {
                                start_plan(self, BATTLE_PLAN_HEAVY_ATTACK, target);
                            }
                            else
                            {
                                start_plan(self, BATTLE_PLAN_LIGHT_ATTACK, target);
                            }
                        }
                    }
                    else if (self->record->character_id == 2 || self->record->character_id == 9)
                    {
                        if (func_0010CAA0(100) < 30 && self->unk2eb6 != 0 && self->unk2eb7 == 0 &&
                            plan_attack_spell((Battle2822A0Object4*)self, (BattleActor*)target) != 0)
                        {
                            priority = 1;
                        }
                    }
                }
            }
        }
    }
    else if (self->mode == 1)
    {
        if (priority == 0 && self->unk2eb4 != 0 && self->unk2eb7 == 0)
        {
            plan_healing_spell((Battle2837D0Object2*)self);
        }
    }
}

struct Battle28A6E0Object
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x2295];
    s8 unk2e1d;
    u8 unk2e1e[0x22];
    s32 unk2e40;
    u8 unk2e44[0x44];
    s8 unk2e88;
    s8 unk2e89;
    s8 unk2e8a;
    s8 unk2e8b;
    s8 unk2e8c;
    u8 unk2e8d[0x7];
    s16 unk2e94;
    u8 unk2e96[0x12];
    u8 unk2ea8;
    u8 unk2ea9;
    u8 unk2eaa;
    u8 unk2eab[0x1];
    s16 unk2eac;
    s16 unk2eae;
    s8 unk2eb0;
    s8 unk2eb1;
    s8 unk2eb2;
    s8 unk2eb3;
    s8 unk2eb4;
    s8 unk2eb5;
    s8 unk2eb6;
    s8 unk2eb7;
};

/**
 * @brief Set how a character plans from its tactic and its skill in attacking and defending.
 * @param self Character to set up.
 */
void apply_ally_tactics(Battle28A6E0Object* self)
{
    s32 state = self->unkb84->character_id;

    if (state == 2 || state == 9)
    {
        switch (self->unk2ea8)
        {
        case 0:
            self->unk2eb4 = 1;
            self->unk2eb5 = 1;
            self->unk2eb6 = 1;
            self->unk2eb7 = 0;
            self->unk2e94 = 10;
            break;
        case 1:
            self->unk2eb4 = 1;
            self->unk2eb5 = 0;
            self->unk2eb6 = 0;
            self->unk2eb7 = 0;
            self->unk2e94 = 10;
            break;
        case 2:
            self->unk2eb4 = 0;
            self->unk2eb5 = 0;
            self->unk2eb6 = 1;
            self->unk2eb7 = 0;
            self->unk2e94 = 10;
            break;
        case 3:
            self->unk2eb4 = 0;
            self->unk2eb5 = 1;
            self->unk2eb6 = 0;
            self->unk2eb7 = 0;
            self->unk2e94 = 10;
            break;
        case 4:
            self->unk2eb4 = 0;
            self->unk2eb5 = 0;
            self->unk2eb6 = 0;
            self->unk2eb7 = 1;
            self->unk2e94 = 30;
            break;
        }
    }
    else
    {
        switch (self->unk2ea8)
        {
        case 0:
            self->unk2eb0 = 0;
            self->unk2eb1 = 0;
            self->unk2eb2 = 0;
            self->unk2eb3 = 0;
            self->unk2e94 = 60;
            break;
        case 1:
            self->unk2eb0 = 1;
            self->unk2eb1 = 0;
            self->unk2eb2 = 1;
            self->unk2eb3 = 0;
            self->unk2e94 = 0x23;
            break;
        case 2:
            self->unk2eb0 = 2;
            self->unk2eb1 = 0;
            self->unk2eb2 = 1;
            self->unk2eb3 = 0;
            self->unk2e94 = 0x1B;
            break;
        case 3:
            self->unk2eb0 = 1;
            self->unk2eb1 = 0;
            self->unk2eb2 = 1;
            self->unk2eb3 = 1;
            self->unk2e94 = 40;
            break;
        case 4:
            self->unk2eb0 = 1;
            self->unk2eb1 = 1;
            self->unk2eb2 = 1;
            self->unk2eb3 = 0;
            self->unk2e94 = 0x23;
            break;
        }
    }

    self->unk2e88 = 0;
    self->unk2e89 = 0;
    self->unk2e8a = 0;
    self->unk2e8b = 0;
    self->unk2e8c = 0;
    self->unk2eac = 10;
    self->unk2eae = 10;

    switch (self->unk2ea9)
    {
    case 1:
    case 0:
        self->unk2e89 = 0;
        self->unk2e8b = 0;
        self->unk2e8c = 0;
        self->unk2e94 += 5;
        break;
    case 2:
        self->unk2e89 = 1;
        self->unk2e8b = 1;
        self->unk2e8c = 0;
        self->unk2e94 += 3;
        break;
    case 10:
    case 9:
    case 8:
    case 7:
    case 6:
    case 5:
    case 4:
    case 3:
        self->unk2e89 = 1;
        self->unk2e8b = 1;
        self->unk2e8c = 1;
        self->unk2eac = (self->unk2ea9 - 3) * 0xC + 20;
        break;
    }

    switch (self->unk2eaa)
    {
    case 1:
    case 0:
        self->unk2e88 = 0;
        self->unk2e8a = 0;
        break;
    case 2:
        self->unk2e88 = 1;
        self->unk2e8a = 0;
        break;
    case 10:
    case 9:
    case 8:
    case 7:
    case 6:
    case 5:
    case 4:
    case 3:
        self->unk2e88 = 1;
        self->unk2e8a = 1;
        self->unk2eae = (self->unk2ea9 - 3) * 0xC + 20;
        break;
    }

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        self->unk2eb6 = 0;
        self->unk2eb5 = 0;
        self->unk2eb4 = 0;
    }

    self->unk2e1d = 0;
    self->unk2e40 = 0;
}

struct Battle28AA20Object4
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    u8 unk13[0x1];
};

struct Battle28AA20Object3
{
    Battle28AA20Object4 unk00[11];
};

struct Battle28AA20Object2
{
    u8 unk00[0xE18];
    Battle28AA20Object3 unke18[36];
    s8 unk2d08[11];
    u8 unk2d13[0x1];
    float unk2d14[11];
    float unk2d40[36];
    float unk2dd0;
    float unk2dd4;
    float unk2dd8;
    s32 unk2ddc[11];
    s32 unk2e08;
    s32 unk2e0c;
    s32 unk2e10;
    s32 unk2e14;
    s8 unk2e18;
    s8 unk2e19;
    s8 unk2e1a;
    s8 unk2e1b;
    s8 unk2e1c;
    s8 unk2e1d;
    s8 unk2e1e;
    s8 unk2e1f;
    s8 unk2e20;
    s8 unk2e21;
    s8 unk2e22;
    s8 unk2e23;
    s8 unk2e24;
    s8 unk2e25;
    u8 unk2e26[0x2];
    float unk2e28;
    float unk2e2c;
    float unk2e30;
    float unk2e34;
    float unk2e38;
    s32 unk2e3c;
    float unk2e40;
    s8 unk2e44;
    u8 unk2e45[0xB];
    s8 unk2e50;
    s8 unk2e51;
    u8 unk2e52[0x2];
    s32 unk2e54;
    s32 unk2e58;
    u8 unk2e5c[0x4];
    FieldVec4A unk2e60;
    float unk2e70;
    float unk2e74;
    float unk2e78;
    float unk2e7c;
    s32 unk2e80;
    float unk2e84;
    s8 unk2e88;
    s8 unk2e89;
    s8 unk2e8a;
    s8 unk2e8b;
    s8 unk2e8c;
    u8 unk2e8d[0x1];
    s16 unk2e8e;
    s16 unk2e90;
    s16 unk2e92;
    s16 unk2e94;
    s8 unk2e96;
    s8 unk2e97;
    s8 unk2e98;
    s8 unk2e99;
    s8 unk2e9a;
    u8 unk2e9b[0x1];
    s32 unk2e9c;
    s32 unk2ea0;
    s32 unk2ea4;
    s8 unk2ea8;
    s8 unk2ea9;
    s8 unk2eaa;
    u8 unk2eab[0x1];
    s16 unk2eac;
    s16 unk2eae;
    s8 unk2eb0;
    s8 unk2eb1;
    s8 unk2eb2;
    s8 unk2eb3;
    s8 unk2eb4;
    s8 unk2eb5;
    s8 unk2eb6;
    s8 unk2eb7;
    s8 unk2eb8;
};

/**
 * @brief Clear everything a character has planned and learned.
 * @param self Character.
 */
void reset_ally_plan(Battle28AA20Object2* self)
{
    for (s32 action = 0; action < 0x24; action++)
    {
        for (s32 slot = 0; slot < 0xB; slot++)
        {
            self->unke18[action].unk00[slot].unk00 = 200.0f;
            self->unke18[action].unk00[slot].unk04 = 10.0f;
            self->unke18[action].unk00[slot].unk0c = 1.0f;
            self->unke18[action].unk00[slot].unk10 = 0;
            self->unke18[action].unk00[slot].unk08 = 100;
            self->unke18[action].unk00[slot].unk11 = 50;
            self->unke18[action].unk00[slot].unk12 = 50;
        }

        self->unk2d40[action] = 0.0f;
    }

    self->unk2dd0 = 2000.0f;
    self->unk2e19 = 0;
    clear_vector((LibVector4*)&self->unk2e60);
    self->unk2e1e = 0;
    self->unk2e21 = 0;
    self->unk2e96 = 0;
    self->unk2e1d = 0;
    self->unk2e40 = 0.0f;
    self->unk2e28 = 0.0f;
    self->unk2e2c = 0.0f;
    self->unk2e30 = 0.0f;
    self->unk2e34 = 0.0f;
    self->unk2e38 = 0.0f;

    for (s32 slot = 0; slot < 11; slot++)
    {
        self->unk2d08[slot] = 0;
        self->unk2d14[slot] = 0.0f;
        self->unk2ddc[slot] = 0;
    }

    self->unk2e1f = 0;
    self->unk2e20 = 0;
    self->unk2e22 = 0;
    self->unk2e18 = 0;
    self->unk2e44 = 0;
    self->unk2e1a = 0;
    self->unk2e08 = 0;
    self->unk2e50 = 0;
    self->unk2e51 = 0;
    self->unk2e54 = 0;
    self->unk2dd4 = 0.0f;
    self->unk2e1b = 0;
    self->unk2e70 = 0.0f;
    self->unk2e74 = 0.0f;
    self->unk2e78 = 0.0f;
    self->unk2e84 = 0.0f;
    self->unk2e88 = 1;
    self->unk2e89 = 1;
    self->unk2e8a = 1;
    self->unk2e8b = 1;
    self->unk2e8c = 1;
    self->unk2e58 = 0;
    self->unk2e8e = 50;
    self->unk2e90 = 50;
    self->unk2e94 = 40;
    self->unk2e3c = 0x44BB8000;
    self->unk2e92 = 50;
    self->unk2e1c = 0;
    self->unk2e7c = 0.0f;
    self->unk2e80 = 0;
    self->unk2e97 = 0;
    self->unk2e98 = 0;
    self->unk2e99 = 0;
    self->unk2e9c = 0;
    self->unk2ea0 = 0;
    self->unk2e9a = 0;
    self->unk2ea4 = 0;
    self->unk2eb0 = 0;
    self->unk2eb1 = 0;
    self->unk2eb2 = 0;
    self->unk2eb3 = 0;
    self->unk2e0c = 0;
    self->unk2eb4 = 1;
    self->unk2eb5 = 1;
    self->unk2eb6 = 1;
    self->unk2eb7 = 0;
    self->unk2dd8 = 0.0f;
    self->unk2ea8 = 0;
    self->unk2eac = 0;
    self->unk2eae = 0;
    self->unk2ea9 = 0;
    self->unk2eaa = 0;
    self->unk2e25 = 0;
    self->unk2e23 = 0;
    self->unk2e24 = 0;
    self->unk2eb8 = 0;
    self->unk2e10 = 0;
    self->unk2e14 = 0;
}
