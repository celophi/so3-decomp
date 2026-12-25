#include "overlays/3454-00/effects/item_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/tail_line_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/might_discharge_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/character_classes_create.h"

class BattleActor;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;

struct Battle3ADD30Object;
class Battle3BFB60Object;
struct Battle3BFB60Object10;
struct Battle3BFB60Object11;
class Battle3BFB60Object12;
class Battle3BFB60Object13;
class Battle3BFB60Object14;
struct Battle3BFB60Object18;
struct Battle3BFB60Object6;
class Battle3BFB60Object7;
struct Battle3BFB60Object8;
struct Battle3BFB60Object9;
class Battle3C0670Object15;
struct Battle3C0670Object2;
class Battle3C0670Object3;
struct Battle3C0670Object4;
class Battle3C0670Object5;
class Battle3C0670Object7;
struct Battle3C0670Object9;
class Battle3C0ED0Object;
struct Battle3C1200Object10;
struct Battle3C1200Object11;
struct Battle3C1200Object12;
struct Battle3C1200Object2;
class Battle3C1200Object3;
struct Battle3C1200Object4;
struct Battle3C1200Object5;
struct Battle3C1200Object6;
class Battle3C1200Object7;
class Battle3C1200Object8;
class Battle3C1200Object9;
class Battle3C1B60Object14;
struct Battle3C1B60Object15;
struct Battle3C1B60Object2;
class Battle3C1B60Object3;
struct Battle3C1B60Object4;
class Battle3C1B60Object5;
class Battle3C1B60Object7;
struct Battle3C1B60Object9;
struct Battle3C2310Object11;
struct Battle3C2310Object3;
class Battle3C2310Object4;
class Battle3C2310Object7;
struct Battle3C2310Object8;
struct Battle3C2740Object13;
class Battle3C2740Object4;
class Battle3C2740Object6;
class Battle3C3010Object12;
class Battle3C3010Object13;
class Battle3C3010Object17;
struct Battle3C3010Object18;
struct Battle3C3010Object2;
struct Battle3C3010Object3;
class Battle3C3010Object6;
struct Battle3C3010Object8;
class Battle3C37C0Object;
struct Battle3C3A10Object3;
class Battle3C3A10Object5;
class Battle3C3A10Object7;
class Battle3C3FC0Object11;
struct Battle3C3FC0Object12;
struct Battle3C3FC0Object15;
class Battle3C3FC0Object4;
struct Battle3C3FC0Object6;
class Battle3C45D0Object2;
struct Battle3C4760Object15;
class Battle3C4760Object17;
struct Battle3C4760Object5;
struct Battle3C4760Object6;
struct Battle3C4760Object7;
struct Battle3C4E70Object2;
struct Battle3C4E70Object6;
struct Battle3C4E70Object7;
struct Battle3C5190Object3;
struct Battle3C5190Object4;
struct Battle3C5190Object5;
struct Battle3C5190Object9;
struct Battle3C58C0Object2;
struct Battle3C58C0Object6;
struct Battle3C5AB0Object2;
struct Battle3C5BB0Object;
struct Battle3C5BB0Object3;
struct Battle3C5C50Object4;
struct Battle3C5C50Object5;
struct Battle3C5D60Object3;
struct Battle3C5F40Object2;
struct Battle3C5F40Object4;
struct Battle3C5F40Object6;

extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16FE80[];
extern u8 D_16FEA0[];
extern u8 D_16FEE0[];
extern u8 D_16FF00[];
extern u8 D_16FF40[];
extern u8 D_16FF60[];
extern u8 D_16FFA0[];
extern u8 D_16FFC0[];
extern FieldVec4A D_3E4200[];
extern FieldVec4A D_3E4210[];
extern FieldVec4A D_3E4220[];
extern FieldVec4A D_3E4230[];
extern FieldVec4A D_3E4240[];
extern FieldVec4A D_3E4250[];
extern u8 D_3E4BD8[];

s32 func_00100B00(u32 value0, s32 value1);

s32 func_0010CAA0(s32 value0);

u32 func_0010CF80();

void func_0043AF80(void* object0, void* object1, float value2);

struct Battle3BFB60Object16
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    Battle3BFB60Object* unk20;
    Battle3BFB60Object9* unk24;
    Battle3BFB60Object6* unk28;
    float unk2c;
    float unk30;
    u8 unk34;
    s8 unk35;
};

struct Battle3BFB60Object9
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
};

class Battle3BFB60Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0);

    u8 unk04[0x228];
    float unk22c;
};

struct Battle3BFB60Object3
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle3BFB60Object6
{
    u8 unk00[0x28C];
    Battle3BFB60Object7* unk28c;
};

class Battle3BFB60Object7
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3BFB60Object8
{
    s32 unk00[1];
};

struct Battle3BFB60Object10
{
    Battle3BFB60Object18* unk00;
    Battle3BFB60Object13* unk04;
    Battle3BFB60Object14* unk08;
};

struct Battle3BFB60Object18
{
    u8 unk00[0x3E4];
    Battle3BFB60Object11* unk3e4;
};

struct Battle3BFB60Object11
{
    u8 unk00[0xA80];
    Battle3BFB60Object12* unka80;
};

class Battle3BFB60Object12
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

    virtual s32 func_slot30();
};

class Battle3BFB60Object13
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);
};

class Battle3BFB60Object14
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);
};

struct Battle3BFB60Object17
{
    FieldVec4A unk0;
};

/**
 * @brief Update one of the three shots that explode.
 *
 * A shot drifts to a random point, picks a random enemy, homes in on it and explodes. The explosion hits every
 * enemy around it.
 *
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_added_blast_shot(BattleClass16FE80* self, Battle3BFB60Object16* shot, u32 index)
{
    FieldVec4A drift_position;
    FieldVec4A drift_direction;
    void* targets[11];
    FieldVec4A shot_position;
    FieldVec4A shot_direction;
    FieldVec4A target_position;
    FieldVec4A blast_center;
    Battle3BFB60Object17 hit_position;
    FieldVec4A fading_color;
    FieldVec4A trail_color;
    FieldVec4A blast_color;

    u8 trail_mode;

    Battle3BFB60Object18* fading_emitter;
    bool emits_smoke = 0;

    switch (shot->unk34)
    {
    case 0:
        trail_mode = 1;
        drift_position = shot->unk24->unk10;
        drift_direction = shot->unk10;
        turn_direction_toward(&drift_position, shot, (Battle3ADD30Object*)&drift_direction, 0.08726646f * D_1B6688, 0);
        shot->unk10 = drift_direction;
        const void* operand775_1 = &drift_position;
        vu0_move_along_xyz(&drift_position, operand775_1, &drift_direction, 20.0f * D_1B6688);
        shot->unk24->unk10 = drift_position;
        Battle3BFB60Object* drift_light = shot->unk20;

        if (drift_light != 0)
        {
            drift_light->func_slot20((s32)&drift_position);
        }

        float wait_time = shot->unk30 + D_1B6688;
        shot->unk30 = wait_time;

        if (!(wait_time < shot->unk2c))
        {
            s32 target_count = 0;
            u8 enemy_side = battle_get_side((BattleActor*)self->target, (BattleActor*)self->unk338);
            Battle3BFB60Object3* actor_list = (Battle3BFB60Object3*)g_battle->app->characters;
            s32 candidate_index = 0;

            while (candidate_index < 0xB)
            {
                void* candidate = (void*)actor_list->unk78[candidate_index];

                if (candidate != 0)
                {
                    if (enemy_side == (battle_get_side((BattleActor*)candidate, (BattleActor*)self->unk338) & 0xFF) &&
                        !battle_actor_is_down((BattleActor*)candidate) && !is_out_of_battle((const BattleObjectB84*)candidate))
                    {
                        targets[target_count] = candidate;
                        target_count++;
                    }
                }

                candidate_index++;
            }

            if (target_count > 0)
            {
                shot->unk30 = 0.0f;
                shot->unk34++;
                shot->unk28 = (Battle3BFB60Object6*)targets[func_0010CAA0(target_count)];
            }
            else
            {
                shot->unk24 = 0;
                shot->unk35 = 0;
                Battle3BFB60Object* unused_light = shot->unk20;

                if (unused_light != 0)
                {
                    unused_light->func_slot10();
                    shot->unk20 = 0;
                }
            }
        }

        break;
    case 1:
        trail_mode = 1;
        BattleState* battle = g_battle;
        shot_position = shot->unk24->unk10;
        shot_direction = shot->unk10;
        u8 has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(self, &shot_position, battle_get_side((BattleActor*)self->target, (BattleActor*)self->unk338) & 0xFF, 100.0f);
        }

        if (!has_hit)
        {
            Battle3BFB60Object6* target = shot->unk28;

            if (!battle_actor_is_down((BattleActor*)target) && !is_out_of_battle((const BattleObjectB84*)target))
            {
                Battle3BFB60Object7* target_node = target->unk28c;

                if (target_node->unk61 == 0)
                {
                    target_node->func_slot60();
                }

                target_position.x = target_node->unk9c;
                target_position.y = target_node->unkac;
                target_position.z = target_node->unkbc;
                target_position.w = 1.0f;
                turn_direction_toward(&shot_position, &target_position, (Battle3ADD30Object*)&shot_direction, 0.1308997f * D_1B6688, 0);
                shot->unk10 = shot_direction;
            }

            const FieldVec4A* position = &shot_position;
            const FieldVec4A* direction = &shot_direction;
            vu0_move_along_xyz(&shot_position, position, direction, 35.0f * D_1B6688);

            BattleState* root = g_battle;
            float ceiling = root->ground_max_y;
            float ground = root->ground_y;

            if (!(shot_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&shot_position) - 20.0f;

                if (!(shot_position.y < lowest_height))
                {
                    shot_position.y = lowest_height;
                    has_hit = 1;
                }
            }

            shot->unk24->unk10 = shot_position;
            Battle3BFB60Object* homing_light = shot->unk20;

            if (homing_light != 0)
            {
                homing_light->func_slot20((s32)&shot_position);
            }

            float homing_time = shot->unk30 + D_1B6688;
            shot->unk30 = homing_time;

            if (!(homing_time < 60.0f))
            {
                has_hit = 1;
            }
        }

        if (has_hit)
        {
            shot->unk30 = 0.0f;
            trail_mode = 2;
            shot->unk34++;
            Battle3BFB60Object* blast_light = shot->unk20;
            emits_smoke = 1;

            if (blast_light != 0)
            {
                blast_light->unk22c = 1.0f;
            }

            s32 sound_index = find_free_sound((Battle3BFB60Object8*)self->sounds, self->sound_count);

            if (sound_index >= 0)
            {
                s32 owner = (s32)self->sound_emitter;
                s32 sound = resident_sound_play_at(g_sound, 0x1E2, (ResidentSoundEmitter*)owner, 0, 0, 0x7F, 0x1F40);

                if ((Battle3BFB60Object8*)self->sounds != 0)
                {
                    ((Battle3BFB60Object8*)self->sounds)->unk00[sound_index] = sound;
                }
            }
        }

        break;
    case 2:
        trail_mode = 2;
        emits_smoke = 1;
        blast_center = shot->unk24->unk10;
        float* timer = self->hit_timers;
        u8 blast_side = battle_get_side((BattleActor*)self->target, (BattleActor*)self->unk338);
        s32 actor_index = 0;
        Battle3BFB60Object3* blast_actor_list = (Battle3BFB60Object3*)g_battle->app->characters;

        while (actor_index < 0xB)
        {
            void* blast_actor = (void*)blast_actor_list->unk78[actor_index];

            if (blast_actor != 0 && blast_side == (battle_get_side((BattleActor*)blast_actor, (BattleActor*)self->unk338) & 0xFF) && *timer <= 0.0f &&
                !battle_actor_is_down((BattleActor*)blast_actor) && !is_out_of_battle((const BattleObjectB84*)blast_actor) &&
                battle_point_near_actor((Battle3ACC50Object*)&blast_center, (Battle3ACC50Object2*)blast_actor, 200.0f) != 0)
            {
                get_near_side_of_actor(self, (Battle3C5BB0Object*)blast_actor, &hit_position, (Battle3C5BB0Object3*)&blast_center);

                s32 hp_damage;
                s32 mp_damage;

                if (self->hp_damage > 0)
                {
                    hp_damage = self->hp_damage + func_0010CAA0(self->hp_damage >> 4);
                }
                else
                {
                    hp_damage = 0;
                }

                if (self->mp_damage > 0)
                {
                    mp_damage = self->mp_damage + func_0010CAA0(self->mp_damage >> 4);
                }
                else
                {
                    mp_damage = 0;
                }

                apply_effect_hit((BattleActor*)self->unk338, (BattleActor*)blast_actor, hp_damage, mp_damage, &blast_center, &hit_position, 2, self->unk23c);
                *timer = self->hit_interval;
            }

            timer++;
            actor_index++;
        }

        float blast_time = shot->unk30 + D_1B6688;
        shot->unk30 = blast_time;

        if (!(blast_time < 8.0f))
        {
            shot->unk30 = 0.0f;
            shot->unk34++;
        }

        break;
    default:
        Battle3BFB60Object* fading_light = shot->unk20;
        trail_mode = 0;
        bool is_light_gone = 0;

        if (fading_light != 0)
        {
            float light_strength = fading_light->unk22c - 0.05f * D_1B6688;

            if (!(light_strength <= 0.0f))
            {
                fading_light->unk22c = light_strength;
            }
            else
            {
                fading_light->unk22c = 0.0f;
                fading_light->func_slot10();
                shot->unk20 = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        Battle3BFB60Object9* fading_cell = shot->unk24;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 6.4f * D_1B6688;

            if (opacity <= 0.0f)
            {
                Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)self->emitters;
                opacity = 0.0f;
                is_cell_gone = 1;

                if (emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    Battle3BFB60Object11* particles = fading_emitter->unk3e4;

                    if (particles != 0)
                    {
                        Battle3BFB60Object12* grid = particles->unka80;

                        if (grid != 0)
                        {
                            clear_slot_used((BattleSlotMask*)grid->func_slot30(), index);
                        }
                    }

                    shot->unk24 = 0;
                }
            }

            fading_color.w = opacity;
            fading_cell->unk20 = fading_color;
        }
        else
        {
            is_cell_gone = 1;
        }

        if (is_light_gone && is_cell_gone)
        {
            shot->unk35 = 0;
        }

        break;
    }

    if (shot->unk24 != 0)
    {
        if ((trail_mode & 0xFF) != 0)
        {
            Battle3BFB60Object10* trail_emitters = (Battle3BFB60Object10*)self->emitters;
            Battle3BFB60Object13* trail_emitter;

            if (trail_emitters == 0)
            {
                trail_emitter = 0;
            }
            else
            {
                trail_emitter = trail_emitters->unk04;
            }

            if (trail_emitter != 0)
            {
                if ((trail_mode) == 1)
                {
                    trail_color = D_3E4240[0];
                    func_0043AF60(trail_emitter, &trail_color, 0.0f);
                    FieldVec4A* position = &shot->unk24->unk10;
                    trail_emitter->func_slot90(1, position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
                else
                {
                    s32 blast_particle_count = 5.0f * D_1B6688;
                    blast_color = D_3E4250[0];
                    func_0043AF80(trail_emitter, &blast_color, 0.0f);
                    FieldVec4A* position = &shot->unk24->unk10;
                    trail_emitter->func_slot90(blast_particle_count, position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }

        if (emits_smoke)
        {
            Battle3BFB60Object10* smoke_emitters = (Battle3BFB60Object10*)self->emitters;
            Battle3BFB60Object14* smoke_emitter;

            if (smoke_emitters == 0)
            {
                smoke_emitter = 0;
            }
            else
            {
                smoke_emitter = smoke_emitters->unk08;
            }

            if (smoke_emitter != 0)
            {
                FieldVec4A* position = &shot->unk24->unk10;
                smoke_emitter->func_slot90((s32)(7.5f * D_1B6688), position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

struct Battle3C0550ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C0550Object : public Battle3C0550ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update the shots, and end the effect once all of them and their particles are gone. */
void BattleClass16FE80::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003B3710((Battle3B3710Object4*)this);

        if (is_finished != 0)
        {
            ((Battle3C0550Object*)&unk290)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 index = 0;
        BattleClass16FE80* shot_owner = this;

        do
        {
            Battle3BFB60Object16* shot = (Battle3BFB60Object16*)shot_owner->unk240;

            if (shot_owner->unk275 != 0)
            {
                if (g_battle->status->phase >= 6 && shot->unk34 < 3)
                {
                    shot->unk34 = 100;
                }

                all_finished = 0;
                update_added_blast_shot((BattleClass16FE80*)this, shot, index);
            }

            index++;
            shot_owner = (BattleClass16FE80*)((u8*)shot_owner + 0x40);
        } while (index < 3);

        if (all_finished && !has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            ((Battle3C0550Object*)&unk290)->func_slot0C();
        }
    }
}

