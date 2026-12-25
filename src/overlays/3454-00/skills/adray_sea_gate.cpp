#include "overlays/3454-00/skills/adray_sea_gate.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Find the wave of the effect, once its model exists. */
void BattleSeaGateEffect::on_model_created()
{
    N57Owner600text_002EF9F0* effect = (N57Owner600text_002EF9F0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk600 = func_473940(effect->unk50, D_3E1018);
}

struct Battle2F09F0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    Battle2F09F0Object3* unk334;
    u8 unk338[0x8];
    s32 unk340;
    u8 unk344[0x2B];
    u8 unk36f;
    u8 unk370[0x290];
    s32 unk600;
    void* unk604;
    void* unk608;
    float unk60c;
};

struct Battle2F09F0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Get the dot product of a vector and three components.
 * @param v First vector.
 * @param x X of the second vector.
 * @param y Y of the second vector.
 * @param z Z of the second vector.
 * @return The dot product.
 */
static inline float dot(const FieldVec4A& v, float x, float y, float z)
{
    return x * v.x + y * v.y + z * v.z;
}

/** @brief Update the attack: turn it to the target, spin its wave and start its two sequences. */
void BattleSeaGateEffect::update()
{
    Battle2F09F0Object2* self = (Battle2F09F0Object2*)this;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A wave_angles;
    FieldVec4A node_position;
    u8 pause_mask = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)self);

    switch (self->unk36f)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 32.0f))
        {
            position = self->unk60;
            direction = self->unk334->unk60;
            direction.y = 0.0f;
            direction.x -= position.x;
            float position_z = position.z;
            direction.z -= position_z;

            if (direction.x == 0.0f && direction.z == 0.0f)
            {
                if (position.x != 0.0f || position_z != 0.0f)
                {
                    clear_vector((LibVector4*)&direction);
                    direction.x -= position.x;
                    direction.z -= position.z;
                }
                else
                {
                    direction.x = 1.0f - battle_random_scaled(0.5f);
                    direction.z = 1.0f - battle_random_scaled(0.5f);
                }
            }

            func_004CF5E0(&direction);
            self->unk60c = func_004CD010(dot(direction, 0.0f, 0.0f, 1.0f));
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
            self->unk36f++;
            start_effect_sequencer((BattleGeneralAttack*)self, self->unk604, 0);
        }

        break;
    case 1:
        void* wave_rotation = (void*)(self->unk600 + 0x30);
        ((LibVector4*)&wave_angles)->func_004CDA40((LibVector4*)wave_rotation);
        wave_angles.y += self->unk60c;
        lib_quaternion_from_euler((FieldVec4B*)wave_rotation, (float*)&wave_angles);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 75.0f))
        {
            self->unk36f++;
            return;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 120.0f))
        {
            Battle2B8150Object6* transform = (Battle2B8150Object6*)operator new(0x210, 0);

            if (transform != 0)
            {
                transform = (Battle2B8150Object6*)func_004DAD90(transform);
            }

            if (transform != 0)
            {
                void* sequencer = (void*)self->unk340;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 30);
                    self->unk340 = 0;
                }

                if (!get_emitter_position((Battle3B5BE0Object3*)self->unk290, &node_position, 3))
                {
                    node_position = self->unk60;
                }

                transform->func_slot20(&node_position);
                self->unk340 = (s32)start_transform_sequencer((Battle3ACD10Object2*)transform, self->unk608, 1);
            }

            self->unk36f++;
        }

        break;
    }
}

struct Battle2F0E00Object6
{
    u8 unk00[0x8];
};

class Battle2F0E00Object3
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
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2F0E00Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x48];
    Battle2F0E00Object* unk2f14;
    s16 unk2f18;
    s16 unk2f1a;
    s32 unk2f1c;
};

struct Battle2F0E00Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2F0E00Object3* unk20;
    Battle2F0E00Object3* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

class Battle2F0E00Object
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
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    Battle2F0E00Object3* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x12];
    s8 unk3aa;
    u8 unk3ab[0x259];
    s32 unk604;
    s32 unk608;
};

/**
 * @brief Run Adray's Sea Gate: an effect while he prepares, then an attack on the ground under the target.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_adray_sea_gate(Battle2F0E00Object3* self)
{
    float marker;
    Battle2F0E00Object4 settings;
    FieldVec4A target_position;

    switch (self->unk570)
    {
    case 0:
        reset_adray_skill_effects((BattleAdrayActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        loop_motion_section((BattleActor*)self, 5, 1, 1, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 7));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)self->unk60;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)self->unk90;
        settings.unk18 = self->unk50;
        settings.unk20 = self;
        settings.unk24 = self;
        void* start_effect = create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            loop_motion_section((BattleActor*)start_effect, 5, 1, 1, 0);
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = (s32)start_effect;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 30.0f);
            Battle2F0E00Object* new_effect = (Battle2F0E00Object*)new (0) BattleSeaGateEffect;
            Battle2F0E00Object* effect = new_effect;

            if (effect != 0)
            {
                effect->unk334 = self->unkb88;
                effect->unk338 = self;
                ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
                s32 ability = self->unkcdf;
                effect->unk358 = 2;
                effect->unk35c = ability;
                target_position = self->unkb88->position;
                target_position.y = get_ground_height(&target_position);
                effect->unk60 = target_position;
                void* attack_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
                void* shape_start = (void*)battle_get_indexed_entry((BattleIndexedData*)attack_data, 4);
                s32 shape_data = battle_copy_aligned((s32)shape_start, battle_get_indexed_entry((BattleIndexedData*)attack_data, 5) - (s32)shape_start);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)attack_data, 2),
                                            battle_get_indexed_entry((BattleIndexedData*)attack_data, 3), shape_data, 1) &
                        0xFF)
                    {
                        shape_start = g_battle->app->effects;
                        s32 slot = battle_add_effect((Battle243E90Object3*)shape_start, effect, 1, 2);

                        if (slot >= 0)
                        {
                            effect->unk394 = from_sixteenths(self->func_slotC8());
                            effect->unk290 = 2;
                            effect->unk294 = slot;
                            effect->unk3aa = 1;
                            has_failed = 0;
                            effect->unk33c = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E05D0);
                            effect->unk350 = 60.0f;
                            add_attack_window((Battle3C8390Object2*)effect, 4, 42.0f, 140.0f);
                            s32 second_window = add_attack_window((Battle3C8390Object2*)effect, 8, 50.0f, 75.0f);
                            s32 third_window = add_attack_window((Battle3C8390Object2*)effect, 8, 130.0f, 160.0f);
                            set_attack_window_power_rate((Battle3C80E0Object2*)effect, second_window, 0.5f);
                            set_attack_window_power_rate((Battle3C80E0Object2*)effect, third_window, 0.5f);
                            s32 end_sequence = battle_get_indexed_entry((BattleIndexedData*)attack_data, 9);
                            effect->unk604 = battle_get_indexed_entry((BattleIndexedData*)attack_data, 8);
                            effect->unk608 = end_sequence;
                            self->unk2f14 = effect;
                            self->unk2f1a = 2;
                            self->unk2f18 = slot;
                            self->unk2f1c = battle_get_effect_serial((Battle243E00Object2*)shape_start, 2, slot);
                        }
                    }
                }

                if (has_failed)
                {
                    effect->func_slot10();
                    effect = 0;
                    FlushCache(0);
                }
            }

            self->unk2f14 = effect;
            self->unk570++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unkcda = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
