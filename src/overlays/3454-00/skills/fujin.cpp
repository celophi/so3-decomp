#include "overlays/3454-00/skills/fujin.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Let the whirlwind end.
 * @param self Whirlwind effect.
 */
void fade_out_fujin(BattleFujinEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        self->state = 2;
        self->advances_motion = 0;
    }

    self->fade_timer += g_frame_ticks;
}

/**
 * @brief Hit an actor with the whirlwind. The hit has no origin.
 * @param self Whirlwind effect.
 * @param origin Unused.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_fujin(BattleEffect* self, s32 origin, void* contact_point, void* actor)
{
    battle_apply_attack_hit(self->unk338, actor, contact_point, self->attack_kind, self->attack_index, 0, self->power_rate * self->power, 0, 0);
}

/** @brief Find the two wind models and the three nodes that spin. */
void BattleFujinEffect::on_model_created()
{
    void* model_scene = model;
    wind_model = (void*)func_00473940(model_scene, (const char*)D_3E0B18);
    spin_node = (s32)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E0B20);
    spin_node2 = (s32)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E0B28);
    spin_node3 = (s32)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E0888);
    second_wind_model = (void*)func_00473940(model_scene, (const char*)D_3E0B38);
}

struct Battle2D01A0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x93];
    BattleActor* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x14];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x30];
    s8 unk39d;
    u8 unk39e[0xC2];
    Battle2D01A0Object* unk460;
    Battle2C5D70Object4* unk464;
    s32 unk468[3];
    float unk474;
    float unk478;
    float unk47c;
    s8 unk480;
    u8 unk481;
};

class Battle2D01A0Object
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
    u8 unk570[0x260];
    float unk7d0;
};

class Battle2D01A0Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Update the whirlwind: spin it around Nel and hit whoever touches it. When its time is up it stays where it is, gets wider and fades out.
 */
void BattleFujinEffect::update()
{
    Battle2D01A0Object4* self = (Battle2D01A0Object4*)this;
    float opacity;
    s32 node_index;
    void* node_rotation;
    FieldVec4A node_angles;
    FieldVec4A new_scale;
    FieldVec4A hit_position;
    FieldVec4A color;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    Battle2D01A0Object* wind_model = self->unk460;

    if (wind_model != 0)
    {
        float texture_offset = self->unk474 + 0.022727273f * g_frame_ticks;

        if (!(texture_offset <= 1.0f))
        {
            texture_offset -= 1.0f;
        }

        self->unk474 = texture_offset;
        wind_model->unk7d0 = texture_offset;
    }

    node_index = 0;

    while (node_index < 3)
    {
        s32 spin_node = self->unk468[node_index];
        node_rotation = (void*)(spin_node + 0x30);

        if (spin_node != 0)
        {
            ((LibVector4*)&node_angles)->func_004CDA40((LibVector4*)node_rotation);
            float yaw = node_angles.y + g_frame_ticks * D_3E0478[node_index];
            node_angles.y = yaw;

            if (!(yaw < 6.2831855f))
            {
                node_angles.y = yaw - 6.2831855f;
            }

            lib_quaternion_from_euler((FieldVec4B*)node_rotation, (float*)&node_angles);
        }

        node_index++;
    }

    u8 step = self->unk36c;

    if (step < 3)
    {
        self->unk60 = self->unk338->position;
    }

    if ((step & 0xFF) >= 2)
    {
        float growth_time = self->unk478;
        float width = 1.0f + 0.0005f * growth_time * growth_time;
        new_scale.y = 1.0f;
        new_scale.w = 1.0f;
        new_scale.x = width;
        new_scale.z = width;
        self->unk70 = new_scale;
        growth_time += g_frame_ticks;
        self->unk478 = growth_time;
    }

    switch (step & 0xFF)
    {
    case 0:
        float start_time = self->unk368 + g_frame_ticks;
        self->unk368 = start_time;

        if (!(start_time < 84.0f))
        {
            self->unk36c++;
            self->unk480 = 1;
            self->unk350 = 8.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk36c++;
            return;
        }

        hit_position = self->unk60;
        float height = self->unk338->height;
        hit_position.y -= 0.5f * height;
        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position, 3, 4);
        float time = self->unk368 + g_frame_ticks;
        self->unk368 = time;

        if (!(time < self->unk47c))
        {
            self->unk36c++;
            return;
        }

        break;
    case 2:
        Battle2D01A0Object* fading_model = self->unk460;
        opacity = 0.0f;

        if (fading_model != 0)
        {
            color = fading_model->unk560;
            opacity = color.w - 0.033333335f * g_frame_ticks;
            opacity = ee_max(opacity, 0.0f);
            color.w = opacity;
            Battle2D01A0Object* first_model = self->unk460;
            first_model->unk560 = color;
            first_model->func_slot8C();
            Battle2C5D70Object4* second_model = self->unk464;

            if (second_model != 0)
            {
                second_model->unk560 = color;
                second_model->func_slot8C();
            }
        }
        else if (self->unk464 != 0)
        {
            FieldVec4A second_color = self->unk464->unk560;
            opacity = second_color.w - 0.033333335f * g_frame_ticks;
            opacity = ee_max(opacity, 0.0f);
            second_color.w = opacity;
            Battle2C5D70Object4* only_second_model = self->unk464;
            only_second_model->unk560 = second_color;
            only_second_model->func_slot8C();
        }

        if (opacity <= 0.0f)
        {
            stop_effect_emitters(self->unk290);
            self->unk36c++;
            return;
        }

        break;
    default:
        if (!has_live_particles((Battle3B5CC0Object7*)self->unk290))
        {
            self->unk39d = 1;

            if (self->unk481 != 0)
            {
                ((Battle2D01A0Object3*)self->unk290)->func_slot0C();
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleFujinEffect::~BattleFujinEffect()
{
}

/**
 * @brief Remove the whirlwind once it has finished and end the ability. When the battle is over it is faded out.
 * @param self Nel.
 */
void update_active_fujin(BattleNelActor* self)
{
    if (g_battle->status->phase <= 4)
    {
        Battle2CD5C0Object2* effect = self->fujin_effect;

        if (effect != 0)
        {
            if (effect->unk39d != 0)
            {
                self->ability_active = 0;
                self->unkcda = 0;
                battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->fujin_effect_pool, self->fujin_effect_slot);
                void* sequencer = (void*)(s32)self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }
            }
        }
        else
        {
            self->ability_active = 0;
            self->unkcda = 0;
            void* leftover_sequencer = (void*)(s32)self->sequencer;

            if (leftover_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, leftover_sequencer, 3);
                self->sequencer = 0;
            }
        }
    }
    else
    {
        Battle2CD5C0Object2* ending_effect = self->fujin_effect;

        if (ending_effect != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->fujin_effect_pool, self->fujin_effect_slot,
                                                     self->fujin_effect_serial);

            if (is_loaded != 0)
            {
                ending_effect->unk3a9 = 1;
                ending_effect->unk360 = 0x3D124925;
                ending_effect->unk481 = 1;
            }

            self->fujin_effect = 0;
            self->fujin_effect_pool = -1;
            self->fujin_effect_slot = -1;
            self->fujin_effect_serial = -1;
        }
    }
}

