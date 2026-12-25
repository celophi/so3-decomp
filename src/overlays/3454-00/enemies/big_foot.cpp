#include "overlays/3454-00/enemies/big_foot.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

s32 func_00473940(void* object0, const char* name);

/** @brief Look up the two animated nodes of the attack's model. */
void BattleBigFootAttack::on_model_created()
{
    void* model = this->model;
    scrolling_part = (Battle358D20Object*)func_00473940(model, (const char*)D_3E3ED0);
    spinning_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3ED8);
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle358E50Object10;
struct Battle358E50Object3;
struct Battle358E50Object5;
class Battle35A620Object11;
struct Battle35A620Object3;
struct Battle35A620Object4;
struct Battle3C83D0Object6;
struct Battle3C8640Object;

extern float D_1B6160[2];
extern u8 D_3E16D0[];
extern u8 D_3E16E0[];
extern u8 D_3E16F0[];
extern u8 D_3E1700[];
extern u8 D_3E1710[];
extern u8 D_3E1720[];
extern u8 D_3E3EE8[];

struct Battle358D20Object
{
    u8 unk00[0x7D0];
    float unk7d0;
};

/** @brief Update the attack: scroll its texture and spin its inner node. */
void BattleBigFootAttack::update()
{
    FieldVec4A angles;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C83D0((Battle3C83D0Object6*)this);
    Battle358D20Object* material_part = scrolling_part;

    if (material_part != 0)
    {
        float time = scroll_time + g_frame_ticks;
        float progress = 0.025f * time;

        if (!(progress <= 1.0f))
        {
            progress -= 1.0f;
            time = 40.0f * progress;
        }

        scroll_time = time;
        material_part->unk7d0 = progress;
    }

    s32 node = spinning_node;

    if (node != 0)
    {
        void* node_rotation = (void*)(node + 0x30);
        ((LibVector4*)&angles)->func_004CDA40((LibVector4*)node_rotation);
        float yaw = angles.y + 0.2617994f * g_frame_ticks;
        angles.y = yaw;

        if (!(yaw < 6.2831855f))
        {
            angles.y = yaw - 6.2831855f;
        }

        lib_quaternion_from_euler((FieldVec4B*)node_rotation, (float*)&angles);
    }
}

class Battle358E50Object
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
    Battle358E50Object10* unk50;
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
    Battle358E50Object5* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x39];
    s8 unk399;
    u8 unk39a[0xBF];
    s8 unk459;
    u8 unk45a[0x1AE];
    s32 unk608;
};

struct Battle358E50Object5
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x6C];
    Battle358E50Object3* unkbf8[50];
    u8 unkcc0[1];
};

class Battle358E50Object2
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

struct Battle358E50Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle358E50Object7
{
    FieldVec4A unk00;
};

struct Battle358E50Object8
{
    FieldVec4A unk00;
};

struct Battle358E50Object10
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle358E50Object3
{
    u8 unk00[0x20];
    u8 unk20[48];
    u16 unk50;
    u16 unk52;
};

struct Battle358E50Object4
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle358E50Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle358E50Object* unk0c;
};

