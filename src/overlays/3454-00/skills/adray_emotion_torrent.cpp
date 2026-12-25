#include "overlays/3454-00/skills/adray_emotion_torrent.h"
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

struct N57Owner600text_002EF9F0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
};

struct N57Owner460text_002EF9F0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
};

struct ConstantByteSetterOwnertext_002EF9F0
{
    u8 unk00[0x39D];
    u8 unk39d;
};

struct ConditionalByteUpdate2FE0text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2454];
    u8 matchFlag;
    u8 updateFlag;
};

struct ConditionalByteUpdate3010text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2484];
    u8 matchFlag;
    u8 updateFlag;
};

struct ConditionalByteUpdate3020text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2494];
    u8 matchFlag;
    u8 updateFlag;
};

struct Battle2EF9F0Object
{
    u8 unk00[0x600];
    Battle2B2050Object* unk600;
};

/**
 * @brief Update the elemental part of Emotion Torrent. It follows the main attack, and fades when that is gone or its own motion ends.
 */
void BattleEmotionTorrentElement::update()
{
    FieldVec4A position;
    u8 pause_mask = unk2a4;
    BattleStatus* target = g_battle->status;

    if (has_missing_bits(target->pause_flags, pause_mask) || target->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)this);

    switch (unk36f)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 264.0f))
        {
            unk36f++;
        }
    case 1:
        Battle2EF9F0Object* effect = followed_effect;

        if (effect != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, followed_pool, followed_slot, followed_serial);

            if (is_loaded)
            {
                LibTransform* node = (LibTransform*)effect->unk600;

                if (!node->matrix_ready)
                {
                    node->update_transform_matrix();
                }

                position.x = node->transform.m[0][3];
                position.y = node->transform.m[1][3];
                position.z = node->transform.m[2][3];
                position.w = 1.0f;
                this->position = position;
            }
            else
            {
                followed_effect = 0;
                battle_set_part_frame(&part_set, 333.0f);
                is_fading = 1;
                fade_rate = 0.125f;
                unk36f++;
            }
        }

        if (is_motion_held(&part_set) != 0)
        {
            is_fading = 1;
            *(s32*)&fade_rate = 0x7F800000;
            unk36f++;
        }

        break;
    }
}

/** @brief Update the attack. After a while it stops following its owner, and then starts a sequence where it is. */
void BattleEmotionTorrentEffect::update()
{
    FieldVec4A position;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)this);

    switch (unk36f)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 264.0f))
        {
            follows_owner_position = 0;
            follows_owner_rotation = 0;
            follows_owner_direction = 0;
            unk36f++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 292.0f))
        {
            Battle2B8150Object6* transform = (Battle2B8150Object6*)operator new(0x210, 0);

            if (transform != 0)
            {
                transform = (Battle2B8150Object6*)func_004DAD90(transform);
            }

            if (transform != 0)
            {
                if (!get_emitter_position((Battle3B5BE0Object3*)&unk290, &position, 1))
                {
                    position = this->position;
                }

                transform->func_slot20(&position);
                sequencer = start_transform_sequencer((Battle3ACD10Object2*)transform, (void*)end_sequence, 1);
            }

            unk36f++;
        }

        break;
    }
}

struct Battle2EFD20Object4
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x5B4];
    s32 unk608;
};

class Battle2EFD20Object3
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

    u8 unk04[0x55C];
    FieldVec4A unk560;
};

/**
 * @brief Store the element of Emotion Torrent and give five of its models the values for that element.
 * @param self Effect to work on.
 * @param element Zero to three for an element, four for none.
 * TODO: My guess is that the three values are a color.
 */
void set_emotion_torrent_element(Battle2EFD20Object4* self, s32 element)
{
    self->unk608 = element;
    s32 model = self->unk50;
    s32 offset_index = element * 3;

    for (s32 i = 0; i < 5; i++)
    {
        Battle2EFD20Object3* glow = (Battle2EFD20Object3*)func_00473940((void*)model, D_3E00C0[i]);

        if (glow != 0)
        {
            float* offset = &D_3E0120[offset_index];
            FieldVec4A offsets = glow->unk560;
            offsets.x = offset[0];
            offsets.y = offset[1];
            offsets.z = offset[2];
            glow->unk560 = offsets;
            glow->func_slot8C();
        }
    }
}