struct Battle3C0670Object11
{
    u8 unk00[0x58];
    Battle3C0670Object15* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x4C];
    Battle3C0670Object2* unk124;
    u8 unk128[0x4C];
    s32 unk174;
    s32 unk178;
    u8 unk17c[0x8];
    Battle3C0670Object9* unk184;
    s32 unk188;
    u8 unk18c[0x4];
    float unk190;
    u8 unk194[0x46];
    s8 unk1da;
    u8 unk1db[0x59];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[1];
};
struct Battle3C0670Object12
{
    s32 unk00;
    s32 unk04;
    void* unk08;
    s32 unk0c;
    s32 unk10;
};
class Battle3C0670Object15
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};
struct Battle3C0670Object2
{
    Battle3C0670Object3* unk00;
};
class Battle3C0670Object3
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x3E0];
    Battle3C0670Object4* unk3e4;
};
struct Battle3C0670Object4
{
    u8 unk00[0xA80];
    Battle3C0670Object5* unka80;
};
class Battle3C0670Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C(s32 value0);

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

    virtual s32 func_slotC0();
};
struct Battle3C0670Object6
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    Battle3C0670Object7* unk20;
    s32 unk24;
    u8 unk28[0x4];
    float unk2c;
    s32 unk30;
    s8 unk34;
    s8 unk35;
    u8 unk36[0xA];
};
struct Battle3C0670Object14
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};
class Battle3C0670Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    s32 unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};
struct Battle3C0670Object9
{
    s32 unk00[4];
};
struct Battle3C0670Object13
{
    u8 unk00[8];
};

struct Battle3C0670Object7Layout
{
    s32 unk00;
    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    s32 unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
    u8 unk29c[0x4];
};
struct Battle3C0670Object7LayoutInit : Battle3C0670Object7Layout
{
    Battle3C0670Object7LayoutInit()
    {
    func_002DE170(this);
    }

    ~Battle3C0670Object7LayoutInit();
};
struct Battle3C0670Object7LayoutMade : Battle3C0670Object7LayoutInit
{
    Battle3C0670Object7LayoutMade()
    {
    unk00 = (s32)D_1789E0;
    fill_vector((BattleVector4View*)&unk220, 1.0f);
    func_001F5DD0((RecordF5C*)unk230);
    func_001F5DD0((RecordF5C*)unk240);
    func_001F5DD0((RecordF5C*)unk250);
    unk260 = 40.0f;
    unk264 = 0;
    unk268 = 480.0f;
    unk274 = 0;
    unk278 = 44.0f;
    unk27c = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    unk28b = 0;
    unk28c = 0;
    unk28d = 0;
    unk28e = 0;
    unk28f = 0;
    unk290 = 0;
    unk291 = 0;
    unk294 = 0;
    unk298 = 7;
    func_0022ECA0(this, 3);
    set_identity_quaternion((BattleQuaternionView*)unk250);
    }
};

/**
 * @brief Start three shots that fly off in a ring from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_blast_shots(Battle3C0670Object11* self, Battle3C0670Object12* params)
{
    Battle3C0670Object13 resources;
    FieldVec4A origin;
    FieldVec4A unused_direction;
    Battle3C0670Object14 sine_cosine;
    FieldVec4A direction;
    FieldVec4A shot_position;
    FieldVec4A drift_goal;
    self->unk174 = params->unk04;
    self->unk178 = params->unk00;
    self->unk234 = params->unk0c;
    self->unk238 = params->unk10;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x3A), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    clear_vector((LibVector4*)&unused_direction);
    Battle3C0670Object3* emitter;
    float step = 2.0943952f;
    float angle = 0.0f;

    if (self->unk124 == 0)
    {
        emitter = 0;
    }
    else
    {
        emitter = self->unk124->unk00;
    }

    if (emitter != 0)
    {
        Battle3C0670Object4* particles = emitter->unk3e4;

        if (particles != 0)
        {
            Battle3C0670Object5* grid = particles->unka80;

            if (grid != 0 && grid->func_slotC0() != 0)
            {
                Battle3C0670Object6* shot = (Battle3C0670Object6*)self->unk240;

                {
                    for (s32 shot_index = 0; shot_index < 3; shot_index++)
                    {
                        func_004CC2D0(angle, &sine_cosine);
                        clear_vector((LibVector4*)&direction);
                        direction.y = -0.4f;
                        direction.x = sine_cosine.unk08;
                        direction.z = sine_cosine.unk0c;
                        func_004CF5E0(&direction);
                        shot->unk10 = direction;
                        vu0_begin_move_along_xyz(params->unk08, &direction, 20.0f);
                        angle += step;
                        vu0_end_move_along_xyz(&shot_position);
                        drift_goal = shot_position;
                        drift_goal.x += 500.0f - 1000.0f * battle_random_fraction();
                        drift_goal.y -= 250.0f + 300.0f * battle_random_fraction();
                        drift_goal.z += 500.0f - 1000.0f * battle_random_fraction();
                        shot->unk00 = drift_goal;
                        emitter->func_slot90(1, &shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        shot->unk24 = grid->func_slot1C(shot_index);
                        shot->unk35 = 1;
                        shot->unk2c = 20.0f + 10.0f * shot_index;
                        shot->unk30 = 0;
                        shot->unk34 = 0;
                        Battle3C0670Object7* light = (Battle3C0670Object7*)new (0) Battle3C0670Object7LayoutMade;

                        if (light != 0)
                        {
                            light->func_slot20(&shot_position);
                            light->unk294 = 5;
                            light->unk28b = 2;

                            switch (light->unk28b)
                            {
                            case 0:
                            case 1:
                                light->unk280 = light->unk268 / light->unk27c;
                                break;
                            case 2:
                                float range = light->unk268;
                                float reach = light->unk27c;
                                light->unk280 = range * range / (reach * reach);
                                break;
                            }

                            light->unk220 = 0x3F0CCCCD;
                            light->unk224 = 1.0f;
                            light->unk228 = 0x3F7AE148;
                            light->unk22c = 0.75f;
                            light->unk268 = 140.0f;

                            switch (light->unk28b)
                            {
                            case 0:
                            case 1:
                                light->unk280 = light->unk268 / light->unk27c;
                                break;
                            case 2:
                                float set_range = light->unk268;
                                float set_reach = light->unk27c;
                                light->unk280 = set_range * set_range / (set_reach * set_reach);
                                break;
                            }

                            light->unk298 = 3;
                            light->unk289 = 1;
                            light->unk288 = 1;
                            light->unk28e = 1;
                            light->unk28d = 1;
                            light->unk27c = 350.0f;

                            switch (light->unk28b)
                            {
                            case 0:
                            case 1:
                                light->unk280 = light->unk268 / light->unk27c;
                                break;
                            case 2:
                                float final_range = light->unk268;
                                float final_reach = light->unk27c;
                                light->unk280 = final_range * final_range / (final_reach * final_reach);
                                break;
                            }

                            g_light_list->append_node(light, -1);
                        }

                        shot->unk20 = light;
                        shot++;
                    }

                    self->unk184 = (Battle3C0670Object9*)func_00100B00(0x10, 0);

                    if (self->unk184 != 0)
                    {
                        for (s32 i = 0; i < 4; i++)
                        {
                            self->unk184->unk00[i] = -1;
                        }

                        self->unk188 = 4;
                    }

                    s32 sound_index = find_free_sound(self->unk184, self->unk188);

                    if (sound_index >= 0)
                    {
                        s32 sound = play_emitter_sound((ResidentSoundEmitter*)self->unk58, 0x1E3, 0x7F, 0);

                        if (self->unk184 != 0)
                        {
                            self->unk184->unk00[sound_index] = sound;
                        }
                    }
                }
            }
        }
    }

    self->unk1da = 2;
    self->unk190 = 10.0f;
    return 1;
}

struct Battle3C0ED0Object3
{
    Battle3C0ED0Object* unk00;
    u8 unk04[0x3C];
};

struct Battle3C0ED0Object2
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x174];
    Battle3C0ED0Object3 unk260[1];
};

class Battle3C0ED0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the lights of the shots. */
BattleClass16FE80::~BattleClass16FE80()
{
    for (s32 i = 0; i < 3; i++)
    {
        Battle3C0ED0Object* light = ((Battle3C0ED0Object2*)this)->unk260[i].unk00;

        if (light != 0)
        {
            light->func_slot10();
            ((Battle3C0ED0Object2*)this)->unk260[i].unk00 = 0;
        }
    }
}
#pragma pop

struct Battle3C0FB0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x20];
    s32 unk260;
    s32 unk264;
    u8 unk268[0xD];
    s8 unk275;
    u8 unk276[0x2A];
    s32 unk2a0;
    s32 unk2a4;
    u8 unk2a8[0xD];
    s8 unk2b5;
    u8 unk2b6[0x2A];
    s32 unk2e0;
    s32 unk2e4;
    u8 unk2e8[0xD];
    s8 unk2f5;
};

/**
 * @brief Start the effect with three unused shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C0FB0(Battle3C0FB0Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FE80;
    self->unke8 = (s32)D_16FEA0;
    self->unk260 = 0;
    self->unk264 = 0;
    self->unk275 = 0;
    self->unk2a0 = 0;
    self->unk2a4 = 0;
    self->unk2b5 = 0;
    self->unk2e0 = 0;
    self->unk2e4 = 0;
    self->unk2f5 = 0;
    return self;
}

/**
 * @brief Hit every enemy inside an upright cylinder.
 *
 * An actor can be hit again only after a pause.
 *
 * @param self Shot effect.
 * @param center Center of the cylinder.
 * @param radius Radius.
 * @param height Height.
 * TODO: My guess is that the last two numbers of the test are the radius and the height.
 */
void hit_actors_in_cylinder(BattleClass16FEE0* self, void* center, float radius, float height)
{
    Battle3BFB60Object17 hit_position;
    Battle3BE7E0Object3* hit_timer = (Battle3BE7E0Object3*)&self->hit_timers;
    s32 target_side = battle_get_side((BattleActor*)self->target, self->unk338) & 0xFF;
    BattleCharacterManager* actor_list = g_battle->app->characters;
    s32 index = 0;

    do
    {
        s32 hp_damage;
        void* actor = actor_list->actors[0];

        if (actor != 0 && target_side == (battle_get_side((BattleActor*)actor, self->unk338) & 0xFF) && hit_timer->unk00 <= 0.0f &&
            !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
            is_actor_in_cylinder((FieldVec4A*)center, (Battle3ACB90Object2*)actor, radius, height) != 0)
        {
            get_near_side_of_actor(self, (Battle3C5BB0Object*)actor, &hit_position, (Battle3C5BB0Object3*)center);

            if (self->hp_damage > 0)
            {
                hp_damage = self->hp_damage + resident_random_below(self->hp_damage >> 4);
            }
            else
            {
                hp_damage = 0;
            }

            s32 mp_damage = self->mp_damage > 0 ? self->mp_damage + resident_random_below(self->mp_damage >> 4) : 0;
            apply_effect_hit((BattleActor*)self->unk338, (BattleActor*)actor, hp_damage, mp_damage, (FieldVec4A*)center, &hit_position, 8, self->unk23c);
            hit_timer->unk00 = self->hit_interval;
        }

        index++;
        hit_timer++;
        actor_list = (BattleCharacterManager*)((u8*)actor_list + 4);
    } while (index < 0xB);
}

struct Battle3C1200Object11
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    Battle3C1200Object4* unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    u8 unk34;
    u8 unk35;
    s8 unk36;
};
struct Battle3C1200Object10
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0xC8];
    Battle3C1200Object5* unk124;
    u8 unk128[0x58];
    s32 unk180;
    Battle3C1200Object2* unk184;
    s32 unk188;
    s32 unk18c;
    u8 unk190[0x1F0];
    Battle3C1200Object3* unk380;
};
struct Battle3C1200Object2
{
    s32 unk00[1];
};
struct Battle3C1200Object4
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
};
class Battle3C1200Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* value0);

    u8 unk04[0x1C];
    FieldVec4A unk20;
    u8 unk30[0x1FC];
    float unk22c;
};
struct Battle3C1200Object5
{
    Battle3C1200Object12* unk00;
    Battle3C1200Object8* unk04;
    Battle3C1200Object9* unk08;
};
struct Battle3C1200Object12
{
    u8 unk00[0x3E4];
    Battle3C1200Object6* unk3e4;
};
struct Battle3C1200Object6
{
    u8 unk00[0xA80];
    Battle3C1200Object7* unka80;
};
class Battle3C1200Object7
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

    virtual BattleSlotMask* func_slot30();
};
class Battle3C1200Object8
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

    virtual BattleSlotMask* func_slot30();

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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);
};
class Battle3C1200Object9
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

    virtual BattleSlotMask* func_slot30();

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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);
};

/**
 * @brief Stop the effect and the sounds of an object and free its sound list.
 * @param self The object.
 */
static inline void stop_effects(Battle3C1200Object10* self)
{
    if (self->unk180 != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, (void*)self->unk180, 0);
        self->unk180 = 0;
    }

    if (self->unk184 != 0)
    {
        for (s32 i = 0; i < self->unk188; i++)
        {
            if (self->unk184->unk00[i] >= 0)
            {
                func_00110920(D_1B65F8, self->unk184->unk00[i], self->unk18c);
                self->unk184->unk00[i] = -1;
            }
        }

        func_00100BE0(self->unk184);
        self->unk184 = 0;
    }
}

