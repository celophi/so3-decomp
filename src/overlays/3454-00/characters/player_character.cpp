#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_condition.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/effects/dash_effect.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/battle_kernel.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/magic/item_effect_list.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/tutorial/battle_tutorial_script.h"

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;
class BattlePlayerActor;

struct Battle21CBF0Object2;
struct Battle243E00Object2;
struct Battle2603B0Object;
struct Battle270810Object6;
struct Battle273110Object4;
struct Battle273110Object5;
struct Battle2743D0Object4;
class Battle2743D0Object5;
struct Battle275000Object;
struct Battle275090Object4;
struct Battle275CA0Object;
struct Battle275CA0Object2;
struct Battle275CA0Object3;
struct Battle276030Object3;
struct Battle276030Object4;
struct Battle2763F0Object3;
struct Battle276750Object2;
struct Battle2773B0Object4;
struct Battle2775F0Object;
struct Battle277AB0Object3;
class Battle277C90Object4;
struct Battle277C90Object5;
class Battle278710Object4;
struct Battle290590Object3;
class Battle2928D0Object2;
struct Battle2928D0Object3;
class Battle2AB490Object3;
struct Battle3BCBE0Object2;
struct Battle3BCBE0Object3;
struct Battle3D9D20Object5;
struct BattleObjectB84;
struct ByteGetterOwnertext_0026E060;

extern u8 D_1B6120[8];
extern s32 D_1B6128[2];
extern ItemCreationAllocationRecord* D_1B64F8;
extern u8 D_3DD1E0[];
extern u8 D_3DD1E4[];
extern FieldVec4A D_3DFD20[];
extern FieldVec4A D_3DFDC0[];

u32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct Battle273B70ObjectBits2c
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle273B70Object
{
    BattlePads* unk00;
    u8 unk04[0x14];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle273B70ObjectBits2c unk2c_bits;
    };
};

struct Battle273B70Object4
{
    u16 unk00[16];
    s32 unk20;
    s32 unk24;
    s32 unk28;
};

struct Battle273B70Object2
{
    u16 unk00;
};

extern Battle273B70Object2 D_3DD310[];

extern Battle273B70Object2 D_3DD330[];

/**
 * @brief Whether the newest inputs of a history are a sequence, newest first.
 * @param self Input history.
 * @param entry First entry of the sequence, which ends with a zero.
 * @return True when the whole sequence was entered.
 */
static inline bool ends_with_sequence(Battle273B70Object4* self, const Battle273B70Object2* entry)
{
    s32 index = self->unk20 - 1;
    index &= 0xF;
    s32 count = self->unk24;

    while (count > 0)
    {
        if (entry->unk00 != self->unk00[index])
        {
            return false;
        }

        entry++;

        if (entry->unk00 == 0)
        {
            return true;
        }

        count--;
        index--;
        index &= 0xF;
    }

    return false;
}

/**
 * @brief Record the pressed buttons and start the bonus of a secret button sequence.
 *
 * The bonus works once per battle. A second try only plays the error sound.
 *
 * @param self Input history.
 * @param actor Character that receives the bonus.
 */
void check_secret_commands(Battle273B70Object4* self, void* actor)
{
    BattlePads* pads = g_battle->pads;
    s32 state = pads->pads[0].pressed & pads->pads[0].button_mask;

    if (state & 0x60F0)
    {
        self->unk00[self->unk20] = state;
        self->unk20++;
        self->unk20 &= 0xF;
        self->unk24++;

        if (self->unk24 > 0x10)
        {
            self->unk24 = 0x10;
        }

        if (self->unk28 & 1 && ends_with_sequence(self, D_3DD310))
        {
            if (((Battle273B70Object*)g_battle)->unk2c_bits.bit5 != 0)
            {
                func_00112400(D_1B65F8, 3, 0, 0, 0x7F, 0x40, 0);
            }
            else
            {
                show_item_result((BattleMagicScript*)(s32)((Battle273B70Object*)g_battle)->unk18->item_effects, 0x173, (BattleActor*)actor, (BattleActor*)actor,
                                 1, 1);
                ((Battle273B70Object*)g_battle)->unk2c_bits.bit5 = 1;
            }

            self->unk20 = 0;
            self->unk24 = 0;
            return;
        }

        if (self->unk28 & 2 && ends_with_sequence(self, D_3DD330))
        {
            if (((Battle273B70Object*)g_battle)->unk2c_bits.bit5 != 0)
            {
                func_00112400(D_1B65F8, 3, 0, 0, 0x7F, 0x40, 0);
            }
            else
            {
                show_item_result((BattleMagicScript*)(s32)((Battle273B70Object*)g_battle)->unk18->item_effects, 0x174, (BattleActor*)actor, (BattleActor*)actor,
                                 1, 1);
                ((Battle273B70Object*)g_battle)->unk2c_bits.bit5 = 1;
            }

            self->unk20 = 0;
            self->unk24 = 0;
            return;
        }
    }
}

/**
 * @brief Decode the damage factor of the chain.
 * @return Factor in sixteenths, or 16 when the two encoded copies differ.
 */
s32 BattlePlayerActor::get_chain_bonus()
{
    s32 bonus = (encoded_chain_bonus ^ 50) - 0x71;

    if ((encoded_chain_bonus_copy ^ 0xC7) - 0x2D == bonus)
    {
        return bonus;
    }

    return 0x10;
}

/**
 * @brief Draw a random value in a range.
 * @param low Lower bound.
 * @param high Upper bound.
 * @return Random value from low up to high.
 */
static inline float random_between(float low, float high)
{
    float range = ee_abs(high - low);

    if (high == low)
    {
        return low;
    }

    return low + range * battle_random_fraction();
}

/**
 * @brief Throw a character into the air at random, with a chance of about two percent.
 * @param self Character.
 */
void try_random_stumble(BattlePlayerActor* self)
{
    if ((battle_random() & 0xFFFF) <= 0x4B0)
    {
        FieldVec4A velocity;
        clear_vector((LibVector4*)&velocity);
        velocity.x = random_between(9.0f, 14.0f);
        velocity.y = -random_between(10.0f, 13.0f);
        velocity.z = random_between(9.0f, 14.0f);
        velocity.w = 1.0f;

        if ((func_0010CF80() & 0xFF) <= 0x7F)
        {
            velocity.x = -velocity.x;
        }

        if ((func_0010CF80() & 0xFF) <= 0x7F)
        {
            velocity.z = -velocity.z;
        }

        battle_actor_set_state((Battle2A0720Object4*)self, 6);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 1, 1);
        play_damage_voice(self, 0);
        play_emitter_sound((ResidentSoundEmitter*)(s32)self->sound_emitter, 0x14D, 0x7F, -0x866);
    }
}

/**
 * @brief Return whether the player controlled a character at its last state change.
 * @param actor Character.
 * @return Nonzero if the player did.
 */
u8 was_player_actor_controlled(const void* actor)
{
    const ByteGetterOwnertext_0026E060* receiver = (const ByteGetterOwnertext_0026E060*)actor;
    return receiver->unkcd3;
}

/**
 * @brief Return whether the player controls a character.
 * @param actor Character.
 * @return Nonzero if the player does.
 */
u8 is_player_actor_controlled(const void* actor)
{
    const ByteGetterOwnertext_0026E060* receiver = (const ByteGetterOwnertext_0026E060*)actor;
    return receiver->unkcd2;
}

/**
 * @brief Return whether a character knows a tactical skill, and disable its menu command if not.
 * @return 1 if it knows at least one.
 */
s32 BattlePlayerActor::has_tactical_skill()
{
    LibCharacterEquipment* equipment = this->equipment;

    for (s32 i = 0; i < 7; i++)
    {
        if (read_tactical_skill_state(this->equipment, i) != 0)
        {
            disabled_menu_commands &= ~8;
            return 1;
        }
    }

    disabled_menu_commands |= 8;
    return 0;
}

