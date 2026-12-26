#include "overlays/3253-00/skills/ethereal_blast.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/fate_enchant_weapon.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle2B5C60Object2
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    s32 unk368;
    u8 unk36c[0xE4];
    Battle2B5C60Object* unk460;
    float unk464;
    s8 unk468;
};

struct Battle2B5C60Object
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Start to end the beam: stop its emitters and let its light fade.
 * @param self Beam effect.
 */
void fade_out_ethereal_blast(Battle2B5C60Object2* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk468 = 1;
        stop_effect_emitters(self->unk290);
        self->unkeb = 0;
        self->unk460 = (Battle2B5C60Object*)func_004A0FC0(self->unk50, D_3E2318);
        Battle2B5C60Object* light = self->unk460;

        if (light != 0)
        {
            self->unk464 = light->unk22c;
        }

        self->unk368 = 0;
    }

    self->unk364 += g_frame_ticks;
}

void test_effect_hit(Battle3B5870Object* self, void* object, u8 value, s8 value2);

/** @brief Update the beam. It hits between the times 52 and 80, and its light fades when it ends. */
void BattleEtherealBlastEffect::update()
{
    FieldVec4A position;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((BattleEffect*)this);
    update_effect_shape_lines((BattleEffectOwner*)&pool);

    if (is_ending == 0)
    {
        u8 state = this->state;

        if (state == 0)
        {
            float time = timer;

            if (52.0f <= time)
            {
                if (80.0f <= time)
                {
                    this->state = state + 1;
                }

                if (get_emitter_position((Battle3B5BE0Object3*)&pool, &position, 1) == 0)
                {
                    position = ((BattleActor*)target)->position;
                    float height = ((BattleActor*)target)->height;
                    position.y -= 0.55f * height;
                }

                test_effect_hit((Battle3B5870Object*)&pool, &position, 0xF, 4);
            }
        }
        else if (has_live_particles((BattleEffectOwner*)&pool) == 0)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
    else if (light != 0 && second_step == 0)
    {
        float brightness = light_brightness * (1.0f - 0.05f * timer);
        brightness = ee_max(brightness, 0.0f);
        (light)->unk22c = brightness;

        if (brightness == 0.0f)
        {
            second_step++;
        }
    }
    else if (has_live_particles((BattleEffectOwner*)&pool) == 0)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }

    timer += g_frame_ticks;
}

/** @brief Destroy the object. */
BattleEtherealBlastEffect::~BattleEtherealBlastEffect()
{
}

struct Battle2B5FB0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0xE4];
    Battle2B5C60Object* unk460;
    float unk464;
    s8 unk468;
};

/**
 * @brief Stop the ability and let its beam fade.
 * @param self Fayt.
 */
void stop_ethereal_blast(BattleFaytActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2B5FB0Object* effect = (Battle2B5FB0Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk468 = 1;
                stop_effect_emitters(effect->unk290);
                effect->unkeb = 0;
                effect->unk460 = (Battle2B5C60Object*)func_004A0FC0(effect->unk50, D_3E2318);
                Battle2B5C60Object* light = effect->unk460;

                if (light != 0)
                {
                    effect->unk464 = light->unk22c;
                }

                effect->unk368 = 0;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2B60B0Object7
{
    u8 unk00[0x8];
};

class Battle2B60B0Object4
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

        u8 unk04[0x4C];
        s32 unk50;
        u8 unk54[0x8];
        Battle2B60B0Object6* unk58;
        FieldVec4A unk60;
        u8 unk70[0x180];
        u8 unk1f0[0x389];
        u8 unk570;
        u8 unk571[0x60E];
        s32 unkb88;
        u8 unkb8c[0x2C];
        void* unkbb8;
        u8 unkbbc[0x125];
        s8 unkcd1;
        u8 unkcd2[0xC];
        u8 unkcdf;
        u8 unkce0[0xAD];
        Battle2B60B0Object7 unkda4[6];
        u8 unkdd4[0x20E8];
        Battle2B60B0Object2* unk2ec0;
        s16 unk2ec4;
        s16 unk2ec6;
        s32 unk2ec8;
        u8 unk2ec0_old[0x10];
};

struct Battle2B60B0Object6
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

class Battle2B60B0Object2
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

        u8 unk04[0x4C];
        void* unk50;
        u8 unk54[0xC];
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x1F0];
        s32 unk290;
        s32 unk294;
        u8 unk298[0x10];
        s32 unk2a8;
        u8 unk2ac[0x88];
        s32 unk334;
        Battle2B60B0Object4* unk338;
        s32 unk33c;
        u8 unk340[0x10];
        float unk350;
        u8 unk354[0x4];
        s32 unk358;
        s32 unk35c;
        u8 unk360[0x34];
        float unk394;
        u8 unk398[0x2];
        s8 unk39a;
        u8 unk39b[0xF];
        s8 unk3aa;
        u8 unk3ab[0x9D];
        s8 unk458;
        u8 unk459[0xF];
        s8 unk468;
};

/**
 * @brief Update the ability that shoots a beam. It creates a flash and the beam, then waits for the motion to end.
 * @param self Fayt.
 */
void update_ethereal_blast_skill(BattleFaytActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->action_step)
    {
    case 0:
        end_enchant_weapon(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (57, D_3E2320) BattleDebugText, D_3E2330);
        }

        position = self->position;
        rotation = *(FieldVec4A*)&((LibTransform*)self->sound_emitter)->orientation;
        BattleEffect* emitter = new (66, D_3E2320) BattleEffect;

        if (emitter != 0)
        {
            emitter->target = self->target;
            emitter->attacker = self;
            static_cast<BattleEffectOwner&>(*emitter).link_owner();
            s32 ability = self->ability;
            emitter->attack_kind = 2;
            emitter->attack_index = ability;
            emitter->position = position;
            emitter->rotation = rotation;
            emitter->model->linked = (LibEntryManager*)self->model;
            bool has_failed = 1;

            if (emitter->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, emitter, 1, 4);

                if (slot >= 0)
                {
                    emitter->ends_itself = 1;
                    emitter->waits_for_particles = 1;
                    emitter->end_mode = 3;
                    emitter->end_limit = 0;
                    emitter->pool = 4;
                    has_failed = 0;
                    emitter->slot = slot;
                }
            }

            if (has_failed)
            {
                delete emitter;
                emitter = 0;
                FlushCache(0);
            }
        }

        if (emitter == 0)
        {
            battle_show_debug_text(new (94, D_3E2320) BattleDebugText, D_3E2350);
        }

        BattleEtherealBlastEffect* effect = new (97, D_3E2320) BattleEtherealBlastEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->attacker = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 index = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = index;
            effect->position = position;
            effect->rotation = rotation;
            effect->unk458[0] = 0;
            s32 source = battle_get_indexed_entry(record, 4);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry(record, 5) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record, 2), battle_get_indexed_entry(record, 3), copy, 1) & 0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->pool = 2;
                        effect->slot = slot;
                        self->ability_effect.pool = 2;
                        has_failed = 0;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (133, D_3E2320) BattleDebugText, D_3E2370);
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        self->action_step++;
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer = self->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