/**
 * @brief Start a sound at the object if its list has room.
 * @param self The object.
 * @param sound Sound number.
 * @param delay Delay.
 */
static inline void start_sound(Battle3C1200Object10* self, s32 sound, s32 delay)
{
    s32 index = find_free_sound(self->unk184, self->unk188);

    if (index >= 0)
    {
        s32 handle = resident_sound_play_at(g_sound, sound, self->unk58, 0, 0, 0x7F, delay);

        if (self->unk184 != 0)
        {
            self->unk184->unk00[index] = handle;
        }
    }
}

/**
 * @brief Get the first part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline Battle3C1200Object12* get_target(Battle3C1200Object10* self)
{
    return self->unk124 != 0 ? self->unk124->unk00 : 0;
}

/**
 * @brief Get the second part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline Battle3C1200Object8* get_trail(Battle3C1200Object10* self)
{
    return self->unk124 != 0 ? self->unk124->unk04 : 0;
}

/**
 * @brief Get the third part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline Battle3C1200Object9* get_smoke(Battle3C1200Object10* self)
{
    return self->unk124 != 0 ? self->unk124->unk08 : 0;
}

/**
 * @brief Fade a model out and destroy it at the end.
 * @param self Object that owns the model.
 * @param index Number of the model; only 0 has one.
 * @return Whether it is gone.
 */
static inline bool fade_model(Battle3C1200Object10* self, u32 index)
{
    bool finished = 1;

    if (index == 0)
    {
        Battle3C1200Object3* model = self->unk380;

        if (model != 0)
        {
            float alpha = model->unk22c - 0.025f * D_1B6688;

            if (!(alpha <= 0.0f))
            {
                model->unk22c = alpha;
                finished = 0;
            }
            else
            {
                model->unk22c = 0.0f;
                model->func_slot10();
                self->unk380 = 0;
            }
        }
    }

    return finished;
}

/**
 * @brief Update one of the five shots that fall and burn.
 *
 * A shot flies in an arc, stays on the ground and hits the enemies around it for a second, then fades.
 *
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_added_scatter_shot(Battle3C1200Object10* self, Battle3C1200Object11* shot, u32 index)
{
    bool is_cell_gone;
    FieldVec4A shot_position;
    FieldVec4A velocity;
    FieldVec4A light_position;
    FieldVec4A landing_color;
    FieldVec4A fire_position;
    FieldVec4A fading_color;
    FieldVec4A flight_emitter_size;
    FieldVec4A fire_emitter_size;

    if (g_battle->status->phase >= 6 && shot->unk34 <= 2)
    {
        shot->unk34 = 100;

        if (index == 0)
        {
            stop_effects(self);
        }
    }

    bool emits_trail = 1;
    bool emits_smoke = 0;

    switch (shot->unk34)
    {
    case 0:
        float flight_time = shot->unk24 + D_1B6688;
        shot->unk24 = flight_time;
        float fall = 0.016666668f * flight_time;
        shot_position = shot->unk00;

        if (!(flight_time < 15.0f))
        {
            hit_actors_in_cylinder((BattleClass16FEE0*)self, &shot_position, 40.0f, 40.0f);
        }

        velocity = shot->unk10;
        shot_position.x += velocity.x * D_1B6688;
        shot_position.y += velocity.y + 25.0f * fall;
        shot_position.z += velocity.z * D_1B6688;

        if (!(shot_position.y < g_battle->ground_y - 20.0f))
        {
            float lowest_height = get_ground_height(&shot_position) - 20.0f;

            if (!(shot_position.y < lowest_height))
            {
                shot_position.y = lowest_height;
                shot->unk24 = 0.0f;
                shot->unk2c = 1.0f;
                shot->unk34++;
                shot->unk35 = 1;

                if (index == 0)
                {
                    start_sound(self, 0x1EE, 0x9C4);
                }
            }
        }

        shot->unk00 = shot_position;
        shot->unk20->unk10 = shot_position;

        if (index == 0)
        {
            Battle3C1200Object3* light = self->unk380;

            if (light != 0)
            {
                light_position = light->unk20;
                light_position.y -= 5.0f;
                light->func_slot20(&light_position);
            }
        }

        emits_smoke = 1;
        break;
    case 1:
        Battle3C1200Object4* landing_cell = shot->unk20;

        if (landing_cell != 0)
        {
            landing_color = landing_cell->unk20;
            float landing_opacity = landing_color.w;
            landing_opacity -= 8.533334f * D_1B6688;

            if (landing_opacity <= 0.0f)
            {
                shot->unk34++;
                landing_opacity = 0.0f;
                Battle3C1200Object12* landing_emitter = get_target(self);

                if (landing_emitter != 0)
                {
                    Battle3C1200Object6* landing_particles = landing_emitter->unk3e4;

                    if (landing_particles != 0)
                    {
                        Battle3C1200Object7* landing_grid = landing_particles->unka80;

                        if (landing_grid != 0)
                        {
                            clear_slot_used(landing_grid->func_slot30(), index);
                        }
                    }

                    shot->unk20 = 0;
                }
            }

            landing_color.w = landing_opacity;
            landing_cell->unk20 = landing_color;
        }
        else
        {
            shot->unk34 = shot->unk34 + 1;
        }
    case 2:
        fire_position = shot->unk00;
        hit_actors_in_cylinder((BattleClass16FEE0*)self, &fire_position, 160.0f, 40.0f);
        float burn_time = shot->unk24 + D_1B6688;
        shot->unk24 = burn_time;

        if (!(burn_time < 60.0f))
        {
            shot->unk24 = 0.0f;
            shot->unk34++;

            if (index == 0)
            {
                stop_effects(self);
            }
        }

        break;
    default:
        emits_trail = 0;
        bool is_light_gone = fade_model(self, index);
        Battle3C1200Object4* fading_cell = shot->unk20;
        is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 4.266667f * D_1B6688;

            if (opacity <= 0.0f)
            {
                opacity = 0.0f;
                is_cell_gone = 1;
                Battle3C1200Object12* fading_emitter = get_target(self);

                if (fading_emitter != 0)
                {
                    Battle3C1200Object6* fading_particles = fading_emitter->unk3e4;

                    if (fading_particles != 0)
                    {
                        Battle3C1200Object7* fading_grid = fading_particles->unka80;

                        if (fading_grid != 0)
                        {
                            clear_slot_used(fading_grid->func_slot30(), index);
                        }
                    }

                    shot->unk20 = 0;
                }
            }

            fading_color.w = opacity;
            fading_cell->unk20 = fading_color;
        }
        else
        {
            is_cell_gone = 1;
        }

        if (is_light_gone && is_cell_gone)
        {
            shot->unk36 = 0;
        }

        break;
    }

    if (emits_trail)
    {
        Battle3C1200Object8* trail_emitter = get_trail(self);

        if (trail_emitter != 0)
        {
            shot->unk28 -= D_1B6688;

            if (shot->unk28 <= 0.0f)
            {
                shot->unk28 += shot->unk2c;

                if (shot->unk35 == 0)
                {
                    flight_emitter_size = D_3E4220[0];
                    func_0043AF60(trail_emitter, &flight_emitter_size, 0.0f);
                }
                else
                {
                    fire_emitter_size = D_3E4230[0];
                    func_0043AEE0(trail_emitter, &fire_emitter_size, 0.0f);
                }

                trail_emitter->func_slot90(1, shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }

    if (emits_smoke)
    {
        Battle3C1200Object9* smoke_emitter = get_smoke(self);

        if (smoke_emitter != 0)
        {
            shot->unk30 -= D_1B6688;

            if (shot->unk30 <= 0.0f)
            {
                shot->unk30 += 5.0f;
                smoke_emitter->func_slot90(1, shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }
}

struct FloatScaleStateView
{
    u8 pad00[0x28];
    float unk28;
    float unk2C;
    u8 pad30[0x30];
    float unk60;
    u8 pad64[0x0C];
    float unk70;
};

struct ConstantByteSetterOwnertext_003C1A40
{
    u8 unk00[0x528];
    u8 unk528;
};

struct SourceByteStateSetterOwnertext_003C1A40
{
    u8 unk00[0x48];
    u8* unk48;
    void* unk4C;
    u8 unk50;
};

struct TwoWordClearArgStateOwnertext_003C1A40
{
    u8 unk00[0x48];
    u32 unk48;
    u32 unk4C;
    u8 unk50;
};

struct IndexedRecordOwnertext_003C1A40
{
    float first;
    float second;
    u32 value08;
    u32 value0C;
    u32 value10;
    u32 value14;
    u8 pad18[0xC];
    u8 flags24;
    u8 pad25[3];
};

struct IndexedRecordTableOwnertext_003C1A40
{
    u8 pad00[0x460];
    IndexedRecordOwnertext_003C1A40 records[1];
};

struct Battle3C1A40ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C1A40Object : public Battle3C1A40ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3C1A40Object3
{
    u8 unk00[0x34];
    u8 unk34;
};

/** @brief Update the shots, and end the effect once all of them and their particles are gone. */
void BattleClass16FEE0::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003B3710((Battle3B3710Object4*)this);

        if (is_finished != 0)
        {
            ((Battle3C1A40Object*)&unk290)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 index = 0;
        BattleClass16FEE0* shot_owner = this;

        do
        {
            Battle3C1A40Object3* shot = (Battle3C1A40Object3*)&shot_owner->unk240;

            if (shot_owner->unk276 != 0)
            {
                if (g_battle->status->phase >= 6 && shot->unk34 <= 2)
                {
                    shot->unk34 = 100;
                }

                all_finished = 0;
                update_added_scatter_shot((Battle3C1200Object10*)this, (Battle3C1200Object11*)shot, index);
            }

            index++;
            shot_owner = (BattleClass16FEE0*)((u8*)shot_owner + 0x40);
        } while (index < 5);

        if (all_finished && !has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            ((Battle3C1A40Object*)&unk290)->func_slot0C();
        }
    }
}

struct Battle3C1B60Object11
{
    u8 unk00[0x58];
    Battle3C1B60Object14* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x24];
    Battle3C1B60Object2* unk124;
    u8 unk128[0x4C];
    s32 unk174;
    s32 unk178;
    u8 unk17c[0x8];
    Battle3C1B60Object9* unk184;
    s32 unk188;
    u8 unk18c[0x4];
    float unk190;
    u8 unk194[0x46];
    s8 unk1da;
    u8 unk1db[0x59];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[320];
    Battle3C1B60Object7* unk380;
};

struct Battle3C1B60Object12
{
    s32 unk00;
    s32 unk04;
    Battle3C1B60Object15* unk08;
    s32 unk0c;
    s32 unk10;
};

class Battle3C1B60Object14
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};

struct Battle3C1B60Object2
{
    Battle3C1B60Object3* unk00;
};

class Battle3C1B60Object3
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x3E0];
    Battle3C1B60Object4* unk3e4;
};

struct Battle3C1B60Object4
{
    u8 unk00[0xA80];
    Battle3C1B60Object5* unka80;
};

class Battle3C1B60Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C(s32 value0);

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

    virtual s32 func_slotC0();
};

struct Battle3C1B60Object18
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s8 unk34;
    s8 unk35;
    s8 unk36;
    u8 unk37[0x9];
};

struct Battle3C1B60Object6
{
    Battle3C1B60Object18 unk00[1];
};

struct Battle3C1B60Object15
{
    FieldVec4A unk00;
};

class Battle3C1B60Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    s32 unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

struct Battle3C1B60Object9
{
    s32 unk00[2];
};

struct Battle3C1B60Object13
{
    u8 unk00[0x8];
};

/**
 * @brief Start five shots that fly from the place of the hit in random arcs.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_scatter_shots(Battle3C1B60Object11* self, Battle3C1B60Object12* params)
{
    Battle3C1B60Object13 resources;
    FieldVec4A origin;
    FieldVec4A start_position;
    FieldVec4A velocity;
    float falloff;
    float set_falloff;
    float final_falloff;
    self->unk174 = params->unk04;
    self->unk178 = params->unk00;
    self->unk234 = params->unk0c;
    self->unk238 = params->unk10;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (!(load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x39), 0, 0) & 0xFF))
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    Battle3C1B60Object2* emitters = self->unk124;
    Battle3C1B60Object3* emitter = 0;

    if (emitters != 0)
    {
        emitter = emitters->unk00;
    }

    if (emitter != 0)
    {
        Battle3C1B60Object4* particles = emitter->unk3e4;

        if (particles != 0)
        {
            Battle3C1B60Object5* grid = particles->unka80;

            if (grid != 0 && grid->func_slotC0() != 0)
            {
                Battle3C1B60Object6* shots = (Battle3C1B60Object6*)self->unk240;
                s32 shot_index = 0;
                start_position = params->unk08->unk00;

                do
                {
                    set_shot_direction((BattleClass15EDC0*)self, 6, (Battle3C5D60Object3*)&start_position);
                    velocity = self->unkf0;
                    velocity.x *= 2.0f + 12.0f * func_0010C8E0();
                    velocity.y = -14.0f + 8.0f * func_0010C8E0();
                    velocity.z *= 2.0f + 12.0f * func_0010C8E0();
                    shots->unk00[shot_index].unk10 = velocity;
                    emitter->func_slot90(1, &start_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    shots->unk00[shot_index].unk00 = start_position;
                    shots->unk00[shot_index].unk20 = grid->func_slot1C(shot_index);
                    shots->unk00[shot_index].unk24 = 0;
                    shots->unk00[shot_index].unk28 = 0;
                    shots->unk00[shot_index].unk2c = 3.0f;
                    shots->unk00[shot_index].unk30 = 0;
                    shots->unk00[shot_index].unk34 = 0;
                    shots->unk00[shot_index].unk35 = 0;
                    shots->unk00[shot_index].unk36 = 1;
                    shot_index++;
                } while (shot_index < 5);

                Battle3C1B60Object7* light = (Battle3C1B60Object7*)new (0) LibLight;

                if (light != 0)
                {
                    light->func_slot20(&start_position);
                    light->unk294 = 5;
                    light->unk28b = 2;

                    switch (light->unk28b)
                    {
                    case 0:
                    case 1:
                        falloff = light->unk268 / light->unk27c;
                        light->unk280 = falloff;
                        break;
                    case 2:
                        float reach = light->unk27c;
                        float range = light->unk268;
                        falloff = range * range / (reach * reach);
                        light->unk280 = falloff;
                        break;
                    }

                    light->unk220 = 0x3F266666;
                    light->unk224 = 1.0f;
                    light->unk228 = 0x3E99999A;
                    light->unk22c = 0.75f;
                    light->unk268 = 200.0f;

                    switch (light->unk28b)
                    {
                    case 0:
                    case 1:
                        set_falloff = light->unk268 / light->unk27c;
                        light->unk280 = set_falloff;
                        break;
                    case 2:
                        float set_reach = light->unk27c;
                        float set_range = light->unk268;
                        set_falloff = set_range * set_range / (set_reach * set_reach);
                        light->unk280 = set_falloff;
                        break;
                    }

                    light->unk298 = 3;
                    light->unk289 = 1;
                    light->unk288 = 1;
                    light->unk28e = 1;
                    light->unk28d = 1;
                    light->unk27c = 500.0f;

                    switch (light->unk28b)
                    {
                    case 0:
                    case 1:
                        final_falloff = light->unk268 / light->unk27c;
                        light->unk280 = final_falloff;
                        break;
                    case 2:
                        float final_reach = light->unk27c;
                        float final_range = light->unk268;
                        final_falloff = final_range * final_range / (final_reach * final_reach);
                        light->unk280 = final_falloff;
                        break;
                    }

                    g_light_list->append_node(light, -1);
                }

                self->unk380 = light;
                self->unk184 = (Battle3C1B60Object9*)func_00100B00(8, 0);

                if (self->unk184 != 0)
                {
                    self->unk184->unk00[0] = -1;
                    self->unk184->unk00[1] = -1;
                    self->unk188 = 2;
                }

                s32 sound_index = find_free_sound(self->unk184, self->unk188);

                if (sound_index >= 0)
                {
                    s32 sound = resident_sound_play_at(g_sound, 0x207, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0x9C4);

                    if (self->unk184 != 0)
                    {
                        self->unk184->unk00[sound_index] = sound;
                    }
                }
            }
        }
    }

    self->unk1da = 2;
    self->unk190 = 20.0f;
    return 1;
}

class Battle3C21B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the light of the shots. */
BattleClass16FEE0::~BattleClass16FEE0()
{
    Battle3C21B0Object* light = this->light;

    if (light != 0)
    {
        light->func_slot10();
        this->light = 0;
    }
}
#pragma pop