/** @brief Find the node that the elemental part follows, once the model exists. */
void BattleEmotionTorrentEffect::on_model_created()
{
    N57Owner600text_002EF9F0* effect = (N57Owner600text_002EF9F0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk600 = func_473390(effect->unk50, D_3E1008);
}

/**
 * @brief Fade out both effects of Emotion Torrent and forget them.
 * @param self Actor to work on.
 */
void stop_adray_emotion_torrent_effects(BattleAdrayActor* self)
{
    self->emotion_torrent_effect.release(0.1f);

    BattleEffect* effect = self->element_effect.object;

    if (effect != 0)
    {
        bool is_loaded = self->element_effect.is_registered();

        if (is_loaded != 0)
        {
            battle_set_part_frame(&effect->part_set, 333.0f);
            effect->is_fading = 1;
            effect->fade_rate = 0.125f;
            effect->unk36f = 100;
        }

        self->element_effect.clear();
    }
}

/**
 * @brief Stop Emotion Torrent early. Effects that have already gone past their first phase keep running.
 * @param self Actor to work on.
 */
void stop_adray_emotion_torrent(BattleAdrayActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase < 6 && self->action_step < 3)
    {
        BattleEffect* effect = self->emotion_torrent_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->emotion_torrent_effect.is_registered();

            if (is_loaded)
            {
                if (effect->unk36f == 0)
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.1f;
                }

                self->emotion_torrent_effect.object = 0;
                self->emotion_torrent_effect.pool = -1;
                self->emotion_torrent_effect.slot = -1;
                self->emotion_torrent_effect.serial = -1;
            }
        }

        BattleEffect* element_effect = self->element_effect.object;

        if (element_effect != 0)
        {
            bool is_element_loaded = self->element_effect.is_registered();

            if (is_element_loaded)
            {
                if (element_effect->unk36f == 0)
                {
                    battle_set_part_frame(&element_effect->part_set, 333.0f);
                    element_effect->is_fading = 1;
                    element_effect->fade_rate = 0.125f;
                    element_effect->unk36f = 100;
                }

                self->element_effect.object = 0;
                self->element_effect.pool = -1;
                self->element_effect.slot = -1;
                self->element_effect.serial = -1;
            }
        }
    }
}

struct Battle2F00B0Object9
{
    u8 unk00[0x8];
};

class Battle2F00B0Object6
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

    virtual u8 func_slotC8();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0xAE8];
    BattleActor* unkb88;
    u8 unkb8c[0xC4];
    Battle2F00B0Object8* unkc50;
    u8 unkc54[0x8B];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2F00B0Object9 unkda4[1071];
    u8 unk2f1c[0x4];
    Battle2EFD20Object4* unk2f20;
    s16 unk2f24;
    s16 unk2f26;
    s32 unk2f28;
    Battle2F00B0Object3* unk2f2c;
    s16 unk2f30;
    s16 unk2f32;
    s32 unk2f34;
};

class Battle2F00B0Object3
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
    Battle2F00B0Object6* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x268];
    s32 unk600;
    s32 unk604;
    s32 unk608;
    s32 unk60c;
};

struct Battle2F00B0Object8
{
    s32 unk00;
};

/**
 * @brief Store which effect the elemental part follows.
 * @param effect Elemental part to change.
 * @param target_effect Effect to follow.
 * @param pool Pool of that effect.
 * @param slot Slot of that effect in the pool.
 * @param serial Serial number of that effect.
 */
static inline void set_handle(Battle2F00B0Object3* effect, void* target_effect, s32 pool, s32 slot, s32 serial)
{
    effect->unk600 = (s32)target_effect;
    effect->unk604 = pool;
    effect->unk608 = slot;
    effect->unk60c = serial;
}

/**
 * @brief Choose an element for Emotion Torrent, create its effect and give the element to the attack. The target's elemental responses set how likely each
 * element is.
 * @param self Actor to work on.
 * TODO: My guess is that a higher response number is a weakness. The numbers 1 and 2 are never chosen.
 */