/**
 * @brief Create the spinning attack of big foot and place it.
 * @param self Enemy that acts.
 * @param records Records of the attack.
 * @param shape_mask Shapes that hit in the first hit window, or 0 for no window.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the attack, or null.
 * @param unused Unused.
 * @return Attack, or null if it could not be created.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* create_big_foot_attack(Battle358E50Object5* self, Battle358E50Object6* records, s32 shape_mask, Battle358E50Object7* position,
                             Battle358E50Object8* rotation, s32 parent, Battle358E50Object9* handle, float unused)
{
    s32 mask;
    s32 serial;
    s32 animation_data;
    mask = shape_mask;
    Battle358E50Object* new_attack = (Battle358E50Object*)new (0) BattleBigFootAttack;
    Battle358E50Object* attack = new_attack;

    s32 slot = -1;
    serial = -1;
    s32 pool = -1;

    if (attack != 0)
    {
        attack->unk334 = self->unkb88;
        attack->unk338 = self;
        ((Battle358E50Object2*)&attack->unk290)->func_slot2C();
        s32 action = self->unk561;
        attack->unk358 = 1;
        attack->unk35c = action;
        attack->unk399 = records->unk0c;

        if (position != 0)
        {
            attack->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            attack->unk90 = rotation->unk00;
        }

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            attack->unk50->unk7c = parent;
        }

        s32 animation_index = records->unk04;
        void* records_table = self->unkcc0;

        if (animation_index >= 0)
        {
            animation_data = battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index);
        }
        else
        {
            animation_data = 0;
        }

        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08);
        s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08 + 1) - shape_data);
        attack->unk459 = 1;
        bool has_failed = 1;

        if (attack->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00), animation_data, copied_shape_data, 1) & 0xFF)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, attack, 1, pool);

            if (slot >= 0)
            {
                attack->unk290 = pool;
                attack->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;

                if (mask != 0)
                {
                    Battle358E50Object3* action_data = self->unkbf8[self->unk561];
                    Battle358E50Object4* timing = (Battle358E50Object4*)action_data->unk20;
                    attack->unk350 = (float)(s32)action_data->unk50;
                    add_attack_window((Battle3C8390Object2*)attack, (u8)mask, (float)(u32)timing->unk02, (float)(u32)timing->unk04);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, 0, action_data->unk52);
                }
            }
        }

        if (has_failed)
        {
            attack->func_slot10();
            attack = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = pool;
        handle->unk0c = attack;
    }

    return attack;
}

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run skill 4: hold the motion for five passes with the spinning attack around it and two sounds. */
void BattleBigFootActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        attack.object = 0;
        set_motion_hold((BattlePartSet*)part_set.parts, 0);
        resume_motion((BattlePartSet*)part_set.parts);
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        attack.object = (BattleGeneralAttack*)create_big_foot_attack((Battle358E50Object5*)this, (Battle358E50Object6*)D_3E1710, 4,
                                                                     (Battle358E50Object7*)&position, 0, (s32)model, (Battle358E50Object9*)&attack.slot, 6.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 47.0f))
        {
            set_motion_hold((BattlePartSet*)part_set.parts, 1);
            action_step++;
            action_counter2 = 0;
            *(s32*)((u8*)this + 0x2FB4) = resident_sound_play_at(g_sound, 0x1F9, sound_emitter, 0, 0, 90, 0xBB8);
            sounds[1] = resident_sound_play_at(g_sound, 0x1E4, sound_emitter, 0, 0, 50, 0);
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            action_counter2++;

            if (action_counter2 < 5)
            {
                battle_set_part_frame((BattlePartSet*)part_set.parts, 47.0f);
            }
            else
            {
                for (s32 i = 0; i < 2; i++)
                {
                    s32 sound = *(s32*)((u8*)this + i * 4 + 0x2FB4);

                    if (sound >= 0)
                    {
                        resident_sound_stop(g_sound, sound, 30);
                        *(s32*)((u8*)this + i * 4 + 0x2FB4) = -1;
                    }
                }

                set_motion_hold((BattlePartSet*)part_set.parts, 0);
                attack.object = 0;
                action_step++;
            }

            resume_motion((BattlePartSet*)part_set.parts);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 5: swing the left hand. If it hit, go on with skill 3 once. */
void BattleBigFootActor::update_skill_5()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1720, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 68.0f))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x1E2, this->attack.object->sound_emitter, 0, 0, 0x7F, 0x9C4);
            resident_sound_play_at(g_sound, 0x257, (ResidentSoundEmitter*)left_hand_joint, 0, 0, 90, 0xBB8);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            bool continues = 0;

            if (can_chain_skill != 0)
            {
                BattleGeneralAttack* attack2 = this->attack.get();

                if (is_other_object(attack2, 0) != 0 && attack2->has_hit != 0)
                {
                    continues = 1;
                }
            }

            this->attack.object = 0;

            if (continues)
            {
                action_step = 0;
                set_action(20);
                begin_skill(0);
                can_chain_skill = 0;
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 3: swing the right hand. If it hit, go on with skill 5 once. */
void BattleBigFootActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1700, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 68.0f))
        {
            action_step++;
            resident_sound_play_at(g_sound, 0x1E2, this->attack.object->sound_emitter, 0, 0, 0x7F, 0x9C4);
            resident_sound_play_at(g_sound, 0x257, (ResidentSoundEmitter*)right_hand_joint, 0, 0, 90, 0xBB8);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            bool continues = 0;

            if (can_chain_skill != 0)
            {
                BattleGeneralAttack* attack2 = this->attack.get();

                if (is_other_object(attack2, 0) != 0 && attack2->has_hit != 0)
                {
                    continues = 1;
                }
            }

            this->attack.object = 0;

            if (continues)
            {
                action_step = 0;
                set_action(0x16);
                begin_skill(0);
                can_chain_skill = 0;
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle359870Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleBigFootActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: breathe on the characters from frame 50 to 127. */
void BattleBigFootActor::update_skill_2()
{
    Battle359870Object3 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 50.0f))
        {
            BattleIndexedData* records = &effect_records;
            action_step++;
            s32 node = (s32)control_joint3;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x26), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x1C);
            settings.unk12c = 0x13;
            settings.unk128 = 1;
            settings.unk124 = this;
            this->breath = battle_create_breath(this, &settings, node, 1, 1, 350.0f);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x29));
            }
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 127.0f))
        {
            action_step++;
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle359A20Object3
{
    u8 unk00[0xB0];
    s32 unkb0;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run skill 1: hold the motion and repeat the attack with a chance of 50 percent each time. */
void BattleBigFootActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        set_motion_hold(&part_set, 0);
        resume_motion(&part_set);
        this->attack.object = 0;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E16F0, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 6.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 57.0f))
        {
            action_step++;
            set_motion_hold(&part_set, 1);

            BattleGeneralAttack* target = this->attack.get();

            if (is_other_object(target, 0) != 0)
            {
                start_effect_sequencer(target, (void*)battle_get_indexed_entry(&effect_records, 0x2A), 0);
            }
        }

        break;
    case 2:
        if (is_motion_held(&part_set) != 0)
        {
            if ((battle_random() & 0xFF) <= 0x80)
            {
                battle_set_part_frame(&part_set, 57.0f);

                BattleGeneralAttack* target3 = this->attack.get();

                if (is_other_object(target3, 0) != 0)
                {
                    battle_set_part_frame(&target3->part_set, 57.0f);
                    set_attack_windows_enabled((Battle3C8350Object*)this->attack.object, 1);
                }
            }
            else
            {
                set_motion_hold(&part_set, 0);

                BattleGeneralAttack* attack = this->attack.get();

                if (is_other_object(attack, 0) != 0)
                {
                    BattleSequencer* sequencer = attack->sequencer;

                    if (sequencer != 0)
                    {
                        sequencer->signal7 = 1;
                    }

                    Battle359A20Object3* effect_part = (Battle359A20Object3*)&this->attack.object->unk290;
                    void* sequencer2 = (void*)effect_part->unkb0;

                    if (sequencer2 != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 20);
                        effect_part->unkb0 = 0;
                    }

                    this->attack.object = 0;
                }

                action_step++;
            }

            resume_motion(&part_set);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: show an effect and loop one section, with two sounds. */