struct Battle3C2260Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x20];
    s32 unk260;
    u8 unk264[0x12];
    s8 unk276;
    u8 unk277[0x29];
    s32 unk2a0;
    u8 unk2a4[0x12];
    s8 unk2b6;
    u8 unk2b7[0x29];
    s32 unk2e0;
    u8 unk2e4[0x12];
    s8 unk2f6;
    u8 unk2f7[0x29];
    s32 unk320;
    u8 unk324[0x12];
    s8 unk336;
    u8 unk337[0x29];
    s32 unk360;
    u8 unk364[0x12];
    s8 unk376;
    u8 unk377[0x9];
    s32 unk380;
};

/**
 * @brief Start the effect with five unused shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C2260(Battle3C2260Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FEE0;
    self->unke8 = (s32)D_16FF00;
    self->unk260 = 0;
    self->unk276 = 0;
    self->unk2a0 = 0;
    self->unk2b6 = 0;
    self->unk2e0 = 0;
    self->unk2f6 = 0;
    self->unk320 = 0;
    self->unk336 = 0;
    self->unk360 = 0;
    self->unk376 = 0;
    self->unk380 = 0;
    return self;
}

struct Battle3C2310Object10
{
    u8 unk00[0x10];
    Battle3C2310Object7* unk10;
    Battle3C2310Object8* unk14;
    float unk18;
    u8 unk1c[0x4];
    s32 unk20;
    u8 unk24;
    s8 unk25;
};

struct Battle3C2310Object8
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
};

struct Battle3C2310Object11
{
    u8 unk00[0x3E4];
    Battle3C2310Object3* unk3e4;
};

struct Battle3C2310Object3
{
    u8 unk00[0xA80];
    Battle3C2310Object4* unka80;
};

class Battle3C2310Object4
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

    virtual BattleSlotMask* func_slot30();
};

struct Battle3C2310Object6
{
    s32 unk00;
    s8 unk04;
};

class Battle3C2310Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0, s32 value1);

    u8 unk04[0x228];
    float unk22c;
};

/**
 * @brief Update one shot of a counter attack. It flies straight and hits the first enemy it meets.
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_counter_ring_shot(BattleClass16FF40* self, Battle3C2310Object10* shot, u32 index)
{
    FieldVec4A shot_position;
    FieldVec4A fading_color;
    s32 hp_damage;
    s32 mp_damage;
    Battle3C2310Object11* emitter;
    Battle3C2310Object11* fading_emitter;

    switch (shot->unk24)
    {
    case 0:
        s32 has_hit;
        Battle3C2310Object8* cell = shot->unk14;
        BattleState* battle = g_battle;
        shot_position = cell->unk10;
        has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(self, &shot_position, battle_get_side((BattleActor*)self->target, self->unk338) & 0xFF, 35.0f) & 0xFF;
        }

        if (has_hit != 0)
        {
            s32 base_hp_damage = self->hp_damage;

            if (base_hp_damage > 0)
            {
                hp_damage = self->hp_damage + func_0010CAA0(base_hp_damage >> 4);
            }
            else
            {
                hp_damage = 0;
            }

            s32 base_mp_damage = self->mp_damage;

            if (base_mp_damage > 0)
            {
                mp_damage = self->mp_damage + func_0010CAA0(base_mp_damage >> 4);
            }
            else
            {
                mp_damage = 0;
            }

            apply_effect_hit((BattleActor*)self->unk338, self->hit_actor, hp_damage, mp_damage, &shot_position, self->unk220, 0, self->unk23c);
            resident_sound_play_at(g_sound, 0x18D, (ResidentSoundEmitter*)(s32)(self->hit_actor)->sound_emitter, 0, 0, 0x7F, 0);
            shot->unk18 = 0.0f;
            shot->unk24++;
            Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)self->emitters;

            if (emitters == 0)
            {
                emitter = 0;
            }
            else
            {
                emitter = (Battle3C2310Object11*)emitters->unk00;
            }

            if (emitter != 0)
            {
                Battle3C2310Object3* particles = emitter->unk3e4;

                if (particles != 0)
                {
                    Battle3C2310Object4* grid = particles->unka80;

                    if (grid != 0)
                    {
                        clear_slot_used(grid->func_slot30(), index);
                    }
                }

                shot->unk14 = 0;
            }

            BattleData_18_c0_4* tail_model;
            s32 tail_index = shot->unk20;

            if (tail_index >= 0)
            {
                BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

                if (tail_pool != 0)
                {
                    tail_model = tail_pool->unk04;
                    Battle3C2310Object6* tail = (Battle3C2310Object6*)(tail_model->unk14 + (tail_index << 7) + 120);
                    tail->unk04 = 1;
                    tail->unk00 = 0;
                }

                shot->unk20 = -1;
            }
        }
        else
        {
            float flight_time = shot->unk18 + D_1B6688;
            shot->unk18 = flight_time;

            if (!(flight_time < 25.0f))
            {
                shot->unk18 = 0.0f;
                shot->unk24++;
            }
        }

        break;
    default:
        Battle3C2310Object7* light = shot->unk10;
        bool is_light_gone = 0;

        if (light != 0)
        {
            float light_strength = light->unk22c - 0.05f * D_1B6688;

            if (!(light_strength <= 0.0f))
            {
                light->unk22c = light_strength;
            }
            else
            {
                light->unk22c = 0.0f;
                light->func_slot10((s32)shot, index);
                shot->unk10 = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        Battle3C2310Object8* fading_cell = shot->unk14;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 8.533334f * D_1B6688;
            float new_opacity = opacity;

            if (new_opacity <= 0.0f)
            {
                Battle3BFB60Object10* fading_emitters = (Battle3BFB60Object10*)self->emitters;
                new_opacity = 0.0f;
                is_cell_gone = 1;

                if (fading_emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = (Battle3C2310Object11*)fading_emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    Battle3C2310Object3* fading_particles = fading_emitter->unk3e4;

                    if (fading_particles != 0)
                    {
                        Battle3C2310Object4* fading_grid = fading_particles->unka80;

                        if (fading_grid != 0)
                        {
                            clear_slot_used(fading_grid->func_slot30(), index);
                        }
                    }

                    shot->unk14 = 0;
                }
            }

            fading_color.w = new_opacity;
            fading_cell->unk20 = fading_color;
        }
        else
        {
            is_cell_gone = 1;
        }

        if (is_light_gone && is_cell_gone)
        {
            shot->unk25 = 0;
        }

        break;
    }

    Battle3C2310Object8* moving_cell = shot->unk14;

    if (moving_cell != 0)
    {
        vu0_begin_move_along_xyz(&moving_cell->unk10, shot, 24.0f * D_1B6688);
        vu0_end_move_along_xyz(&shot->unk14->unk10);
    }
}

struct Battle3C2740Object12
{
    FieldVec4A unk00;
    Battle3C2740Object4* unk10;
    Battle3C2740Object13* unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    u8 unk24;
    s8 unk25;
};

struct Battle3C2740Object13
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
};

class Battle3C2740Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x228];
    float unk22c;
};

class Battle3C2740Object6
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

    virtual s32 func_slot30();
};

struct Battle3C2740Object9
{
    s32 unk00;
    s8 unk04;
};

/**
 * @brief Update one shot of the ring.
 *
 * It flies outward, waits, turns to the target with a tail line behind it and homes in until it hits something.
 *
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_added_ring_shot(BattleClass16FF40* self, Battle3C2740Object12* shot, u32 index)
{

    Battle3C2310Object3* particles;

    BattleData_18_c0* tail_pool;

    FieldVec4A shot_position;
    FieldVec4A fading_color;
    Battle3C2310Object11* emitter;
    Battle3C2310Object11* hit_emitter;
    Battle3C2310Object11* fading_emitter;
    u8 state = shot->unk24;

    switch (state)
    {
    case 0:
        Battle3C2740Object13* cell = shot->unk14;
        float step = 12.0f * D_1B6688;
        vu0_begin_move_along_xyz(&cell->unk10, shot, step);
        vu0_end_move_along_xyz(&shot->unk14->unk10);
        shot->unk18 += D_1B6688;

        if (!(shot->unk18 < 36.0f))
        {
            shot->unk18 = 0.0f;
            shot->unk1c = 8.0f + 6.0f * battle_random_fraction();
            shot->unk24++;
        }

        break;
    case 1:
        float wait_time = shot->unk18 + D_1B6688;
        shot->unk18 = wait_time;

        if (!(wait_time < shot->unk1c))
        {
            shot->unk18 = 0.0f;
            shot->unk24++;
            set_shot_direction(self, 3, (Battle3C5D60Object3*)&shot->unk14->unk10);
            shot->unk00 = self->direction;
            Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)self->emitters;

            if (emitters == 0)
            {
                emitter = 0;
            }
            else
            {
                emitter = (Battle3C2310Object11*)emitters->unk00;
            }

            if (emitter != 0 && (particles = emitter->unk3e4, particles != 0) && (tail_pool = g_battle->app->tail_lines, tail_pool != 0))
            {
                BattleCellTailSource* tail_source = new (0) BattleCellTailSource;

                if (tail_source != 0)
                {
                    tail_source->cell = shot->unk14;
                    tail_source->model = particles;
                    tail_source->start_color.x = 122.88f;
                    tail_source->start_color.y = 128.0f;
                    tail_source->start_color.z = 70.4f;
                    tail_source->start_color.w = 96.0f;
                    tail_source->end_color.x = 122.88f;
                    tail_source->end_color.y = 128.0f;
                    tail_source->end_color.z = 70.4f;
                    tail_source->end_color.w = 0.0f;
                    tail_source->start_width = 5.0f;
                    tail_source->end_width = 2.0f;
                    tail_source->point_count = 7;
                    shot->unk20 = add_tail_line(tail_pool->unk00, (Battle3BE670Object2*)((s32)tail_source));
                    return;
                }
            }
        }

        break;
    case 2:
        BattleState* battle = g_battle;
        bool has_ended = 0;
        shot_position = shot->unk14->unk10;
        u8 has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(self, &shot_position, battle_get_side((BattleActor*)self->target, self->unk338) & 0xFF, 20.0f);

            if (has_hit)
            {
                s32 hp_damage;

                if (self->hp_damage > 0)
                {
                    hp_damage = self->hp_damage + func_0010CAA0(self->hp_damage >> 4);
                }
                else
                {
                    hp_damage = 0;
                }

                s32 mp_damage;

                if (self->mp_damage > 0)
                {
                    mp_damage = self->mp_damage + func_0010CAA0(self->mp_damage >> 4);
                }
                else
                {
                    mp_damage = 0;
                }

                apply_effect_hit((BattleActor*)((s32)self->unk338), (BattleActor*)((s32)self->hit_actor), hp_damage, mp_damage, &shot_position, self->unk220, 0,
                                 self->unk23c);
                resident_sound_play_at(g_sound, 0x18D, (ResidentSoundEmitter*)(s32)(self->hit_actor)->sound_emitter, 0, 0, 0x7F, 0);
                has_ended = 1;
            }

            float homing_time = shot->unk18 + D_1B6688;
            shot->unk18 = homing_time;

            if (!(homing_time < 45.0f))
            {
                has_ended = 1;
            }
        }

        if (!has_ended)
        {
            turn_shot_toward_target(self, 0.05235988f, (Battle3C5C50Object4*)&shot_position, (Battle3C5C50Object5*)shot);
            shot->unk00 = self->direction;
            const void* operand4172_1 = &shot_position;
            vu0_move_along_xyz(&shot_position, operand4172_1, shot, 50.0f * D_1B6688);

            BattleState* ground_battle = g_battle;
            float ceiling = ground_battle->ground_max_y;
            float ground = ground_battle->ground_y;

            if (!(shot_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&shot_position) - 20.0f;

                if (!(shot_position.y < lowest_height))
                {
                    has_ended = 1;
                    shot_position.y = lowest_height;
                    has_hit = has_ended;
                }
            }

            shot->unk14->unk10 = shot_position;
            Battle3C2740Object4* homing_light = shot->unk10;

            if (homing_light != 0)
            {
                homing_light->func_slot20((s32)&shot_position);
            }
        }

        if (has_ended)
        {
            shot->unk18 = 0.0f;
            shot->unk24++;

            if (has_hit)
            {
                Battle3BFB60Object10* hit_emitters = (Battle3BFB60Object10*)self->emitters;

                if (hit_emitters == 0)
                {
                    hit_emitter = 0;
                }
                else
                {
                    hit_emitter = (Battle3C2310Object11*)hit_emitters->unk00;
                }

                if (hit_emitter != 0)
                {
                    Battle3C2310Object3* hit_particles = hit_emitter->unk3e4;

                    if (hit_particles != 0)
                    {
                        Battle3C2740Object6* hit_grid = (Battle3C2740Object6*)hit_particles->unka80;

                        if (hit_grid != 0)
                        {
                            clear_slot_used((BattleSlotMask*)hit_grid->func_slot30(), index);
                        }
                    }

                    shot->unk14 = 0;
                }
            }

            BattleData_18_c0_4* tail_model;
            s32 tail_index = shot->unk20;

            if (tail_index >= 0)
            {
                BattleData_18_c0* hit_tail_pool = g_battle->app->tail_lines;

                if (hit_tail_pool != 0)
                {
                    tail_model = hit_tail_pool->unk04;
                    Battle3C2740Object9* tail = (Battle3C2740Object9*)(tail_model->unk14 + (tail_index << 7) + 120);
                    tail->unk04 = 1;
                    tail->unk00 = 0;
                }

                shot->unk20 = -1;
                return;
            }
        }

        break;
    default:
        Battle3C2740Object4* light = shot->unk10;
        bool is_light_gone = 0;

        if (light != 0)
        {
            float light_strength = light->unk22c - 0.025f * D_1B6688;

            if (!(light_strength <= 0.0f))
            {
                light->unk22c = light_strength;
            }
            else
            {
                light->unk22c = 0.0f;
                light->func_slot10();
                shot->unk10 = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        Battle3C2740Object13* fading_cell = shot->unk14;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 4.266667f * D_1B6688;

            if (opacity <= 0.0f)
            {
                Battle3BFB60Object10* fading_emitters = (Battle3BFB60Object10*)self->emitters;
                opacity = 0.0f;
                is_cell_gone = 1;

                if (fading_emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = (Battle3C2310Object11*)fading_emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    Battle3C2310Object3* fading_particles = fading_emitter->unk3e4;

                    if (fading_particles != 0)
                    {
                        Battle3C2740Object6* fading_grid = (Battle3C2740Object6*)fading_particles->unka80;

                        if (fading_grid != 0)
                        {
                            clear_slot_used((BattleSlotMask*)fading_grid->func_slot30(), index);
                        }
                    }

                    shot->unk14 = 0;
                }
            }

            fading_color.w = opacity;
            fading_cell->unk20 = fading_color;
        }
        else
        {
            is_cell_gone = 1;
        }

        if (is_light_gone && is_cell_gone)
        {
            shot->unk25 = 0;
        }

        break;
    }
}

struct Battle3C2E70ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C2E70Object : public Battle3C2E70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3C2E70Object5
{
    u8 unk00[0x20];
    s32 unk20;
    u8 unk24;
    u8 unk25;
    u8 unk26[0xA];
};

struct Battle3C2E70Object2
{
    Battle3C2E70Object5 unk00[1];
};

struct Battle3C2E70Object3
{
    s32 unk00;
    s8 unk04;
};

/** @brief Update the shots, and end the effect once all of them are gone. */
void BattleClass16FF40::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003B3710((Battle3B3710Object4*)this);

        if (is_finished != 0)
        {
            ((Battle3C2E70Object*)&unk290)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 shot_count = this->shot_count;
        Battle3C2E70Object2* shots = (Battle3C2E70Object2*)&unk240;
        u16 is_counter = this->is_counter;
        is_counter &= 0xFF;

        for (s32 i = 0; i < shot_count; i++)
        {
            if (shots->unk00[i].unk25 != 0)
            {
                all_finished = 0;

                if (g_battle->status->phase >= 6 && shots->unk00[i].unk24 <= 2)
                {
                    shots->unk00[i].unk24 = 100;
                    s32 tail_index = shots->unk00[i].unk20;

                    if (tail_index >= 0)
                    {
                        BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

                        if (tail_pool != 0)
                        {
                            Battle3C2E70Object3* tail = (Battle3C2E70Object3*)(tail_pool->unk04->unk14 + (tail_index << 7) + 120);
                            tail->unk04 = 1;
                            tail->unk00 = 0;
                        }

                        shots->unk00[i].unk20 = -1;
                    }
                }

                if (is_counter == 0)
                {
                    update_added_ring_shot(this, (Battle3C2740Object12*)&shots->unk00[i], i);
                }
                else
                {
                    update_counter_ring_shot(this, (Battle3C2310Object10*)&shots->unk00[i], i);
                }
            }
        }

        if (all_finished)
        {
            ((Battle3C2E70Object*)&unk290)->func_slot0C();
        }
    }
}

