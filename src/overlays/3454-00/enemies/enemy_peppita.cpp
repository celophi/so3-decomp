#include "overlays/3454-00/enemies/enemy_peppita.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/dream_combo_object.h"
#include "overlays/3454-00/skills/fairy_arts_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle2A23E0Object;
struct Battle2A23E0Object2;
struct Battle2BCCD0Object;
struct Battle2BD950Object;
struct Battle2BDF60Object4;
struct Battle2BE170Object;
struct Battle2BE8D0Object;
class Battle2FBAD0Object;
struct Battle2FBAD0Object6;
struct Battle2FBAD0Object7;
struct Battle2FC2D0Object2;
struct Battle2FC950Object2;
struct Battle3AD460Object;
struct Battle3AD460Object2;
struct Battle3ADD30Object;
struct Battle3B2F80Object;
struct Battle3B5AC0Object2;

extern float D_3E3710[];

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Remember that an attack did damage, who was hit last and whether it was the target.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyPeppitaActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    has_hit = 1;
    last_hit_actor = (s32)hit_actor;

    if ((s32)hit_actor == (s32)target)
    {
        has_hit_target = 1;
    }
}

/**
 * @brief Stop Dream Hammer: release the sequence and end the hammer effect.
 * @param self Enemy that acts.
 */
void stop_enemy_peppita_dream_hammer(BattleEnemyPeppitaActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* skill_effect = self->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                attach_dream_combo((Battle2BDF60Object4*)skill_effect);
            }

            self->skill_effect.clear();
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Stop Faerie Friend: release the sequence and send the fairy away.
 * @param self Enemy that acts.
 */
void stop_enemy_peppita_faerie_friend(BattleEnemyPeppitaActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* skill_effect = self->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                cancel_fairy_arts((Battle2BCCD0Object*)skill_effect);
            }

            self->skill_effect.clear();
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

class Battle2FBAD0Object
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
    Battle2FBAD0Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x9C];
    s32 unk334;
    BattleEnemyPeppitaActor* unk338;
    s32 unk33c;
    u8 unk340[0x18];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0xF];
    s8 unk3aa;
    u8 unk3ab[0xAD];
    s8 unk458;
    u8 unk459[0x7];
    BattleEnemyPeppitaActor* unk460;
    s32 unk464;
    s32 unk468;
};

class Battle2FBAD0Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle2FBAD0Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle2FBAD0Object6
{
    u8 unk00[0x29];
    u8 unk29;
};

s32 func_00100AC0(u32 value0, s32 value1);

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run Dream Hammer: a chain of up to five random blows that goes on while they hit and the fury lasts, then a
 *        last blow.
 */
