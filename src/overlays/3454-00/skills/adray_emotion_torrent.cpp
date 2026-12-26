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
    LibTransform* unk600;
};

/**
 * @brief Update the elemental part of Emotion Torrent. It follows the main attack, and fades when that is gone or its own motion ends.
 */
void BattleEmotionTorrentElement::update()
{
    FieldVec4A position;
    u8 pause_mask = effect_pause_mask;
    BattleStatus* target = g_battle->status;

    if (has_missing_bits(target->pause_flags, pause_mask) || target->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)this);

    switch (third_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 264.0f))
        {
            third_step++;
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
                third_step++;
            }
        }

        if (is_motion_held(&part_set) != 0)
        {
            is_fading = 1;
            *(s32*)&fade_rate = 0x7F800000;
            third_step++;
        }

        break;
    }
}

/** @brief Update the attack. After a while it stops following its owner, and then starts a sequence where it is. */
void BattleEmotionTorrentEffect::update()
{
    FieldVec4A position;
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)this);

    switch (third_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 264.0f))
        {
            follows_owner_position = 0;
            follows_owner_rotation = 0;
            follows_owner_direction = 0;
            third_step++;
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
                if (!get_emitter_position((BattleEffectOwner*)&pool, &position, 1))
                {
                    position = this->position;
                }

                transform->func_slot20(&position);
                sequencer = start_transform_sequencer((Battle3ACD10Object2*)transform, (void*)end_sequence, 1);
            }

            third_step++;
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
 */
void BattleAdrayActor::stop_adray_emotion_torrent_effects()
{
    emotion_torrent_effect.release(0.1f);

    BattleEffect* effect = element_effect.object;

    if (effect != 0)
    {
        bool is_loaded = element_effect.is_registered();

        if (is_loaded != 0)
        {
            battle_set_part_frame(&effect->part_set, 333.0f);
            effect->is_fading = 1;
            effect->fade_rate = 0.125f;
            effect->third_step = 100;
        }

        element_effect.clear();
    }
}

/**
 * @brief Stop Emotion Torrent early. Effects that have already gone past their first phase keep running.
 */
void BattleAdrayActor::stop_adray_emotion_torrent()
{
    ability_active = 0;
    void* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase < 6 && action_step < 3)
    {
        BattleEffect* effect = emotion_torrent_effect.object;

        if (effect != 0)
        {
            bool is_loaded = emotion_torrent_effect.is_registered();

            if (is_loaded)
            {
                if (effect->third_step == 0)
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.1f;
                }

                emotion_torrent_effect.clear();
            }
        }

        BattleEffect* element_effect = this->element_effect.object;

        if (element_effect != 0)
        {
            bool is_element_loaded = this->element_effect.is_registered();

            if (is_element_loaded)
            {
                if (element_effect->third_step == 0)
                {
                    battle_set_part_frame(&element_effect->part_set, 333.0f);
                    element_effect->is_fading = 1;
                    element_effect->fade_rate = 0.125f;
                    element_effect->third_step = 100;
                }

                this->element_effect.clear();
            }
        }
    }
}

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
static inline void set_handle(BattleEmotionTorrentElement* effect, void* target_effect, s32 pool, s32 slot, s32 serial)
{
    effect->followed_effect = (Battle2EF9F0Object*)((s32)target_effect);
    effect->followed_pool = pool;
    effect->followed_slot = slot;
    effect->followed_serial = serial;
}

/**
 * @brief Choose an element for Emotion Torrent, create its effect and give the element to the attack. The target's elemental responses set how likely each
 * element is.
 * @param self Actor to work on.
 * TODO: My guess is that a higher response number is a weakness. The numbers 1 and 2 are never chosen.
 */