struct Battle3C3010Object10
{
    u8 unk00[0x58];
    Battle3C3010Object17* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x4C];
    Battle3C3010Object2* unk124;
    u8 unk128[0x4C];
    s32 unk174;
    Battle3C3010Object18* unk178;
    u8 unk17c[0x8];
    Battle3C3010Object8* unk184;
    s32 unk188;
    u8 unk18c[0xA8];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[384];
    s32 unk3c0;
    s8 unk3c4;
};
struct Battle3C3010Object11
{
    Battle3C3010Object18* unk00;
    s32 unk04;
    void* unk08;
    s32 unk0c;
    s32 unk10;
};
class Battle3C3010Object17
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};
struct Battle3C3010Object2
{
    Battle3C3010Object13* unk00;
};
class Battle3C3010Object13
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x3E0];
    Battle3C3010Object3* unk3e4;
};
struct Battle3C3010Object3
{
    u8 unk00[0xA80];
    Battle3C3010Object12* unka80;
};
struct Battle3C3010Object21
{
    FieldVec4A unk00;
    Battle3C3010Object6* unk10;
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x4];
    s32 unk20;
    s8 unk24;
    s8 unk25;
    u8 unk26[0xA];
};
class Battle3C3010Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C(s32 value0);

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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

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

    virtual s32 func_slotC0();
};
struct Battle3C3010Object16
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};
struct Battle3C3010Object18
{
    u8 unk00[0x520];
    float unk520;
};
struct Battle3C3010Object5
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    s32 unk50;
    Battle3C3010Object3* unk54;
    u8 unk58[0x18];
};
class Battle3C3010Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    s32 unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};
struct Battle3C3010Object8
{
    s32 unk00[1];
};
struct Battle3C3010Object15
{
    u8 unk00[0x8];
};

struct Battle3C3010Object6Layout
{
    s32 unk00;
    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    s32 unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
    u8 unk29c[0x4];
};
struct Battle3C3010Object5Init : Battle3C3010Object5
{
    Battle3C3010Object5Init()
    {
    }

    ~Battle3C3010Object5Init();
};
struct Battle3C3010Object5Made : Battle3C3010Object5Init
{
    Battle3C3010Object5Made()
    {
    unk44 = (s32)D_16BB00;
    unk2c = 0;
    unk2d = 0;
    unk2e = 0;
    unk34 = 0;
    unk3c = 1.0f;
    unk40 = 1.0f;
    unk30 = 0;
    unk44 = (s32)D_16CB30;
    }
};
struct Battle3C3010Object6LayoutInit2 : Battle3C3010Object6Layout
{
    Battle3C3010Object6LayoutInit2()
    {
    func_002DE170(this);
    }

    ~Battle3C3010Object6LayoutInit2();
};
struct Battle3C3010Object6LayoutMade2 : Battle3C3010Object6LayoutInit2
{
    Battle3C3010Object6LayoutMade2()
    {
    unk00 = (s32)D_1789E0;
    fill_vector((BattleVector4View*)&unk220, 1.0f);
    func_001F5DD0((RecordF5C*)unk230);
    func_001F5DD0((RecordF5C*)unk240);
    func_001F5DD0((RecordF5C*)unk250);
    unk260 = 40.0f;
    unk264 = 0;
    unk268 = 480.0f;
    unk274 = 0;
    unk278 = 44.0f;
    unk27c = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    unk28b = 0;
    unk28c = 0;
    unk28d = 0;
    unk28e = 0;
    unk28f = 0;
    unk290 = 0;
    unk291 = 0;
    unk294 = 0;
    unk298 = 7;
    func_0022ECA0(this, 3);
    set_identity_quaternion((BattleQuaternionView*)unk250);
    }
};

/**
 * @brief Start shots that fly off in a full ring, from the place of the hit or from around the owner.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most eight.
 * @param is_counter One for a counter attack, whose shots fly straight.
 * @return One if the effect was started.
 */
s32 start_added_ring_shots(Battle3C3010Object10* self, Battle3C3010Object11* params, s32 shot_count, u8 is_counter)
{
    Battle3C3010Object15 resources;
    FieldVec4A origin;
    FieldVec4A unused_direction;
    Battle3C3010Object16 sine_cosine;
    FieldVec4A direction;
    FieldVec4A shot_position;
    self->unk3c0 = shot_count;
    self->unk3c4 = is_counter;
    self->unk174 = params->unk04;
    self->unk178 = params->unk00;
    self->unk234 = params->unk0c;
    self->unk238 = params->unk10;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x38), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    clear_vector((LibVector4*)&unused_direction);
    Battle3C3010Object13* emitter;
    float step = 6.2831855f / shot_count;
    float angle = 0.0f;

    if (self->unk124 == 0)
    {
        emitter = 0;
    }
    else
    {
        emitter = self->unk124->unk00;
    }

    if (emitter != 0)
    {
        Battle3C3010Object3* particles = emitter->unk3e4;

        if (particles != 0)
        {
            Battle3C3010Object12* grid = particles->unka80;

            if (grid != 0 && grid->func_slotC0() != 0)
            {
                Battle3C3010Object21* shot = (Battle3C3010Object21*)self->unk240;

                {
                    for (s32 shot_index = 0; shot_index < shot_count; shot_index++)
                    {
                        func_004CC2D0(angle, &sine_cosine);
                        clear_vector((LibVector4*)&direction);
                        direction.x = sine_cosine.unk08;
                        direction.z = sine_cosine.unk0c;
                        float distance;

                        if (is_counter == 0)
                        {
                            direction.y = -0.4f;
                            distance = 20.0f;
                        }
                        else
                        {
                            distance = 10.0f + self->unk178->unk520;
                        }

                        func_004CF5E0(&direction);
                        shot->unk00 = direction;
                        vu0_begin_move_along_xyz(params->unk08, &direction, distance);
                        angle += step;
                        vu0_end_move_along_xyz(&shot_position);
                        emitter->func_slot90(1, &shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        shot->unk14 = grid->func_slot1C(shot_index);

                        if (shot->unk14 != 0)
                        {
                            shot->unk25 = 1;
                            shot->unk18 = 0;
                            shot->unk24 = 0;

                            if (is_counter == 1)
                            {
                                Battle3C3010Object13* tail_emitter;

                                if (self->unk124 == 0)
                                {
                                    tail_emitter = 0;
                                }
                                else
                                {
                                    tail_emitter = self->unk124->unk00;
                                }

                                if (tail_emitter != 0)
                                {
                                    Battle3C3010Object3* tail_particles = tail_emitter->unk3e4;

                                    if (tail_particles != 0)
                                    {
                                        BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

                                        if (tail_pool != 0)
                                        {
                                            Battle3C3010Object5* tail_source = new (0) Battle3C3010Object5Made;

                                            if (tail_source != 0)
                                            {
                                                tail_source->unk50 = shot->unk14;
                                                tail_source->unk54 = tail_particles;
                                                tail_source->unk00 = 122.88f;
                                                tail_source->unk04 = 128.0f;
                                                tail_source->unk08 = 70.4f;
                                                tail_source->unk0c = 96.0f;
                                                tail_source->unk10 = 122.88f;
                                                tail_source->unk14 = 128.0f;
                                                tail_source->unk18 = 70.4f;
                                                tail_source->unk1c = 0;
                                                tail_source->unk20 = 5.0f;
                                                tail_source->unk24 = 2.0f;
                                                tail_source->unk28 = 7;
                                                shot->unk20 = add_tail_line(tail_pool->unk00, (Battle3BE670Object2*)((s32)tail_source));
                                            }
                                        }
                                    }
                                }
                            }

                            Battle3C3010Object6* light = (Battle3C3010Object6*)new (0) Battle3C3010Object6LayoutMade2;

                            if (light != 0)
                            {
                                light->func_slot20(&shot_position);
                                light->unk294 = 5;
                                light->unk28b = 2;

                                switch (light->unk28b)
                                {
                                case 0:
                                case 1:
                                    light->unk280 = light->unk268 / light->unk27c;
                                    break;
                                case 2:
                                    float range = light->unk268;
                                    float reach = light->unk27c;
                                    light->unk280 = range * range / (reach * reach);
                                    break;
                                }

                                light->unk220 = 0x3F75C28F;
                                light->unk224 = 1.0f;
                                light->unk228 = 0x3F0CCCCD;
                                light->unk22c = 0.75f;
                                light->unk268 = 140.0f;

                                switch (light->unk28b)
                                {
                                case 0:
                                case 1:
                                    light->unk280 = light->unk268 / light->unk27c;
                                    break;
                                case 2:
                                    float set_range = light->unk268;
                                    float set_reach = light->unk27c;
                                    light->unk280 = set_range * set_range / (set_reach * set_reach);
                                    break;
                                }

                                light->unk298 = 3;
                                light->unk289 = 1;
                                light->unk288 = 1;
                                light->unk28e = 1;
                                light->unk28d = 1;
                                light->unk27c = 360.0f;

                                switch (light->unk28b)
                                {
                                case 0:
                                case 1:
                                    light->unk280 = light->unk268 / light->unk27c;
                                    break;
                                case 2:
                                    float final_range = light->unk268;
                                    float final_reach = light->unk27c;
                                    light->unk280 = final_range * final_range / (final_reach * final_reach);
                                    break;
                                }

                                g_light_list->append_node(light, -1);
                            }

                            shot->unk10 = light;
                        }

                        shot++;
                    }

                    self->unk184 = (Battle3C3010Object8*)func_00100B00(4, 0);

                    if (self->unk184 != 0)
                    {
                        for (s32 i = 0; i < 1; i++)
                        {
                            self->unk184->unk00[i] = -1;
                        }

                        self->unk188 = 1;
                    }

                    s32 sound_index = find_free_sound(self->unk184, self->unk188);

                    if (sound_index >= 0)
                    {
                        s32 sound = play_emitter_sound((ResidentSoundEmitter*)self->unk58, 0x20D, 0x7F, 0);

                        if (self->unk184 != 0)
                        {
                            self->unk184->unk00[sound_index] = sound;
                        }
                    }
                }
            }
        }
    }

    return 1;
}

struct Battle3C37C0Object4
{
    Battle3C37C0Object* unk00;
    u8 unk04[0xC];
    s32 unk10;
    u8 unk14[0x1C];
};

struct Battle3C37C0Object3
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x164];
    Battle3C37C0Object4 unk250[7];
    u8 unk3a0[0x20];
    s32 unk3c0;
};

class Battle3C37C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3C37C0Object2
{
    s32 unk00;
    s8 unk04;
};

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the lights of the shots and let their tail lines fade. */
BattleClass16FF40::~BattleClass16FF40()
{
    Battle3C37C0Object3* self = (Battle3C37C0Object3*)this;
    s32 shot_count = self->unk3c0;

    for (s32 i = 0; i < shot_count; i++)
    {
        Battle3C37C0Object* light = self->unk250[i].unk00;

        if (light != 0)
        {
            light->func_slot10();
            self->unk250[i].unk00 = 0;
        }

        s32 tail_index = self->unk250[i].unk10;

        if (tail_index >= 0)
        {
            BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

            if (tail_pool != 0)
            {
                Battle3C37C0Object2* tail = (Battle3C37C0Object2*)(((BattleData_18_c0_4*)*(s32*)&tail_pool->unk04)->unk14 + (tail_index << 7) + 120);
                tail->unk04 = 1;
                tail->unk00 = 0;
            }

            self->unk250[i].unk10 = -1;
        }
    }
}
#pragma pop