/**
 * @brief Apply the next effect of the item in use to every target.
 *
 * A target that is down is skipped only when it is an enemy.
 *
 * @param self Character that uses the item.
 */
void apply_next_item_effect(BattlePlayerActor* self)
{
    s32 effect;

    while (true)
    {
        s32 index = self->item_effect_index;

        if (index >= 8)
        {
            return;
        }

        effect = self->item_effects[index];

        if (effect > 0)
        {
            self->item_effect_index = index + 1;
            break;
        }

        self->item_effect_index = index + 1;
    }

    for (s32 i = 0; i < self->item_target_count; i++)
    {
        void* target = (void*)self->item_targets[i];

        if (target != 0)
        {
            if ((battle_get_side((BattleActor*)target, 0) & 0xFF) == 1)
            {
                if (is_out_of_battle((const BattleObjectB84*)target) || battle_actor_is_down((BattleActor*)target))
                {
                    continue;
                }
            }
            else if (is_out_of_battle((const BattleObjectB84*)target))
            {
                continue;
            }

            show_item_result(g_battle->app->item_effects, effect, (BattleActor*)target, self, 1, 1);
        }
    }

    self->item_effect_timer = 6.0f;
}

class Battle2743D0Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x34];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle2743D0Object4* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x35C];
    u8 unk570;
    u8 unk571[0x117];
    float unk688;
    s32 unk68c;
    u8 unk690[0x38];
    float unk6c8;
    u8 unk6cc[0x334];
    u8 unka00[16];
    FieldVec4A unka10;
    u8 unka20[0x2A8];
    s32 unkcc8;
    u8 unkccc[0x1E];
    s8 unkcea;
    s8 unkceb;
    u8 unkcec[0x4];
    s16 unkcf0;
    u8 unkcf2[0x12];
    Battle2743D0Object5* unkd04[8];
};

struct Battle2743D0Object6
{
    Battle2743D0Object5* unk00;
    u8 unk04[0x2C];
};

struct Battle2743D0Object4
{
    u8 unk00[0x203];
    u8 unk203;
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Test an allocation number.
 * @param number One-based record number.
 * @return True inside the table.
 */
static inline bool is_allocation_number(s16 number)
{
    return number > 0 && number <= 3000;
}

/**
 * @brief Read an allocation record.
 * @param records Allocation table.
 * @param number One-based record number.
 * @return Record, or zero for a number outside the table.
 */
static inline ItemCreationAllocationRecord* get_allocation(ItemCreationAllocationRecord* records, s16 number)
{
    if (!is_allocation_number(number))
    {
        return 0;
    }

    return &records[number - 1];
}

/**
 * @brief Calculate an allocation record's checksum from its six halfwords and stored shift.
 * @param record Allocation record.
 * @return Calculated checksum.
 */
static inline u16 get_allocation_checksum(ItemCreationAllocationRecord* record)
{
    return (0x83CF << record->checksum_shift) ^ ((((const u16*)record)[4] + (((const u16*)record)[0] + ((const u16*)record)[2])) ^
                                                 (((const u16*)record)[1] + (((const u16*)record)[3] + ((const u16*)record)[5])));
}

/**
 * @brief Test an allocation record's checksum against its six packed halfwords.
 * @param record Allocation record to validate.
 * @return True when the stored checksum differs.
 */
static inline bool is_allocation_invalid(ItemCreationAllocationRecord* record)
{
    return record->checksum != get_allocation_checksum(record);
}

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record to read.
 * @return Definition index, or zero when the checksum differs.
 */
static inline u16 get_definition_index(ItemCreationAllocationRecord* record)
{
    if (is_allocation_invalid(record))
    {
        return 0;
    }

    return record->definition_factors.bits.definition_index;
}

/**
 * @brief Read an actor's model state.
 * @param self Actor.
 * @return State, or 1 without a model.
 */
static inline u8 get_model_state(Battle2743D0Object5* self)
{
    Battle2743D0Object4* model = self->unk1f0[self->unk213];

    if (model == 0)
    {
        return 1;
    }

    return model->unk203;
}

/**
 * @brief Start to turn an actor to another one.
 * @param self Actor to turn.
 * @param target Target; 0 and the actor itself are ignored.
 */
static inline void face_target(Battle2743D0Object5* self, Battle2743D0Object5* target)
{
    if (target != 0 && target != self)
    {
        FieldVec4A direction = target->unk60;
        direction.x = self->unk60.x - direction.x;
        direction.y = self->unk60.y - direction.y;
        direction.z = self->unk60.z - direction.z;
        func_004CF5E0(&direction);
        direction.x = -direction.x;
        direction.y = 0.0f;
        direction.z = -direction.z;
        direction.w = 1.0f;
        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(self->unka00, &angles);
        self->unka10 = self->unk90;
        self->unk688 = 0.3f;
        self->unk68c = 0;
    }
}

/**
 * @brief Tell whether the targets of an actor are down.
 * @param self Actor whose targets are tested.
 * @return 2 if no target stands, 1 if none is down, 0 if there are both.
 */
static inline s32 get_target_kind(Battle2743D0Object5* self)
{
    s32 standing = 0;
    s32 down = 0;

    for (s32 i = 0; i < self->unkcea; i++)
    {
        Battle2743D0Object5* target = self->unkd04[i];

        if (target != 0)
        {
            if (battle_get_side((BattleActor*)target, (void*)0) == 0)
            {
                standing++;
            }
            else
            {
                down++;
            }
        }
    }

    if (standing == 0)
    {
        return 2;
    }

    if (down == 0)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Update the state in which a character uses an item.
 *
 * The first step turns to the target, shows the name of the item and may use it up. The state ends with the motion.
 *
 * @param self Character.
 */
void update_item_use(Battle2743D0Object5* self)
{
    if (self->unk570 == 0)
    {
        Battle2743D0Object5* target;

        if (self->unkcea < 2)
        {
            target = self->unkd04[0];
        }
        else
        {
            Battle2743D0Object6 found;
            find_nearest_actor(g_battle->app->characters, (Battle273110Object4*)self, (Battle273110Object5*)&found, (u8)(get_target_kind(self)));
            target = found.unk00;
        }

        if (target != 0)
        {
            face_target(self, target);
        }

        if (self->unk6c8 <= 60.0f)
        {
            self->unk6c8 = 60.0f;
        }

        battle_actor_use_fury((BattleActor*)self, (float)1.0f);
        ItemCreationAllocationRecord* record = get_allocation(D_1B64F8, self->unkcf0);

        if (record != 0)
        {
            void* name_display = g_battle->app->technique_name;
            show_technique_name((Battle2603B0Object*)name_display, self, (u16)(get_definition_index(record) + 1), (s32)2);

            if (func_0040D680(record) > func_0010CAA0(100))
            {
                func_0040C9F0(D_1B64F8, self->unkcf0);
            }
        }

        self->unkceb = 0;
        self->unkcc8 = 0;
        self->unkd4 = -1;
        self->func_slot20(0x13, 0.0f, 0, 0);
        self->unk570++;
        return;
    }

    if (get_model_state(self))
    {
        battle_actor_set_state((Battle2A0720Object4*)self, (s32)0);
    }
}

struct Battle274730Object5
{
    u8 unk00[0xCEB];
    s8 unkceb;
    u8 unkcec[0x4];
    s16 unkcf0;
    u16 unkcf2[8];
    u8 unkd02[0x2E];
    s32 unkd30;
    s32 unkd34;
};

struct Battle274730Object6
{
    u32 unk00;
    u16 unk04;
    u8 unk06[0x6];
    u16 unk0c;
    u8 unk0e[0x12];
};

struct Battle274730Object4
{
    Battle274730Object6 unk00[1];
};

/**
 * @brief Return an item definition.
 * @param table Definition table.
 * @param index Definition number.
 * @return Definition.
 */
static inline Battle274730Object6* get_definition(Battle274730Object4* table, u16 index)
{
    return &table->unk00[index];
}

/**
 * @brief Store the item a character is about to use, with its effects and flags.
 * @param self Character.
 * @param item_id Allocation number of the item.
 * @return 1 if it was stored, 0 if another item is still working.
 */
s32 prepare_item_use(Battle274730Object5* self, s16 item_id)
{
    if (self->unkceb >= 8)
    {
        self->unkcf0 = item_id;
        ItemCreationAllocationRecord* record = get_allocation(D_1B64F8, item_id);

        for (s32 i = 0; i < 8; i++)
        {
            self->unkcf2[i] = func_0040D930(record, i);
        }

        self->unkd30 = get_definition((Battle274730Object4*)D_1B64F0, get_definition_index(record))->unk04 & 0x3FFF;
        self->unkd34 = get_definition((Battle274730Object4*)D_1B64F0, get_definition_index(record))->unk0c & 0x3FFF;
        return 1;
    }

    return 0;
}

struct Battle274900Object4
{
    u8 unk00[0x4];
};

struct Battle274900Object2
{
    Battle274900Object4 unk00[826];
    u8 unkce8[0x2];
    s8 unkcea;
    s8 unkceb;
    u8 unkcec[0x18];
    s32 unkd04[11];
};

/**
 * @brief Store the actors an item is used on, unless another item is still working.
 * @param self Character that uses the item.
 * @param count Number of targets.
 * @param targets Target actors.
 */
void set_item_targets(Battle274900Object2* self, s32 count, const s32* targets)
{
    if (self->unkceb >= 8)
    {
        self->unkcea = count;

        for (s32 i = 0; i < 11; i++)
        {
            self->unkd04[i] = 0;
        }

        for (s32 i = 0; i < count; i++)
        {
            self->unkd04[i] = *targets++;
        }
    }
}

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the effect. */
BattleCommonModelEffect::~BattleCommonModelEffect()
{
}
#pragma pop

class Battle274A90Object3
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

    virtual s32 func_slot6C(s32 ability);

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x1B0];
    s32 unkd38;
    u8 unkd3c[0x50];
    s32 unkd8c[1];
};

