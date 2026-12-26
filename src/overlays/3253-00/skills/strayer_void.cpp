#include "overlays/3253-00/skills/strayer_void.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_placement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/fate_enchant_weapon.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/3253-00/system/battle_setup.h"

s32 func_004A1120(void* object0, const char* name);

/** @brief Find the nodes of the effect that turn and scroll. */
void BattleStrayerVoidEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    spin_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E2388);
    aura_shapes[0] = (ScrollingAuraShape*)func_004A1120(model, (const char*)D_3E2398);
    aura_shapes[1] = (ScrollingAuraShape*)func_004A1120(model, (const char*)D_3E23B0);
}

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Update the field of strikes.
 *
 * While it is held, every opponent within range is hit at random moments and cannot act.
 *
 */
void BattleStrayerVoidEffect::update()
{
    s32 marker;
    FieldVec4A angles;
    FieldVec4A position;
    FieldVec4A hit_origin;
    FieldVec4A hit_point;
    FieldVec4A offset;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C38B0((Battle3C83D0Object6*)this);
        s32 i = 0;

        while (i < 2)
        {
            ScrollingAuraShape* aura = aura_shapes[i];

            if (aura != 0)
            {
                float scroll_time = scroll_times[i] + D_1B66B4;
                float phase = scroll_time * D_1B6100[i];

                if (!(phase <= 1.0f))
                {
                    phase -= 1.0f;
                    scroll_time = phase * D_1B60F8[i];
                }

                scroll_times[i] = scroll_time;

                if (i == 0)
                {
                    aura->scroll_y = phase;
                }
                else
                {
                    aura->scroll_x = phase;
                }
            }

            i++;
        }

        LibTransform* node = spin_node;
        LibVector4* spin_rotation = &node->orientation;

        if (node != 0)
        {
            func_004CDA40(&angles, spin_rotation);
            float angle = angles.y + 0.12566371f * D_1B66B4;
            angles.y = angle;

            if (!(angle < 6.2831855f))
            {
                angles.y = angle - 6.2831855f;
            }

            func_004E8EE0(spin_rotation, &angles);
        }

        switch (unk36f)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                unk36f++;
                return;
            }

            break;
        case 1:
            position = this->position;
            u8 side = get_actor_side((BattleActor*)this->target);

            if (g_battle->status->phase <= 4)
            {
                float* hit_timer = hit_timers;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 j = 0;

                while (j < 0xB)
                {
                    BattleActor* target = characters->actors[j];

                    if (target != 0 && side == get_actor_side(target) && !battle_actor_is_down(target) && !is_out_of_battle((const BattleObjectB84*)target) &&
                        is_actor_in_range(&position, target, 1000.0f))
                    {
                        if (*hit_timer <= 0.0f && (resident_next_random_word() & 0xFF) <= 0x19)
                        {
                            *hit_timer = hit_interval;
                            hit_origin = this->position;
                            hit_point = target->position;
                            float height = target->height;
                            hit_point.y -= 0.3f * height;
                            vu0_subtract_xyz(&offset, &hit_origin, &hit_point);
                            offset.y = 0.0f;
                            func_004EA000(&offset);
                            float reach = target->radius;
                            float distance = 1.15f;
                            distance *= reach;
                            hit_point.x += offset.x * distance;
                            hit_point.z += offset.z * distance;
                            ((BattleActor*)unk338)->unk543_bits.overrides_silent_hit = 1;
                            ((BattleActor*)unk338)->unk543_bits.silent_hit = 1;
                            battle_apply_attack_hit((BattleActor*)unk338, target, &hit_point, attack_kind, attack_index, &hit_origin, 0x1A, 0, 0);
                            ((BattleActor*)unk338)->unk543_bits.overrides_silent_hit = 0;
                        }

                        if (!get_actor_disable_flags(target))
                        {
                            func_002AFE70(target);
                        }
                    }

                    hit_timer++;
                    j++;
                }
            }

            if (is_ending)
            {
                unk36f++;
            }

            break;
        }
    }
}

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Stop the ability, fade its effect out and make Fayt visible again.
 * @param self Fayt.
 */
void stop_strayer_void(BattleFaytActor* self)
{
    self->ability_active = 0;
    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 0x3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        self->ability_effect.release(0.035714287f);
    }
    else
    {
        self->ability_effect.object = 0;
    }

    set_model_render_mode((Battle270480Object4*)self, 0);
    FieldVec4A color = self->scale;
    color.w = 1.0f;
    battle_effect_body_set_color((Battle270810Object6*)self, &color);
}

class Battle2B2050Object;
class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle270480Object4;
class Battle2B6A60Object3;
struct Battle2B6A60Object6;
class Battle2B6A60Object7;

float func_004E7600(void* object0, void* object1);

struct Battle2B6A60Object10
{
    u8 unk00[0x8];
};