void create_emotion_torrent_element(Battle2F00B0Object6* self)
{
    s32 element;
    s32 shape_start;
    u32 total_weight;
    s32 model_entry;
    s32 weights[5];
    s32 element_mask;
    s32 sequence_entry;
    void* effects;
    Battle2F00B0Object3* effect;
    void* skill_data;

    total_weight = 0x19;
    element = 4;

    for (s32 i = 0; i < 4; i++)
    {
        switch (self->unkb88->elemental_responses[i])
        {
        case 1:
        case 2:
            weights[i] = -1;
            break;
        case 3:
            weights[i] = 0xC;
            total_weight += 0xC;
            break;
        case 4:
            weights[i] = 60;
            total_weight += 60;
            break;
        case 5:
            weights[i] = 100;
            total_weight += 100;
            break;
        default:
            weights[i] = 30;
            total_weight += 30;
            break;
        }
    }

    s32 roll = func_0010CF80() % total_weight;

    for (s32 j = 0; j < 5; j++)
    {
        s32 weight = weights[j];

        if (roll < weight)
        {
            element = j;
            break;
        }

        if (weight > 0)
        {
            roll -= weight;
        }
    }

    switch (element)
    {
    case 0:
        model_entry = 0xC;
        element_mask = 1;
        sequence_entry = 0x18;
        break;
    case 1:
        model_entry = 6;
        element_mask = 2;
        sequence_entry = 0x16;
        break;
    case 2:
        model_entry = 3;
        element_mask = 4;
        sequence_entry = 0x15;
        break;
    case 3:
        model_entry = 9;
        element_mask = 8;
        sequence_entry = 0x17;
        break;
    default:
        model_entry = 0xF;
        element_mask = 0;
        sequence_entry = 0x19;
        break;
    }

    Battle2F00B0Object3* new_effect = (Battle2F00B0Object3*)new (0) BattleEmotionTorrentElement;
    effect = new_effect;

    if (effect != 0)
    {
        effect->unk334 = (s32)self->unkb88;
        effect->unk338 = self;
        ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
        s32 ability = self->unkcdf;
        effect->unk358 = 2;
        effect->unk35c = ability;
        effect->unk60 = self->unk60;
        effect->unk90 = self->unk90;
        skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry + 1);
        s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry + 2) - shape_start);
        bool has_failed = 1;

        if (shape_data != 0)
        {
            if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry),
                                    battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry + 2), shape_data, 1) &
                0xFF)
            {
                effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

                if (slot >= 0)
                {
                    set_motion_hold((BattlePartSet*)effect->unk1f0, 1);
                    set_handle(effect, self->unk2f20, self->unk2f26, self->unk2f24, self->unk2f28);
                    float chain_rate = from_sixteenths(self->func_slotC8());
                    has_failed = 0;
                    effect->unk394 = chain_rate;
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    effect->unk350 = 60.0f;
                    add_attack_window((Battle3C8390Object2*)effect, 4, 264.0f, 294.0f);
                    start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, sequence_entry), 0);
                    self->unk2f32 = 2;
                    self->unk2f30 = slot;
                    self->unk2f34 = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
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

    self->unk2f2c = effect;
    set_emotion_torrent_element(self->unk2f20, element);
    self->unkc50->unk00 = element_mask;
}

struct Battle2F0510Object4
{
    u8 unk00[0x8];
};

class Battle2F0510Object3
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
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2F0510Object4 unkda4[1071];
    u8 unk2f1c[0x4];
    Battle2F0510Object* unk2f20;
    s16 unk2f24;
    s16 unk2f26;
    s32 unk2f28;
};

class Battle2F0510Object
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
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2F0510Object3* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xD];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x2];
    s8 unk3aa;
    u8 unk3ab[0x259];
    s32 unk604;
};

/**
 * @brief Run Adray's Emotion Torrent: one attack with three hit windows and an effect of a random element.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_adray_emotion_torrent(Battle2F0510Object3* self)
{
    switch (self->unk570)
    {
    case 0:
        reset_adray_skill_effects((BattleAdrayActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 20));
        Battle2F0510Object* new_effect = (Battle2F0510Object*)new (0) BattleEmotionTorrentEffect;
        Battle2F0510Object* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = (s32)self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk60 = self->unk60;
            effect->unk90 = self->unk90;
            effect->unk3a5 = 0;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 1);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 2) - shape_start);
            bool has_failed = 1;

            if (shape_or_effects != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 2), (s32)shape_or_effects, 1) &
                    0xFF)
                {
                    shape_or_effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)shape_or_effects, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        effect->unk3aa = 1;
                        has_failed = 0;
                        effect->unk33c = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E05D0);
                        effect->unk350 = 25.0f;
                        add_attack_window((Battle3C8390Object2*)effect, 4, 115.0f, 130.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 295.0f, 310.0f);
                        s32 last_window = add_attack_window((Battle3C8390Object2*)effect, 4, 320.0f, 360.0f);
                        set_all_attack_windows_resistance((Battle3C8150Object2*)effect, 0x20);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 40.0f, 35.0f);
                        effect->unk604 = battle_get_indexed_entry((BattleIndexedData*)skill_data, 0x1A);
                        self->unk2f20 = effect;
                        self->unk2f26 = 2;
                        self->unk2f24 = slot;
                        self->unk2f28 = battle_get_effect_serial((Battle243E00Object2*)shape_or_effects, 2, slot);
                        create_emotion_torrent_element((Battle2F00B0Object6*)self);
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

        self->unk2f20 = effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 240.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.1f);
            self->unk570++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 264.0f))
        {
            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2f20 = 0;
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