struct Battle274A90Object4
{
    u8 unk00[12];
};

struct Battle274A90Object
{
    Battle274A90Object4 unk00[1];
};

extern Battle274A90Object D_3DD244[];

struct Battle274A90Object2
{
    u16 unk00;
    u16 unk02;
    s32 unk04;
};

extern Battle274A90Object2 D_3DD2D0[];

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Return a random number from 0 to limit.
 * @param limit Upper bound.
 * @return Random number.
 */
static inline float random_below(float limit)
{
    return limit * func_0010C8E0();
}

/**
 * @brief Roll the special effects of the ability that is linked to an attack, and return its fury factor.
 * @param self Character.
 * @param index Attack number, 0 to 11.
 * @param only_reads_cost Nonzero to return the factor without a roll.
 * @return Factor for the fury cost, 1 without a discount.
 */
float roll_attack_effects(Battle274A90Object3* self, s32 index, s32 only_reads_cost)
{
    s32 level;
    s32 kind;
    s32 chance;
    s32 ability;
    s32 flags;
    float scale;

    if (index < 0 || index >= 0xC)
    {
        self->unkd38 = 0;
        return 1.0f;
    }

    scale = 1.0f;
    ability = self->unkd8c[D_3DD244[0].unk00[self->unkb84->character_id].unk00[index]];

    if (ability == 0x8D)
    {
        s32 count = ABS(self->func_slot6C(0x8D));

        if (count != 0)
        {
            scale = 0.7f - 0.02223f * (count - 1);
        }
    }

    if (only_reads_cost != 0)
    {
        return scale;
    }

    flags = self->unkd38;
    level = self->func_slot6C(0x85);

    if (level != 0 && ability == 0x85 && (func_0010CF80() & 0xFF) < (u32)(ABS(level) * 6 + 0xC) &&
        func_0010CAA0(character_max_hp(self->unkb84)) < character_hp(self->unkb84))
    {
        flags |= 1;
    }
    else
    {
        flags &= ~1;
    }

    level = self->func_slot6C(0x86);

    if (level != 0 && ability == 0x86 && (func_0010CF80() & 0xFF) < (u32)(ABS(level) * 8 + 8) &&
        random_below(character_fury(self->unkb84)) < character_fury(self->unkb84))
    {
        flags |= 2;
    }
    else
    {
        flags &= ~2;
    }

    for (u32 i = 0; i < 7; i++)
    {
        kind = D_3DD2D0[i].unk00;
        level = self->func_slot6C(kind);

        if (level != 0 && ability == kind)
        {
            chance = D_3DD2D0[i].unk02;

            if (chance == 0xFF || (func_0010CF80() & 0xFF) < (u32)(chance * ABS(level) + 40))
            {
                flags |= D_3DD2D0[i].unk04;
                continue;
            }
        }

        flags &= ~D_3DD2D0[i].unk04;
    }

    self->unkd38 = flags;
    return scale;
}
#pragma pop

/**
 * @brief Return the counterattack that the factors of a character give.
 * @return Number of the counterattack, or 0 for none.
 */
s32 BattlePlayerActor::choose_counter_attack()
{
    s32 flags = factor_flags;

    if (flags & 0x400000)
    {
        return 0x292;
    }

    return !(flags & 0x200000) ? 0 : 0x1AC;
}

struct Battle274F60Object
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle274F60Object2
{
    s32 unk00;
    u8 unk04[0x4];
};

/**
 * @brief Roll the added attacks that the factors of a character give.
 *
 * Each factor has a chance of one in four.
 *
 * @return Number of the first added attack that succeeds, or 0 for none.
 */
s32 BattlePlayerActor::choose_added_attack()
{
    s32 flags = factor_flags2;

    for (u32 i = 0; i < 0xD; i++)
    {
        if ((u16)resident_next_random_word() <= 0x3FFF && flags & ((Battle274F60Object*)D_3DD1E0)[i].unk00)
        {
            return ((Battle274F60Object2*)D_3DD1E4)[i].unk00;
        }
    }

    return 0;
}

struct Battle275000Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xCC];
    s8 unk476;
};

/**
 * @brief Let the effect of a rushing character fade out.
 * @param self Character that rushed.
 */
void release_dash_effect(BattlePlayerActor* self)
{
    Battle275000Object* target = (Battle275000Object*)self->dash_effect;

    if (target != 0)
    {
        bool result =
            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->dash_effect_list, self->dash_effect_slot, self->dash_effect_resource);

        if (result != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
            target->unk476 = 1;
        }

        self->dash_effect = 0;
        self->dash_effect_list = -1;
        self->dash_effect_slot = -1;
        self->dash_effect_resource = -1;
    }
}

class Battle275090Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle275090Object4* unk334;
    Battle275090Object4* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3F];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x5];
    s8 unk475;
    s8 unk476;
};

struct Battle275090Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x4C1];
    u8 unk561;
    u8 unk562[0x136];
    float unk698;
    u8 unk69c[0x4E8];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x258];
    Battle275090Object* unkde0;
    s16 unkde4;
    s16 unkde6;
    s32 unkde8;
};

class Battle275090Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle275090Object5
{
    FieldVec4A unk00;
};

struct Battle275090Object6
{
    u8 unk00[0x8];
};

void* func_00100AC0(s32 value0, s32 value1);

/**
 * @brief Create the effect that surrounds a character while it rushes forward.
 * @param self Character that rushes.
 * @param offset Offset from the character, or null for the usual one.
 */