class Battle2B6A60Object8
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

        u8 unk04[0x3C];
        FieldVec4A unk40;
        u8 unk50[0xC];
        Battle2B6A60Object7* unk58;
        FieldVec4A unk60;
        u8 unk70[0x20];
        FieldVec4A unk90;
        u8 unka0[0x150];
        u8 unk1f0[816];
        float unk520;
        u8 unk524[0x55];
        u8 unk570;
        u8 unk571;
        u8 unk572[0x1E1];
        float unk758;
        u8 unk75c[0x2D0];
        u8 unka30[344];
        Battle2B6A60Object6* unkb88;
        u8 unkb8c[0x2C];
        BattleSequencer* unkbb8;
        u8 unkbbc[0x125];
        s8 unkcd1;
        u8 unkcd2[0xC];
        u8 unkcdf;
        u8 unkce0[0xAD];
        Battle2B6A60Object10 unkda4[6];
        u8 unkdd4[0x20E8];
        u8 unk2ebc[0x4];
        Battle2B6A60Object3* unk2ec0;
        s16 unk2ec4;
        s16 unk2ec6;
        s32 unk2ec8;
        u8 unk2ecc[0x4];
        s16 unk2ee8;
        u8 unk2eea[0x12];
        float unk2efc;
};

class Battle2B6A60Object3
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
        u8 unka0[0x150];
        u8 unk1f0[160];
        s32 unk290;
        s32 unk294;
        u8 unk298[0x10];
        s32 unk2a8;
        u8 unk2ac[0x88];
        Battle2B6A60Object6* unk334;
        Battle2B6A60Object8* unk338;
        s32 unk33c;
        u8 unk340[0x10];
        float unk350;
        u8 unk354[0x4];
        s32 unk358;
        s32 unk35c;
        u8 unk360[0x28];
        float unk394;
        u8 unk398[0x1];
        s8 unk399;
        s8 unk39a;
        u8 unk39b[0xE];
        s8 unk3aa;
        u8 unk3ab[0x25E];
        s32 unk608;
        s32 unk60c;
        u8 unk610[0x4];
        s8 unk614;
        u8 unk609_old[0x17];
};

struct Battle2B6A60Object6
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[508];
    Battle2B2050Object* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle2B6A60Object7
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual void func_slot1C();

        virtual void func_slot20(s32 value0);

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

        u8 unk04[0x8C];
        u8 unk90[192];
        u8 unk150[190];
        union
        {
            u8 unk20e;
            Battle2B17D0Object3Bits546 unk20e_bits;
        };
};

/**
 * @brief Get the reach of an attack.
 * @param actor Attacker.
 * @return Reach.
 */
static inline float attack_range(const Battle2B6A60Object8* actor)
{
    return actor->unk758;
}

/**
 * @brief Get the radius of an actor's body.
 * @param actor Actor to read.
 * @return Radius.
 */
static inline float body_radius(const Battle2B6A60Object6* actor)
{
    return actor->unk520;
}

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(Battle2B6A60Object3* effect, s32 kind, s32 index)
{
    effect->unk358 = kind;
    effect->unk35c = index;
}

/**
 * @brief Update the ability that strikes a wide area and ends next to the target.
 *
 * The first part can be kept up with the button and fury. Then Fayt fades away, appears again beside his target and strikes once more.
 *
 * @param self Fayt.
 */