void BattleEnemyPeppitaActor::update_skill_4()
{
    float marker;

    s32 slot;
    u8 next_step;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        void* records = &effect_records;
        action_counter2 = 0;
        action_counter3 = 0;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x29));
        battle_actor_turn_to_actor(this, this->target, (float)0.5f);
        Battle2FBAD0Object* effect = (Battle2FBAD0Object*)func_00100AC0(0x4C0, 0);

        if (effect != 0)
        {
            effect = (Battle2FBAD0Object*)func_002BE8D0((Battle2BE8D0Object*)effect);
        }

        if (effect != 0)
        {
            effect->unk334 = (s32)this->target;
            effect->unk338 = this;
            ((Battle2FBAD0Object2*)&effect->unk290)->func_slot2C();
            s32 action = this->action;
            effect->unk358 = 1;
            effect->unk35c = action;
            effect->unk458 = 0;
            effect->unk50->unk7c = (s32)model;
            effect->unk460 = this;
            effect->unk60 = position;
            effect->unk90 = rotation;
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x25);
            effect->unk464 = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x24);
            effect->unk468 = entry;
            s32 entry2 = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x22);
            s32 entry_copy = battle_copy_aligned(entry2, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x23) - entry2);
            bool has_failed = 1;

            if (entry_copy != 0)
            {
                s32 entry3 = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x21);
                u8 is_loaded = effect->func_slot54(entry3, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x23), entry_copy, 1);

                if (is_loaded)
                {
                    void* effects = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E3860);
                        effect->unk290 = 4;
                        effect->unk294 = slot;
                        effect->unk39a = 2;
                        this->skill_effect.pool = 4;
                        has_failed = 0;
                        this->skill_effect.slot = slot;
                        this->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)4, slot);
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

        this->skill_effect.object = (BattleEffect*)effect;
        has_hit_target = 1;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);
        s32 marker2 = (u32)marker;

        if (action_counter2 < (marker2 & 0xFF))
        {
            skip_motion_movement((BattlePartSet*)part_set.parts);
            s32 new_target = 0;

            if (has_hit_target != 0 || func_0010C8E0() <= 0.35f)
            {
                new_target = (s32)this->target;
            }
            else if (has_hit != 0)
            {
                new_target = last_hit_actor;
            }

            bool has_chained = 0;

            if (new_target != 0)
            {
                u8 fury_cost = ((Battle2FBAD0Object6*)action_data[this->action])->unk29;
                float fury_cost2 = (float)(u32)fury_cost;

                if (!(0.0625f * record->scaled_fury < fury_cost2))
                {
                    battle_actor_use_fury(this, fury_cost2);
                    this->target = (BattleActor*)(void*)new_target;
                    has_chained = 1;
                    float roll = 4.99f * func_0010C8E0();
                    slot = (u32)roll;
                    next_step = (slot & 0xFF) + 1 & 0xFF;

                    if (next_step == action_counter2)
                    {
                        next_step = (next_step + 1) & 0xFF;

                        if (next_step > 5)
                        {
                            next_step = 1;
                        }
                    }

                    action_counter2 = next_step;
                    action_counter3 = 0;
                }
            }

            has_hit = 0;
            has_hit_target = 0;

            if (!has_chained)
            {
                next_step = 6;
                action_step++;
            }

            battle_set_part_frame((BattlePartSet*)part_set.parts, D_3E3710[next_step & 0xFF]);
            Battle2FBAD0Object* skill_effect = (Battle2FBAD0Object*)this->skill_effect.object;

            if (skill_effect != 0)
            {
                bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                          (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded2)
                {
                    start_dream_combo_step((Battle2BE170Object*)skill_effect, next_step, D_3E3710[next_step & 0xFF]);
                }
                else
                {
                    this->skill_effect.object = 0;
                }
            }

            battle_actor_turn_to_actor(this, this->target, (float)0.2f);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2FBFF0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleEnemyPeppitaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Kaboom: create the attack with a second effect tied to it, and let it hit faster near the end. */
void BattleEnemyPeppitaActor::update_skill_3()
{
    Battle2FBFF0Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        this->skill_effect.object = 0;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        BattleIndexedData* records = &effect_records;
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 40));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0x1C;
        settings.unk08 = 30;
        settings.unk0c = 0x1D;
        settings.unk10 = (s32)&position;
        settings.unk00 = (s32)records;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(records, 0x1F), battle_get_indexed_entry(records, 0x20));
            add_attack_window((Battle3C8390Object2*)attack, 4, 46.0f, 105.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 101.0f, 150.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 50.0f, 30.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x177);
            this->skill_effect.pool = settings.unk3a;
            this->skill_effect.slot = settings.unk38;
            this->skill_effect.serial = settings.unk3c;
        }

        this->skill_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 105.0f))
        {
            BattleGeneralAttack* skill_effect = (BattleGeneralAttack*)this->skill_effect.object;

            if (skill_effect != 0)
            {
                bool is_loaded = this->skill_effect.is_registered();

                if (is_loaded)
                {
                    skill_effect->hit_interval = 5.0f;
                }
                else
                {
                    this->skill_effect.object = 0;
                }
            }

            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 150.0f))
        {
            this->skill_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2FC2D0Object3
{
    u8 unk00[0x60];
    u8 unk60[1281];
    u8 unk561;
    u8 unk562[0x75E];
    u8 unkcc0[1];
};

struct Battle2FC2D0Object5
{
    FieldVec4A unk00;
};

struct Battle2FC2D0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2FC2D0Object3* unk20;
    BattleActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2FC2D0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x234];
    u8 unk290[8];
    s32 unk298;
    float unk29c;
    u8 unk2a0[0xA4];
    Battle2FC2D0Object2* unk344;
};