void create_dash_effect(Battle275090Object4* self, Battle275090Object5* offset)
{
    Battle275090Object6 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    Battle275090Object* target = (Battle275090Object*)new (0) BattleDashEffect;
    Battle275090Object* target2 = target;

    if (target2 != 0)
    {
        s32 state = self->unkb84->character_id - 1;
        target2->unk334 = self;
        target2->unk338 = self;
        ((Battle275090Object2*)&target2->unk290)->func_slot2C();
        s32 value561 = self->unk561;
        target2->unk358 = 1;
        target2->unk35c = value561;
        target2->unk90 = self->unk90;
        float height = -0.5f * self->unk698;
        vector = self->unk60;
        vector.y += height;

        if (offset == 0)
        {
            vector2 = D_3DFDC0[state];
        }
        else
        {
            vector2 = offset->unk00;
        }

        func_004CCBE0(&self->unk90, &vector3);
        target2->unk2b0 = vector3;
        target2->unk3a2 = 0;
        target2->unk460 = vector2;
        target2->unk475 = 1;
        vector.x += vector3.x * vector2.x;
        vector.y += vector2.y;
        vector.z += vector3.z * vector2.z;
        target2->unk60 = vector;
        set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)(void*)(g_battle->status->common_file));
        bool state2 = 1;

        if (target2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)&data, (s32)0xB), battle_get_indexed_entry((BattleIndexedData*)&data, (s32)0xC),
                                 0, 0) &
            0xFF)
        {
            s32 result;
            s32 valueb4 = (s32)g_battle->app->effects;
            result = battle_add_effect((Battle243E90Object3*)valueb4, target2, 1, 2);

            if (result >= 0)
            {
                vector4 = D_3DFD20[state];
                battle_effect_body_set_color((Battle270810Object6*)target2, &vector4);
                target2->unk39f = 1;
                target2->unk3a1 = 1;
                target2->unk298 = 1;
                target2->unk29c = 2.0f;
                target2->unk290 = 2;
                target2->unk294 = result;
                target2->unk350 = 60.0f;
                state2 = 0;
                self->unkde6 = 2;
                self->unkde4 = result;
                self->unkde8 = battle_get_effect_serial((Battle243E00Object2*)valueb4, (s32)2, result);
            }
        }

        if (state2)
        {
            target2->func_slot10();
            target2 = 0;
            func_00121FE0(0);
        }
    }

    self->unkde0 = target2;
}

/**
 * @brief Update an attack in which the character rushes forward with a repeated motion.
 *
 * The button for an ability can cancel it.
 *
 * @param self Character that attacks.
 * @param run_frame Frame at which the rush starts.
 * @param end_frame Frame to go on at after the rush.
 */
void update_dash_attack_loop(BattlePlayerActor* self, float run_frame, float end_frame)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    s32 state;

    if (self->can_cancel != 0 && check_ability_cancel((Battle278710Object4*)self, 0))
    {
        if (self->record->character_id == 1)
        {
            void* value108 = g_battle->app->tutorial;

            if (value108 != 0)
            {
                show_tutorial_action_message((Battle3D9D20Object5*)value108, 1);
            }
        }

        return;
    }

    s32 value570 = self->action_step;

    switch (value570)
    {
    case 0:
        BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

        if (motion != 0)
        {
            motion->holds_at_section_end = 1;
        }

        self->action_step++;
        break;
    case 1:
        BattleBodyPart* motion2 = self->part_set.parts[self->part_set.index];

        if (motion2 == 0)
        {
            state = 0;
        }
        else
        {
            state = motion2->is_held;
        }

        if (state == 0)
        {
            return;
        }

        self->action_step++;
        self->action_timer = 0.0f;
        func_004CCBE0(&self->rotation, &vector);
        vector.x *= 40.0f;
        vector.y = 0.0f;
        vector.z *= 40.0f;
        vector.w = 1.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&vector, 0, 1);
        create_dash_effect((Battle275090Object4*)self, 0);
        BattleBodyPart* motion3 = self->part_set.parts[self->part_set.index];

        if (motion3 != 0)
        {
            motion3->skips_movement = 1;
        }

        BattleBodyPart* motion4 = self->part_set.parts[self->part_set.index];

        if (motion4 != 0)
        {
            motion4->frame = run_frame;
        }

        BattleBodyPart* motion5 = self->part_set.parts[self->part_set.index];

        if (motion5 != 0)
        {
            motion5->holds_at_section_end = 0;
        }

        BattleBodyPart* motion6 = self->part_set.parts[self->part_set.index];

        if (motion6 != 0)
        {
            motion6->is_held = 0;
        }

        BattleBodyPart* motion7 = self->part_set.parts[self->part_set.index];

        if (motion7 != 0)
        {
            motion7->repeats_section = 1;
            return;
        }

        break;
    case 2:
        func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->position, 2, self->radius);
        self->action_timer += g_frame_ticks;
        float result2 = ee_abs(self->velocity.x);
        float result3 = ee_abs(self->velocity.z);

        if (result2 < 10.0f && result3 < 10.0f)
        {
            if (self->is_on_ground == 0)
            {
                goto block_31;
            }

            goto block_33;
        }

    block_31:

        if (self->is_blocked != 0 || !(self->action_timer < 6.0f))
        {
        block_33:
            BattleBodyPart* motion8 = self->part_set.parts[self->part_set.index];

            if (motion8 != 0)
            {
                motion8->skips_movement = 1;
            }

            BattleBodyPart* motion9 = self->part_set.parts[self->part_set.index];

            if (motion9 != 0)
            {
                motion9->frame = end_frame;
            }

            BattleBodyPart* motion10 = self->part_set.parts[self->part_set.index];

            if (motion10 != 0)
            {
                motion10->repeats_section = 0;
            }

            Battle275000Object* target4 = (Battle275000Object*)self->dash_effect;

            if (target4 != 0)
            {
                bool result = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->dash_effect_list, self->dash_effect_slot,
                                                      self->dash_effect_resource);

                if (result)
                {
                    target4->unk3a9 = 1;
                    target4->unk360 = 0x3D124925;
                    target4->unk476 = 1;
                }

                self->dash_effect = 0;
                self->dash_effect_list = -1;
                self->dash_effect_slot = -1;
                self->dash_effect_resource = -1;
            }

            self->action_step++;

            if (!(self->action_timer < 6.0f))
            {
                func_004CCBE0(&self->rotation, &vector2);
                vector2.x *= 8.0f;
                vector2.y = 0.0f;
                vector2.z *= 8.0f;
                vector2.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&vector2, 0, 1);
                return;
            }
        }
        else
        {
            func_004CCBE0(&self->rotation, &vector3);
            vector3.x *= 40.0f;
            vector3.y = 0.0f;
            vector3.z *= 40.0f;
            vector3.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&vector3, 0, 1);
        }

        break;
    }
}

/**
 * @brief Update an attack in which the character rushes forward in one pose.
 *
 * The button for an ability can cancel it.
 *
 * @param self Character that attacks.
 * @param end_frame Frame to go on at after the rush.
 */