struct Battle3C3900Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x10];
    s32 unk250;
    s32 unk254;
    u8 unk258[0x8];
    s32 unk260;
    u8 unk264[0x1];
    s8 unk265;
    u8 unk266[0x1A];
    s32 unk280;
    s32 unk284;
    u8 unk288[0x8];
    s32 unk290;
    u8 unk294[0x1];
    s8 unk295;
    u8 unk296[0x1A];
    s32 unk2b0;
    s32 unk2b4;
    u8 unk2b8[0x8];
    s32 unk2c0;
    u8 unk2c4[0x1];
    s8 unk2c5;
    u8 unk2c6[0x1A];
    s32 unk2e0;
    s32 unk2e4;
    u8 unk2e8[0x8];
    s32 unk2f0;
    u8 unk2f4[0x1];
    s8 unk2f5;
    u8 unk2f6[0x1A];
    s32 unk310;
    s32 unk314;
    u8 unk318[0x8];
    s32 unk320;
    u8 unk324[0x1];
    s8 unk325;
    u8 unk326[0x1A];
    s32 unk340;
    s32 unk344;
    u8 unk348[0x8];
    s32 unk350;
    u8 unk354[0x1];
    s8 unk355;
    u8 unk356[0x1A];
    s32 unk370;
    s32 unk374;
    u8 unk378[0x8];
    s32 unk380;
    u8 unk384[0x1];
    s8 unk385;
    u8 unk386[0x1A];
    s32 unk3a0;
    s32 unk3a4;
    u8 unk3a8[0x8];
    s32 unk3b0;
    u8 unk3b4[0x1];
    s8 unk3b5;
};

/**
 * @brief Start the effect with eight unused shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C3900(Battle3C3900Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FF40;
    self->unke8 = (s32)D_16FF60;
    self->unk250 = 0;
    self->unk254 = 0;
    self->unk260 = -1;
    self->unk265 = 0;
    self->unk280 = 0;
    self->unk284 = 0;
    self->unk290 = -1;
    self->unk295 = 0;
    self->unk2b0 = 0;
    self->unk2b4 = 0;
    self->unk2c0 = -1;
    self->unk2c5 = 0;
    self->unk2e0 = 0;
    self->unk2e4 = 0;
    self->unk2f0 = -1;
    self->unk2f5 = 0;
    self->unk310 = 0;
    self->unk314 = 0;
    self->unk320 = -1;
    self->unk325 = 0;
    self->unk340 = 0;
    self->unk344 = 0;
    self->unk350 = -1;
    self->unk355 = 0;
    self->unk370 = 0;
    self->unk374 = 0;
    self->unk380 = -1;
    self->unk385 = 0;
    self->unk3a0 = 0;
    self->unk3a4 = 0;
    self->unk3b0 = -1;
    self->unk3b5 = 0;
    return self;
}

struct Battle3C3A10Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x4];
    Battle3C3A10Object5* unk24;
    float unk28;
    float unk2c;
    float unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38[8];
};
struct Battle3C3A10Object6
{
    u8 unk00[0xD0];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x24];
    Battle3C3A10Object3* unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x61];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[16];
    BattleActor* unk230;
    s32 unk234;
    s32 unk238;
    s32 unk23c;
    Battle3C3A10Object4 unk240[3];
    s32 unk300;
};
class Battle3C3A10Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};
struct Battle3C3A10Object3
{
    Battle3C3A10Object7* unk00;
};
class Battle3C3A10Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x228];
    float unk22c;
};
class Battle3C3A10Object7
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);
};

/**
 * @brief Update the homing shots, and end the effect once all of them and their particles are gone.
 *
 * A shot turns to the target faster and faster until it hits an actor or the ground.
 *
 */
void BattleClass16FFA0::update()
{
    Battle3C3A10Object6* self = (Battle3C3A10Object6*)this;
    FieldVec4A shot_position;
    FieldVec4A flight_emitter_size;
    FieldVec4A hit_emitter_size;
    FieldVec4A new_position;
    Battle3C3A10Object7* emitter;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        func_003B3710((Battle3B3710Object4*)self);

        if (self->unk1dd != 0)
        {
            ((Battle3C3A10Object2*)self->unkd0)->func_slot0C();
            return;
        }

        s32 can_hit = g_battle->status->phase < 5;
        u8 target_side = battle_get_side(self->unk174, self->unk178);
        Battle3C3A10Object3* emitters = self->unk124;

        if (emitters == 0)
        {
            emitter = 0;
        }
        else
        {
            emitter = emitters->unk00;
        }

        s32 shot_count = self->unk300;
        bool all_finished = 1;
        s32 index = 0;

        for (; index < shot_count; index++)
        {
            Battle3C3A10Object4* shot = &self->unk240[index];

            if (shot->unk36 != 0)
            {
                all_finished = 0;
                bool can_turn = 1;

                switch (shot->unk34)
                {
                case 0:
                    can_turn = 0;
                    float wait_time = shot->unk30 + D_1B6688;
                    shot->unk30 = wait_time;

                    if (!(wait_time < 16.0f))
                    {
                        shot->unk30 = 0.0f;
                        shot->unk34++;
                    }

                    break;
                case 1:
                    shot_position = shot->unk00;

                    if (can_hit != 0)
                    {
                        if (find_shot_hit((BattleClass15EDC0*)self, &shot_position, target_side, (float)25.0f) != 0)
                        {
                            s32 hp_damage;
                            s32 mp_damage;

                            if (self->unk234 > 0)
                            {
                                hp_damage = self->unk234 + func_0010CAA0(self->unk234 >> 4);
                            }
                            else
                            {
                                hp_damage = 0;
                            }

                            if (self->unk238 > 0)
                            {
                                mp_damage = self->unk238 + func_0010CAA0(self->unk238 >> 4);
                            }
                            else
                            {
                                mp_damage = 0;
                            }

                            apply_effect_hit(self->unk178, (BattleActor*)self->unk230, hp_damage, mp_damage, &shot_position, self->unk220, 4, self->unk23c);
                            resident_sound_play_at(g_sound, 0x1BB, self->unk230->sound_emitter, 0, 0, 0x7F, 0);
                            shot->unk37 = 1;
                            shot->unk35 = 0;
                            shot->unk30 = 0.0f;
                            shot->unk34++;
                        }

                        float flight_time = shot->unk30 + D_1B6688;
                        shot->unk30 = flight_time;

                        if (!(flight_time < 100.0f))
                        {
                            shot->unk37 = 2;
                            shot->unk30 = 0.0f;
                            shot->unk34++;
                        }
                    }

                    break;
                default:
                    Battle3C3A10Object5* fading_light = shot->unk24;

                    if (fading_light != 0)
                    {
                        float light_strength = fading_light->unk22c - 0.033333335f * D_1B6688;

                        if (!(light_strength <= 0.0f))
                        {
                            fading_light->unk22c = light_strength;
                        }
                        else
                        {
                            shot->unk37 = 2;
                            shot->unk35 = 0;
                            shot->unk36 = 0;
                            shot->unk30 = 0.0f;
                            fading_light->unk22c = 0.0f;
                            fading_light->func_slot10();
                            shot->unk24 = 0;
                        }
                    }
                    else
                    {
                        shot->unk37 = 2;
                        shot->unk35 = 0;
                        shot->unk36 = 0;
                        shot->unk30 = 0.0f;
                    }

                    break;
                }

                if (emitter != 0)
                {
                    switch (shot->unk37)
                    {
                    case 0:
                        flight_emitter_size = D_3E4200[0];
                        func_0043AF60(emitter, &flight_emitter_size, 0.0f);
                        emitter->func_slot90(2, shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    case 1:
                        hit_emitter_size = D_3E4210[0];
                        func_0043AF80(emitter, &hit_emitter_size, 0.0f);
                        emitter->func_slot90(5, shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    }
                }

                if (shot->unk35 != 0)
                {
                    if (can_turn)
                    {
                        float turn_speed = shot->unk28 + 0.008726646f * D_1B6688;
                        turn_speed = ee_min(turn_speed, shot->unk2c);
                        turn_shot_toward_target((BattleClass15EDC0*)self, turn_speed, (Battle3C5C50Object4*)shot, (Battle3C5C50Object5*)&shot->unk10);
                        shot->unk10 = self->unkf0;
                        shot->unk28 = turn_speed;
                    }

                    FieldVec4A* direction = &shot->unk10;
                    vu0_move_along_xyz(&new_position, shot, direction, 30.0f * D_1B6688);
                    BattleState* battle = g_battle;
                    float ceiling = battle->ground_max_y;
                    float ground = battle->ground_y;

                    if (!(new_position.y < ground - 20.0f))
                    {
                        float lowest_height = get_ground_height(&new_position) - 20.0f;

                        if (!(new_position.y < lowest_height))
                        {
                            new_position.y = lowest_height;
                            shot->unk37 = 1;
                            shot->unk35 = 0;
                            shot->unk30 = 0.0f;
                            shot->unk34 = 100;
                        }
                    }

                    shot->unk00 = new_position;
                    Battle3C3A10Object5* light = shot->unk24;

                    if (light != 0)
                    {
                        light->func_slot20((s32)&new_position);
                    }
                }
            }
        }

        if (all_finished && !has_live_particles((Battle3B5CC0Object7*)self->unkd0))
        {
            ((Battle3C3A10Object2*)self->unkd0)->func_slot0C();
        }
    }
}

struct Battle3C3FC0Object7
{
    s32 unk00;
    u8 unk04[0x54];
    Battle3C3FC0Object11* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    void* unk178;
    u8 unk17c[0x8];
    Battle3C3FC0Object6* unk184;
    s32 unk188;
    u8 unk18c[0xA8];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[192];
    s32 unk300;
};

struct Battle3C3FC0Object8
{
    BattleActor* unk00;
    s32 unk04;
    Battle3C3FC0Object12* unk08;
    s32 unk0c;
    s32 unk10;
};

class Battle3C3FC0Object11
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};

struct Battle3C3FC0Object15
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle3C3FC0Object16
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    s32 unk20;
    Battle3C3FC0Object4* unk24;
    float unk28;
    float unk2c;
    s32 unk30;
    s8 unk34;
    s8 unk35;
    s8 unk36;
    s8 unk37;
    u8 unk38[0x8];
};

struct Battle3C3FC0Object3
{
    Battle3C3FC0Object16 unk00[1];
};

struct Battle3C3FC0Object12
{
    FieldVec4A unk00;
};

struct Battle3C3FC0Object10
{
    s32 unk00[12];
};

class Battle3C3FC0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    float unk220;
    float unk224;
    s32 unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

struct Battle3C3FC0Object6
{
    s32 unk00[2];
};

struct Battle3C3FC0Object9
{
    u8 unk00[0x8];
};

/**
 * @brief Start shots that go up from the place of the hit, each with a random target of the other side.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most three.
 * @return One if the effect was started.
 */
s32 start_added_homing_shots(Battle3C3FC0Object7* self, Battle3C3FC0Object8* params, s32 shot_count)
{
    s32 side;
    s32 actor_index;
    s32 candidate_count;
    Battle3C3FC0Object15* actor_list;
    Battle3C3FC0Object4* light;
    Battle3C3FC0Object3* shots;
    void* candidate;
    s32 shot_index;
    s32* next_candidate;
    Battle3C3FC0Object9 resources;
    FieldVec4A origin;
    Battle3C3FC0Object10 candidates;
    self->unk300 = shot_count;
    self->unk174 = params->unk04;
    self->unk178 = params->unk00;
    self->unk234 = params->unk0c;
    self->unk238 = params->unk10;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x36), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    candidate_count = 0;
    side = battle_get_side(params->unk00, self->unk178) & 0xFF;

    for (actor_index = 0, actor_list = (Battle3C3FC0Object15*)g_battle->app->characters, next_candidate = candidates.unk00; actor_index < 0xB; actor_index++)
    {
        candidate = (void*)actor_list->unk78[actor_index];

        if (candidate != 0 && side != (battle_get_side((BattleActor*)candidate, self->unk178) & 0xFF) && !battle_actor_is_down((BattleActor*)candidate) &&
            !is_out_of_battle((const BattleObjectB84*)candidate))
        {
            *next_candidate++ = (s32)candidate;
            candidate_count++;
        }
    }

    if (candidate_count <= 0)
    {
        return 0;
    }

    shots = (Battle3C3FC0Object3*)self->unk240;

    for (shot_index = 0; shot_index < shot_count; shot_index++)
    {
        s32 direction_mode = shot_index > 0 ? 6 : 5;
        set_shot_direction((BattleClass15EDC0*)self, direction_mode, (Battle3C5D60Object3*)params->unk08);
        shots->unk00[shot_index].unk10 = self->unkf0;
        shots->unk00[shot_index].unk00 = params->unk08->unk00;
        shots->unk00[shot_index].unk20 = candidates.unk00[func_0010CF80() % candidate_count];
        shots->unk00[shot_index].unk28 = 0.05235988f * func_0010C8E0();
        shots->unk00[shot_index].unk2c = 0.1308997f + 0.06981317f * func_0010C8E0();
        shots->unk00[shot_index].unk30 = 0;
        shots->unk00[shot_index].unk34 = 0;
        shots->unk00[shot_index].unk35 = 1;
        shots->unk00[shot_index].unk36 = 1;
        shots->unk00[shot_index].unk37 = 0;
        light = (Battle3C3FC0Object4*)new (0) LibLight;

        if (light != 0)
        {
            light->func_slot20(&self->unk60);
            light->unk294 = 5;
            light->unk28b = 2;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float reach = light->unk27c;
                float range = light->unk268;
                light->unk280 = range * range / (reach * reach);
                break;
            }

            light->unk220 = 1.0f;
            light->unk224 = 0.5f;
            light->unk228 = 0;
            light->unk22c = 1.0f;
            light->unk268 = 250.0f;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float set_reach = light->unk27c;
                float set_range = light->unk268;
                light->unk280 = set_range * set_range / (set_reach * set_reach);
                break;
            }

            light->unk298 = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->unk28d = 1;
            light->unk27c = 600.0f;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float final_reach = light->unk27c;
                float final_range = light->unk268;
                light->unk280 = final_range * final_range / (final_reach * final_reach);
                break;
            }

            g_light_list->append_node(light, -1);
        }

        shots->unk00[shot_index].unk24 = light;
    }

    self->unk184 = (Battle3C3FC0Object6*)func_00100B00(8, 0);

    if (self->unk184 != 0)
    {
        self->unk184->unk00[0] = -1;
        self->unk184->unk00[1] = -1;
        self->unk188 = 2;
    }

    s32 sound_index = find_free_sound(self->unk184, self->unk188);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x1D9, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);

        if (self->unk184 != 0)
        {
            self->unk184->unk00[sound_index] = sound;
        }
    }

    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    return 1;
}

struct Battle3C45D0Entry
{
    u8 unk00[0x24];
    Battle3C45D0Object2* unk24;
    u8 unk28[0x18];
};

struct Battle3C45D0Object
{
    u8 unk00[0x240];
    Battle3C45D0Entry unk240[3];
    s32 unk300;
};