void create_emotion_torrent_element(BattleAdrayActor* self)
{
    s32 element;
    s32 shape_start;
    u32 total_weight;
    s32 model_entry;
    s32 weights[5];
    s32 element_mask;
    s32 sequence_entry;
    void* effects;
    BattleEmotionTorrentElement* effect;
    void* skill_data;

    total_weight = 0x19;
    element = 4;

    for (s32 i = 0; i < 4; i++)
    {
        switch (self->target->elemental_responses[i])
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

    BattleEmotionTorrentElement* new_effect = (BattleEmotionTorrentElement*)new (0) BattleEmotionTorrentElement;
    effect = new_effect;

    if (effect != 0)
    {
        effect->target = (void*)((s32)self->target);
        effect->attacker = (void*)self;
        ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
        s32 ability = self->ability;
        effect->attack_kind = 2;
        effect->attack_index = ability;
        effect->position = self->position;
        effect->rotation = self->rotation;
        skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
        shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry + 1);
        s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry + 2) - shape_start);
        bool has_failed = 1;

        if (shape_data != 0)
        {
            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry)),
                                    battle_get_indexed_entry((BattleIndexedData*)skill_data, model_entry + 2), shape_data, 1) &
                0xFF)
            {
                effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

                if (slot >= 0)
                {
                    set_motion_hold((BattlePartSet*)&effect->part_set, 1);
                    set_handle(effect, (Battle2EFD20Object4*)self->emotion_torrent_effect.object, self->emotion_torrent_effect.pool, self->emotion_torrent_effect.slot, self->emotion_torrent_effect.serial);
                    float chain_rate = from_sixteenths(self->get_chain_bonus());
                    has_failed = 0;
                    effect->power_rate = chain_rate;
                    effect->pool = 2;
                    effect->slot = slot;
                    effect->hit_interval = 60.0f;
                    add_attack_window((Battle3C8390Object2*)effect, 4, 264.0f, 294.0f);
                    ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, sequence_entry), 0);
                    self->element_effect.pool = 2;
                    self->element_effect.slot = slot;
                    self->element_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                }
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            func_00121FE0(0);
        }
    }

    self->element_effect.object = (BattleEffect*)effect;
    set_emotion_torrent_element((Battle2EFD20Object4*)self->emotion_torrent_effect.object, element);
    ((Battle2F00B0Object8*)self->action_data[22])->unk00 = element_mask;
}

/**
 * @brief Run Adray's Emotion Torrent: one attack with three hit windows and an effect of a random element.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_adray_emotion_torrent(BattleAdrayActor* self)
{
    switch (self->action_step)
    {
    case 0:
        ((BattleAdrayActor*)self)->reset_adray_skill_effects();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot(self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)&self->part_set, 0);
        self->action_step++;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 20)));
        BattleEmotionTorrentEffect* new_effect = (BattleEmotionTorrentEffect*)new (0) BattleEmotionTorrentEffect;
        BattleEmotionTorrentEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->target = (void*)((s32)self->target);
            effect->attacker = (void*)self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->position = self->position;
            effect->rotation = self->rotation;
            effect->follows_owner_position = 0;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 1);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 2) - shape_start);
            bool has_failed = 1;

            if (shape_or_effects != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)skill_data, 0)),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 2), (s32)shape_or_effects, 1) &
                    0xFF)
                {
                    shape_or_effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)shape_or_effects, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->get_chain_bonus());
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)((s32)lib_find_named_entry((LibEntryManager*)effect->model, (char*)D_3E05D0));
                        effect->hit_interval = 25.0f;
                        add_attack_window((Battle3C8390Object2*)effect, 4, 115.0f, 130.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 295.0f, 310.0f);
                        s32 last_window = add_attack_window((Battle3C8390Object2*)effect, 4, 320.0f, 360.0f);
                        set_all_attack_windows_resistance((BattleGeneralAttack*)effect, 0x20);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 40.0f, 35.0f);
                        effect->end_sequence = battle_get_indexed_entry((BattleIndexedData*)skill_data, 0x1A);
                        self->emotion_torrent_effect.object = (BattleEffect*)effect;
                        self->emotion_torrent_effect.pool = 2;
                        self->emotion_torrent_effect.slot = slot;
                        self->emotion_torrent_effect.serial = battle_get_effect_serial((Battle243E00Object2*)shape_or_effects, 2, slot);
                        create_emotion_torrent_element((BattleAdrayActor*)self);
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

        self->emotion_torrent_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 240.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, 0.1f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 264.0f))
        {
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->emotion_torrent_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