void BattleBigFootActor::update_special_attack()
{
    s32 marker;
    s32 marker2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E16E0, (Battle27BD10Object4*)&position,
                                                                 (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            action_step++;
            set_motion_repeat(&part_set, 1);
        }

        break;
    case 2:
        if (get_motion_marker(&part_set, (float*)&marker2))
        {
            action_step++;
            set_motion_repeat(&part_set, 0);
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            effect.object = 0;
        }

        break;
    }

    action_timer += g_frame_ticks;
    u8 sound_count = action_counter2;

    if (sound_count <= 1 && !(action_timer < D_1B6160[sound_count]))
    {
        action_counter2 = sound_count + 1;
        resident_sound_play_at(g_sound, 0x209, sound_emitter, 0, 0, 0x7F, -0x1770);
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Attacks 0 and 1 play the swing of one hand, attack 6 shows an effect. */
void BattleBigFootActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        effect.object = 0;
        action_step = 0;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 60.0f))
            {
                resident_sound_play_at(g_sound, 0x257, (ResidentSoundEmitter*)right_hand_joint, 0, 0, 90, 0xBB8);
                action_step++;
            }

            break;
        }
    }
    else if (action == 1)
    {
        switch (action_step)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 60.0f))
            {
                resident_sound_play_at(g_sound, 0x257, (ResidentSoundEmitter*)left_hand_joint, 0, 0, 90, 0xBB8);
                action_step++;
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E16D0, (Battle27BD10Object4*)&position,
                                                                     (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 38.0f))
            {
                resident_sound_play_at(g_sound, 0x209, sound_emitter, 0, 0, 0x7F, -0x1770);
                action_step++;
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                effect.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Play a motion. Below 30 percent HP the standing motion is replaced by a tired one.
 * @param self Enemy to animate.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the old motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 */
void set_big_foot_motion(BattleBigFootActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 new_motion = motion;

    if (new_motion == 0)
    {
        if ((float)character_hp(self->record) / (float)character_max_hp(self->record) <= 0.3f)
        {
            new_motion = 0x12;
        }
    }

    set_actor_motion(self, new_motion, blend_frames, is_looping, keeps_time);
}
#pragma pop

/**
 * @brief Handle a state change: stop the effects, the breath and the sounds. A new skill may continue once more.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleBigFootActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (new_state == 0xC)
    {
        can_chain_skill = 1;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    if (previous_state == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            s32 sound = sounds[i];

            if (sound >= 0)
            {
                resident_sound_stop(g_sound, sound, 10);
                sounds[i] = -1;
            }
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