void update_strayer_void_skill(BattleFaytActor* self)
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A color;
    FieldVec4A target_position;
    FieldVec4A target_forward;
    FieldVec4A place;
    FieldVec4A new_rotation;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A effect_position;
    FieldVec4A color2;

    switch (self->action_step)
    {
    case 0:
        end_enchant_weapon(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->unk2ee8 = 0;
        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        BattleSequencer* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (65, D_3E23C0) BattleDebugText, D_3E23D0);
        }

        BattleStrayerVoidEffect* effect = new (68, D_3E23C0) BattleStrayerVoidEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            position = self->position;
            effect->position = position;
            rotation = self->rotation;
            effect->rotation = rotation;
            effect->emitter_count = 0xD;
            BattleIndexedData* record2 = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 source = battle_get_indexed_entry(record2, 3);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry(record2, 4) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record2, 2), battle_get_indexed_entry(record2, 4), copy, 1) & 0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->hit_mode = 2;
                        effect->hit_interval = 20.0f;
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        has_failed = 0;
                        self->unk2ee8 = 1;
                        self->ability_effect.pool = 2;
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

        self->ability_effect.object = (BattleGeneralAttack*)effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (119, D_3E23C0) BattleDebugText, D_3E23F0);
        }

        break;
    case 1:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            self->action_step++;
            set_motion_repeat(&self->part_set, (u8)1);
            self->strayer_void_timer = 0.0f;
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -100) != 0)
        {
            self->action_counter2 = 1;
        }

        bool has_ended = 0;
        float timer = self->strayer_void_timer + D_1B66B4;
        self->strayer_void_timer = timer;

        if (!(timer < 4.0f))
        {
            self->strayer_void_timer = 0.0f;

            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x1A, 0, 1) != 0)
            {
                self->action_counter2 = 0;
            }
            else
            {
                has_ended = 1;
            }
        }

        if (g_battle->status->phase <= 5 && has_ended)
        {
            set_motion_repeat(&self->part_set, (u8)0);
            set_motion_hold(&self->part_set, (u8)1);
            battle_set_part_frame(&self->part_set, (float)128.0f);
            BattleStrayerVoidEffect* effect2 = (BattleStrayerVoidEffect*)self->ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->ability_effect.pool, self->ability_effect.slot,
                                                     self->ability_effect.serial);

                if (alive)
                {
                    set_motion_repeat(&effect2->part_set, (u8)0);
                    set_motion_hold(&effect2->part_set, (u8)1);
                    battle_set_part_frame(&effect2->part_set, (float)128.0f);
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            self->action_step++;
            BattleSequencer* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                last_sequencer->signal7 = 1;
                BattleSequencer* sequencer3 = self->sequencer;

                if (sequencer3 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 20);
                    self->sequencer = 0;
                    return;
                }
            }
        }

        break;
    case 3:
        float frame = battle_get_part_frame(&self->part_set);

        if (!(frame < 146.0f))
        {
            set_model_render_mode((Battle270480Object4*)self, 2);
            color = self->scale;
            float frames_left = 151.0f - frame;
            frames_left = ee_max(frames_left, 0.0f);
            color.w = 0.2f * frames_left;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);
        }

        if (is_motion_held(&self->part_set) != 0)
        {
            battle_set_part_frame(&self->part_set, (float)154.0f);
            set_motion_hold(&self->part_set, (u8)0);
            resume_motion(&self->part_set);
            BattleStrayerVoidEffect* effect3 = (BattleStrayerVoidEffect*)self->ability_effect.object;

            if (effect3 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->ability_effect.pool, self->ability_effect.slot,
                                                     self->ability_effect.serial);

                if (alive)
                {
                    battle_set_part_frame(&effect3->part_set, (float)154.0f);
                    effect3->is_ending = 1;
                    set_motion_repeat(&effect3->part_set, (u8)0);
                    set_motion_hold(&effect3->part_set, (u8)0);
                    resume_motion(&effect3->part_set);
                    effect3->hit_interval = 100.0f;
                    add_attack_window((Battle3C8390Object2*)effect3, 4, (float)170.0f, (float)184.0f);
                }

                self->ability_effect.object = 0;
            }

            self->action_step++;
            self->strayer_void_timer = 0.0f;
            float saved_reach = self->max_reach;

            if (self->unk2ee8 != 0)
            {
                self->max_reach = 300.0f;
            }
            else
            {
                self->max_reach = 150.0f;
            }

            u8 has_place = find_reachable_place(self, &place, 1);
            self->max_reach = saved_reach;

            if (has_place)
            {
                skip_motion_movement(&self->part_set);
                vu0_difference_xyz_vf1(&direction, &place, &self->target->position);
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                func_004E8EE0(&new_rotation, &angles);
                self->position = place;
                self->rotation = new_rotation;

                if (effect3 != 0)
                {
                    effect3->position = place;
                    effect3->rotation = new_rotation;
                }

                LibTransform* transform = (LibTransform*)self->sound_emitter;
                transform->set_translation_vector((LibVector4*)&place);
                transform->update_transform_matrix();
                mark_transpose_current(transform);
                BattleIndexedData* record3 = &self->ability_data[find_ability_slot(self, self->ability)];
                BattleEffect* warp = new (262, D_3E23C0) BattleEffect;

                if (warp != 0)
                {
                    effect_position = place;
                    effect_position.y -= 150.0f;
                    warp->position = effect_position;
                    warp->target = self;
                    warp->unk338 = self;
                    static_cast<BattleEffectOwner&>(*warp).link_owner();
                    warp->has_filters = 1;
                    bool has_failed = 1;

                    if (warp->load((void*)battle_get_indexed_entry(record3, 0), battle_get_indexed_entry(record3, 1), 0, 0) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, warp, 1, 2);

                        if (slot >= 0)
                        {
                            warp->ends_itself = 1;
                            warp->waits_for_particles = 1;
                            warp->unk298 = 3;
                            warp->unk29c = 0;
                            warp->unk290 = 2;
                            has_failed = 0;
                            warp->unk294 = slot;
                        }
                    }

                    if (has_failed)
                    {
                        delete warp;
                        warp = 0;
                        FlushCache(0);
                    }
                }

                if (warp == 0)
                {
                    battle_show_debug_text(new (293, D_3E23C0) BattleDebugText, D_3E2410);
                }

                self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record3, 8));

                if (self->sequencer == 0)
                {
                    battle_show_debug_text(new (298, D_3E23C0) BattleDebugText, D_3E2430);
                }
            }
        }

        break;
    case 4:
        float timer2 = self->strayer_void_timer + D_1B66B4;
        self->strayer_void_timer = timer2;

        if (!(timer2 < 5.0f))
        {
            set_model_render_mode((Battle270480Object4*)self, 0);
            timer2 = 5.0f;
            self->action_step++;
        }

        float height = 0.2f * timer2;
        color2 = self->scale;
        color2.w = height;
        battle_effect_body_set_color((Battle270810Object6*)self, &color2);
        break;
    default:
        if (self->unk2ee8 == 0)
        {
            update_player_action(self);
        }

        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* sequencer4 = self->sequencer;

            if (sequencer4 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
