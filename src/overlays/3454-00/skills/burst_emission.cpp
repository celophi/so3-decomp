#include "overlays/3454-00/skills/burst_emission.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2D5870Object;
struct Battle3B5870Object;

struct Battle2D5500Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

/**
 * @brief Update the burst: it hits as long as Maria keeps firing, then plays the end of its motion and is released after its last particle.
 */
void BattleBurstEmissionEffect::update()
{
    float marker;
    FieldVec4A center;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    switch (state)
    {
    case 0:
        if (is_looping != 0 || is_canceled != 0)
        {
            state = 1;
            hit_interval = 10.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase > 5 || is_canceled != 0)
        {
            state = 2;
            set_motion_repeat(&part_set, 0);
            battle_set_part_frame(&part_set, 50.0f);
            return;
        }

        center = position;
        test_effect_hit((Battle3B5870Object*)&unk290, &center, 0xF, 4);

        if (is_looping == 0)
        {
            get_motion_marker(&part_set, &marker);

            if (!(marker < 2.0f))
            {
                state = 2;
                return;
            }
        }

        break;
    case 2:
        Battle2D5500Object* particles = hit_particles;

        if (particles != 0)
        {
            particles->unk1dd = 1;
            hit_particles = 0;
        }

        if (battle_part_is_finished(&part_set))
        {
            state = 3;
            return;
        }

        break;
    case 3:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        break;
    default:
        static_cast<BattleEffectOwner&>(*this).release();
        break;
    }
}

/** @brief Destroy the object. */
BattleBurstEmissionEffect::~BattleBurstEmissionEffect()
{
}

struct Battle2D5790Object2
{
    u8 unk00[0x479];
    s8 unk479;
};

/**
 * @brief Stop Burst Emission: end its sounds and tell the burst to end.
 * @param self Maria.
 */
void stop_burst_emission(BattleMariaActor* self)
{
    self->ability_active = 0;
    BattleSequencer* running_sequencer = self->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2D5790Object2* effect = (Battle2D5790Object2*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk479 = 1;
            }

            self->ability_effect.clear();
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2D5870Object6
{
    u8 unk00[0x8];
};

class Battle2D5870Object5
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
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D5870Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2D5870Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x44];
    float unk2f10;
};

class Battle2D5870Object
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
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2D5870Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
    s32 unk474;
    s8 unk478;
    s8 unk479;
};

/**
 * @brief Update Burst Emission. The firing part repeats as long as the button is pressed again in time and the fury can be paid.
 * @param self Maria.
 */
void update_burst_emission_skill(Battle2D5870Object5* self)
{
    float marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    u8 step = self->unk570;
    Battle2D5870Object* current_effect = self->unk2ec0;

    switch (step)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)((void*)self->unk1f0), (u8)0);
        self->unk570++;
        BattleSequencer* old_sequencer = self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = battle_start_sequencer(
            self,
            (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)])), 6));
        Battle2D5870Object* made = (Battle2D5870Object*)new (0) BattleBurstEmissionEffect;
        Battle2D5870Object* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            void* manager = (void*)self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = (s32)manager;
            effect->unk458 = 0;
            effect->unk60 = start_position = self->unk60;
            effect->unk90 = start_rotation = self->unk90;
            void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            effect->unk474 = battle_get_indexed_entry((BattleIndexedData*)ability_data, 3);
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 2), shape_data, 1) &
                    0xFF)
                {
                    manager = (void*)(s32)g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk394 = chain_bonus;
                        effect->unk39a = 2;
                        effect->unk290 = 2;
                        effect->unk294 = effect_slot;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, 2, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = effect;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)((void*)self->unk1f0), (float*)((void*)&marker));

        if (!(marker < 1.0f))
        {
            self->unk570++;
            self->unk2f10 = 0.0f;
            set_motion_repeat((BattlePartSet*)((void*)self->unk1f0), (u8)1);

            if (current_effect != 0)
            {
                current_effect->unk478 = 1;
                set_motion_repeat((BattlePartSet*)((void*)current_effect->unk1f0), (u8)1);
            }
        }

        break;
    case 2:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)self, 0x1A, 0, -100) != 0)
        {
            self->unk571 = 1;
        }

        float loop_time = self->unk2f10 + D_1B6688;
        self->unk2f10 = loop_time;

        if (!(loop_time < 4.0f))
        {
            self->unk2f10 = 0.0f;

            if (self->unk571 != 0 && pay_skill_step_fury((BattlePlayerActor*)self, 0x1A, 0, 1) != 0)
            {
                self->unk571 = 0;
                return;
            }

            self->unk570++;
            set_motion_repeat((BattlePartSet*)((void*)self->unk1f0), (u8)0);

            if (current_effect != 0)
            {
                current_effect->unk478 = 0;
                set_motion_repeat((BattlePartSet*)((void*)current_effect->unk1f0), (u8)0);
                self->unk2ec0 = 0;
            }

            BattleSequencer* looping_sequencer = self->unkbb8;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signal7 = 1;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)self->unk1f0)))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* last_sequencer = self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