struct Battle2FC2D0Object2
{
    s32 unk00;
    s32 unk04;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit an actor on the side that faces her and show the blast there.
 * @param self Enemy that acts.
 * @param target Actor to hit.
 * @param hit_point_out Receives the place of the hit. Null for the actors after the first, which also leaves the
 *                      sounds out.
 */
void hit_actor_with_instanto_blast(Battle2FC2D0Object3* self, BattleActor* target, Battle2FC2D0Object5* hit_point_out)
{
    FieldVec4A start;
    FieldVec4A hit_position;
    FieldVec4A direction;
    Battle2FC2D0Object6 settings;
    start = *(FieldVec4A*)self->unk60;
    hit_position = target->position;
    float height = target->height;
    hit_position.y -= 0.5f * height;
    vu0_subtract_xyz(&direction, self->unk60, &hit_position);
    direction.y = 0.0f;
    func_004CF5E0(&direction);
    bool returns_point = 0;
    float radius = target->radius;
    float reach = 1.15f * radius;
    hit_position.x += direction.x * reach;
    hit_position.z += direction.z * reach;

    if (hit_point_out != 0)
    {
        returns_point = 1;
        hit_point_out->unk00 = hit_position;
    }

    battle_apply_attack_hit(self, target, &hit_position, 1, self->unk561, 0, 0x100, 0, 0);
    settings.unk00 = (s32)self->unkcc0;
    settings.unk24 = target;
    settings.unk04 = 0x1A;
    settings.unk08 = 0x1B;
    settings.unk1c = 0;
    settings.unk0c = (s32)&hit_position;
    settings.unk18 = 0;
    settings.unk30 = 1;
    settings.unk20 = self;
    settings.unk10 = 0;
    settings.unk14 = 0;
    Battle2FC2D0Object* effect = (Battle2FC2D0Object*)(s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

    if (effect != 0)
    {
        effect->unk298 = 1;
        effect->unk29c = 1.0f;

        if (returns_point && allocate_sound_slots((Battle3B5AC0Object2*)effect->unk290, 2) != 0)
        {
            s32 sound = resident_sound_play_at(g_sound, 0x1B7, (ResidentSoundEmitter*)(((u32)effect->unk58)), 0, 0, 100, 0);
            Battle2FC2D0Object2* sounds = effect->unk344;

            if (sounds != 0)
            {
                sounds->unk00 = sound;
            }

            s32 sound2 = resident_sound_play_at(g_sound, 0x1C6, (ResidentSoundEmitter*)(((u32)effect->unk58)), 0, 0, 0x7F, 0);
            Battle2FC2D0Object2* sounds2 = effect->unk344;

            if (sounds2 != 0)
            {
                sounds2->unk04 = sound2;
            }
        }
    }
}

/** @brief Run Instanto Blast: hit the target at frame 55, then every opponent within 500 of that place. */
void BattleEnemyPeppitaActor::update_skill_2()
{
    Battle2FC2D0Object5 hit_point;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x27));
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 40.0f))
        {
            battle_actor_turn_to_actor(this, this->target, 0.2f);
            action_step++;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            action_step = step + 1;
            return;
        }

        if (!(battle_get_part_frame(&part_set) < 55.0f))
        {
            action_step++;
            bool has_hit = 0;

            if (!battle_actor_is_down(this->target) && !is_out_of_battle((const BattleObjectB84*)this->target))
            {
                hit_actor_with_instanto_blast((Battle2FC2D0Object3*)this, this->target, &hit_point);
                has_hit = 1;
            }

            if (has_hit)
            {
                s32 side = battle_get_side(this->target, 0) & 0xFF;
                s32 index = 0;
                BattleCharacterManager* characters = g_battle->app->characters;

                do
                {
                    void* nearest = characters->actors[0];

                    if (nearest != 0 && nearest != this->target && side == (battle_get_side((BattleActor*)nearest, 0) & 0xFF) &&
                        !battle_actor_is_down((BattleActor*)nearest) && !is_out_of_battle((const BattleObjectB84*)nearest) &&
                        battle_point_near_actor((Battle3ACC50Object*)&hit_point, (Battle3ACC50Object2*)nearest, 500.0f) != 0)
                    {
                        hit_actor_with_instanto_blast((Battle2FC2D0Object3*)this, (BattleActor*)nearest, 0);
                    }

                    index++;
                    characters = (BattleCharacterManager*)((u8*)characters + 4);
                } while (index < 0xB);

                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = (void*)(s32)this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Run Faerie Friend: create the fairy effect and wait for the motion to end. */
void BattleEnemyPeppitaActor::update_skill_1()
{
    FieldVec4A position;
    FieldVec4A rotation;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleIndexedData* records = &effect_records;
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x26));
        BattleGeneralAttack* memory = (BattleGeneralAttack*)operator new(0x480, 0);

        if (memory != 0)
        {
            memory = (BattleGeneralAttack*)func_002BD950((Battle2BD950Object*)memory);
        }

        if (memory != 0)
        {
            memory->target = this->target;
            memory->unk338 = this;
            static_cast<BattleEffectOwner&>(*memory).link_owner();
            s32 action = this->action;
            memory->attack_kind = 1;
            memory->attack_index = action;
            memory->position = position = this->position;
            memory->rotation = rotation = this->rotation;
            s32 entry = battle_get_indexed_entry(records, 0x18);
            s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry(records, 0x19) - entry);
            bool has_failed = 1;

            if (entry_copy != 0)
            {
                if (memory->load((void*)battle_get_indexed_entry(records, 0x17), battle_get_indexed_entry(records, 0x19), entry_copy, 1) & 0xFF)
                {
                    void* effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)effects, memory, 1, 2);

                    if (slot >= 0)
                    {
                        memory->hit_mode = 2;
                        has_failed = 0;
                        memory->unk290 = 2;
                        memory->unk294 = slot;
                        skill_effect.pool = 2;
                        skill_effect.slot = slot;
                        skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                memory->destroy();
                memory = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = memory;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

class Battle2FC950Object3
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

    virtual void func_slot5C(s32 value0);

    u8 unk04[0x1EC];
    u8 unk1f0[851];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle2FC950Object2* unkbf8[1];
};

struct Battle2FC950Object2
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0xC];
    s16 unk1c;
    s16 unk1e;
};