class Battle3C45D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

// TODO: Find out why only one level of the base destructors is inlined here.
#pragma push
#pragma inline_depth(1)
/** @brief Free the lights of the shots. */
BattleClass16FFA0::~BattleClass16FFA0()
{
    Battle3C45D0Object* self = (Battle3C45D0Object*)this;

    s32 shot_count = self->unk300;

    for (s32 i = 0; i < shot_count; i++)
    {
        Battle3C45D0Object2* light = self->unk240[i].unk24;

        if (light != 0)
        {
            light->func_slot10();
            self->unk240[i].unk24 = 0;
        }
    }
}
#pragma pop

struct Battle3C46C0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x24];
    s32 unk264;
    u8 unk268[0xE];
    s8 unk276;
    u8 unk277[0x2D];
    s32 unk2a4;
    u8 unk2a8[0xE];
    s8 unk2b6;
    u8 unk2b7[0x2D];
    s32 unk2e4;
    u8 unk2e8[0xE];
    s8 unk2f6;
    u8 unk2f7[0x9];
    s32 unk300;
};

/**
 * @brief Start the effect without shots.
 * @param self Shot effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C46C0(Battle3C46C0Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FFA0;
    self->unke8 = (s32)D_16FFC0;
    self->unk264 = 0;
    self->unk276 = 0;
    self->unk2a4 = 0;
    self->unk2b6 = 0;
    self->unk2e4 = 0;
    self->unk2f6 = 0;
    self->unk300 = 0;
    return self;
}

struct Battle3C4760Object13
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x24];
    Battle3C4760Object5** unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x8];
    Battle3C4760Object15* unk184;
    s32 unk188;
    u8 unk18c[0x1C];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x2C];
    u8 unk1d9;
    u8 unk1da[0x3];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[16];
    BattleActor* unk230;
    s32 unk234;
    s32 unk238;
    s32 unk23c;
    u8 unk240[1];
};

class Battle3C4760Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3C4760Object5
{
    u8 unk00[0x3E4];
    Battle3C4760Object6* unk3e4;
    u8 unk3e8[0x4];
    s32 unk3ec;
};

struct Battle3C4760Object6
{
    u8 unk00[0xA80];
    Battle3C4760Object17* unka80;
};

class Battle3C4760Object17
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

    virtual Battle3C4760Object7* func_slot30();
};

struct Battle3C4760Object7
{
    u8 unk00[0x4];
    s32 unk04;
    u64* unk08;
};

struct Battle3C4760Object15
{
    s32 unk00[1];
};

/**
 * @brief Stops all models of the object and clears the slots of the first one's effect list, then goes on to the next state.
 * @param self The object.
 */
static inline void finish_shot(Battle3C4760Object13* self)
{
    self->unk1a8 = 0.0f;
    s32 count;
    Battle3C4760Object5** models = self->unk124;

    if (models != 0)
    {
        count = self->unk1d9;

        for (s32 i = 0; i < count; i++)
        {
            Battle3C4760Object5* model = *models;

            if (model != 0)
            {
                model->unk3ec = 0;
            }

            models++;
        }
    }

    Battle3C4760Object5** list = self->unk124;
    Battle3C4760Object5* first;

    if (list == 0)
    {
        first = 0;
    }
    else
    {
        first = *list;
    }

    if (first != 0)
    {
        Battle3C4760Object6* owner = first->unk3e4;

        if (owner != 0)
        {
            Battle3C4760Object7* mask = owner->unka80->func_slot30();

            if (mask != 0)
            {
                s32 count = mask->unk04;

                for (s32 i = 0; i < count; i++)
                {
                    mask->unk08[i] = 0;
                }
            }
        }
    }

    self->unk1ac++;
}

/** @brief Fly to a point above the target, then dive at the target until the shot hits something. */
void BattleClass170000::update()
{
    Battle3C4760Object13* self = (Battle3C4760Object13*)this;
    FieldVec4A flight_direction;
    FieldVec4A new_position;
    FieldVec4A angles;
    FieldVec4A dive_position;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        func_003B3710((Battle3B3710Object4*)self);

        if (self->unk1dd != 0)
        {
            ((Battle3C4760Object2*)self->unkd0)->func_slot0C();
            return;
        }

        switch (self->unk1ac)
        {
        case 0:
            flight_direction = self->unkf0;
            turn_direction_toward(&self->unk60, self->unk240, (Battle3ADD30Object*)&flight_direction, 0.08726646f, 0);
            self->unkf0 = flight_direction;
            const void* operand766_1 = &self->unk60;
            vu0_move_along_xyz(&new_position, operand766_1, &flight_direction, 16.0f * D_1B6688);
            bool has_arrived = 0;
            self->unk60 = new_position;

            if (vector_distance(&new_position, self->unk240) <= 50.0f)
            {
                has_arrived = 1;
            }
            else
            {
                float climb_time = self->unk1a8 + D_1B6688;
                self->unk1a8 = climb_time;

                if (!(climb_time < 120.0f))
                {
                    has_arrived = 1;
                }
            }

            if (has_arrived)
            {
                set_shot_direction((BattleClass15EDC0*)self, 3, 0);
                flight_direction = self->unkf0;
                self->unk1a8 = 0.0f;
                self->unk1ac++;
            }

            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &flight_direction, 0.0f);
            func_004CE4C0(self->unk90, &angles);
            break;
        case 1:
            BattleState* battle_state = g_battle;
            dive_position = self->unk60;

            if (battle_state->status->phase <= 4)
            {
                if (find_shot_hit((BattleClass15EDC0*)self, &dive_position, battle_get_side(self->unk174, self->unk178) & 0xFF, 20.0f) != 0)
                {

                    s32 hp_damage;
                    s32 mp_damage;

                    if (self->unk234 > 0)
                    {
                        hp_damage = self->unk234 + func_0010CAA0(self->unk234 >> 4);
                    }
                    else
                    {
                        hp_damage = 0;
                    }

                    if (self->unk238 > 0)
                    {
                        mp_damage = self->unk238 + func_0010CAA0(self->unk238 >> 4);
                    }
                    else
                    {
                        mp_damage = 0;
                    }

                    apply_effect_hit((BattleActor*)((s32)self->unk178), (BattleActor*)((s32)self->unk230), hp_damage, mp_damage, &dive_position, self->unk220,
                                     8, self->unk23c);
                    resident_sound_play_at(g_sound, 0x18D, self->unk230->sound_emitter, 0, 0, 0x7F, 0);
                    finish_shot(self);
                }

                float dive_time = self->unk1a8 + D_1B6688;
                self->unk1a8 = dive_time;

                if (!(dive_time < 40.0f))
                {
                    finish_shot(self);
                }
            }

            turn_shot_toward_target((BattleClass15EDC0*)self, 0.06981317f, 0, 0);
            const FieldVec4A* position = &dive_position;
            const FieldVec4A* direction = &self->unkf0;
            vu0_move_along_xyz(&dive_position, position, direction, 60.0f * D_1B6688);

            BattleState* battle = g_battle;
            float ceiling = battle->ground_max_y;
            float ground = battle->ground_y;

            if (!(dive_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&dive_position) - 20.0f;

                if (!(dive_position.y < lowest_height))
                {
                    dive_position.y = lowest_height;
                    finish_shot(self);
                }
            }

            self->unk60 = dive_position;
            break;
        default:
            if (!has_live_particles((Battle3B5CC0Object7*)self->unkd0))
            {
                if (!has_playing_sound(self->unk184, self->unk188))
                {
                    ((Battle3C4760Object2*)self->unkd0)->func_slot0C();
                }
            }

            break;
        }
    }
}

struct Battle3C4E70Object3
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    Battle3C4E70Object6* unk174;
    s32 unk178;
    u8 unk17c[0x8];
    Battle3C4E70Object2* unk184;
    s32 unk188;
    u8 unk18c[0xA8];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    FieldVec4A unk240;
};

struct Battle3C4E70Object4
{
    s32 unk00;
    Battle3C4E70Object6* unk04;
    Battle3C4E70Object7* unk08;
    s32 unk0c;
    s32 unk10;
};

struct Battle3C4E70Object7
{
    FieldVec4A unk00;
};

struct Battle3C4E70Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle3C4E70Object2
{
    s32 unk00[2];
};

struct Battle3C4E70Object5
{
    u8 unk00[0x8];
};

// TODO: this one only matches with level 4 and inline depth 7; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Start a shot that first rises to a random point above the target.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_diving_shot(Battle3C4E70Object3* self, Battle3C4E70Object4* params)
{
    Battle3C4E70Object5 resources;
    self->unk174 = params->unk04;
    self->unk178 = params->unk00;
    self->unk60 = params->unk08->unk00;
    self->unk234 = params->unk0c;
    self->unk238 = params->unk10;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x37), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction((BattleClass15EDC0*)self, 4, 0);
    self->unk240 = self->unk174->unk60;
    self->unk240.x += 200.0f - battle_random_below(400.0f);
    self->unk240.y -= self->unk174->unk698 + 400.0f;
    self->unk240.z += 200.0f - battle_random_below(400.0f);
    self->unk184 = (Battle3C4E70Object2*)func_00100B00(8, 0);

    if (self->unk184 != 0)
    {
        self->unk184->unk00[0] = -1;
        self->unk184->unk00[1] = -1;
        self->unk188 = 2;
    }

    s32 sound_index = find_free_sound(self->unk184, self->unk188);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x20D, self->unk58, 0, 0, 0x7F, 0);

        if (self->unk184 != 0)
        {
            self->unk184->unk00[sound_index] = sound;
        }
    }

    return 1;
}
#pragma pop

struct Battle3C5190Object6
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x60];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x24];
    Battle3C5190Object4* unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x8];
    Battle3C5190Object9* unk184;
    s32 unk188;
    u8 unk18c[0x14];
    s32 unk1a0;
    u8 unk1a4[0x4];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x2C];
    u8 unk1d9;
    u8 unk1da[0x3];
    u8 unk1dd;
    u8 unk1de[0xB];
    s8 unk1e9;
    u8 unk1ea[0x36];
    u8 unk220[16];
    BattleActor* unk230;
    s32 unk234;
    s32 unk238;
    s32 unk23c;
    Battle3C5190Object3* unk240;
    float unk244;
};

class Battle3C5190Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3C5190Object3
{
    u8 unk00[0x30];
    u8 unk30[58];
    s16 unk6a;
};

struct Battle3C5190Object4
{
    Battle3C5190Object5* unk00;
};

struct Battle3C5190Object5
{
    u8 unk00[0x3EC];
    float unk3ec;
};

struct Battle3C5190Object9
{
    s32 unk00[1];
};

/**
 * @brief Let the shot fall and bounce, then spin it along the ground to the target until it hits.
 *
 * It raises dust where it touches the ground.
 *
 */
void BattleClass170060::update()
{
    Battle3C5190Object6* self = (Battle3C5190Object6*)this;
    FieldVec4A fall_position;
    FieldVec4A fall_direction;
    FieldVec4A start_angles;
    FieldVec4A angles;
    FieldVec4A roll_position;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        func_003B3710((Battle3B3710Object4*)self);

        if (self->unk1dd != 0)
        {
            ((Battle3C5190Object2*)self->unkd0)->func_slot0C();
            return;
        }

        switch (self->unk1ac)
        {
        case 0:
            float fall_time = self->unk1a8 + D_1B6688;
            self->unk1a8 = fall_time;
            BattleState* fall_battle = g_battle;
            fall_position = self->unk60;
            fall_direction = self->unkf0;
            float time = 0.016666668f * fall_time;
            fall_position.x += 8.5f * fall_direction.x * D_1B6688;
            fall_position.y += -10.0f + 45.0f * time;
            fall_position.z += 8.5f * fall_direction.z * D_1B6688;

            float ground2 = fall_battle->ground_y;

            if (!(fall_position.y < ground2 - 20.0f))
            {
                float fall_height = get_ground_height(&fall_position) - 20.0f;

                if (!(fall_position.y < fall_height))
                {
                    fall_position.y = fall_height;
                    self->unk1a8 = 0.0f;
                    self->unk1ac++;
                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&fall_position, 2, 20.0f);
                }
            }

            self->unk60 = fall_position;
            break;
        case 1:
        case 2:
            if (self->unk1ac == 2)
            {
                Battle3C5190Object3* start_node = self->unk240;
                void* start_rotation = start_node->unk30;

                if (start_node != 0)
                {
                    ((LibVector4*)&start_angles)->func_004CDA40((const LibVector4*)start_rotation);
                    start_angles.z += self->unk244 * D_1B6688;

                    if (!(start_angles.y < 6.2831855f))
                    {
                        start_angles.y -= 6.2831855f;
                    }

                    func_004CE4C0(start_rotation, &start_angles);
                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->unk60, 2, 20.0f);
                }
            }

            float wait_time = self->unk1a8 + D_1B6688;
            self->unk1a8 = wait_time;

            if (!(wait_time < 8.0f))
            {
                self->unk1a8 = 0.0f;
                self->unk1ac++;
                set_shot_direction((BattleClass15EDC0*)self, 2, 0);

                if (!(self->unkf0.x < 0.0f))
                {
                    self->unk244 = 0.34906584f;
                }
                else
                {
                    self->unk244 = -0.34906584f;
                }

                if (self->unk240 == 0)
                {
                    self->unk240 = (Battle3C5190Object3*)func_00473940(self->unk50, (const char*)D_3E4BD8);
                    return;
                }
            }

            break;
        case 3:
        case 4:
            Battle3C5190Object3* spin_node = self->unk240;
            void* rotation = spin_node->unk30;

            if (spin_node != 0)
            {
                ((LibVector4*)&angles)->func_004CDA40((const LibVector4*)rotation);
                angles.z += self->unk244 * D_1B6688;

                if (!(angles.y < 6.2831855f))
                {
                    angles.y -= 6.2831855f;
                }

                func_004CE4C0(rotation, &angles);
            }

            turn_shot_toward_target((BattleClass15EDC0*)self, 0.06981317f, 0, 0);
            const FieldVec4A* position = &self->unk60;
            const FieldVec4A* direction = &self->unkf0;
            vu0_move_along_xyz(&roll_position, position, direction, 24.0f * D_1B6688);

            BattleState* battle = g_battle;
            float ceiling = battle->ground_max_y;
            float ground = battle->ground_y;

            if (!(roll_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&roll_position) - 20.0f;

                if (!(roll_position.y < lowest_height))
                {
                    roll_position.y = lowest_height;
                    float fall_speed = self->unkf0.y;

                    if (!(fall_speed <= 0.0f))
                    {
                        self->unkf0.y = -fall_speed;
                    }

                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&roll_position, 2, 20.0f);
                }
            }

            self->unk60 = roll_position;

            if (g_battle->status->phase <= 4 && self->unk1ac == 3)
            {
                if (find_shot_hit((BattleClass15EDC0*)self, &roll_position, battle_get_side(self->unk174, self->unk178) & 0xFF, 20.0f) != 0)
                {

                    s32 hp_damage;
                    s32 mp_damage;

                    if (self->unk234 > 0)
                    {
                        hp_damage = self->unk234 + func_0010CAA0(self->unk234 >> 4);
                    }
                    else
                    {
                        hp_damage = 0;
                    }

                    if (self->unk238 > 0)
                    {
                        mp_damage = self->unk238 + func_0010CAA0(self->unk238 >> 4);
                    }
                    else
                    {
                        mp_damage = 0;
                    }

                    apply_effect_hit((BattleActor*)((s32)self->unk178), (BattleActor*)((s32)self->unk230), hp_damage, mp_damage, &roll_position, self->unk220,
                                     0, self->unk23c);
                    resident_sound_play_at(g_sound, 0x18D, self->unk230->sound_emitter, 0, 0, 0x7F, 0);
                    Battle3C5190Object3* hit_node = self->unk240;

                    if (hit_node != 0)
                    {
                        hit_node->unk6a = 1;
                    }

                    Battle3C5190Object4* emitters = self->unk124;
                    Battle3C5190Object5* emitter;

                    if (emitters == 0)
                    {
                        emitter = 0;
                    }
                    else
                    {
                        emitter = emitters->unk00;
                    }

                    if (emitter != 0)
                    {
                        emitter->unk3ec = 240.0f;
                    }

                    self->unk1a8 = 0.0f;
                    self->unk1ac = 100;
                }

                float roll_time = self->unk1a8 + D_1B6688;
                self->unk1a8 = roll_time;

                if (!(roll_time < 35.0f))
                {
                    self->unk1e9 = 1;
                    self->unk1a0 = 0x3D124925;
                    self->unk1ac++;
                    return;
                }
            }

            break;
        case 100:
            float end_time = self->unk1a8 + D_1B6688;
            self->unk1a8 = end_time;

            if (!(end_time < 10.0f))
            {
                s32 emitter_count;
                Battle3C5190Object4* next_emitter = self->unk124;

                if (next_emitter != 0)
                {
                    emitter_count = self->unk1d9;

                    for (s32 i = 0; i < emitter_count; i++)
                    {
                        Battle3C5190Object5* stopped_emitter = next_emitter->unk00;

                        if (stopped_emitter != 0)
                        {
                            *(s32*)&stopped_emitter->unk3ec = 0;
                        }

                        next_emitter++;
                    }
                }

                self->unk1ac++;
                return;
            }

            break;
        default:
            if (!has_live_particles((Battle3B5CC0Object7*)self->unkd0))
            {
                if (!has_playing_sound(self->unk184, self->unk188))
                {
                    ((Battle3C5190Object2*)self->unkd0)->func_slot0C();
                }
            }

            break;
        }
    }
}