void update_dash_attack(BattlePlayerActor* self, float end_frame)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    s32 state;

    if (self->can_cancel != 0 && check_ability_cancel((Battle278710Object4*)self, 0))
    {
        if (self->record->character_id == 1)
        {
            void* value108 = g_battle->app->tutorial;

            if (value108 != 0)
            {
                show_tutorial_action_message((Battle3D9D20Object5*)value108, 1);
            }
        }

        return;
    }

    s32 value570 = self->action_step;

    switch (value570)
    {
    case 0:
        BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

        if (motion != 0)
        {
            motion->holds_at_section_end = 1;
        }

        self->action_step++;
        break;
    case 1:
        BattleBodyPart* motion2 = self->part_set.parts[self->part_set.index];

        if (motion2 == 0)
        {
            state = 0;
        }
        else
        {
            state = motion2->is_held;
        }

        if (state != 0)
        {
            self->action_step++;
            self->action_timer = 0.0f;
            func_004CCBE0(&self->rotation, &vector);
            vector.x *= 40.0f;
            vector.y = 0.0f;
            vector.z *= 40.0f;
            vector.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&vector, 0, 1);
            create_dash_effect((Battle275090Object4*)self, 0);
        }

        break;
    case 2:
        func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->position, 2, self->radius);
        self->action_timer += g_frame_ticks;
        float result2 = ee_abs(self->velocity.x);
        float result3 = ee_abs(self->velocity.z);

        if (result2 < 10.0f && result3 < 10.0f)
        {
            if (self->is_on_ground == 0)
            {
                goto block_22;
            }

            goto block_24;
        }

    block_22:

        if (self->is_blocked != 0 || !(self->action_timer < 6.0f))
        {
        block_24:
            BattleBodyPart* motion3 = self->part_set.parts[self->part_set.index];

            if (motion3 != 0)
            {
                motion3->skips_movement = 1;
            }

            BattleBodyPart* motion4 = self->part_set.parts[self->part_set.index];

            if (motion4 != 0)
            {
                motion4->frame = end_frame;
            }

            BattleBodyPart* motion5 = self->part_set.parts[self->part_set.index];

            if (motion5 != 0)
            {
                motion5->holds_at_section_end = 0;
            }

            BattleBodyPart* motion6 = self->part_set.parts[self->part_set.index];

            if (motion6 != 0)
            {
                motion6->is_held = 0;
            }

            Battle275000Object* target2 = (Battle275000Object*)self->dash_effect;

            if (target2 != 0)
            {
                bool result = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->dash_effect_list, self->dash_effect_slot,
                                                      self->dash_effect_resource);

                if (result)
                {
                    target2->unk3a9 = 1;
                    target2->unk360 = 0x3D124925;
                    target2->unk476 = 1;
                }

                self->dash_effect = 0;
                self->dash_effect_list = -1;
                self->dash_effect_slot = -1;
                self->dash_effect_resource = -1;
            }

            self->action_step++;

            if (!(self->action_timer < 6.0f))
            {
                func_004CCBE0(&self->rotation, &vector2);
                vector2.x *= 8.0f;
                vector2.y = 0.0f;
                vector2.z *= 8.0f;
                vector2.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&vector2, 0, 1);
                return;
            }
        }
        else
        {
            func_004CCBE0(&self->rotation, &vector3);
            vector3.x *= 40.0f;
            vector3.y = 0.0f;
            vector3.z *= 40.0f;
            vector3.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&vector3, 0, 1);
        }

        break;
    }
}

/** @brief Refresh the equipment of a character without changing its stamina, then release its effects. */
void BattlePlayerActor::release_effects()
{
    s32 stamina = equipment_stamina(equipment);
    refresh_equipment();
    set_equipment_stamina(equipment, stamina);
    release_actor_effects(this);
}

/**
 * @brief Raise the mastery of an ability by one use.
 * @param ability Ability number.
 */
void BattlePlayerActor::add_ability_use(s32 ability)
{
    func_0040A520(equipment, record->character_id, ability, 1, 0);
}

struct Battle275CA0Object2
{
    s32 unk00;
};

struct Battle275CA0Object3
{
    s32 unk00;
};

struct Battle275CA0Object
{
    u8 unk00[0x724];
    float unk724;
    float unk728;
    u8 unk72c[0x458];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x165];
    s8 unkced;
    s8 unkcee;
    u8 unkcef[0x69];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[1];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return whether a character can pay the HP and MP cost of the ability in a slot.
 *
 * The slots 2 and 3 use the other pair of costs.
 *
 * @param self Character.
 * @param slot Ability slot, 0 to 5.
 * @param hp_output Receives the HP cost, or null.
 * @param mp_output Receives the MP cost, or null.
 * @return 1 if it can pay and would keep at least one HP and one MP.
 */
s32 can_pay_slot_cost(Battle275CA0Object* self, s32 slot, Battle275CA0Object2* hp_output, Battle275CA0Object3* mp_output)
{
    s32 hp_cost;
    s32 mp_cost;
    s32 long_hp_cost;
    s32 long_mp_cost;

    if (hp_output != 0)
    {
        hp_output->unk00 = 0;
    }

    if (mp_output != 0)
    {
        mp_output->unk00 = 0;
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

    if (func_004095C0(ability, self->unkb84, self->unkd58, &mp_cost, &hp_cost, 0, 0, 0, 0, &long_mp_cost, (void*)&long_hp_cost) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            if (ability > 0 && ability <= 0x8E)
            {
                hp_cost = long_hp_cost;
                mp_cost = long_mp_cost;
            }
        }

        hp_cost = hp_cost * (self->unkced + 100) / 100;
        mp_cost = mp_cost * (self->unkcee + 100) / 100;

        if (hp_cost < 0)
        {
            hp_cost = 0;
        }

        if (mp_cost < 0)
        {
            mp_cost = 0;
        }

        if (!(self->unk724 <= 0.0f) && ability > 0 && ability <= 0x1D)
        {
            mp_cost = 0;
        }

        if (!(self->unk728 <= 0.0f))
        {
            hp_cost = 0;
        }

        if (hp_output != 0)
        {
            hp_output->unk00 = hp_cost;
        }

        if (mp_output != 0)
        {
            mp_output->unk00 = mp_cost;
        }

        LibCharacterRecord* record = self->unkb84;

        if (hp_cost > 0)
        {
            if (character_hp(record) - hp_cost <= 0)
            {
                return 0;
            }
        }

        if (mp_cost > 0)
        {
            if (character_mp(record) - mp_cost <= 0)
            {
                return 0;
            }
        }
    }

    return 1;
}
#pragma pop

struct Battle276030Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x660];
    LibCharacterRecord* unkb84;
};

class Battle276030Object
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

    virtual s32 func_slotAC();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
    u8 unk69c[0x4E8];
    Battle276030Object4* unkb84;
    u8 unkb88[0xA0];
    Battle276030Object3* unkc28;
    Battle276030Object3* unkc2c;
    u8 unkc30[0x128];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[18];
    s32 unkdd4;
    s32 unkdd8;
    s32 unkddc;

    /** @brief Character record. */
    Battle276030Object4* get_unkb84() const
    {
    return unkb84;
    }
};

struct Battle276030Object3
{
    u8 unk00[0x18];
    u16 unk18;
};

struct Battle276030Object4
{
    s16 unk00;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Whether the ability in a slot can be used.
 * @param self Actor.
 * @param slot Ability slot.
 * @return Non-zero when it can be used.
 */
static inline s32 can_use_slot(Battle276030Object* self, s32 slot)
{
    s32 cost;
    s32 cost2;

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->unkd8c[slot];

    if (ability <= 0 || ability > 0x8E)
    {
        return 0;
    }

    if (func_004095C0(ability, self->get_unkb84(), self->unkd58, 0, 0, 0, &cost, 0, &cost2, 0, 0) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, 0, cost, 1.0f);
    }

    return 0;
}

/**
 * @brief Select the dash attack in a slot when its target is in reach.
 * @param self Character.
 * @param slot Ability slot.
 * @param target Actor to attack.
 * @param keep_height Whether the target must be high enough above the character for the ability 0x82.
 * @param play_sound Whether a failure plays a sound.
 * @return Number of the ability, or 0 if it cannot be used.
 * TODO: My guess is that keep_height tests how far the target is above the character.
 */
