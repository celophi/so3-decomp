#include "overlays/3454-00/skills/strayer_void.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

s32 func_00473940(void* object0, const char* name);

/** @brief Find the nodes of the effect that turn and scroll. */
void BattleStrayerVoidEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    spin_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E06F0);
    aura_shape = func_00473940(model, (const char*)D_3E0700);
    aura_ball_shape = func_00473940(model, (const char*)D_3E0710);
}

struct Battle2B64D0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0x63];
    u8 unk308[44];
    BattleActor* unk334;
    Battle2B64D0Object9* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xF];
    u8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0x268];
    Battle2B64D0Object2* unk600[2];
    float unk608[2];
    s32 unk610;
    u8 unk614;
};

struct Battle2B64D0Object2
{
    u8 unk00[0x7D0];
    float unk7d0;
    float unk7d4;
};

struct Battle2B64D0Object3
{
    float unk00;
};

struct Battle2B64D0Object9
{
    u8 unk00[0x543];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
};

float func_004CE4C0(void* object0, const void* object1);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Update the field of strikes.
 *
 * While it is held, every opponent within range is hit at random moments and cannot act.
 *
 */
void BattleStrayerVoidEffect::update()
{
    Battle2B64D0Object6* self = (Battle2B64D0Object6*)this;
    s32 marker;
    FieldVec4A angles;
    FieldVec4A position;
    FieldVec4A hit_origin;
    FieldVec4A hit_point;
    FieldVec4A offset;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003C83D0((Battle3C83D0Object6*)self);
        s32 i = 0;

        while (i < 2)
        {
            Battle2B64D0Object2* aura = self->unk600[i];

            if (aura != 0)
            {
                float scroll_time = self->unk608[i] + D_1B6688;
                float phase = scroll_time * D_1B6158[i];

                if (!(phase <= 1.0f))
                {
                    phase -= 1.0f;
                    scroll_time = phase * D_1B6150[i];
                }

                self->unk608[i] = scroll_time;

                if (i == 0)
                {
                    aura->unk7d4 = phase;
                }
                else
                {
                    aura->unk7d0 = phase;
                }
            }

            i++;
        }

        s32 spin_node = self->unk610;
        void* spin_rotation = (void*)(spin_node + 0x30);

        if (spin_node != 0)
        {
            func_004CDA40(&angles, spin_rotation);
            float angle = angles.y + 0.12566371f * D_1B6688;
            angles.y = angle;

            if (!(angle < 6.2831855f))
            {
                angles.y = angle - 6.2831855f;
            }

            func_004CE4C0(spin_rotation, &angles);
        }

        switch (self->unk36f)
        {
        case 0:
            if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk36f++;
                return;
            }

            break;
        case 1:
            position = self->unk60;
            s32 side = battle_get_side(self->unk334, self->unk338) & 0xFF;

            if (g_battle->status->phase <= 4)
            {
                Battle2B64D0Object3* hit_timer = (Battle2B64D0Object3*)self->unk308;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 j = 0;

                while (j < 0xB)
                {
                    BattleActor* target = characters->actors[j];

                    if (target != 0 && (side & 0xFF) == (battle_get_side(target, self->unk338) & 0xFF) && !battle_actor_is_down(target) &&
                        !is_out_of_battle((const BattleObjectB84*)target) && is_actor_in_range(&position, target, 1000.0f))
                    {
                        if (hit_timer->unk00 <= 0.0f && (func_0010CF80() & 0xFF) <= 0x12)
                        {
                            hit_timer->unk00 = self->unk350 + 25.0f * func_0010C8E0();
                            hit_origin = self->unk60;
                            hit_point = target->position;
                            float height = target->height;
                            hit_point.y -= 0.3f * height;
                            vu0_subtract_xyz(&offset, &hit_origin, &hit_point);
                            offset.y = 0.0f;
                            func_004CF5E0(&offset);
                            float reach = target->radius;
                            float distance = 1.15f;
                            distance *= reach;
                            hit_point.x += offset.x * distance;
                            hit_point.z += offset.z * distance;
                            self->unk338->unk543_bits.overrides_silent_hit = 1;
                            self->unk338->unk543_bits.silent_hit = 1;
                            battle_apply_attack_hit(self->unk338, target, &hit_point, self->unk358, self->unk35c, &hit_origin,
                                                    (s32)(self->unk394 * (32.0f + 32.0f * func_0010C8E0())), 0, 0);
                            self->unk338->unk543_bits.overrides_silent_hit = 0;
                        }

                        if (!get_actor_disable_flags((BattleActor*)(Battle290B90Object*)target) && is_actor_invincible(target) == 0)
                        {
                            func_002AA980(target);
                        }
                    }

                    hit_timer++;
                    j++;
                }
            }

            if (self->unk614 != 0)
            {
                self->unk36f++;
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
        sequencer->signal7 = 1;
    }

    BattleSequencer* sequencer2 = self->sequencer;

    if (sequencer2 != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 0xC);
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

float func_004CCBE0(void* object0, void* object1);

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
    u8 unk50[0x8];
    Battle2B6A60Object7* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x4C];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x1E6];
    float unk758;
    u8 unk75c[0x2D4];
    u8 unka30[344];
    Battle2B6A60Object6* unkb88;
    u8 unkb8c[0x2C];
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2B6A60Object10 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2B6A60Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x1C];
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
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x1];
    s8 unk399;
    s8 unk39a;
    u8 unk39b[0xF];
    s8 unk3aa;
    u8 unk3ab[0x25D];
    s32 unk608;
    s32 unk60c;
    u8 unk610[0x4];
    s8 unk614;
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

