#include "overlays/3454-00/skills/magnetic_field.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/magnetic_field_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

extern u8 D_3E0BE0[];
extern u8 D_3E0BF0[];

/** @brief Destroy the object. */
BattleMagneticFieldEffect::~BattleMagneticFieldEffect()
{
}

struct Battle2D6A10Object5
{
    u8 unk00[0x8];
};

class Battle2D6A10Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual u8 func_slotC8();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x104];
    s32 unkcc0;
    u8 unkcc4[0xD];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D6A10Object5 unkda4[1072];
    u8 unk2f24[0x4];
    BattleMagneticFieldEffect* unk2f28;
    s16 unk2f2c;
    s16 unk2f2e;
    s32 unk2f30;
};

/**
 * @brief Update Magnetic Field: create the field around Maria and wait for the end of the motion.
 * @param actor Maria.
 */
void update_magnetic_field_skill(void* actor)
{
    BattleMagneticFieldEffect* effect;
    BattleMagneticFieldEffect* made;
    void* ability_data;
    bool has_failed;
    s32 effect_slot;
    void* manager;
    float chain_bonus;
    void* last_sequencer;
    void* old_sequencer;

    FieldVec4A start_position;
    Battle2D6A10Object4* self = (Battle2D6A10Object4*)actor;

    switch (self->unk570)
    {
    case 0:
        ((BattleMariaActor*)self)->stop_maria_skill_effects();
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->unkcc0 = 0;
        self->func_slot20(((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
        self->unk570++;
        old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (int)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]),
                                                  (s32)4));
        made = new (0) BattleMagneticFieldEffect;
        effect = made;

        if (effect != 0)
        {
            effect->target = (void*)self->unkb88;
            effect->attacker = self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->unk458[0] = 0;
            effect->has_filters = 1;
            effect->position = start_position = self->unk60;
            ability_data = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)];
            has_failed = 1;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0)),
                                    battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1), 0, 0) &
                0xFF)
            {
                manager = (void*)(s32)g_battle->app->effects;
                effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (effect_slot >= 0)
                {
                    chain_bonus = from_sixteenths(self->func_slotC8());
                    has_failed = 0;
                    effect->power_rate = chain_bonus;
                    effect->pool = 2;
                    effect->slot = effect_slot;
                    effect->hit_interval = 30.0f;
                    self->unk2f2e = 2;
                    self->unk2f2c = effect_slot;
                    self->unk2f30 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, effect_slot);
                    ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5), (s32)0);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2f28 = effect;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