s32 select_dash_attack(Battle276030Object* self, s32 slot, Battle276030Object2* target, bool keep_height, bool play_sound)
{
    if (target == 0)
    {
        return 0;
    }

    if ((character_flags(target->unkb84) & 1) || battle_get_side((BattleActor*)target, self) == 0)
    {
        return 0;
    }

    if (self->unkd8c[slot] != 0x81 && self->unkd8c[slot] != 130)
    {
        return 0;
    }

    s32 i;
    FieldVec4A position = self->unk60;
    position.w = 1.0f;
    const FieldVec4A* target_position = &target->unk60;
    s32 sound = -1;
    float height = 0.85f * self->unk698;
    float radius = target->unk520;

    for (i = 0; i < 2; i++)
    {
        s32 kind = D_1B6128[i];

        if (keep_height && kind == 0xD && position.y - target_position->y < height)
        {
            continue;
        }

        float range = 10.0f + self->unk520;
        Battle276030Object3* skill = kind == 0xD ? self->unkc2c : self->unkc28;

        if (skill != 0)
        {
            range += skill->unk18 * 8;
        }
        else
        {
            range += 180.0f;
        }

        float reach = range + radius;
        float dz = target_position->z - position.z;
        float dx = target_position->x - position.x;

        if (!(dx * dx + dz * dz <= reach * reach))
        {
            continue;
        }

        s32 ability = self->unkd8c[slot];

        if (ability != kind)
        {
            continue;
        }

        if (can_pay_slot_cost((Battle275CA0Object*)self, slot, 0, 0) != 0)
        {
            if (can_use_slot(self, slot) != 0)
            {
                s32 action = func_0040AE00(self->unkb84->unk00, ability);

                if (action == -1)
                {
                    sound = 3;
                    continue;
                }

                self->unkdd4 = slot;
                self->unkdd8 = slot;
                self->unkddc = action;
                return kind;
            }

            sound = 0x11;
        }
        else
        {
            sound = 3;
        }
    }

    if (play_sound && sound != -1 && self->func_slotAC() != 0)
    {
        func_00112400(D_1B65F8, sound, 0, 0, 0x7F, 0x40, 0);
    }

    return 0;
}
#pragma pop

class Battle2763F0Object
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

    virtual s32 func_slotAC();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x660];
    Battle2763F0Object3* unkb84;

    Battle2763F0Object3* get_unkb84() const
    {
    return unkb84;
    }

    u8 unkb88[0x1D0];
    void* unkd58;

    u8 unkd5c[0x30];
    s32 unkd8c[18];
    s32 unkdd4;
    u8 unkdd8[0x4];
    s32 unkddc;
};

struct Battle2763F0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle2763F0Object3
{
    s16 unk00;
};

/**
 * @brief Whether the ability in a slot can be used.
 * @param self Actor.
 * @param slot Ability slot.
 * @param reason Cleared when given.
 * @return Non-zero when it can be used.
 */
static inline s32 can_use_slot(Battle2763F0Object* self, s32 slot, s32* reason)
{
    s32 cost;
    s32 cost2;

    if (reason != 0)
    {
        *reason = 0;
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

    if (func_004095C0(ability, self->get_unkb84(), self->unkd58, 0, 0, 0, &cost, 0, &cost2, 0, 0) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, 0, cost, 1.0f);
    }

    return 0;
}

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle2763F0Object* self, Battle2763F0Object2* other)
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
 * @brief Select the ability that belongs to a button and the distance to the target.
 *
 * The first of two slots is for targets nearer than 500 units.
 *
 * @param self Character.
 * @param buttons Pressed attack buttons.
 * @param target Actor to attack.
 * @param play_sound Whether a failure plays a sound.
 * @return 0 if an ability is ready, 1 without the fury, 2 without the HP or MP, 3 without an ability in the slot, 0xFF if nothing can be done.
 */
s32 select_slot_ability(Battle2763F0Object* self, u8 buttons, Battle2763F0Object2* target, bool play_sound)
{
    if (target == 0)
    {
        return 0xFF;
    }

    if (battle_actor_is_down((BattleActor*)target))
    {
        return 0xFF;
    }

    if (!(buttons & 0xC))
    {
        return 0xFF;
    }

    s32 slot;
    s32 sound;
    s32 status;
    s32 ability;

    if (buttons & 4)
    {
        slot = 0;
    }
    else
    {
        slot = 2;
    }

    if (!(get_gap(self, target) < 500.0f))
    {
        slot++;
    }

    ability = self->unkd8c[slot];

    if (ability == 0x81 || ability == 130)
    {
        if (select_dash_attack((Battle276030Object*)self, slot, (Battle276030Object2*)target, false, play_sound) != 0)
        {
            return 0;
        }

        return 0xFF;
    }

    sound = -1;
    status = 3;

    if (ability != 0 && ability <= 0x80)
    {
        if (can_pay_slot_cost((Battle275CA0Object*)((s32)self), slot, 0, 0) != 0)
        {
            if (can_use_slot(self, slot, 0) != 0)
            {
                s32 action = func_0040AE00(self->unkb84->unk00, ability);
                sound = 3;

                if (action == -1)
                {
                    status = 0xFF;
                }
                else
                {
                    self->unkdd4 = slot;
                    self->unkddc = action;
                    return 0;
                }
            }
            else
            {
                sound = 0x11;
                status = 1;
            }
        }
        else
        {
            sound = 3;
            status = 2;
        }
    }

    if (play_sound && sound != -1 && self->func_slotAC() != 0)
    {
        func_00112400(D_1B65F8, sound, 0, 0, 0x7F, 0x40, 0);
    }

    return status;
}

struct Battle276750Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x6D4];
    Battle276750Object2* unkbf8[54];
    s8 unkcd0;
    u8 unkcd1[0x1];
    u8 unkcd2;
    u8 unkcd3[0xD];
    s8 unkce0;
    u8 unkce1[0x2];
    u8 unkce3;
    u8 unkce4[0x6C];
    BattleActor* unkd50;
    u8 unkd54[0x38];
    s32 unkd8c[18];
    s32 unkdd4;
    u8 unkdd8[0x4];
    s32 unkddc;
};

struct Battle276750Object2
{
    u8 unk00[0x18];
    u16 unk18;
};

struct Battle276750Object3Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle276750Object3
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle276750Object3Bits2c unk2c_bits;
    };
};

s32 select_slot_ability(Battle2763F0Object* self, u8 buttons, Battle2763F0Object2* target, bool value3);

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle276750Object4* self, BattleActor* other)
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

/** @brief Start the attack or ability that belongs to the pressed buttons. */
void BattlePlayerActor::handle_action_buttons()
{
    Battle276750Object4* self = (Battle276750Object4*)this;

    if (self->unkd50 == 0)
    {
        return;
    }

    if (battle_actor_is_down(self->unkd50))
    {
        return;
    }

    u8 buttons = self->unkce3;

    if (buttons == 0)
    {
        return;
    }

    s32 first;
    u8 pressed = buttons;

    if (pressed & 1)
    {
        first = 0;
    }
    else if (pressed & 2)
    {
        first = 6;
    }

    if (buttons & 3)
    {
        float gap = get_gap(self, self->unkd50);

        for (s32 i = first; i < first + 3; i++)
        {
            Battle276750Object2* attack = self->unkbf8[i];

            if (attack != 0 && !(attack->unk18 * 8 < gap))
            {
                if (can_pay_attack_fury((Battle290590Object3*)self, i, 0, 0, roll_attack_effects((Battle274A90Object3*)self, i, 1)) != 0)
                {
                    if (self->unkcd2 != 0 && !func_00290C00((BattlePlayerActor*)self) && ((Battle276750Object3*)g_battle)->unk2c_bits.bit7 == 0)
                    {
                        set_camera_mode((Battle2492C0Object6*)(((Battle276750Object3*)g_battle)->unk18->camera), 3, 0);
                    }

                    func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkd50, i);
                    return;
                }

                func_00112400(D_1B65F8, 0x11, 0, 0, 0x7F, 0x40, 0);
            }
        }

        return;
    }

    if (select_slot_ability((Battle2763F0Object*)self, buttons, (Battle2763F0Object2*)self->unkd50, 1) == 0)
    {
        if (self->unkcd2 != 0 && !func_00290C00((BattlePlayerActor*)self) && ((Battle276750Object3*)g_battle)->unk2c_bits.bit7 == 0)
        {
            set_camera_mode((Battle2492C0Object6*)(((Battle276750Object3*)g_battle)->unk18->camera), 3, 0);
        }

        self->unkce0 = self->unkdd4;

        if (self->unkddc >= 0x1A)
        {
            if ((s32)((Battle276750Object3*)g_battle)->unk18->tutorial != 0)
            {
                show_tutorial_action_message((Battle3D9D20Object5*)(void*)(s32)((Battle276750Object3*)g_battle)->unk18->tutorial, 0);
            }

            func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkd50, self->unkddc - 8);
        }
        else if (self->unkd8c[self->unkdd4] == 130 || self->unkd8c[self->unkdd4] == 0x81)
        {
            if ((s32)((Battle276750Object3*)g_battle)->unk18->tutorial != 0)
            {
                show_tutorial_action_message((Battle3D9D20Object5*)(void*)(s32)((Battle276750Object3*)g_battle)->unk18->tutorial, 0);
            }

            if (self->unkd8c[self->unkdd4] == 130)
            {
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkd50, 0xD);
            }
            else
            {
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkd50, 0xC);
            }
        }

        if (buttons & 4)
        {
            self->unkcd0 = 1;
        }
        else
        {
            self->unkcd0 = 0;
        }
    }
}