struct Battle3C58C0Object3
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    s32 unk174;
    s32 unk178;
    u8 unk17c[0x8];
    Battle3C58C0Object2* unk184;
    s32 unk188;
    u8 unk18c[0xA8];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    s32 unk240;
};

struct Battle3C58C0Object4
{
    s32 unk00;
    s32 unk04;
    Battle3C58C0Object6* unk08;
    s32 unk0c;
    s32 unk10;
};

struct Battle3C58C0Object6
{
    FieldVec4A unk00;
};

struct Battle3C58C0Object2
{
    s32 unk00[2];
};

struct Battle3C58C0Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Start a shot that is thrown up from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_rolling_shot(Battle3C58C0Object3* self, Battle3C58C0Object4* params)
{
    Battle3C58C0Object5 resources;
    self->unk174 = params->unk04;
    self->unk178 = params->unk00;
    self->unk60 = params->unk08->unk00;
    self->unk234 = params->unk0c;
    self->unk238 = params->unk10;
    self->unk240 = 0;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x35), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (slot >= 0)
    {
        self->unkd0 = 2;
        self->unkd4 = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction((BattleClass15EDC0*)self, 1, 0);
    self->unk184 = (Battle3C58C0Object2*)func_00100B00(8, 0);

    if (self->unk184 != 0)
    {
        self->unk184->unk00[0] = -1;
        self->unk184->unk00[1] = -1;
        self->unk188 = 2;
    }

    s32 sound_index = find_free_sound(self->unk184, self->unk188);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x1C9, self->unk58, 0, 0, 0x7F, 0);

        if (self->unk184 != 0)
        {
            self->unk184->unk00[sound_index] = sound;
        }
    }

    return 1;
}

struct Battle3C5AB0Object2
{
    u8 unk00[0x78];
    void* unk78[11];
};

/**
 * @brief Find an actor of one side near a point and remember it together with the place of the hit.
 * @param self Shot effect.
 * @param point Position to test.
 * @param side Side of the actors to test.
 * @param distance Greatest distance.
 * @return One if there is such an actor.
 */
u8 find_shot_hit(BattleClass15EDC0* self, void* point, u8 side, float distance)
{
    s32 index;
    Battle3C5AB0Object2* actor_list = (Battle3C5AB0Object2*)g_battle->app->characters;

    for (index = 0; index < 0xB; index++)
    {
        u8 result;
        void* actor = actor_list->unk78[index];

        if (actor != 0)
        {
            result = battle_get_side((BattleActor*)actor, self->unk338);

            if (side == result && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                result = battle_point_near_actor((Battle3ACC50Object*)point, (Battle3ACC50Object2*)actor, distance);

                if (result != 0)
                {
                    get_near_side_of_actor(self, (Battle3C5BB0Object*)actor, (Battle3BFB60Object17*)self->unk220, (Battle3C5BB0Object3*)point);
                    self->hit_actor = (BattleActor*)actor;
                    return 1;
                }
            }
        }
    }

    return 0;
}

struct Battle3C5BB0Object3
{
    FieldVec4A unk00;
};

struct Battle3C5BB0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

/**
 * @brief Get the place on the surface of an actor that faces a point.
 * @param self Unused.
 * @param actor The actor.
 * @param output Place on the surface.
 * @param point The point.
 */
void get_near_side_of_actor(void* self, Battle3C5BB0Object* actor, Battle3BFB60Object17* output, Battle3C5BB0Object3* point)
{
    FieldVec4A from;
    FieldVec4A surface_position;
    from = point->unk00;
    surface_position = actor->unk60;
    surface_position.y -= 0.5f * actor->get_unk698();
    float offset_x = from.x - surface_position.x;
    float offset_z = from.z - surface_position.z;
    float inverse = ee_rsqrt(1.0f, offset_x * offset_x + offset_z * offset_z);
    float radius = actor->unk520;
    offset_x *= inverse;
    offset_z *= inverse;
    surface_position.x += offset_x * radius;
    surface_position.z += offset_z * radius;
    output->unk0 = surface_position;
}

struct Battle3C5C50Object4
{
    FieldVec4A unk00;
};

struct Battle3C5C50Object5
{
    FieldVec4A unk00;
};

/**
 * @brief Turn the flight direction toward the target, unless the target is down.
 * @param self Shot effect, which receives the direction.
 * @param turn_speed Greatest turn per frame, in radians.
 * @param position Position of the shot, or null for the effect's own.
 * @param direction Current direction, or null for the effect's own.
 */
void turn_shot_toward_target(BattleClass15EDC0* self, float turn_speed, Battle3C5C50Object4* position, Battle3C5C50Object5* direction)
{
    FieldVec4A target_position;
    FieldVec4A start;
    FieldVec4A new_direction;
    BattleActor* target = (BattleActor*)self->target;

    if (!battle_actor_is_down(target) && !is_out_of_battle((const BattleObjectB84*)target))
    {
        LibTransform* target_node = (LibTransform*)target->body_joint;

        if (!target_node->matrix_ready)
        {
            target_node->update_transform_matrix();
        }

        target_position.x = target_node->transform.m[0][3];
        target_position.y = target_node->transform.m[1][3];
        target_position.z = target_node->transform.m[2][3];
        target_position.w = 1.0f;

        if (position != 0)
        {
            start = position->unk00;
        }
        else
        {
            start = self->position;
        }

        if (direction != 0)
        {
            new_direction = direction->unk00;
        }
        else
        {
            new_direction = self->direction;
        }

        turn_direction_toward(&start, &target_position, (Battle3ADD30Object*)&new_direction, turn_speed * g_frame_ticks, 0);
        self->direction = new_direction;
    }
}

struct Battle3C5D60Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Set the flight direction from where the target is.
 *
 * The modes are: 1 away on the level, 2 toward it but rising or falling the other way, 3 straight at it, 4 away
 * and up, 5 away in a high arc, 6 random and up.
 *
 * @param self Shot effect, which receives the direction.
 * @param mode Mode, 1 to 6. Others mean straight away from the target.
 * @param position Position of the shot, or null for the effect's own.
 */
void set_shot_direction(BattleClass15EDC0* self, u32 mode, Battle3C5D60Object3* position)
{
    FieldVec4A start;
    FieldVec4A target_position;
    FieldVec4A direction;

    if (position != 0)
    {
        start = position->unk00;
    }
    else
    {
        start = self->position;
    }

    LibTransform* target_node = (LibTransform*)(((BattleActor*)self->target)->body_joint);

    if (!target_node->matrix_ready)
    {
        target_node->update_transform_matrix();
    }

    target_position.x = target_node->transform.m[0][3];
    target_position.y = target_node->transform.m[1][3];
    target_position.z = target_node->transform.m[2][3];
    target_position.w = 1.0f;
    vu0_subtract_xyz(&direction, &start, &target_position);

    switch (mode)
    {
    case 1:
        direction.y = 0.0f;
        break;
    case 2:
        direction.x = -direction.x;
        direction.z = -direction.z;
        break;
    case 3:
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
        break;
    case 4:
        if (!(direction.y <= 0.0f))
        {
            direction.y = -direction.y;
        }

        break;
    case 5:
        direction.y = 0.0f;
        func_004CF5E0(&direction);
        direction.y = -0.5f;
        break;
    case 6:
        float random_value = resident_random_fraction();
        float random_x = 2.0f * random_value;
        random_x = 1.0f - random_x;
        direction.x = random_x;
        direction.y = 0.0f;
        direction.z = 1.0f - 2.0f * resident_random_fraction();
        func_004CF5E0(&direction);
        direction.y = -1.25f;
        break;
    }

    func_004CF5E0(&direction);
    self->direction = direction;
}

class Battle3C5F40Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x18];
    s32* unk1c;
    s32 unk20;
    u8 unk24[0x4C];
    FieldVec4A unk70;
    FieldVec4A unk80;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    s32 unka0;
    u8 unka4[0xC];
    FieldVec4A unkb0;
    FieldVec4A unkc0;
    float unkd0;
    float unkd4;
    float unkd8;
    float unkdc;
    s32 unke0;
    u8 unke4[0xC];
    Battle3C5F40Object6* unkf0;
    float unkf4;
    float unkf8;
    s32 unkfc;
    u8 unk100[0x1];
    u8 unk101;
};

struct Battle3C5F40Object6
{
    u8 unk00[0xA3C];
    Battle3C5F40Object4* unka3c;
    Battle3C5F40Object2* unka40;
    u8 unka44[0xC];
    s32 unka50;
    u8 unka54[0x2];
    s8 unka56;
};

struct Battle3C5F40Object2
{
    FieldVec4A unk00;
    s32 unk10;
    u8 unk14;
    s8 unk15;
    u8 unk16[0xA];
};

struct Battle3C5F40Object3
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
};

struct Battle3C5F40Object4
{
    u8 unk00[0x40];
    float unk40;
    u32 unk44;
    u8 unk48[0x48];
    float unk90;
    u32 unk94;
    u8 unk98[8];
};

/**
 * @brief Find a part that is not in use.
 * @param model Model that owns the parts.
 * @return Its index, or -1 when all are in use.
 */
static inline s32 find_free_part(Battle3C5F40Object6* model)
{
    s32 i;
    Battle3C5F40Object2* part;
    s32 count;
    count = model->unka50;
    i = 0;
    part = model->unka40;

    while (i < count)
    {
        if (part->unk14 == 0)
        {
            return i;
        }

        i++;
        part++;
    }

    return -1;
}

/**
 * @brief Find an empty place in the sound list of an object.
 * @param self The object.
 * @return The place, or -1.
 */
static inline s32 find_free_sound(Battle3C5F40Object5* self)
{
    s32* sounds = self->unk1c;

    if (sounds != 0)
    {
        s32 count = self->unk20;

        for (s32 i = 0; i < count; i++)
        {
            if (sounds[i] < 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Start a ring of a wave with a sound at every interval, and release the emitter after the last ring.
 * @param self Wave ring emitter.
 */
void func_003C5F40(Battle3C5F40Object5* self)
{
    float interval;
    float time;
    Battle3C5F40Object6* model;
    s32 ring_index;
    s32 sound_index;
    Battle3C5F40Object2* ring;
    s32 sound;
    Battle3C5F40Object3* ring_settings;
    Battle3C5F40Object4* ring_colors;
    BattleStatus* status;
    status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    self->unkf8 += D_1B6688;
    interval = self->unkf4;
    time = self->unkf8;

    if (!(time < interval))
    {
        self->unkf8 = time - interval;
        model = self->unkf0;

        if (model != 0)
        {
            ring_index = find_free_part(model);

            if (ring_index >= 0)
            {
                ring = &model->unka40[ring_index];

                if (ring != 0)
                {
                    clear_vector((LibVector4*)&ring->unk00);
                    ring->unk00.w = 1.0f;
                    ring->unk10 = 0;
                    ring->unk14 = 0;
                    ring->unk15 = 1;
                }

                ring_settings = (Battle3C5F40Object3*)(s32)reset_wave_ring((Battle39FE80Object2*)model, ring_index);
                ring_settings->unk00 = self->unk70;
                ring_settings->unk10 = self->unk80;
                ring_settings->unk30 = self->unk90;
                ring_settings->unk34 = self->unk94;
                ring_settings->unk38 = self->unk98;
                ring_settings->unk3c = self->unk9c;
                ring_settings->unk44 = self->unka0;
                ring_settings->unk50 = self->unkb0;
                ring_settings->unk60 = self->unkc0;
                ring_settings->unk80 = self->unkd0;
                ring_settings->unk84 = self->unkd4;
                ring_settings->unk88 = self->unkd8;
                ring_settings->unk8c = self->unkdc;
                ring_settings->unk94 = self->unke0;
                model->unka40[ring_index].unk14 = 1;
                s32 first = ring_index * 2;
                ring_colors = (Battle3C5F40Object4*)((u8*)model->unka3c + first * 0x50);
                ring_colors->unk40 = (float)(ring_colors->unk44 >> 0x18);
                ring_colors->unk90 = (float)(ring_colors->unk94 >> 0x18);
            }

            sound_index = find_free_sound(self);

            if (sound_index >= 0)
            {
                sound = resident_sound_play_at(g_sound, 0x221, (ResidentSoundEmitter*)model, 0, 0, 0x7F, 0);

                if (self->unk1c != 0)
                {
                    self->unk1c[sound_index] = sound;
                }
            }
        }

        self->unkfc++;

        if (self->unkfc >= self->unk101)
        {
            model->unka56 = 1;
            self->unkf0 = 0;
            self->func_slot20();
        }
    }
}
