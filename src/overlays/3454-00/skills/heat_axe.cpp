#include "overlays/3454-00/skills/heat_axe.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2C5C50Object2
{
    s32 unk00;
};

/**
 * @brief Create the explosion where the axe strikes the ground.
 * @param self Axe effect.
 * @param position Position of the explosion.
 */
void create_heat_axe_explosion(BattleHeatAxeEffect* self, void* position)
{
    Battle2C3720Object8 settings;

    if (g_battle->status->phase <= 5)
    {
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = self->ability_record;
        settings.unk04 = 3;
        settings.unk08 = 5;
        settings.unk0c = 4;
        settings.unk10 = (s32)position;
        settings.unk24 = (s32)self->unk338;
        settings.unk28 = (s32)self->target;
        settings.unk2c = self->attack_kind;
        settings.unk30 = self->attack_index;
        settings.unk34 = 16.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = self->power_rate;
            attack->power = 0x40;
            add_attack_window((Battle3C8390Object2*)attack, 4, 1.0f, 32.0f);

            if (allocate_sound_slots((Battle3B5AC0Object2*)&attack->unk290, 1) != 0)
            {
                s32 sound = resident_sound_play_at(g_sound, 440, attack->sound_emitter, 0, 0, 0x7F, 0);
                Battle2C5C50Object2* sounds = (Battle2C5C50Object2*)attack->sounds;

                if (sounds != 0)
                {
                    sounds->unk00 = sound;
                }
            }
        }
    }
}

class Battle2C5D70Object4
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

    virtual float func_slot8C();

    u8 unk04[0x55C];
    FieldVec4A unk560;
};

/**
 * @brief Update the axe.
 *
 * It follows its holder and hits between the times 160 and 165. Then it creates an explosion if the ground is close. When it was canceled it fades out.
 *
 */
void BattleHeatAxeEffect::update()
{
    float ground;
    FieldVec4A hit_position;
    FieldVec4A blast_position;
    FieldVec4A color;
    bool has_ended;
    float time;
    LibTransform* hit_transform;
    Battle2B2050Object* hit_node;
    LibTransform* hit_transform2;
    Battle2B2050Object* hit_node2;
    Battle2C5D70Object4* axe_shape;
    float fade_time;
    Battle2C5D70Object4* axe_shape2;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);
    has_ended = 0;

    if (is_canceled == 0)
    {
        if (!battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            position = (holder)->position;
            rotation = (holder)->rotation;
            time = timer;

            if (has_struck == 0)
            {
                if (time <= 165.0f)
                {
                    if (160.0f <= time)
                    {
                        hit_transform = (LibTransform*)this->hit_node;

                        if (hit_transform != 0)
                        {
                            if (!hit_transform->matrix_ready)
                            {
                                hit_transform->update_transform_matrix();
                            }

                            hit_node = (Battle2B2050Object*)this->hit_node;
                            hit_position.x = hit_node->unk9c;
                            hit_position.y = hit_node->unkac;
                            hit_position.z = hit_node->unkbc;
                            hit_position.w = 1.0f;
                        }
                        else
                        {
                            hit_position = position;
                        }

                        test_effect_hit((Battle3B5870Object*)&unk290, &hit_position, 0xF, 4);
                    }
                }
                else
                {
                    has_struck = 1;
                    hit_transform2 = (LibTransform*)this->hit_node;

                    if (hit_transform2 != 0)
                    {
                        if (!hit_transform2->matrix_ready)
                        {
                            hit_transform2->update_transform_matrix();
                        }

                        hit_node2 = (Battle2B2050Object*)this->hit_node;
                        blast_position.x = hit_node2->unk9c;
                        blast_position.y = hit_node2->unkac;
                        blast_position.z = hit_node2->unkbc;
                        blast_position.w = 1.0f;
                    }
                    else
                    {
                        blast_position = position;
                    }

                    battle_sample_ground_height(g_battle->app->stage_holder->stage, &blast_position, (Battle265660Object3*)&ground);

                    if (ground <= 60.0f + blast_position.y)
                    {
                        blast_position.y = ground;
                        create_heat_axe_explosion(this, &blast_position);
                    }
                }
            }

            time += g_frame_ticks;
            timer = time;
        }
        else
        {
            has_ended = 1;
        }
    }
    else
    {
        axe_shape = fading_shape;

        if (axe_shape != 0)
        {
            fade_time = timer;

            if (fade_time <= 10.0f)
            {
                color = axe_shape->unk560;
                color.w = ee_max(1.0f - 0.1f * fade_time, 0.0f);
                axe_shape2 = fading_shape;
                axe_shape2->unk560 = color;
                axe_shape2->func_slot8C();
                fade_time += g_frame_ticks;
                timer = fade_time;
            }
            else if (has_live_particles((Battle3B5CC0Object7*)&unk290) == 0)
            {
                has_ended = 1;
            }
        }
        else
        {
            has_ended = 1;
        }
    }

    if (has_ended)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }
}