/**
 * @brief Run an attack for the far distance. When the target is not about to attack her she switches to the close
 *        attack instead.
 * @param self Enemy that acts.
 */
void update_enemy_peppita_far_attack(Battle2FC950Object3* self)
{
    bool is_heavy;
    s32 step = self->unk570;

    switch (step)
    {
    case 0:
        BattleActor* target_actor = self->unkb88;
        s32 state = target_actor->state;
        bool keeps_distance = 0;

        if ((state == 5 || state == 10) && battle_get_angle_to((Battle3AD460Object*)target_actor, (Battle3AD460Object2*)self) <= 0.5235988f)
        {
            keeps_distance = 1;
            self->unk570++;
        }

        if (!keeps_distance)
        {
            if (self->unk561 == 2)
            {
                self->unk561 = 0;
                is_heavy = 0;
            }
            else
            {
                self->unk561 = 6;
                is_heavy = 1;
            }

            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            s32 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->func_slot5C(flags);
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)self, (BattleActor*)(Battle2A23E0Object2*)self->unkb88, 0.0f);
            self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
            self->unk55f = 0;
            func_002709E0((BattleEffectBody*)self, is_heavy, 0);
        }

        break;
    case 1:
        Battle2FC950Object2* action_data = self->unkbf8[self->unk561];
        action_data->unk0f = 0xFF;
        action_data->unk1c = 0x19;
        action_data->unk1e = 40;
        self->unk570++;
        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 61.0f))
        {
            Battle2FC950Object2* action_data2 = self->unkbf8[self->unk561];
            action_data2->unk0f = 0xFF;
            action_data2->unk1c = 0x19;
            action_data2->unk1e = 70;
            self->unk570++;
        }

        break;
    }
}

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/**
 * @brief Run the light attack for the middle distance: turn to the target and dash at it for five ticks.
 * @param receiver Enemy that acts.
 */
