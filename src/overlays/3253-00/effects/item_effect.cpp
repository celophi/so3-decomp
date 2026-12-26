#include "overlays/3253-00/effects/item_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/might_discharge_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/character_classes_create.h"
#include "overlays/3454-00/battle_tail_line_grid.h"

class Battle3BFB60Object7;
class Battle3BFB60Object;
class Battle3C0670Object15;
class Battle3C0670Object7;
class Battle3C0ED0Object;
class Battle3C1200Object3;
class Battle3C1B60Object14;
class Battle3C2310Object7;
class Battle3C3010Object17;
class Battle3C3010Object6;
class Battle3C37C0Object;
class Battle3C3FC0Object11;
class Battle3C45D0Object2;
class BattleActor;
class LibTransform;
struct Battle3BFB60Object10;
struct Battle3BFB60Object6;
struct Battle3BFB60Object8;
struct Battle3BFB60Object9;
struct Battle3C0670Object2;
struct Battle3C0670Object9;
struct Battle3C1200Object4;
struct Battle3C1200Object5;
struct Battle3C1B60Object2;
struct Battle3C1B60Object9;
struct Battle3C2310Object8;
struct Battle3C2740Object13;
struct Battle3C3010Object2;
struct Battle3C3010Object8;
struct Battle3C3A10Object3;
struct Battle3C3FC0Object15;
struct Battle3C3FC0Object6;
struct Battle3C4E70Object2;
struct Battle3C5190Object4;
struct Battle3C58C0Object2;
struct Battle3C5BB0Object;
struct Battle3C5C50Object5;
struct Battle3C5F40Object2;
struct Battle3C5F40Object4;
struct Battle3C5F40Object6;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

extern FieldVec4A D_3E9410[];
extern FieldVec4A D_3E9420[];
extern FieldVec4A D_3E9430[];
extern FieldVec4A D_3E9440[];
extern FieldVec4A D_3E9450[];
extern FieldVec4A D_3E9460[];
extern u8 D_3EA798[];