struct Battle276AF0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x7BF];
    u8 unkce3;
    u8 unkce4;
    u8 unkce5[0x3];
    s8 unkce8[104];
    BattleActor* unkd50;
};

/**
 * @brief Return the horizontal distance between the bodies of two actors.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance without both radii, or the largest float if there is no second actor.
 */
static inline float get_gap(Battle276AF0Object2* self, BattleActor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* p = &other->position;
    offset.x -= p->x;
    offset.y = 0.0f;
    offset.z -= p->z;
    float radius = other->radius;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Add pressed buttons to those of a character.
 *
 * For a newly pressed ability button it also stores whether the target is 500 units away or more.
 *
 * @param self Character.
 * @param buttons Buttons to add.
 */
void press_player_buttons(Battle276AF0Object2* self, s32 buttons)
{

    if (buttons != 0)
    {
        s32 combined = self->unkce3 | buttons;
        self->unkce3 = combined;

        if ((u8)buttons & 0xC)
        {
            BattleActor* target = self->unkd50;

            if (target != 0 && !battle_actor_is_down(target))
            {
                s32 index = 0;

                while (index < 2)
                {
                    if ((u8)buttons & D_1B6120[index] && !(self->unkce4 & D_1B6120[index]) && self->unkce3 & D_1B6120[index])
                    {
                        s32 is_far;

                        if (!(get_gap(self, self->unkd50) < 500.0f))
                        {
                            is_far = 1;
                        }
                        else
                        {
                            is_far = 0;
                        }

                        self->unkce8[index] = is_far;
                    }

                    index++;
                }
            }
        }
    }
}

struct Battle276C80Marker
{
    u8 unk00[0x360];
    float unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xCC];
    s8 unk476;
};

struct Battle276C80Bits
{
    u8 bits0 : 7;
    u8 bit7 : 1;
};

struct Battle276C80Game
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    Battle276C80Bits unk2c;
};

class Battle276C80Actor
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

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    u8 unk04[0x54F];
    u8 unk553;
    u8 unk554[0x77E];
    u8 unkcd2;
    u8 unkcd3;
    u8 unkcd4[0x3];
    s8 unkcd7;
    s8 unkcd8;
    s8 unkcd9;
    u8 unkcda[0x2];
    s8 unkcdc;
    s8 unkcdd;
    u8 unkcde[0x5A];
    s32 unkd38;
    u8 unkd3c[0x1C];
    LibCharacterEquipment* unkd58;
    u8 unkd5c[0x84];
    Battle276C80Marker* unkde0;
    s16 unkde4;
    s16 unkde6;
    s32 unkde8;
};

/**
 * @brief Take stamina for the state a character enters, and clear what belonged to the old one.
 * @param self Character whose state changes.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void update_player_on_state_change(Battle276C80Actor* self, u8 new_state, s32 previous_state)
{
    self->func_slot110();

    if (new_state == 0 || new_state == 9 || new_state == 6)
    {
        self->func_slotD0();
    }

    switch (new_state)
    {
    case 1:
    case 4:
    {
        LibCharacterEquipment* equipment = self->unkd58;
        set_equipment_stamina(equipment, equipment_stamina(equipment) - 1);
        break;
    }
    case 5:
    {
        LibCharacterEquipment* equipment = self->unkd58;
        set_equipment_stamina(equipment, equipment_stamina(equipment) - 2);
        break;
    }
    case 6:
    {
        LibCharacterEquipment* equipment = self->unkd58;
        set_equipment_stamina(equipment, equipment_stamina(equipment) - 2);
        break;
    }
    case 10:
    {
        LibCharacterEquipment* equipment = self->unkd58;
        set_equipment_stamina(equipment, equipment_stamina(equipment) - 4);
        break;
    }
    case 11:
    {
        LibCharacterEquipment* equipment = self->unkd58;
        set_equipment_stamina(equipment, equipment_stamina(equipment) - 3);
        break;
    }
    case 9:
    {
        LibCharacterEquipment* equipment = self->unkd58;
        set_equipment_stamina(equipment, equipment_stamina(equipment) - 3);
        break;
    }
    case 0:
        if (((Battle276C80Game*)g_battle)->unk2c.bit7 == 0)
        {
            if (self->unkcd2 != 0)
            {
                reset_attack_input((Battle21CBF0Object2*)(((Battle276C80Game*)g_battle)->unk18->kernel), 0);
            }
        }
        else
        {
            s32 player = -1;

            if (self->unk553 == 0)
            {
                player = 0;
            }
            else if (self->unk553 == 1)
            {
                player = 1;
            }

            if (player >= 0)
            {
                reset_attack_input((Battle21CBF0Object2*)(((Battle276C80Game*)g_battle)->unk18->kernel), (void*)player);
            }
        }

        break;
    }

    self->unkcd7 = 0;
    self->unkcd8 = 0;
    self->unkcd9 = 0;
    self->unkcdc = 0;
    self->unkcdd = 0;
    self->unkd38 = 0;
    self->unkcd3 = self->unkcd2;
    Battle276C80Marker* marker = self->unkde0;

    if (marker != 0)
    {
        bool active = battle_is_effect_loaded((Battle243D50Object*)(((Battle276C80Game*)g_battle)->unk18->effects), self->unkde6, self->unkde4, self->unkde8);

        if (active)
        {
            marker->unk3a9 = 1;
            marker->unk360 = 1.0f / 28.0f;
            marker->unk476 = 1;
        }

        self->unkde0 = 0;
        self->unkde6 = -1;
        self->unkde4 = -1;
        self->unkde8 = -1;
    }
}

/** @brief Set the bonus and the count of the chain to their start values. */
void BattlePlayerActor::reset_chain()
{
    encoded_chain_bonus_copy = 250;
    encoded_chain_bonus = 0xB3;
    chain_count = 0;
}

struct Battle2773B0Object3
{
    Battle2773B0Object4* unk00;
    u8 unk04[0x2C];
};

struct Battle2773B0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Update the state in which a character taunts the enemies.
 *
 * The first step turns to the nearest actor and starts the timer that draws the enemies. The state ends with the motion.
 *
 * @param self Character.
 * TODO: My guess is that this is a taunt, because the enemies prefer the character while the timer runs.
 */
void update_taunt(BattlePlayerActor* self)
{
    Battle2773B0Object3 found;
    FieldVec4A direction;
    FieldVec4A angles;
    s32 is_finished;

    if (self->action_step == 0)
    {
        if (self->unk718 <= 900.0f)
        {
            self->unk718 = 900.0f;
        }

        find_nearest_actor(g_battle->app->characters, (Battle273110Object4*)self, (Battle273110Object5*)&found, 2);

        if (found.unk00 != 0 && found.unk00 != 0 && (void*)found.unk00 != (void*)self)
        {
            direction = found.unk00->unk60;
            direction.x = self->position.x - direction.x;
            direction.y = self->position.y - direction.y;
            direction.z = self->position.z - direction.z;
            func_004CF5E0(&direction);
            direction.x = -direction.x;
            direction.y = 0.0f;
            direction.z = -direction.z;
            direction.w = 1.0f;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&self->turn_target_rotation, (float*)&angles);
            self->turn_start_rotation = self->rotation;
            self->turn_ticks = 0.3f;
            self->turn_elapsed = 0.0f;
        }

        if (self->fury_recovery_delay <= 60.0f)
        {
            self->fury_recovery_delay = 60.0f;
        }

        battle_actor_use_fury(self, 1.0f);
        func_002AD1C0(self);
        self->part_index = -1;
        self->set_motion(0x16, 0.0f, 0, 0);

        if (self->player_controlled != 0 && g_battle->unk2c_bits.is_versus == 0)
        {
            set_camera_mode((Battle2492C0Object6*)g_battle->app->camera, 0xD, 0);
        }

        self->action_step++;
        return;
    }

    BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if (is_finished != 0)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
    }
}