void update_enemy_peppita_lunge_attack(void* receiver)
{
    FieldVec4A position;
    FieldVec4A position2;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A velocity2;
    BattleEnemyPeppitaActor* self = (BattleEnemyPeppitaActor*)receiver;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 41.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 90.0f))
        {
            self->lunge_time = 5.0f;
            self->action_step++;
            return;
        }

        break;
    case 2:
        position = self->position;
        position2 = self->target->position;
        position2.y = 0.0f;
        position.y = 0.0f;
        func_004CCBE0(&self->rotation, &direction);
        turn_direction_toward(&position, &position2, (Battle3ADD30Object*)&direction, 0.08726646f, 0);
        clear_vector((LibVector4*)&angles);
        angles.w = 1.0f;
        func_004CEE30(&angles, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        float distance = vector_distance(&position, &position2);
        distance -= 50.0f + self->target->radius;
        distance /= self->lunge_time;
        distance = ee_min(distance, 60.0f);
        vu0_scale_xyz(&velocity, &direction, distance);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        float time = self->lunge_time - g_frame_ticks;
        self->lunge_time = time;

        if (time <= 0.0f)
        {
            self->action_step++;
            return;
        }

        break;
    case 3:
        clear_vector((LibVector4*)&velocity2);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity2, 0, 1);
        self->action_step++;
        break;
    }
}

class Battle2FCD90Object2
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

    virtual void func_slot5C(s32 value0);

    u8 unk04[0x53F];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x2];
    union
    {
    u8 unk546;
    BattleFlagBits unk546_bits;
    };
    u8 unk547[0x18];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x143];
    float unk6b4;
    u8 unk6b8[0x4D0];
    BattleActor* unkb88;
};

/**
 * @brief Run an attack for the close distance. When the target attacks in her direction she switches to the far attack
 *        and cannot be hit for a moment.
 * @param self Enemy that acts.
 */
void update_enemy_peppita_close_attack(Battle2FCD90Object2* self)
{
    bool is_heavy;
    float invincible_time;

    if (self->unk570 == 0)
    {
        BattleActor* target_actor = self->unkb88;
        s32 state = target_actor->state;

        if (state != 5)
        {
            if (state == 10)
            {
                goto block_4;
            }

            goto block_12;
        }

    block_4:

        if (battle_get_angle_to((Battle3AD460Object*)target_actor, (Battle3AD460Object2*)self) <= 0.5235988f)
        {
            if (self->unk561 == 0)
            {
                self->unk561 = 2;
                is_heavy = 0;
                invincible_time = 90.0f;
            }
            else
            {
                self->unk561 = 8;
                is_heavy = 1;
                invincible_time = 150.0f;
            }

            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            s32 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->func_slot5C(flags);
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)self, (BattleActor*)(Battle2A23E0Object2*)self->unkb88, 0.0f);
            self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
            self->unk55f = 0;
            func_002709E0((BattleEffectBody*)self, is_heavy, 0);

            if (self->unk6b4 < invincible_time)
            {
                self->unk6b4 = invincible_time;
                self->unk546_bits.overrides_silent_hit = 0;
            }

            return;
        }

    block_12:
        self->unk570++;
    }
}

/** @brief Run the current attack. */
void BattleEnemyPeppitaActor::update_attack()
{
    switch (action)
    {
    case 1:
        update_enemy_peppita_lunge_attack(this);
        break;
    case 0:
    case 6:
        update_enemy_peppita_close_attack((Battle2FCD90Object2*)this);
        break;
    case 2:
    case 8:
        update_enemy_peppita_far_attack((Battle2FC950Object3*)this);
        break;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Clean up the running skill when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyPeppitaActor::on_state_change(u8 new_state, u8 previous_state)
{
    u8 action = this->action;

    if (action >= 0x12)
    {
        u32 new_state2 = new_state;
        new_state2 &= 0xFF;

        if (new_state2 - 6 > 1)
        {
            if (new_state2 == 0x10)
            {
                goto block_4;
            }
        }
        else
        {
        block_4:

            switch (this->action)
            {
            case 0x12:
                stop_enemy_peppita_faerie_friend(this);
                break;
            case 0x15:
                stop_enemy_peppita_dream_hammer(this);
                break;
            case 20:
                if (g_battle->status->phase < 6)
                {
                    BattleEffect* skill_effect = this->skill_effect.object;

                    if (skill_effect != 0)
                    {
                        bool is_loaded = this->skill_effect.is_registered();

                        if (is_loaded)
                        {
                            skill_effect->is_fading = 1;
                            skill_effect->fade_rate = 0.035714287f;
                        }
                    }
                }

                this->skill_effect.object = 0;
            default:
                void* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }

                break;
            }
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyPeppitaActor::BattleEnemyPeppitaActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    unk2f9c.object = 0;
    unk2f9c.slot = -1;
    unk2f9c.pool = -1;
    unk2f9c.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
}