void func_0043AF80(void* object0, void* object1, float value2);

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
    LibParticleEmitter* unk00;
    LibParticleEmitter* unk04;
    LibParticleEmitter* unk08;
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
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedBlastShots::update_added_blast_shot(BattleBlastShot* shot, u32 index)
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

    LibParticleEmitter* fading_emitter;
    bool emits_smoke = 0;

    switch (shot->unk34)
    {
    case 0:
        trail_mode = 1;
        drift_position = (shot->cell)->unk10;
        drift_direction = shot->unk10;
        turn_direction_toward(&drift_position, shot, &drift_direction, 0.08726646f * g_frame_ticks, 0);
        shot->unk10 = drift_direction;
        const void* operand775_1 = &drift_position;
        vu0_move_along_xyz(&drift_position, operand775_1, &drift_direction, 20.0f * g_frame_ticks);
        (shot->cell)->unk10 = drift_position;
        Battle3BFB60Object* drift_light = shot->light;

        if (drift_light != 0)
        {
            drift_light->func_slot20((s32)&drift_position);
        }

        float wait_time = shot->unk30 + g_frame_ticks;
        shot->unk30 = wait_time;

        if (!(wait_time < shot->unk2c))
        {
            s32 target_count = 0;
            u8 enemy_side = get_actor_side((BattleActor*)this->target);
            BattleCharacterManager* actor_list = g_battle->app->characters;
            s32 candidate_index = 0;

            while (candidate_index < 0xB)
            {
                void* candidate = (void*)(int)actor_list->actors[candidate_index];

                if (candidate != 0)
                {
                    if (enemy_side == (get_actor_side((BattleActor*)candidate) & 0xFF) &&
                        !((BattleActor*)candidate)->is_down() && !is_out_of_battle((const BattleObjectB84*)candidate))
                    {
                        targets[target_count] = candidate;
                        target_count++;
                    }
                }

                candidate_index++;
            }

            if (target_count >= 0)
            {
                shot->unk30 = 0.0f;
                shot->unk34++;
                shot->target = ((Battle3BFB60Object6*)targets[(s32)resident_random_below(target_count)]);
            }
        }

        break;
    case 1:
        trail_mode = 1;
        BattleState* battle = g_battle;
        shot_position = (shot->cell)->unk10;
        shot_direction = shot->unk10;
        u8 has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(&shot_position, get_actor_side((BattleActor*)this->target) & 0xFF, 100.0f);
        }

        if (!has_hit)
        {
            Battle3BFB60Object6* target = shot->target;

            if (!((BattleActor*)target)->is_down() && !is_out_of_battle((const BattleObjectB84*)target))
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
                turn_direction_toward(&shot_position, &target_position, &shot_direction, 0.1308997f * g_frame_ticks, 0);
                shot->unk10 = shot_direction;
            }

            const FieldVec4A* position = &shot_position;
            const FieldVec4A* direction = &shot_direction;
            vu0_move_along_xyz(&shot_position, position, direction, 35.0f * g_frame_ticks);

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

            (shot->cell)->unk10 = shot_position;
            Battle3BFB60Object* homing_light = shot->light;

            if (homing_light != 0)
            {
                homing_light->func_slot20((s32)&shot_position);
            }

            float homing_time = shot->unk30 + g_frame_ticks;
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
            Battle3BFB60Object* blast_light = shot->light;
            emits_smoke = 1;

            if (blast_light != 0)
            {
                blast_light->unk22c = 1.0f;
            }

            s32 sound_index = find_free_sound((Battle3BFB60Object8*)sounds, sound_count);

            if (sound_index >= 0)
            {
                s32 owner = (s32)sound_emitter;
                s32 sound = resident_sound_play_at(g_sound, 0x1A8, (LibTransform*)owner, 0, 0, 0x7F, 0x1F40);
                set_effect_sound((Battle3BFB60Object8*)sounds, sound_count, sound_index, sound);
            }
        }

        break;
    case 2:
        trail_mode = 2;
        emits_smoke = 1;
        blast_center = (shot->cell)->unk10;
        BattleState* blast_battle = g_battle;
        float* timer = hit_timers;
        u8 blast_side = get_actor_side((BattleActor*)this->target);
        s32 actor_index = 0;
        BattleCharacterManager* blast_actor_list = blast_battle->app->characters;

        while (actor_index < 0xB)
        {
            void* blast_actor = (void*)(int)blast_actor_list->actors[actor_index];

            if (blast_actor != 0 && blast_side == (get_actor_side((BattleActor*)blast_actor) & 0xFF) && *timer <= 0.0f &&
                !((BattleActor*)blast_actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)blast_actor) &&
                battle_point_near_actor((Battle3ACC50Object*)&blast_center, (BattleActor*)blast_actor, 200.0f) != 0)
            {
                get_near_side_of_actor(this, (Battle3C5BB0Object*)blast_actor, &hit_position, &blast_center);

                s32 hp_damage;
                s32 mp_damage;

                if (this->hp_damage > 0)
                {
                    hp_damage = this->hp_damage + (s32)resident_random_below(this->hp_damage >> 4);
                }
                else
                {
                    hp_damage = 0;
                }

                if (this->mp_damage > 0)
                {
                    mp_damage = this->mp_damage + (s32)resident_random_below(this->mp_damage >> 4);
                }
                else
                {
                    mp_damage = 0;
                }

                apply_effect_hit((BattleActor*)attacker, (BattleActor*)blast_actor, hp_damage, mp_damage, &blast_center, &hit_position, 2);
                *timer = hit_interval;
            }

            timer++;
            actor_index++;
        }

        float blast_time = shot->unk30 + g_frame_ticks;
        shot->unk30 = blast_time;

        if (!(blast_time < 8.0f))
        {
            shot->unk30 = 0.0f;
            shot->unk34++;
        }

        break;
    default:
        Battle3BFB60Object* fading_light = shot->light;
        trail_mode = 0;
        bool is_light_gone = 0;

        if (fading_light != 0)
        {
            float light_strength = fading_light->unk22c - 0.05f * g_frame_ticks;

            if (!(light_strength <= 0.0f))
            {
                fading_light->unk22c = light_strength;
            }
            else
            {
                fading_light->unk22c = 0.0f;
                fading_light->func_slot10();
                shot->light = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        Battle3BFB60Object9* fading_cell = shot->cell;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 6.4f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;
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
                    LibGridBase* grid = fading_emitter->source->reference;
                    clear_slot_used(grid->get_live_cells(), index);

                    shot->cell = 0;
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

    if (shot->cell != 0)
    {
        if ((trail_mode & 0xFF) != 0)
        {
            Battle3BFB60Object10* trail_emitters = (Battle3BFB60Object10*)this->emitters;
            LibParticleEmitter* trail_emitter;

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
                    trail_color = D_3E9450[0];
                    func_0043AF60(trail_emitter, &trail_color, 0.0f);
                    FieldVec4A* position = &(shot->cell)->unk10;
                    trail_emitter->emit_entries(1, (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
                else
                {
                    s32 blast_particle_count = 5.0f * g_frame_ticks;
                    blast_color = D_3E9460[0];
                    func_0043AF80(trail_emitter, &blast_color, 0.0f);
                    FieldVec4A* position = &(shot->cell)->unk10;
                    trail_emitter->emit_entries(blast_particle_count, (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }

        if (emits_smoke)
        {
            Battle3BFB60Object10* smoke_emitters = (Battle3BFB60Object10*)this->emitters;
            LibParticleEmitter* smoke_emitter;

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
                FieldVec4A* position = &(shot->cell)->unk10;
                smoke_emitter->emit_entries((s32)(7.5f * g_frame_ticks), (const LibVector4*)position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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
void BattleAddedBlastShots::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((Battle3C0550Object*)&pool)->func_slot0C();
            return;
        }

        bool all_finished = 1;

        for (s32 i = 0; i < 3; i++)
        {
            BattleBlastShot* shot = &shots[i];

            if (shot->unk35 != 0)
            {
                if (g_battle->status->phase >= 6 && shot->unk34 < 3)
                {
                    shot->unk34 = 100;
                }

                all_finished = 0;
                update_added_blast_shot((BattleBlastShot*)shot, i);
            }
        }

        if (all_finished && !((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            ((Battle3C0550Object*)&pool)->func_slot0C();
        }
    }
}

struct Battle3C0670Object11
{
    u8 unk00[0x5C];
    Battle3C0670Object15* unk58;
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x4C];
    Battle3C0670Object2* unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3C0670Object9* unk184;
    s32 unk188;
    u8 unk18c[0x4];
    float unk190;
    u8 unk194[0x3A];
    s8 unk1da;
    u8 unk1db[0x55];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[0x10];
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
    LibParticleEmitter* unk00;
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
        func_002C5FA0(this);
    }

    ~Battle3C0670Object7LayoutInit();
};
struct Battle3C0670Object7LayoutMade : Battle3C0670Object7LayoutInit
{
    Battle3C0670Object7LayoutMade()
    {
        unk00 = (s32)D_17F4E0;
        fill_vector((BattleVector4View*)&unk220, 1.0f);
        func_001FCD80((RecordF5C*)unk230);
        func_001FCD80((RecordF5C*)unk240);
        func_001FCD80((RecordF5C*)unk250);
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
        ((LibTransformOwner*)this)->set_type_id(3);
        set_identity_quaternion((BattleQuaternionView*)unk250);
    }
};

/**
 * @brief Start three shots that fly off in a ring from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_blast_shots(Battle3C0670Object11* self, BattleAddedAttackSettings* params)
{
    Battle3C0670Object13 resources;
    FieldVec4A origin;
    FieldVec4A unused_direction;
    Battle3C0670Object14 sine_cosine;
    FieldVec4A direction;
    FieldVec4A shot_position;
    FieldVec4A drift_goal;
    self->unk174 = params->target;
    self->unk178 = params->attacker;
    self->unk234 = params->hp_damage;
    self->unk238 = params->mp_damage;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x3A), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    s32 slot = g_battle->app->effects->add(self, 1, 2);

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
    LibParticleEmitter* emitter;
    Battle3C0670Object7* light;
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
        LibGridBase* grid = emitter->source->reference;
        Battle3C0670Object6* shot = (Battle3C0670Object6*)self->unk240;

        for (s32 shot_index = 0; shot_index < 3; shot_index++)
        {
            lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
            clear_vector((LibVector4*)&direction);
            direction.y = -0.4f;
            direction.x = sine_cosine.unk08;
            direction.z = sine_cosine.unk0c;
            lib_normalize_vector3((float*)&direction);
            shot->unk10 = direction;
            vu0_begin_move_along_xyz(params->position, &direction, 20.0f);
            angle += step;
            vu0_end_move_along_xyz(&shot_position);
            drift_goal = shot_position;
            drift_goal.x += 500.0f - 1000.0f * battle_random_fraction();
            drift_goal.y -= 250.0f + 300.0f * battle_random_fraction();
            drift_goal.z += 500.0f - 1000.0f * battle_random_fraction();
            shot->unk00 = drift_goal;
            emitter->emit_entries(1, (const LibVector4*)&shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            shot->unk24 = (s32)grid->func_slot1c(shot_index);
            shot->unk35 = 1;
            shot->unk2c = 20.0f + 10.0f * shot_index;
            shot->unk30 = 0;
            shot->unk34 = 0;
            light = (Battle3C0670Object7*)new (2500, D_3EA700) Battle3C0670Object7LayoutMade;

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

            if (light == 0)
            {
                battle_show_debug_text(new (2518, D_3EA700) BattleDebugText, D_3EA720);
            }

            shot++;
        }

        self->unk184 = (Battle3C0670Object9*)operator new[](0x10, 299, D_3EA490);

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
            s32 sound = play_emitter_sound((LibTransform*)self->unk58, 0x1A9, 0x7F, 0);
            set_effect_sound(self->unk184, self->unk188, sound_index, sound);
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
    u8 unkec[0x164];
    Battle3C0ED0Object3 unk260[1];
};

class Battle3C0ED0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/** @brief Free the lights of the shots. */
BattleAddedBlastShots::~BattleAddedBlastShots()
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

/** @brief Create the effect without shots. */
BattleAddedBlastShots::BattleAddedBlastShots()
{
    for (s32 i = 0; i < 3; i++)
    {
        shots[i].light = 0;
        shots[i].cell = 0;
        shots[i].unk35 = 0;
    }
}

/**
 * @brief Hit every enemy inside an upright cylinder.
 *
 * An actor can be hit again only after a pause.
 *
 * @param center Center of the cylinder.
 * @param radius Radius.
 * @param height Height.
 * TODO: My guess is that the last two numbers of the test are the radius and the height.
 */
void BattleAddedScatterShots::hit_actors_in_cylinder(void* center, float radius, float height)
{
    Battle3BFB60Object17 hit_position;
    Battle3BE7E0Object3* hit_timer = (Battle3BE7E0Object3*)&hit_timers;
    s32 target_side = get_actor_side((BattleActor*)target) & 0xFF;
    BattleCharacterManager* actor_list = g_battle->app->characters;
    s32 index = 0;

    do
    {
        s32 hp_damage;
        void* actor = actor_list->actors[0];

        if (actor != 0 && target_side == (get_actor_side((BattleActor*)actor) & 0xFF) && hit_timer->unk00 <= 0.0f &&
            !((BattleActor*)actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)actor) &&
            is_actor_in_cylinder((FieldVec4A*)center, (BattleActor*)actor, radius, height) != 0)
        {
            get_near_side_of_actor(this, (Battle3C5BB0Object*)actor, &hit_position, (FieldVec4A*)center);

            if (this->hp_damage > 0)
            {
                hp_damage = this->hp_damage + resident_random_below(this->hp_damage >> 4);
            }
            else
            {
                hp_damage = 0;
            }

            s32 mp_damage = this->mp_damage > 0 ? this->mp_damage + resident_random_below(this->mp_damage >> 4) : 0;
            apply_effect_hit((BattleActor*)attacker, (BattleActor*)actor, hp_damage, mp_damage, (FieldVec4A*)center, &hit_position, 8);
            hit_timer->unk00 = hit_interval;
        }

        index++;
        hit_timer++;
        actor_list = (BattleCharacterManager*)((u8*)actor_list + 4);
    } while (index < 0xB);
}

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
    LibParticleEmitter* unk00;
    LibParticleEmitter* unk04;
    LibParticleEmitter* unk08;
};

/**
 * @brief Stop the effect and the sounds of an object and free its sound list.
 * @param self The object.
 */
static inline void stop_effects(BattleAddedScatterShots* self)
{
    self->release_sequencer(0);

    if (self->sounds != 0)
    {
        for (s32 i = 0; i < self->sound_count; i++)
        {
            if (self->sounds[i] >= 0)
            {
                resident_sound_stop(g_sound, self->sounds[i], self->sound_fade_time);
                self->sounds[i] = -1;
            }
        }

        operator delete[](self->sounds);
        self->sounds = 0;
    }
}

/**
 * @brief Start a sound at the object if its list has room.
 * @param self The object.
 * @param sound Sound number.
 * @param delay Delay.
 */
static inline void start_sound(BattleAddedScatterShots* self, s32 sound, s32 delay)
{
    s32 index = find_free_sound(self->sounds, self->sound_count);

    if (index >= 0)
    {
        s32 handle = resident_sound_play_at(g_sound, sound, self->sound_emitter, 0, 0, 0x7F, delay);
        set_effect_sound(self->sounds, self->sound_count, index, handle);
    }
}

/**
 * @brief Get the first part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline LibParticleEmitter* get_target(BattleAddedScatterShots* self)
{
    return (Battle3C1200Object5*)self->emitters != 0 ? ((Battle3C1200Object5*)self->emitters)->unk00 : 0;
}

/**
 * @brief Get the second part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline LibParticleEmitter* get_trail(BattleAddedScatterShots* self)
{
    return (Battle3C1200Object5*)self->emitters != 0 ? ((Battle3C1200Object5*)self->emitters)->unk04 : 0;
}

/**
 * @brief Get the third part of an object.
 * @param self The object.
 * @return The part, or null.
 */
static inline LibParticleEmitter* get_smoke(BattleAddedScatterShots* self)
{
    return (Battle3C1200Object5*)self->emitters != 0 ? ((Battle3C1200Object5*)self->emitters)->unk08 : 0;
}

/**
 * @brief Fade a model out and destroy it at the end.
 * @param self Object that owns the model.
 * @param index Number of the model; only 0 has one.
 * @return Whether it is gone.
 */
static inline bool fade_model(BattleAddedScatterShots* self, u32 index)
{
    bool finished = 1;

    if (index == 0)
    {
        Battle3C1200Object3* model = (Battle3C1200Object3*)self->light;

        if (model != 0)
        {
            float alpha = model->unk22c - 0.025f * g_frame_ticks;

            if (!(alpha <= 0.0f))
            {
                model->unk22c = alpha;
                finished = 0;
            }
            else
            {
                model->unk22c = 0.0f;
                model->func_slot10();
                self->light = 0;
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
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedScatterShots::update_added_scatter_shot(BattleScatterShot* shot, u32 index)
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
            stop_effects(this);
        }
    }

    bool emits_trail = 1;
    bool emits_smoke = 0;

    switch (shot->unk34)
    {
    case 0:
        float flight_time = shot->unk24 + g_frame_ticks;
        shot->unk24 = flight_time;
        float fall = 0.016666668f * flight_time;
        shot_position = shot->unk00;

        if (!(flight_time < 15.0f))
        {
            hit_actors_in_cylinder(&shot_position, 40.0f, 40.0f);
        }

        velocity = shot->unk10;
        shot_position.x += velocity.x * g_frame_ticks;
        shot_position.y += velocity.y + 25.0f * fall;
        shot_position.z += velocity.z * g_frame_ticks;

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
                    start_sound(this, 0x1B4, 0x9C4);
                }
            }
        }

        shot->unk00 = shot_position;
        (shot->cell)->unk10 = shot_position;

        if (index == 0)
        {
            Battle3C1200Object3* light = (Battle3C1200Object3*)this->light;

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
        Battle3C1200Object4* landing_cell = shot->cell;

        if (landing_cell != 0)
        {
            landing_color = landing_cell->unk20;
            float landing_opacity = landing_color.w;
            landing_opacity -= 8.533334f * g_frame_ticks;

            if (landing_opacity <= 0.0f)
            {
                shot->unk34++;
                landing_opacity = 0.0f;
                LibParticleEmitter* landing_emitter = get_target(this);

                if (landing_emitter != 0)
                {
                    LibGridBase* landing_grid = landing_emitter->source->reference;
                    clear_slot_used(landing_grid->get_live_cells(), index);

                    shot->cell = 0;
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
        hit_actors_in_cylinder(&fire_position, 160.0f, 40.0f);
        float burn_time = shot->unk24 + g_frame_ticks;
        shot->unk24 = burn_time;

        if (!(burn_time < 60.0f))
        {
            shot->unk24 = 0.0f;
            shot->unk34++;

            if (index == 0)
            {
                stop_effects(this);
            }
        }

        break;
    default:
        emits_trail = 0;
        bool is_light_gone = fade_model(this, index);
        Battle3C1200Object4* fading_cell = shot->cell;
        is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 4.266667f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                opacity = 0.0f;
                is_cell_gone = 1;
                LibParticleEmitter* fading_emitter = get_target(this);

                if (fading_emitter != 0)
                {
                    LibGridBase* fading_grid = fading_emitter->source->reference;
                    clear_slot_used(fading_grid->get_live_cells(), index);

                    shot->cell = 0;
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
        LibParticleEmitter* trail_emitter = get_trail(this);

        if (trail_emitter != 0)
        {
            shot->unk28 -= g_frame_ticks;

            if (shot->unk28 <= 0.0f)
            {
                shot->unk28 += shot->unk2c;

                if (shot->unk35 == 0)
                {
                    flight_emitter_size = D_3E9430[0];
                    func_0043AF60(trail_emitter, &flight_emitter_size, 0.0f);
                }
                else
                {
                    fire_emitter_size = D_3E9440[0];
                    func_0043AEE0(trail_emitter, &fire_emitter_size, 0.0f);
                }

                trail_emitter->emit_entries(1, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    }

    if (emits_smoke)
    {
        LibParticleEmitter* smoke_emitter = get_smoke(this);

        if (smoke_emitter != 0)
        {
            shot->unk30 -= g_frame_ticks;

            if (shot->unk30 <= 0.0f)
            {
                shot->unk30 += 5.0f;
                smoke_emitter->emit_entries(1, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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
    u8 unk00[0x518];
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

/** @brief Update the shots, and end the effect once all of them and their particles are gone. */
void BattleAddedScatterShots::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((Battle3C1A40Object*)&pool)->func_slot0C();
            return;
        }

        bool all_finished = 1;

        for (s32 i = 0; i < 5; i++)
        {
            BattleScatterShot* shot = &shots[i];

            if (shot->unk36 != 0)
            {
                if (g_battle->status->phase >= 6 && shot->unk34 <= 2)
                {
                    shot->unk34 = 100;
                }

                all_finished = 0;
                update_added_scatter_shot((BattleScatterShot*)shot, i);
            }
        }

        if (all_finished && !((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            ((Battle3C1A40Object*)&pool)->func_slot0C();
        }
    }
}

struct Battle3C1B60Object11
{
    u8 unk00[0x5C];
    Battle3C1B60Object14* unk58;
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x24];
    Battle3C1B60Object2* unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3C1B60Object9* unk184;
    s32 unk188;
    u8 unk18c[0x4];
    float unk190;
    u8 unk194[0x3A];
    s8 unk1da;
    u8 unk1db[0x55];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[320];
    LibLight* unk380;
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
    LibParticleEmitter* unk00;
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
s32 start_added_scatter_shots(Battle3C1B60Object11* self, BattleAddedAttackSettings* params)
{
    Battle3C1B60Object13 resources;
    FieldVec4A origin;
    FieldVec4A start_position;
    FieldVec4A velocity;
    LibLight* light;
    float set_falloff;
    self->unk174 = params->target;
    self->unk178 = params->attacker;
    self->unk234 = params->hp_damage;
    self->unk238 = params->mp_damage;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (!(load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x39), 0, 0) & 0xFF))
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    s32 slot = g_battle->app->effects->add(self, 1, 2);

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
    LibParticleEmitter* emitter = 0;

    if (emitters != 0)
    {
        emitter = emitters->unk00;
    }

    if (emitter != 0)
    {
        LibGridBase* grid = emitter->source->reference;
        Battle3C1B60Object6* shots = (Battle3C1B60Object6*)self->unk240;
        s32 shot_index = 0;
        start_position = *params->position;

        do
        {
            ((BattleAddedAttackShot*)self)->set_shot_direction(6, &start_position);
            velocity = self->unkf0;
            velocity.x *= 2.0f + 12.0f * resident_random_fraction();
            velocity.y = -14.0f + 8.0f * resident_random_fraction();
            velocity.z *= 2.0f + 12.0f * resident_random_fraction();
            shots->unk00[shot_index].unk10 = velocity;
            emitter->emit_entries(1, (const LibVector4*)&start_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            shots->unk00[shot_index].unk00 = start_position;
            shots->unk00[shot_index].unk20 = (s32)grid->func_slot1c(shot_index);
            shots->unk00[shot_index].unk24 = 0;
            shots->unk00[shot_index].unk28 = 0;
            shots->unk00[shot_index].unk2c = 3.0f;
            shots->unk00[shot_index].unk30 = 0;
            shots->unk00[shot_index].unk34 = 0;
            shots->unk00[shot_index].unk35 = 0;
            shots->unk00[shot_index].unk36 = 1;
            shot_index++;
        } while (shot_index < 5);

        light = (LibLight*)new (2035, D_3EA700) LibLight;

        if (light != 0)
        {
            light->set_translation_vector((const LibVector4*)&start_position);
            light->kind = 5;
            light->set_falloff(2);

            light->color.x = 0.65f;
            light->color.y = 1.0f;
            light->color.z = 0.3f;
            light->color.w = 0.75f;
            light->set_range(200.0f);

            light->mask = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->has_cutoff = 1;
            light->set_cutoff_distance(500.0f);

            g_light_list->append_node(light, -1);
        }

        self->unk380 = light;

        if (light == 0)
        {
            battle_show_debug_text(new (2053, D_3EA700) BattleDebugText, D_3EA740);
        }

        self->unk184 = (Battle3C1B60Object9*)operator new[](8, 299, D_3EA490);

        if (self->unk184 != 0)
        {
            self->unk184->unk00[0] = -1;
            self->unk184->unk00[1] = -1;
            self->unk188 = 2;
        }

        s32 sound_index = find_free_sound(self->unk184, self->unk188);

        if (sound_index >= 0)
        {
            s32 sound = resident_sound_play_at(g_sound, 0x1CD, (LibTransform*)self->unk58, 0, 0, 0x7F, 0x9C4);
            set_effect_sound(self->unk184, self->unk188, sound_index, sound);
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

/** @brief Free the light of the shots. */
BattleAddedScatterShots::~BattleAddedScatterShots()
{
    Battle3C21B0Object* light = this->light;

    if (light != 0)
    {
        light->func_slot10();
        this->light = 0;
    }
}

/** @brief Create the effect without shots. */
BattleAddedScatterShots::BattleAddedScatterShots()
{
    for (s32 i = 0; i < 5; i++)
    {
        shots[i].cell = 0;
        shots[i].unk36 = 0;
    }

    light = 0;
}

struct Battle3C2310Object8
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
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
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedRingShots::update_counter_ring_shot(BattleRingShot* shot, u32 index)
{
    FieldVec4A shot_position;
    FieldVec4A fading_color;
    s32 hp_damage;
    s32 mp_damage;
    LibParticleEmitter* emitter;
    LibParticleEmitter* fading_emitter;

    switch (shot->unk24)
    {
    case 0:
        s32 has_hit;
        Battle3C2310Object8* cell = (Battle3C2310Object8*)shot->trail;
        BattleState* battle = g_battle;
        shot_position = cell->unk10;
        has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(&shot_position, get_actor_side((BattleActor*)target) & 0xFF, 35.0f) & 0xFF;
        }

        if (has_hit != 0)
        {
            s32 base_hp_damage = this->hp_damage;

            if (base_hp_damage > 0)
            {
                hp_damage = this->hp_damage + (s32)resident_random_below(base_hp_damage >> 4);
            }
            else
            {
                hp_damage = 0;
            }

            s32 base_mp_damage = this->mp_damage;

            if (base_mp_damage > 0)
            {
                mp_damage = this->mp_damage + (s32)resident_random_below(base_mp_damage >> 4);
            }
            else
            {
                mp_damage = 0;
            }

            apply_effect_hit((BattleActor*)attacker, hit_actor, hp_damage, mp_damage, &shot_position, unk220, 0);
            resident_sound_play_at(g_sound, 0x153, (LibTransform*)(s32)(hit_actor)->sound_emitter, 0, 0, 0x7F, 0);
            shot->unk18 = 0.0f;
            shot->unk24++;
            Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;

            if (emitters == 0)
            {
                emitter = 0;
            }
            else
            {
                emitter = (LibParticleEmitter*)emitters->unk00;
            }

            if (emitter != 0)
            {
                LibGridBase* grid = emitter->source->reference;
                clear_slot_used(grid->get_live_cells(), index);

                shot->trail = 0;
            }

            s32 tail_index = shot->grid_index;

            if (tail_index >= 0)
            {
                g_battle->app->tail_lines->get_lines()->cells[tail_index].fade_out();

                shot->grid_index = -1;
            }
        }
        else
        {
            float flight_time = shot->unk18 + g_frame_ticks;
            shot->unk18 = flight_time;

            if (!(flight_time < 25.0f))
            {
                shot->unk18 = 0.0f;
                shot->unk24++;
            }
        }

        break;
    default:
        Battle3C2310Object7* light = (Battle3C2310Object7*)shot->cell;
        bool is_light_gone = 0;

        if (light != 0)
        {
            float light_strength = light->unk22c - 0.05f * g_frame_ticks;

            if (!(light_strength <= 0.0f))
            {
                light->unk22c = light_strength;
            }
            else
            {
                light->unk22c = 0.0f;
                light->func_slot10((s32)shot, index);
                shot->cell = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        Battle3C2310Object8* fading_cell = (Battle3C2310Object8*)shot->trail;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 8.533334f * g_frame_ticks;
            float new_opacity = opacity;

            if (new_opacity <= 0.0f)
            {
                Battle3BFB60Object10* fading_emitters = (Battle3BFB60Object10*)this->emitters;
                new_opacity = 0.0f;
                is_cell_gone = 1;

                if (fading_emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = (LibParticleEmitter*)fading_emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    LibGridBase* fading_grid = fading_emitter->source->reference;
                    clear_slot_used(fading_grid->get_live_cells(), index);

                    shot->trail = 0;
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

    Battle3C2310Object8* moving_cell = (Battle3C2310Object8*)shot->trail;

    if (moving_cell != 0)
    {
        vu0_begin_move_along_xyz(&moving_cell->unk10, shot, 24.0f * g_frame_ticks);
        vu0_end_move_along_xyz(&((Battle3C2310Object8*)shot->trail)->unk10);
    }
}

struct Battle3C2740Object13
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
};

/**
 * @brief Update one shot of the ring.
 *
 * It flies outward, waits, turns to the target with a tail line behind it and homes in until it hits something.
 *
 * @param shot The shot.
 * @param index Index of the shot.
 */
void BattleAddedRingShots::update_added_ring_shot(BattleRingShot* shot, u32 index)
{
    FieldVec4A shot_position;
    FieldVec4A fading_color;
    LibParticleEmitter* emitter;
    LibParticleEmitter* hit_emitter;
    LibParticleEmitter* fading_emitter;
    u8 state = shot->unk24;

    switch (state)
    {
    case 0:
        Battle3C2740Object13* cell = (Battle3C2740Object13*)shot->trail;
        float step = 12.0f * g_frame_ticks;
        vu0_begin_move_along_xyz(&cell->unk10, shot, step);
        vu0_end_move_along_xyz(&((Battle3C2740Object13*)shot->trail)->unk10);
        shot->unk18 += g_frame_ticks;

        if (!(shot->unk18 < 36.0f))
        {
            shot->unk18 = 0.0f;
            shot->unk1c = 8.0f + 6.0f * battle_random_fraction();
            shot->unk24++;
        }

        break;
    case 1:
        float wait_time = shot->unk18 + g_frame_ticks;
        shot->unk18 = wait_time;

        if (!(wait_time < shot->unk1c))
        {
            shot->unk18 = 0.0f;
            shot->unk24++;
            set_shot_direction(3, (FieldVec4A*)&((Battle3C2740Object13*)shot->trail)->unk10);
            shot->unk00 = direction;
            BattleCellTailSource* tail_source = new (1618, D_3EA700) BattleCellTailSource;

            if (tail_source != 0)
            {
                tail_source->cell = (LibCommonGridCell*)shot->trail;
                Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;

                if (emitters == 0)
                {
                    emitter = 0;
                }
                else
                {
                    emitter = (LibParticleEmitter*)emitters->unk00;
                }

                if (emitter != 0)
                {
                    tail_source->model = (LibImageModel*)emitter->source;
                }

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
                shot->grid_index = g_battle->app->tail_lines->get_model()->add_line(tail_source);
                return;
            }
        }

        break;
    case 2:
        BattleState* battle = g_battle;
        bool has_ended = 0;
        shot_position = ((Battle3C2740Object13*)shot->trail)->unk10;
        u8 has_hit = 0;

        if (battle->status->phase <= 4)
        {
            has_hit = find_shot_hit(&shot_position, get_actor_side((BattleActor*)target) & 0xFF, 20.0f);

            if (has_hit)
            {
                s32 hp_damage;

                if (this->hp_damage > 0)
                {
                    hp_damage = this->hp_damage + (s32)resident_random_below(this->hp_damage >> 4);
                }
                else
                {
                    hp_damage = 0;
                }

                s32 mp_damage;

                if (this->mp_damage > 0)
                {
                    mp_damage = this->mp_damage + (s32)resident_random_below(this->mp_damage >> 4);
                }
                else
                {
                    mp_damage = 0;
                }

                apply_effect_hit((BattleActor*)((s32)attacker), (BattleActor*)((s32)hit_actor), hp_damage, mp_damage, &shot_position, unk220, 0);
                resident_sound_play_at(g_sound, 0x153, (LibTransform*)(s32)(hit_actor)->sound_emitter, 0, 0, 0x7F, 0);
                has_ended = 1;
            }

            float homing_time = shot->unk18 + g_frame_ticks;
            shot->unk18 = homing_time;

            if (!(homing_time < 45.0f))
            {
                has_ended = 1;
            }
        }

        if (!has_ended)
        {
            ::turn_shot_toward_target(this, 0.05235988f, (FieldVec4A*)&shot_position, (Battle3C5C50Object5*)shot);
            shot->unk00 = direction;
            const void* operand4172_1 = &shot_position;
            vu0_move_along_xyz(&shot_position, operand4172_1, shot, 50.0f * g_frame_ticks);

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

            ((Battle3C2740Object13*)shot->trail)->unk10 = shot_position;
            LibLight* homing_light = (LibLight*)shot->cell;

            if (homing_light != 0)
            {
                homing_light->set_translation_vector((const LibVector4*)((s32)&shot_position));
            }
        }

        if (has_ended)
        {
            shot->unk18 = 0.0f;
            shot->unk24++;

            if (has_hit)
            {
                Battle3BFB60Object10* hit_emitters = (Battle3BFB60Object10*)this->emitters;

                if (hit_emitters == 0)
                {
                    hit_emitter = 0;
                }
                else
                {
                    hit_emitter = (LibParticleEmitter*)hit_emitters->unk00;
                }

                if (hit_emitter != 0)
                {
                    LibGridBase* hit_grid = hit_emitter->source->reference;
                    clear_slot_used(hit_grid->get_live_cells(), index);

                    shot->trail = 0;
                }
            }

            s32 tail_index = shot->grid_index;

            if (tail_index >= 0)
            {
                g_battle->app->tail_lines->get_lines()->cells[tail_index].fade_out();
                shot->grid_index = -1;
                return;
            }
        }

        break;
    default:
        LibLight* light = (LibLight*)shot->cell;
        bool is_light_gone = 0;

        if (light != 0)
        {
            float light_strength = light->color.w - 0.025f * g_frame_ticks;

            if (!(light_strength <= 0.0f))
            {
                light->color.w = light_strength;
            }
            else
            {
                light->color.w = 0.0f;
                light->destroy();
                shot->cell = 0;
                is_light_gone = 1;
            }
        }
        else
        {
            is_light_gone = 1;
        }

        Battle3C2740Object13* fading_cell = (Battle3C2740Object13*)shot->trail;
        bool is_cell_gone = 0;

        if (fading_cell != 0)
        {
            fading_color = fading_cell->unk20;
            float opacity = fading_color.w;
            opacity -= 4.266667f * g_frame_ticks;

            if (opacity <= 0.0f)
            {
                Battle3BFB60Object10* fading_emitters = (Battle3BFB60Object10*)this->emitters;
                opacity = 0.0f;
                is_cell_gone = 1;

                if (fading_emitters == 0)
                {
                    fading_emitter = 0;
                }
                else
                {
                    fading_emitter = (LibParticleEmitter*)fading_emitters->unk00;
                }

                if (fading_emitter != 0)
                {
                    LibGridBase* fading_grid = fading_emitter->source->reference;
                    clear_slot_used(fading_grid->get_live_cells(), index);

                    shot->trail = 0;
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

/** @brief Update the shots, and end the effect once all of them are gone. */
void BattleAddedRingShots::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();

        if (is_finished != 0)
        {
            ((Battle3C2E70Object*)&pool)->func_slot0C();
            return;
        }

        bool all_finished = 1;
        s32 shot_count = this->shot_count;
        u16 is_counter = this->is_counter;
        is_counter &= 0xFF;

        for (s32 i = 0; i < shot_count; i++)
        {
            BattleRingShot* shot = &shots[i];

            if (shot->unk25 != 0)
            {
                all_finished = 0;

                if (g_battle->status->phase >= 6 && shot->unk24 <= 2)
                {
                    shot->unk24 = 100;
                    s32 tail_index = shot->grid_index;

                    if (tail_index >= 0)
                    {
                        ((BattleTailLineGrid*)g_battle->app->tail_lines->grid)->cells[tail_index].fade_out();
                        shot->grid_index = -1;
                    }
                }

                if (is_counter == 0)
                {
                    update_added_ring_shot((BattleRingShot*)shot, i);
                }
                else
                {
                    update_counter_ring_shot((BattleRingShot*)shot, i);
                }
            }
        }

        if (all_finished)
        {
            ((Battle3C2E70Object*)&pool)->func_slot0C();
        }
    }
}

struct Battle3C3010Object10
{
    u8 unk00[0x5C];
    Battle3C3010Object17* unk58;
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x4C];
    Battle3C3010Object2* unk124;
    u8 unk128[0x4C];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3C3010Object8* unk184;
    s32 unk188;
    u8 unk18c[0x98];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[384];
    s32 unk3c0;
    s8 unk3c4;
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
    LibParticleEmitter* unk00;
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
struct Battle3C3010Object16
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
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
struct Battle3C3010Object6LayoutInit2 : Battle3C3010Object6Layout
{
    Battle3C3010Object6LayoutInit2()
    {
        func_002C5FA0(this);
    }

    ~Battle3C3010Object6LayoutInit2();
};
struct Battle3C3010Object6LayoutMade2 : Battle3C3010Object6LayoutInit2
{
    Battle3C3010Object6LayoutMade2()
    {
        unk00 = (s32)D_17F4E0;
        fill_vector((BattleVector4View*)&unk220, 1.0f);
        func_001FCD80((RecordF5C*)unk230);
        func_001FCD80((RecordF5C*)unk240);
        func_001FCD80((RecordF5C*)unk250);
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
        ((LibTransformOwner*)this)->set_type_id(3);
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
s32 start_added_ring_shots(Battle3C3010Object10* self, BattleAddedAttackSettings* params, s32 shot_count, u8 is_counter)
{
    Battle3C3010Object15 resources;
    FieldVec4A origin;
    FieldVec4A unused_direction;
    Battle3C3010Object16 sine_cosine;
    FieldVec4A direction;
    FieldVec4A shot_position;
    self->unk3c0 = shot_count;
    self->unk3c4 = is_counter;
    self->unk174 = params->target;
    self->unk178 = params->attacker;
    self->unk234 = params->hp_damage;
    self->unk238 = params->mp_damage;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x38), 0, 0) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk58->func_slot20(&origin);
    s32 slot = g_battle->app->effects->add(self, 1, 2);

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
    LibParticleEmitter* emitter;
    Battle3C3010Object6* light;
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
        LibGridBase* grid = emitter->source->reference;
        Battle3C3010Object21* shot = (Battle3C3010Object21*)self->unk240;

        for (s32 shot_index = 0; shot_index < shot_count; shot_index++)
        {
            lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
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
                distance = 10.0f + self->unk178->radius;
            }

            lib_normalize_vector3((float*)&direction);
            shot->unk00 = direction;
            vu0_begin_move_along_xyz(params->position, &direction, distance);
            angle += step;
            vu0_end_move_along_xyz(&shot_position);
            emitter->emit_entries(1, (const LibVector4*)&shot_position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            shot->unk14 = (s32)grid->func_slot1c(shot_index);

            shot->unk25 = 1;
            shot->unk18 = 0;
            shot->unk24 = 0;

            if (is_counter == 1)
            {
                BattleCellTailSource* tail_source = new (1466, D_3EA700) BattleCellTailSource;

                if (tail_source != 0)
                {
                    tail_source->cell = (LibCommonGridCell*)shot->unk14;
                    LibParticleEmitter* tail_emitter;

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
                        tail_source->model = (LibImageModel*)tail_emitter->source;
                    }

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
                    shot->unk20 = g_battle->app->tail_lines->get_model()->add_line(tail_source);
                }
            }

            light = (Battle3C3010Object6*)new (1485, D_3EA700) Battle3C3010Object6LayoutMade2;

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

            if (light == 0)
            {
                battle_show_debug_text(new (1503, D_3EA700) BattleDebugText, D_3EA760);
            }

            shot++;
        }

        self->unk184 = (Battle3C3010Object8*)operator new[](4, 299, D_3EA490);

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
            s32 sound = play_emitter_sound((LibTransform*)self->unk58, 0x1D3, 0x7F, 0);
            set_effect_sound(self->unk184, self->unk188, sound_index, sound);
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
    u8 unkec[0x154];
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

/** @brief Free the lights of the shots and let their tail lines fade. */
BattleAddedRingShots::~BattleAddedRingShots()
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
            ((BattleTailLineGrid*)g_battle->app->tail_lines->grid)->cells[tail_index].fade_out();
            self->unk250[i].unk10 = -1;
        }
    }
}

/** @brief Create the effect without shots. */
BattleAddedRingShots::BattleAddedRingShots()
{
    for (s32 i = 0; i < 8; i++)
    {
        shots[i].cell = 0;
        shots[i].trail = 0;
        shots[i].grid_index = -1;
        shots[i].unk25 = 0;
    }
}

struct Battle3C3A10Object3
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Update the homing shots, and end the effect once all of them and their particles are gone.
 *
 * A shot turns to the target faster and faster until it hits an actor or the ground.
 *
 */
void BattleAddedHomingShots::update()
{
    BattleAddedHomingShots* self = (BattleAddedHomingShots*)this;
    FieldVec4A shot_position;
    FieldVec4A flight_emitter_size;
    FieldVec4A hit_emitter_size;
    FieldVec4A new_position;
    LibParticleEmitter* emitter;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        ((BattleModelEffect*)self)->BattleModelEffect::update();

        if (self->is_finished != 0)
        {
            ((BattleModelSettings*)&self->pool)->release();
            return;
        }

        s32 can_hit = g_battle->status->phase < 5;
        u8 target_side = get_actor_side((BattleActor*)self->target);
        emitter = (Battle3C3A10Object3*)self->emitters == 0 ? 0 : ((Battle3C3A10Object3*)self->emitters)->unk00;

        s32 shot_count = self->shot_count;
        bool all_finished = 1;
        s32 index = 0;

        for (; index < shot_count; index++)
        {
            BattleHomingShot* shot = &self->shots[index];

            if (shot->unk36 != 0)
            {
                all_finished = 0;
                bool can_turn = 1;

                switch (shot->unk34)
                {
                case 0:
                    can_turn = 0;
                    float wait_time = shot->unk30 + g_frame_ticks;
                    shot->unk30 = wait_time;

                    if (!(wait_time < 16.0f))
                    {
                        shot->unk30 = 0.0f;
                        shot->unk34++;
                    }

                    break;
                case 1:
                    shot_position = shot->unk0;

                    if (can_hit != 0)
                    {
                        if (((BattleAddedAttackShot*)self)->find_shot_hit(&shot_position, target_side, (float)25.0f) != 0)
                        {
                            s32 hp_damage;
                            s32 mp_damage;

                            if (self->hp_damage > 0)
                            {
                                hp_damage = self->hp_damage + (s32)resident_random_below(self->hp_damage >> 4);
                            }
                            else
                            {
                                hp_damage = 0;
                            }

                            if (self->mp_damage > 0)
                            {
                                mp_damage = self->mp_damage + (s32)resident_random_below(self->mp_damage >> 4);
                            }
                            else
                            {
                                mp_damage = 0;
                            }

                            apply_effect_hit((BattleActor*)self->attacker, (BattleActor*)self->hit_actor, hp_damage, mp_damage, &shot_position, self->unk220, 4);
                            resident_sound_play_at(g_sound, 0x181, self->hit_actor->sound_emitter, 0, 0, 0x7F, 0);
                            shot->unk37 = 1;
                            shot->unk35 = 0;
                            shot->unk30 = 0.0f;
                            shot->unk34++;
                        }

                        float flight_time = shot->unk30 + g_frame_ticks;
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
                    LibLight* fading_light = (LibLight*)shot->light;

                    if (fading_light != 0)
                    {
                        float light_strength = fading_light->color.w - 0.033333335f * g_frame_ticks;

                        if (!(light_strength <= 0.0f))
                        {
                            fading_light->color.w = light_strength;
                        }
                        else
                        {
                            shot->unk37 = 2;
                            shot->unk35 = 0;
                            shot->unk36 = 0;
                            shot->unk30 = 0.0f;
                            fading_light->color.w = 0.0f;
                            fading_light->destroy();
                            shot->light = 0;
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
                        flight_emitter_size = D_3E9410[0];
                        func_0043AF60(emitter, &flight_emitter_size, 0.0f);
                        emitter->emit_entries(2, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    case 1:
                        hit_emitter_size = D_3E9420[0];
                        func_0043AF80(emitter, &hit_emitter_size, 0.0f);
                        emitter->emit_entries(5, (const LibVector4*)shot, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        break;
                    }
                }

                if (shot->unk35 != 0)
                {
                    if (can_turn)
                    {
                        float turn_speed = shot->unk28 + 0.008726646f * g_frame_ticks;
                        turn_speed = ee_min(turn_speed, shot->unk2c);
                        turn_shot_toward_target((BattleAddedAttackShot*)self, turn_speed, (FieldVec4A*)shot, (Battle3C5C50Object5*)&shot->unk10);
                        shot->unk10 = self->direction;
                        shot->unk28 = turn_speed;
                    }

                    FieldVec4A* direction = &shot->unk10;
                    vu0_move_along_xyz(&new_position, shot, direction, 30.0f * g_frame_ticks);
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

                    shot->unk0 = new_position;
                    LibLight* light = (LibLight*)shot->light;

                    if (light != 0)
                    {
                        light->set_translation_vector((const LibVector4*)((s32)&new_position));
                    }
                }
            }
        }

        if (all_finished && !((BattleEffectOwner*)&self->pool)->has_live_particles())
        {
            ((BattleModelSettings*)&self->pool)->release();
        }
    }
}

struct Battle3C3FC0Object7
{
    s32 unk00;
    u8 unk04[0x58];
    Battle3C3FC0Object11* unk58;
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3C3FC0Object6* unk184;
    s32 unk188;
    u8 unk18c[0x98];
    s32 unk234;
    s32 unk238;
    u8 unk23c[0x4];
    u8 unk240[192];
    s32 unk300;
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
    LibLight* unk24;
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

struct Battle3C3FC0Object10
{
    s32 unk00[12];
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
s32 start_added_homing_shots(Battle3C3FC0Object7* self, BattleAddedAttackSettings* params, s32 shot_count)
{
    s32 side;
    s32 actor_index;
    s32 candidate_count;
    Battle3C3FC0Object15* actor_list;
    LibLight* light;
    Battle3C3FC0Object3* shots;
    void* candidate;
    s32 shot_index;
    s32* next_candidate;
    Battle3C3FC0Object9 resources;
    FieldVec4A origin;
    Battle3C3FC0Object10 candidates;
    self->unk300 = shot_count;
    self->unk174 = params->target;
    self->unk178 = params->attacker;
    self->unk234 = params->hp_damage;
    self->unk238 = params->mp_damage;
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
    side = get_actor_side(params->attacker) & 0xFF;

    for (actor_index = 0, actor_list = (Battle3C3FC0Object15*)g_battle->app->characters, next_candidate = candidates.unk00; actor_index < 0xB; actor_index++)
    {
        candidate = (void*)actor_list->unk78[actor_index];

        if (candidate != 0 && side != (get_actor_side((BattleActor*)candidate) & 0xFF) && !((BattleActor*)candidate)->is_down() &&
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
        ((BattleAddedAttackShot*)self)->set_shot_direction(direction_mode, params->position);
        shots->unk00[shot_index].unk10 = self->unkf0;
        shots->unk00[shot_index].unk00 = *params->position;
        shots->unk00[shot_index].unk20 = candidates.unk00[resident_next_random_word() % candidate_count];
        shots->unk00[shot_index].unk28 = 0.05235988f * resident_random_fraction();
        shots->unk00[shot_index].unk2c = 0.1308997f + 0.06981317f * resident_random_fraction();
        shots->unk00[shot_index].unk30 = 0;
        shots->unk00[shot_index].unk34 = 0;
        shots->unk00[shot_index].unk35 = 1;
        shots->unk00[shot_index].unk36 = 1;
        shots->unk00[shot_index].unk37 = 0;
        light = (LibLight*)new (1083, D_3EA700) LibLight;

        if (light != 0)
        {
            light->set_translation_vector((const LibVector4*)&self->unk60);
            light->kind = 5;
            light->set_falloff(2);

            light->color.x = 1.0f;
            light->color.y = 0.5f;
            light->color.z = 0.0f;
            light->color.w = 1.0f;
            light->set_range(250.0f);

            light->mask = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->has_cutoff = 1;
            light->set_cutoff_distance(600.0f);

            g_light_list->append_node(light, -1);
        }

        shots->unk00[shot_index].unk24 = light;

        if (light == 0)
        {
            battle_show_debug_text(new (1101, D_3EA700) BattleDebugText, D_3EA780);
        }
    }

    self->unk184 = (Battle3C3FC0Object6*)operator new[](8, 299, D_3EA490);

    if (self->unk184 != 0)
    {
        self->unk184->unk00[0] = -1;
        self->unk184->unk00[1] = -1;
        self->unk188 = 2;
    }

    s32 sound_index = find_free_sound(self->unk184, self->unk188);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x19F, (LibTransform*)self->unk58, 0, 0, 0x7F, 0);
        set_effect_sound(self->unk184, self->unk188, sound_index, sound);
    }

    s32 slot = g_battle->app->effects->add(self, 1, 2);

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

class Battle3C45D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/** @brief Free the lights of the shots. */
BattleAddedHomingShots::~BattleAddedHomingShots()
{
    s32 count = shot_count;

    for (s32 i = 0; i < count; i++)
    {
        Battle3C45D0Object2* light = shots[i].light;

        if (light != 0)
        {
            light->func_slot10();
            shots[i].light = 0;
        }
    }
}

/** @brief Create the effect without shots. */
BattleAddedHomingShots::BattleAddedHomingShots()
{
    for (s32 i = 0; i < 3; i++)
    {
        shots[i].light = 0;
        shots[i].unk36 = 0;
    }

    shot_count = 0;
}

/**
 * @brief Stops all models of the object and clears the slots of the first one's effect list, then goes on to the next state.
 * @param self The object.
 */
static inline void finish_shot(BattleAddedDivingShot* self)
{
    self->timer = 0.0f;
    s32 count;
    LibParticleEmitter** models = (LibParticleEmitter**)self->emitters;

    if (models != 0)
    {
        count = self->emitter_count;

        for (s32 i = 0; i < count; i++)
        {
            LibParticleEmitter* model = *models;

            if (model != 0)
            {
                model->emission_rate = 0.0f;
            }

            models++;
        }
    }

    LibParticleEmitter** list = (LibParticleEmitter**)self->emitters;
    LibParticleEmitter* first;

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
        LibGridBitset* live_cells = first->source->reference->get_live_cells();

        if (live_cells != 0)
        {
            live_cells->clear();
        }
    }

    self->state++;
}

/** @brief Fly to a point above the target, then dive at the target until the shot hits something. */
void BattleAddedDivingShot::update()
{
    BattleAddedDivingShot* self = (BattleAddedDivingShot*)this;
    FieldVec4A flight_direction;
    FieldVec4A new_position;
    FieldVec4A angles;
    FieldVec4A dive_position;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        ((BattleModelEffect*)self)->BattleModelEffect::update();

        if (self->is_finished != 0)
        {
            ((BattleModelSettings*)&self->pool)->release();
            return;
        }

        switch (self->state)
        {
        case 0:
            flight_direction = self->direction;
            turn_direction_toward(&self->position, &self->dive_start, (FieldVec4A*)&flight_direction, 0.08726646f, 0);
            self->direction = flight_direction;
            const void* operand766_1 = &self->position;
            vu0_move_along_xyz(&new_position, operand766_1, &flight_direction, 16.0f * g_frame_ticks);
            bool has_arrived = 0;
            self->position = new_position;

            if (vector_distance(&new_position, &self->dive_start) <= 50.0f)
            {
                has_arrived = 1;
            }
            else
            {
                float climb_time = self->timer + g_frame_ticks;
                self->timer = climb_time;

                if (!(climb_time < 120.0f))
                {
                    has_arrived = 1;
                }
            }

            if (has_arrived)
            {
                ((BattleAddedAttackShot*)self)->set_shot_direction(3, 0);
                flight_direction = self->direction;
                self->timer = 0.0f;
                self->state++;
            }

            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &flight_direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (const float*)&angles);
            break;
        case 1:
            BattleState* battle_state = g_battle;
            dive_position = self->position;

            if (battle_state->status->phase <= 4)
            {
                if (((BattleAddedAttackShot*)self)->find_shot_hit(&dive_position, get_actor_side((BattleActor*)self->target) & 0xFF, 20.0f) != 0)
                {
                    s32 hp_damage;
                    s32 mp_damage;

                    if (self->hp_damage > 0)
                    {
                        hp_damage = self->hp_damage + (s32)resident_random_below(self->hp_damage >> 4);
                    }
                    else
                    {
                        hp_damage = 0;
                    }

                    if (self->mp_damage > 0)
                    {
                        mp_damage = self->mp_damage + (s32)resident_random_below(self->mp_damage >> 4);
                    }
                    else
                    {
                        mp_damage = 0;
                    }

                    apply_effect_hit((BattleActor*)self->attacker, self->hit_actor, hp_damage, mp_damage, &dive_position, self->unk220,
                                     8);
                    resident_sound_play_at(g_sound, 0x153, self->hit_actor->sound_emitter, 0, 0, 0x7F, 0);
                    finish_shot(self);
                }

                float dive_time = self->timer + g_frame_ticks;
                self->timer = dive_time;

                if (!(dive_time < 40.0f))
                {
                    finish_shot(self);
                }
            }

            turn_shot_toward_target((BattleAddedAttackShot*)self, 0.06981317f, 0, 0);
            const FieldVec4A* position = &dive_position;
            const FieldVec4A* direction = &self->direction;
            vu0_move_along_xyz(&dive_position, position, direction, 60.0f * g_frame_ticks);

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

            self->position = dive_position;
            break;
        default:
            if (!((BattleEffectOwner*)&self->pool)->has_live_particles())
            {
                if (!has_playing_sound(self->sounds, self->sound_count))
                {
                    ((BattleModelSettings*)&self->pool)->release();
                }
            }

            break;
        }
    }
}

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
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 BattleAddedDivingShot::start_added_diving_shot(BattleAddedAttackSettings* params)
{
    Battle3C4E70Object5 resources;
    target = params->target;
    attacker = params->attacker;
    position = *params->position;
    hp_damage = params->hp_damage;
    mp_damage = params->mp_damage;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)this, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x37), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = g_battle->app->effects->add(this, 1, 2);

    if (slot >= 0)
    {
        pool = 2;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction(4, 0);
    dive_start = ((BattleActorBody*)target)->position;
    dive_start.x += 200.0f - battle_random_below(400.0f);
    dive_start.y -= ((BattleActorBody*)target)->height + 400.0f;
    dive_start.z += 200.0f - battle_random_below(400.0f);
    sounds = new (299, D_3EA490) s32[2];

    if ((Battle3C4E70Object2*)sounds != 0)
    {
        ((Battle3C4E70Object2*)sounds)->unk00[0] = -1;
        ((Battle3C4E70Object2*)sounds)->unk00[1] = -1;
        sound_count = 2;
    }

    s32 sound_index = find_free_sound((Battle3C4E70Object2*)sounds, sound_count);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x1D3, sound_emitter, 0, 0, 0x7F, 0);
        set_effect_sound((Battle3C4E70Object2*)sounds, sound_count, sound_index, sound);
    }

    return 1;
}
#pragma pop

struct Battle3C5190Object4
{
    LibParticleEmitter* unk00;
};

/**
 * @brief Let the shot fall and bounce, then spin it along the ground to the target until it hits.
 *
 * It raises dust where it touches the ground.
 *
 */
void BattleAddedRollingShot::update()
{
    BattleAddedRollingShot* self = (BattleAddedRollingShot*)this;
    FieldVec4A fall_position;
    FieldVec4A fall_direction;
    FieldVec4A start_angles;
    FieldVec4A angles;
    FieldVec4A roll_position;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        ((BattleModelEffect*)self)->BattleModelEffect::update();

        if (self->is_finished != 0)
        {
            ((BattleModelSettings*)&self->pool)->release();
            return;
        }

        switch (self->state)
        {
        case 0:
            float fall_time = self->timer + g_frame_ticks;
            self->timer = fall_time;
            BattleState* fall_battle = g_battle;
            fall_position = self->position;
            fall_direction = self->direction;
            float time = 0.016666668f * fall_time;
            fall_position.x += 8.5f * fall_direction.x * g_frame_ticks;
            fall_position.y += -10.0f + 45.0f * time;
            fall_position.z += 8.5f * fall_direction.z * g_frame_ticks;

            float ground2 = fall_battle->ground_y;

            if (!(fall_position.y < ground2 - 20.0f))
            {
                float fall_height = get_ground_height(&fall_position) - 20.0f;

                if (!(fall_position.y < fall_height))
                {
                    fall_position.y = fall_height;
                    self->timer = 0.0f;
                    self->state++;
                    func_003B7F70((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&fall_position, 2, 20.0f);
                }
            }

            self->position = fall_position;
            break;
        case 1:
        case 2:
            if (self->state == 2)
            {
                LibTransform* start_node = (LibTransform*)self->spin_node;
                void* start_rotation = (u8*)&start_node->orientation;

                if (start_node != 0)
                {
                    ((LibVector4*)&start_angles)->func_004CDA40((const LibVector4*)start_rotation);
                    start_angles.z += self->spin_speed * g_frame_ticks;

                    if (!(start_angles.y < 6.2831855f))
                    {
                        start_angles.y -= 6.2831855f;
                    }

                    lib_quaternion_from_euler((FieldVec4B*)start_rotation, (const float*)&start_angles);
                    func_003B7F70((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&self->position, 2, 20.0f);
                }
            }

            float wait_time = self->timer + g_frame_ticks;
            self->timer = wait_time;

            if (!(wait_time < 8.0f))
            {
                self->timer = 0.0f;
                self->state++;
                ((BattleAddedAttackShot*)self)->set_shot_direction(2, 0);

                if (!(self->direction.x < 0.0f))
                {
                    self->spin_speed = 0.34906584f;
                }
                else
                {
                    self->spin_speed = -0.34906584f;
                }

                if ((LibTransform*)self->spin_node == 0)
                {
                    self->spin_node = (void*)((LibTransform*)func_004A1120(self->model, (const char*)D_3EA798));
                    return;
                }
            }

            break;
        case 3:
        case 4:
            LibTransform* spin_node = (LibTransform*)self->spin_node;
            void* rotation = (u8*)&spin_node->orientation;

            if (spin_node != 0)
            {
                ((LibVector4*)&angles)->func_004CDA40((const LibVector4*)rotation);
                angles.z += self->spin_speed * g_frame_ticks;

                if (!(angles.y < 6.2831855f))
                {
                    angles.y -= 6.2831855f;
                }

                lib_quaternion_from_euler((FieldVec4B*)rotation, (const float*)&angles);
            }

            turn_shot_toward_target((BattleAddedAttackShot*)self, 0.06981317f, 0, 0);
            const FieldVec4A* position = &self->position;
            const FieldVec4A* direction = &self->direction;
            vu0_move_along_xyz(&roll_position, position, direction, 24.0f * g_frame_ticks);

            BattleState* battle = g_battle;
            float ceiling = battle->ground_max_y;
            float ground = battle->ground_y;

            if (!(roll_position.y < ground - 20.0f))
            {
                float lowest_height = get_ground_height(&roll_position) - 20.0f;

                if (!(roll_position.y < lowest_height))
                {
                    roll_position.y = lowest_height;
                    float fall_speed = self->direction.y;

                    if (!(fall_speed <= 0.0f))
                    {
                        self->direction.y = -fall_speed;
                    }

                    func_003B7F70((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&roll_position, 2, 20.0f);
                }
            }

            self->position = roll_position;

            if (g_battle->status->phase <= 4 && self->state == 3)
            {
                if (((BattleAddedAttackShot*)self)->find_shot_hit(&roll_position, get_actor_side((BattleActor*)self->target) & 0xFF, 20.0f) != 0)
                {
                    s32 hp_damage;
                    s32 mp_damage;

                    if (self->hp_damage > 0)
                    {
                        hp_damage = self->hp_damage + (s32)resident_random_below(self->hp_damage >> 4);
                    }
                    else
                    {
                        hp_damage = 0;
                    }

                    if (self->mp_damage > 0)
                    {
                        mp_damage = self->mp_damage + (s32)resident_random_below(self->mp_damage >> 4);
                    }
                    else
                    {
                        mp_damage = 0;
                    }

                    apply_effect_hit((BattleActor*)self->attacker, self->hit_actor, hp_damage, mp_damage, &roll_position, self->unk220,
                                     0);
                    resident_sound_play_at(g_sound, 0x153, self->hit_actor->sound_emitter, 0, 0, 0x7F, 0);
                    LibTransform* hit_node = (LibTransform*)self->spin_node;

                    if (hit_node != 0)
                    {
                        hit_node->draw_flags = 1;
                    }

                    Battle3C5190Object4* emitters = (Battle3C5190Object4*)self->emitters;
                    LibParticleEmitter* emitter;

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
                        emitter->emission_rate = 240.0f;
                    }

                    self->timer = 0.0f;
                    self->state = 100;
                }

                float roll_time = self->timer + g_frame_ticks;
                self->timer = roll_time;

                if (!(roll_time < 35.0f))
                {
                    self->is_fading = 1;
                    self->fade_rate = 0.035714287f;
                    self->state++;
                    return;
                }
            }

            break;
        case 100:
            float end_time = self->timer + g_frame_ticks;
            self->timer = end_time;

            if (!(end_time < 10.0f))
            {
                s32 emitter_count;
                Battle3C5190Object4* next_emitter = (Battle3C5190Object4*)self->emitters;

                if (next_emitter != 0)
                {
                    emitter_count = self->emitter_count;

                    for (s32 i = 0; i < emitter_count; i++)
                    {
                        LibParticleEmitter* stopped_emitter = next_emitter->unk00;

                        if (stopped_emitter != 0)
                        {
                            *(s32*)&stopped_emitter->emission_rate = 0;
                        }

                        next_emitter++;
                    }
                }

                self->state++;
                return;
            }

            break;
        default:
            if (!((BattleEffectOwner*)&self->pool)->has_live_particles())
            {
                if (!has_playing_sound(self->sounds, self->sound_count))
                {
                    ((BattleModelSettings*)&self->pool)->release();
                }
            }

            break;
        }
    }
}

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
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 BattleAddedRollingShot::start_added_rolling_shot(BattleAddedAttackSettings* params)
{
    Battle3C58C0Object5 resources;
    target = params->target;
    attacker = params->attacker;
    position = *params->position;
    hp_damage = params->hp_damage;
    mp_damage = params->mp_damage;
    spin_node = 0;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)this, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x35), 0, 0) == 0)
    {
        return 0;
    }

    s32 slot = g_battle->app->effects->add(this, 1, 2);

    if (slot >= 0)
    {
        pool = 2;
        this->slot = slot;
    }
    else
    {
        return 0;
    }

    set_shot_direction(1, 0);
    sounds = new (299, D_3EA490) s32[2];

    if ((Battle3C58C0Object2*)sounds != 0)
    {
        ((Battle3C58C0Object2*)sounds)->unk00[0] = -1;
        ((Battle3C58C0Object2*)sounds)->unk00[1] = -1;
        sound_count = 2;
    }

    s32 sound_index = find_free_sound((Battle3C58C0Object2*)sounds, sound_count);

    if (sound_index >= 0)
    {
        s32 sound = resident_sound_play_at(g_sound, 0x18F, sound_emitter, 0, 0, 0x7F, 0);
        set_effect_sound((Battle3C58C0Object2*)sounds, sound_count, sound_index, sound);
    }

    return 1;
}

/**
 * @brief Find an actor of one side near a point and remember it together with the place of the hit.
 * @param point Position to test.
 * @param side Side of the actors to test.
 * @param distance Greatest distance.
 * @return One if there is such an actor.
 */
u8 BattleAddedAttackShot::find_shot_hit(void* point, u8 side, float distance)
{
    s32 index;
    BattleCharacterManager* actor_list = g_battle->app->characters;

    for (index = 0; index < 0xB; index++)
    {
        u8 result;
        void* actor = actor_list->actors[index];

        if (actor != 0)
        {
            result = get_actor_side((BattleActor*)actor);

            if (side == result && !((BattleActor*)actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                result = battle_point_near_actor((Battle3ACC50Object*)point, (BattleActor*)actor, distance);

                if (result != 0)
                {
                    get_near_side_of_actor(this, (Battle3C5BB0Object*)actor, (Battle3BFB60Object17*)unk220, (FieldVec4A*)point);
                    hit_actor = (BattleActor*)actor;
                    return 1;
                }
            }
        }
    }

    return 0;
}

struct Battle3C5BB0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x17C];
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
void get_near_side_of_actor(void* self, Battle3C5BB0Object* actor, Battle3BFB60Object17* output, FieldVec4A* point)
{
    FieldVec4A from;
    FieldVec4A surface_position;
    from = (*point);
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
void turn_shot_toward_target(BattleAddedAttackShot* self, float turn_speed, FieldVec4A* position, Battle3C5C50Object5* direction)
{
    FieldVec4A target_position;
    FieldVec4A start;
    FieldVec4A new_direction;
    BattleActor* target = (BattleActor*)self->target;

    if (!target->is_down() && !is_out_of_battle((const BattleObjectB84*)target))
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
            start = (*position);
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

        turn_direction_toward(&start, &target_position, (FieldVec4A*)&new_direction, turn_speed * g_frame_ticks, 0);
        self->direction = new_direction;
    }
}

/**
 * @brief Set the flight direction from where the target is.
 *
 * The modes are: 1 away on the level, 2 toward it but rising or falling the other way, 3 straight at it, 4 away
 * and up, 5 away in a high arc, 6 random and up.
 *
 * @param mode Mode, 1 to 6. Others mean straight away from the target.
 * @param position Position of the shot, or null for the effect's own.
 */
void BattleAddedAttackShot::set_shot_direction(u32 mode, const FieldVec4A* position)
{
    FieldVec4A start;
    FieldVec4A target_position;
    FieldVec4A direction;

    if (position != 0)
    {
        start = (*position);
    }
    else
    {
        start = this->position;
    }

    LibTransform* target_node = (((BattleActor*)target)->body_joint);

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
        lib_normalize_vector3((float*)&direction);
        direction.y = -0.5f;
        break;
    case 6:
        float random_value = resident_random_fraction();
        float random_x = 2.0f * random_value;
        random_x = 1.0f - random_x;
        direction.x = random_x;
        direction.y = 0.0f;
        direction.z = 1.0f - 2.0f * resident_random_fraction();
        lib_normalize_vector3((float*)&direction);
        direction.y = -1.25f;
        break;
    }

    lib_normalize_vector3((float*)&direction);
    this->direction = direction;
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
    u8 unk00[0xA38];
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
    s32 i = 0;
    Battle3C5F40Object2* part = model->unka40;

    for (; i < model->unka50; i++, part++)
    {
        if (part->unk14 == 0)
        {
            return i;
        }
    }

    printf(D_3E9E10);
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
void func_003C1730(Battle3C5F40Object5* self)
{
    float interval;
    float time;
    Battle3C5F40Object6* model;
    s32 ring_index;
    s32 sound_index;
    Battle3C5F40Object2* ring;
    s32 sound;
    BattleWaveRing* ring_settings;
    Battle3C5F40Object4* ring_colors;
    BattleStatus* status;
    status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    self->unkf8 += g_frame_ticks;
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

                ring_settings = ((BattleMultiWaveModel*)model)->reset_wave_ring(ring_index);
                ring_settings->velocity = self->unk70;
                ring_settings->acceleration = self->unk80;
                ring_settings->alpha_speed = self->unk90;
                ring_settings->alpha_acceleration = self->unk94;
                ring_settings->radius = self->unk98;
                ring_settings->height = self->unk9c;
                ring_settings->color = self->unka0;
                ring_settings[1].velocity = self->unkb0;
                ring_settings[1].acceleration = self->unkc0;
                ring_settings[1].alpha_speed = self->unkd0;
                ring_settings[1].alpha_acceleration = self->unkd4;
                ring_settings[1].radius = self->unkd8;
                ring_settings[1].height = self->unkdc;
                ring_settings[1].color = self->unke0;
                model->unka40[ring_index].unk14 = 1;
                s32 first = ring_index * 2;
                ring_colors = (Battle3C5F40Object4*)((u8*)model->unka3c + first * 0x50);
                ring_colors->unk40 = (float)(ring_colors->unk44 >> 0x18);
                ring_colors->unk90 = (float)(ring_colors->unk94 >> 0x18);
            }

            sound_index = find_free_sound(self);

            if (sound_index >= 0)
            {
                sound = resident_sound_play_at(g_sound, 0x1E7, (LibTransform*)model, 0, 0, 0x7F, 0);

                if (self->unk1c != 0)
                {
                    if (sound_index >= self->unk20)
                    {
                        func_115C20(81, D_3EA958, 0x18A9F, 0, 0, 0, 0);
                    }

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