struct Battle2B6A60Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    void* unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    void* unk20;
    void* unk24;
    u8 unk28[0x8];
    u8 unk30;
    u8 unk31[0xF];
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
void update_strayer_void_skill(Battle2B6A60Object8* self)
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
    Battle2B6A60Object9 settings;
    FieldVec4A effect_position;
    FieldVec4A color2;

    switch (self->unk570)
    {
    case 0:
        end_enchant_weapon((BattleFaytActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unk2ee8 = 0;
        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        BattleSequencer* sequencer = self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        Battle2B6A60Object3* new_effect = (Battle2B6A60Object3*)new (0) BattleStrayerVoidEffect;
        Battle2B6A60Object3* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            set_origin(effect, 2, self->unkcdf);
            position = self->unk60;
            effect->unk60 = position;
            rotation = self->unk90;
            effect->unk90 = rotation;
            effect->unk399 = 0xD;
            void* record2 = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record2, (s32)3);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record2, (s32)4) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record2, (s32)2),
                                        battle_get_indexed_entry((BattleIndexedData*)record2, (s32)4), copy, 1) &
                    0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E06E0);
                        effect->unk39a = 2;
                        effect->unk350 = 24.0f;
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        has_failed = 0;
                        self->unk2ee8 = 1;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot);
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
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            self->unk570++;
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk2efc = 0.0f;
        }

        break;
    case 2:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)self, (s32)0x1A, (s32)0, -100) != 0)
        {
            self->unk571 = 1;
        }

        bool has_ended = 0;
        float timer = self->unk2efc + D_1B6688;
        self->unk2efc = timer;

        if (!(timer < 4.0f))
        {
            self->unk2efc = 0.0f;

            if (self->unk571 != 0 && pay_skill_step_fury((BattlePlayerActor*)self, (s32)0x1A, (s32)0, (s32)1) != 0)
            {
                self->unk571 = 0;
            }
            else
            {
                has_ended = 1;
            }
        }

        if (g_battle->status->phase <= 5 && has_ended)
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)128.0f);
            Battle2B6A60Object3* effect2 = self->unk2ec0;

            if (effect2 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (alive)
                {
                    set_motion_repeat((BattlePartSet*)effect2->unk1f0, (u8)0);
                    set_motion_hold((BattlePartSet*)effect2->unk1f0, (u8)1);
                    battle_set_part_frame((BattlePartSet*)effect2->unk1f0, (float)128.0f);
                }
                else
                {
                    self->unk2ec0 = 0;
                }
            }

            self->unk570++;
            BattleSequencer* sequencer2 = self->unkbb8;

            if (sequencer2 != 0)
            {
                sequencer2->signal7 = 1;
                BattleSequencer* sequencer3 = self->unkbb8;

                if (sequencer3 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 20);
                    self->unkbb8 = 0;
                    return;
                }
            }
        }

        break;
    case 3:
        float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);

        if (!(frame < 146.0f))
        {
            set_model_render_mode((Battle270480Object4*)self, (s32)2);
            color = self->unk40;
            float frames_left = 151.0f - frame;
            frames_left = ee_max(frames_left, 0.0f);
            color.w = 0.2f * frames_left;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);
        }

        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)154.0f);
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
            resume_motion((BattlePartSet*)self->unk1f0);
            Battle2B6A60Object3* effect3 = self->unk2ec0;

            if (effect3 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (alive)
                {
                    battle_set_part_frame((BattlePartSet*)effect3->unk1f0, (float)154.0f);
                    effect3->unk614 = 1;
                    set_motion_repeat((BattlePartSet*)effect3->unk1f0, (u8)0);
                    set_motion_hold((BattlePartSet*)effect3->unk1f0, (u8)0);
                    resume_motion((BattlePartSet*)effect3->unk1f0);
                    effect3->unk350 = 100.0f;
                    add_attack_window((Battle3C8390Object2*)effect3, (s32)4, (float)170.0f, (float)184.0f);
                }

                self->unk2ec0 = 0;
            }

            self->unk570++;
            self->unk2efc = 0.0f;
            float saved_reach = self->unk758;

            if (self->unk2ee8 != 0)
            {
                self->unk758 = 300.0f;
            }
            else
            {
                self->unk758 = 120.0f;
            }

            Battle2B2050Object* body_node = self->unkb88->unk28c;

            if (body_node->unk61 == 0)
            {
                body_node->func_slot60();
            }

            target_position.x = body_node->unk9c;
            target_position.y = body_node->unkac;
            target_position.z = body_node->unkbc;
            target_position.w = 1.0f;
            func_004CCBE0(self->unkb88->unk90, &target_forward);
            vu0_scale_and_subtract_xyz(self->unka30, &target_forward, &target_position, attack_range(self) + (self->unk520 + body_radius(self->unkb88)));
            bool has_place = 0;
            Battle2B6A60Object6* target = self->unkb88;
            self->unkb88 = 0;

            if (find_reachable_place((BattleActor*)self, &place, 1))
            {
                self->unkb88 = target;
                has_place = 1;
            }
            else
            {
                self->unkb88 = target;

                if (find_reachable_place((BattleActor*)self, &place, 1))
                {
                    has_place = 1;
                }
            }

            self->unk758 = saved_reach;

            if (has_place)
            {
                skip_motion_movement((BattlePartSet*)self->unk1f0);
                vu0_difference_xyz_vf1(&direction, &place, self->unkb88->unk60);
                direction.y = 0.0f;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(&new_rotation, &angles);
                self->unk60 = place;
                self->unk90 = new_rotation;

                if (effect3 != 0)
                {
                    effect3->unk60 = place;
                    effect3->unk90 = new_rotation;
                }

                Battle2B6A60Object7* transform = self->unk58;
                transform->func_slot20((s32)&place);
                transform->func_slot60();
                transform->unk20e_bits.bit0 = 1;
                transform->unk20e_bits.bit1 = 0;
                ee_transpose_matrix(transform->unk150, transform->unk90);
                void* record3 = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                settings.unk1c = 0;
                settings.unk18 = 0;
                settings.unk10 = 0;
                settings.unk14 = 0;
                settings.unk30 = 0;
                settings.unk00 = (s32)record3;
                settings.unk04 = 0;
                settings.unk08 = 1;
                effect_position = place;
                effect_position.y -= 150.0f;
                settings.unk0c = &effect_position;
                settings.unk20 = self;
                settings.unk24 = self;
                create_effect_from_settings((Battle3AC3F0Object5*)&settings);
                self->unkbb8 = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record3, (s32)8));
                return;
            }
        }

        break;
    case 4:
        float timer2 = self->unk2efc + D_1B6688;
        self->unk2efc = timer2;

        if (!(timer2 < 5.0f))
        {
            set_model_render_mode((Battle270480Object4*)self, (s32)0);
            timer2 = 5.0f;
            self->unk570++;
        }

        float height = 0.2f * timer2;
        color2 = self->unk40;
        color2.w = height;
        battle_effect_body_set_color((Battle270810Object6*)self, &color2);
        break;
    default:
        if (self->unk2ee8 == 0)
        {
            update_player_action((BattleActor*)self);
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (s32)0);
            BattleSequencer* sequencer4 = self->unkbb8;

            if (sequencer4 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