/**
 * @brief Update the state in which a character cannot act.
 * @param actor Character.
 * @return Whether the state is over.
 */
s32 update_player_disabled(void* actor)
{
    return update_disabled_actor((Battle2AB490Object3*)actor);
}

class Battle2775F0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    Battle2775F0Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x35C];
    u8 unk570;
    u8 unk571[0x117];
    s32 unk688;
    u8 unk68c[0x374];
    FieldVec4A unka00;
    u8 unka10[0x2C5];
    s8 unkcd5;
    u8 unkcd6[0x6A];
    FieldVec4A unkd40;
};

struct Battle2775F0Object
{
    u8 unk00[0x207];
    u8 unk207;
    s8 unk208;
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Build the rotation that faces a direction.
 * @param result Resulting rotation.
 * @param direction Direction to face.
 */
static inline void get_facing_rotation(FieldVec4A* result, FieldVec4A* direction)
{
    FieldVec4A rotation;
    clear_vector((LibVector4*)&rotation);
    func_004CEE30(&rotation, direction, 0.0f);
    func_004CE4C0(result, &rotation);
}

/**
 * @brief Turn an actor to a direction.
 * @param self Actor.
 * @param direction New direction.
 */
static inline void face_direction(Battle2775F0Object2* self, FieldVec4A* direction)
{
    get_facing_rotation(&self->unka00, direction);
    self->unk688 = 0;
}

/**
 * @brief Update the state in which a character poses at the end of the battle.
 *
 * It turns to a fixed direction and plays the motion. Then the motion repeats, and the character stays near the place it has reached.
 *
 * @param self Character.
 */
void update_victory_pose(Battle2775F0Object2* self)
{
    FieldVec4A direction;
    FieldVec4A offset;
    FieldVec4A quaternion;
    FieldVec4A vector4;
    s32 is_at_section_end;

    switch (self->unk570)
    {
    case 0:
    {
        FieldVec4A direction;
        FieldVec4A quaternion;
        float angle = 180.0f;
        func_004CC2D0(0.017453292f * angle, &quaternion);
        direction.y = 0.0f;
        direction.x = quaternion.w;
        direction.z = quaternion.z;
        face_direction(self, &direction);
        self->unk90 = self->unka00;
        self->func_slot20(0x11, 5.0f + 15.0f * func_0010C8E0(), 0, 0);
        self->unk570++;
    }

    break;
    case 1:
        Battle2775F0Object* motion_part = self->unk1f0[self->unk213];

        if (motion_part == 0)
        {
            is_at_section_end = 0;
        }
        else
        {
            is_at_section_end = motion_part->unk207;
        }

        if (is_at_section_end != 0)
        {
            Battle2775F0Object* repeated_part = self->unk1f0[self->unk213];

            if (repeated_part != 0)
            {
                repeated_part->unk208 = 1;
            }

            self->unkcd5 = 1;
            self->unkd40 = self->unk60;
            self->unk570++;
        }

        break;
    default:
        offset = self->unk60;
        offset.x -= self->unkd40.x;
        offset.y -= self->unkd40.y;
        offset.z -= self->unkd40.z;

        if (!(vector_length(&offset) <= 4.0f))
        {
            self->unk60 = self->unkd40;
        }

        break;
    }
}

struct Battle2777D0Object2
{
    s32 unk00;
};

/**
 * @brief Find the slot an ability is set in.
 * @param self Character to search.
 * @param ability Ability number.
 * @return Slot, or -1 if the ability is not set.
 */
s32 find_ability_slot(BattlePlayerActor* self, s32 ability)
{
    if (ability > 0 && ability <= 0x9A)
    {
        Battle2777D0Object2* target = (Battle2777D0Object2*)&self->slot_abilities[0];
        s32 state = 0;

        do
        {
            if (target->unk00 == ability)
            {
                return state;
            }

            state++;
            target++;
        } while (state < 6);
    }

    return -1;
}

/**
 * @brief Read the mastery of an ability.
 * @param ability Ability number.
 * @return Mastery, negative when the lookup reports -1, or 0 without the ability.
 */
s32 BattlePlayerActor::get_ability_mastery(s32 ability)
{
    s32 mastery;
    s32 signed_mastery;
    s16 character_id = record->character_id;
    s32 skill_index = func_0040AF10(character_id, ability);

    if (skill_index <= -1)
    {
        return 0;
    }

    s32 status = equipment->get_skill_mastery(character_id, skill_index, 0, 0, &mastery, 0, 0);

    if (status == 0)
    {
        return 0;
    }

    if (status == -1)
    {
        signed_mastery = -mastery;
    }
    else
    {
        signed_mastery = mastery;
    }

    return signed_mastery;
}

/**
 * @brief Read the level of an ability that is set in a slot.
 * @param ability Ability number.
 * @return Level, negative when the lookup reports -1, or 0 if no slot has the ability.
 */
s32 BattlePlayerActor::get_ability_level(s32 ability)
{
    s32 level;
    s32 signed_level;
    s32 skill_index = func_0040AE00(record->character_id, ability);

    if (skill_index <= -1)
    {
        return 0;
    }

    s32 status = lib_resolve_detail_entry(equipment, record->character_id, skill_index, 0, 0, &level, 0);

    if (status == 0)
    {
        return 0;
    }

    if (find_ability_slot(this, ability) <= -1)
    {
        return 0;
    }

    if (status == -1)
    {
        signed_level = -level;
    }
    else
    {
        signed_level = level;
    }

    return signed_level;
}

/**
 * @brief Decode a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum or index.
 */
static inline s32 checked_tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    if (equipment->tactical_skill_states_checksum != tactical_skill_states_checksum(equipment->encoded_tactical_skill_states))
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 7)
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[index] ^ 0x77;
}

/**
 * @brief Read the state of a tactical skill.
 * @param number Number of the skill, starting at 1.
 * @return State of the skill, as a single bit for skill 5, or 0.
 */
s32 BattlePlayerActor::get_tactical_skill_state(s32 number)
{
    s32 skill_state;
    number--;
    skill_state = checked_tactical_skill_state(equipment, number);

    if (skill_state < 0)
    {
        skill_state = 0;
    }

    if (number == 4 && skill_state > 0)
    {
        skill_state = 1 << (skill_state - 1);
    }

    return skill_state;
}

struct Battle277AB0Object
{
    u8 unk00[0xB84];
    Battle277AB0Object3* unkb84;
    u8 unkb88[0x1D0];
    LibCharacterEquipment* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[1];
};

struct Battle277AB0Object3
{
    s16 unk00;
};

/**
 * @brief Give a character its equipment and read the abilities of its slots.
 * @param self Character.
 * @param equipment Equipment of the character.
 */
void set_player_equipment(Battle277AB0Object* self, LibCharacterEquipment* equipment)
{
    s32 ability;
    self->unkd58 = equipment;

    for (s32 i = 0; i < 6; i++)
    {
        s32 entry = battle_skill_index(equipment, i) - 1;

        if (entry >= 0 && lib_resolve_detail_entry(equipment, self->unkb84->unk00, entry, &ability, 0, 0, 0) != 0)
        {
            self->unkd8c[i] = ability;
        }
    }
}