struct Battle2BF720Object2;
class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2D07E0Object2;
struct Battle2D0B70Object;

extern float D_3E0460[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2D07E0Object5
{
    u8 unk00[0x8];
};

class Battle2D07E0Object4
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

    virtual s32 func_slot6C(s32 value0);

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
    s8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D07E0Object5 unkda4[1067];
    Battle2D07E0Object2* unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

class Battle2D07E0Object2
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2D07E0Object4* unk338;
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
    u8 unk459[0x1B];
    s32 unk474;
    s32 unk478;
    float unk47c;
    s8 unk480;
    s8 unk481;
};

/**
 * @brief Update Fujin: create the whirlwind around Nel. Its time grows with the level of the ability.
 * @param self Nel.
 */
void update_fujin_skill(Battle2D07E0Object4* self)
{
    float extra_time;

    switch (self->unk570)
    {
    case 0:

        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        Battle2D07E0Object2* made = (Battle2D07E0Object2*)new (0) BattleFujinEffect;
        Battle2D07E0Object2* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            FieldVec4A start_position = self->unk60;
            effect->unk60 = start_position;
            effect->unk458 = 0;
            void* manager = (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned((s32)manager, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - (s32)manager);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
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
                        self->unk2f02 = 2;
                        self->unk2f00 = effect_slot;
                        self->unk2f04 = battle_get_effect_serial((Battle243E00Object2*)manager, 2, effect_slot);
                        s32 level = self->func_slot6C(0x43);

                        if (level < 0)
                        {
                            level = -level;
                        }

                        switch (level)
                        {
                        case 0:
                            extra_time = 0.0f;
                            break;
                        case 3:
                        case 2:
                        case 1:
                            extra_time = 180.0f;
                            break;
                        case 7:
                        case 6:
                        case 5:
                        case 4:
                            extra_time = 300.0f;
                            break;
                        default:
                            extra_time = 480.0f;
                            break;
                        }

                        effect->unk47c = 84.0f + extra_time;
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

        self->unk2efc = effect;
        self->unk570++;
        self->unk571 = 0;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
        }

        break;
    }
}