struct Battle2C6080Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x414];
    s32 unk468;
};

/**
 * @brief Load the effect and find the point of the axe that hits.
 * @param self Axe effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_heat_axe(Battle2C6080Object* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    self->unk468 = (s32)lib_find_named_entry(self->unk50, (char*)D_3E0878);
    return 1;
}

/** @brief Destroy the object. */
BattleHeatAxeEffect::~BattleHeatAxeEffect()
{
}

struct Battle2C6170Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0x100];
    s32 unk46c;
    u8 unk470[0x1];
    s8 unk471;
};

struct Battle2C6170Object2
{
    u8 unk00[0x6A];
    s16 unk6a;
};

/**
 * @brief Stop the ability. An axe that has not struck yet is hidden and fades out.
 * @param self Roger.
 */
void stop_heat_axe(BattleRogerActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2C6170Object* effect = (Battle2C6170Object*)self->ability_effect.object;

        if (effect != 0)
        {
            if (self->action_step <= 1)
            {
                bool is_loaded = self->ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->unk471 = 1;
                    effect->unk368 = 0;
                    effect->unkeb = 0;
                    stop_effect_emitters(effect->unk290);
                    Battle2C6170Object2* flame_shape = (Battle2C6170Object2*)func_00473940(effect->unk50, (const char*)D_3E09A8);

                    if (flame_shape != 0)
                    {
                        flame_shape->unk6a = 1;
                    }

                    effect->unk46c = func_00473940(effect->unk50, (const char*)D_3E09B0);
                }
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

struct Battle2BF720Object2;
class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2C6290Object11;
class Battle2C6290Object4;
struct Battle3ADD30Object;

float func_004CCBE0(void* object0, void* object1);

struct Battle2C6290Object8
{
    u8 unk00[0x8];
};

class Battle2C6290Object6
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
    FieldVec4A unk60;
    u8 unk70[0x20];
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
    Battle2C6290Object8 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2C6290Object4* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x2C];
    Battle2BF720Object9 unk2ef8[1];
};

class Battle2C6290Object4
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
    Battle2C6290Object11* unk50;
    u8 unk54[0x23C];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    Battle2C6290Object6* unk338;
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
    u8 unk3ab[0xB5];
    s32 unk460;
    Battle2C6290Object6* unk464;
    u8 unk468[0x8];
    s8 unk470;
    s8 unk471;
};

struct Battle2C6290Object11
{
    u8 unk00[0x7C];
    s32 unk7c;
};

static inline bool is_attack_live(const Battle2BF720Object9* attack)
{
    BattleState* battle = g_battle;
    s32 kind = attack->unk06;
    s32 slot = attack->unk04;
    s32 serial = attack->unk08;
    return battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, kind, slot, serial);
}

/**
 * @brief Update Heat Axe: create its effect, then turn to the target and dash at it with a speed that depends on the distance.
 * @param actor Roger.
 */
void update_heat_axe_skill(void* actor)
{
    FieldVec4A start;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A movement;
    FieldVec4A no_movement;
    Battle2C6290Object6* self = (Battle2C6290Object6*)actor;
    float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);

    if (126.0f <= frame && frame <= 164.0f)
    {
        start = self->unk60;
        goal = self->unkb88->position;
        goal.y = 0.0f;
        start.y = 0.0f;

        if (frame <= 162.0f)
        {
            func_004CCBE0(self->unk90, &direction);
            turn_direction_toward(&start, &goal, (Battle3ADD30Object*)&direction, 0.13962634f, 0);
            clear_vector((LibVector4*)&angles);
            angles.w = 1.0f;
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(self->unk90, &angles);
        }
        else
        {
            func_004CCBE0(self->unk90, &direction);
        }
    }

    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool result5 = is_attack_live(&self->unk2ef8[i]);

                if (result5)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* current_sequencer = (void*)self->unkbb8;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)8));
        Battle2C6290Object4* made = (Battle2C6290Object4*)new (0) BattleHeatAxeEffect;
        Battle2C6290Object4* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk50->unk7c = self->unk50;
            effect->unk464 = self;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2), shape_data, 1) &
                    0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                    if (effect_slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E06E0);
                        effect->unk460 = (s32)ability_data;
                        effect->unk290 = 4;
                        effect->unk294 = effect_slot;
                        effect->unk39a = 2;
                        has_failed = 0;
                        self->unk2ec6 = 4;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, effect_slot);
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
        if (!(frame < 156.0f))
        {
            self->unk570 = step + 1;
            self->unk2ec0 = 0;
        }

        break;
    case 2:
        float distance = vector_distance(&start, &goal);
        distance *= 0.5f;
        float speed = distance;
        speed = ee_min(speed, 65.0f);

        if (frame < 164.0f)
        {
            vu0_scale_xyz(&movement, &direction, speed);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, 0, 1);
            return;
        }

        clear_vector((LibVector4*)&no_movement);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, 0, 1);
        self->unk570++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
