#include "overlays/3454-00/skills/last_ditch.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2BF390Object
{
    u8 unk00[0x600];
    FieldVec4A unk600;
    s32 unk610;
};

struct Battle2BF390Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor and remember it and the point of contact.
 * @param self Hit effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_last_ditch(Battle2BF390Object* self, void* origin, Battle2BF390Object2* point, void* hit_actor)
{
    apply_attack_window_hit((Battle3C7E70Object3*)self, origin, point, hit_actor);
    self->unk600 = point->unk00;
    self->unk610 = (s32)hit_actor;
}

class Battle2B2050Object;
struct Battle2BF720Object2;
class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2BF560Object;
class Battle2BF720Object3;

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Keep the hit effect in front of the attacker's head, and release it when the motion has passed the frame 245.
 */
void BattleLastDitchEffect::update()
{
    FieldVec4A position;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C83D0((Battle3C83D0Object6*)this);
        LibTransform* head_joint = (LibTransform*)((Battle2B2050Object*)((BattleActor*)unk338)->head_joint);

        if (!head_joint->matrix_ready)
        {
            head_joint->update_transform_matrix();
        }

        position.x = head_joint->transform.m[0][3];
        position.y = head_joint->transform.m[1][3];
        position.z = head_joint->transform.m[2][3];
        position.w = 1.0f;
        position.x += 50.0f * direction.x;
        position.z += 50.0f * direction.z;
        this->position = position;
        float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);

        if (!(frame < 245.0f) && frame < 265.0f)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
}

struct ConstantByteSetterOwnertext_002BF510
{
    u8 unk00[0x39D];
    u8 unk39d;
};

struct NestedWordResultOwnertext_002BF510
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x1DC];
    u32 unk230;
    u32 unk234;
    u8 unk238[0x228];
    u32 unk460;
    u8 unk464[0x10];
    u32 unk474;
};

/**
 * @brief Load the attack and set one more kind of target it can hit.
 * @param self Hit effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_last_ditch(BattleLastDitchEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_general_attack((Battle3C8640Object*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    self->hit_target_flags |= 0x80;
    return 1;
}

struct Battle2BF560Object3 : public BattlePlayerActor
{
    Battle2BF560Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2BF560Object
{
    u8 unk00[0x610];
    s32 unk610;
};

/**
 * @brief Check whether the actor that was hit is still in front of Roger and can be hit.
 * @param self Roger.
 * @param uses_body Nonzero to test in front of the body, 0 to test in front of the head.
 * @return Nonzero if it is still there.
 */
u8 is_last_ditch_target_held(Battle2BF560Object3* self, u8 uses_body)
{
    FieldVec4A position;
    FieldVec4A forward;
    Battle2BF560Object* effect = self->unk2ec0;

    if (effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2ec6, self->unk2ec4, self->unk2ec8);

        if (is_loaded)
        {
            void* hit_actor = (void*)effect->unk610;

            if (is_actor_invincible((BattleActor*)hit_actor) != 0 || battle_actor_is_down((BattleActor*)hit_actor) ||
                is_out_of_battle((const BattleObjectB84*)hit_actor))
            {
                return 0;
            }

            func_004CCBE0(&self->rotation, &forward);

            if (uses_body == 0)
            {
                Battle2B2050Object* head_joint = (Battle2B2050Object*)self->head_joint;

                if (head_joint->unk61 == 0)
                {
                    head_joint->func_slot60();
                }

                position.x = head_joint->unk9c;
                position.y = head_joint->unkac;
                position.z = head_joint->unkbc;
                position.w = 1.0f;
            }
            else
            {
                position = self->position;
                float reach = 20.0f + self->radius;
                position.x += forward.x * reach;
                float height = self->height;
                position.y -= 0.8f * height;
                position.z += forward.z * reach;
            }

            vu0_move_along_xyz(&position, &position, &forward, 35.0f);
            return battle_point_near_actor((Battle3ACC50Object*)&position, (Battle3ACC50Object2*)hit_actor, 45.0f);
        }

        self->unk2ec0 = 0;
    }

    return 0;
}

struct Battle2BF720Object8
{
    u8 unk00[0x8];
};

struct Battle2BF720Object9
{
    Battle2BF720Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

class Battle2BF720Object5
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
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x4C];
    u8 unk570;
    u8 unk571;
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
    Battle2BF720Object8 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2BF720Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x2C];
    Battle2BF720Object9 unk2ef8[1];
};

struct Battle2BF720Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

class Battle2BF720Object3
{
public:
    virtual void func_slot08(s32 value0);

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
    Battle2BF720Object5* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x25E];
    u8 unk5f6;
    u8 unk5f7[0x19];
    void* unk610;
};

struct Battle2BF720Object6
{
    float unk00;
    s32 unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle2BF720Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle2BF720Object3* unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2BF720Object5* unk20;
    Battle2BF720Object5* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

/**
 * @brief Update the ability in which Roger throws himself at the target.
 *
 * After a hit he holds the target, keeps it from acting and throws it away at the end. After a miss he lands and slides through the dust.
 *
 * @param self Roger.
 */
void update_last_ditch_skill(Battle2BF720Object5* self)
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2BF720Object6 velocity;
    FieldVec4A zero;
    Battle2BF720Object7 settings;
    FieldVec4A zero2;
    FieldVec4A throw_velocity;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* sequencer = (void*)self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ef8[i].unk06,
                                                         (s32)self->unk2ef8[i].unk04, self->unk2ef8[i].unk08);

                if (is_loaded)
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
        self->unk570 = 1;
        void* sequencer2 = (void*)self->unkbb8;

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
            self->unkbb8 = 0;
        }

        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        Battle2BF720Object3* new_effect = (Battle2BF720Object3*)new (0) BattleLastDitchEffect;
        Battle2BF720Object3* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 index = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = index;
            effect->unk60 = position = self->unk60;
            effect->unk90 = rotation = self->unk90;
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record, (s32)1);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record, (s32)2) - source);
            bool has_failed = 1;

            if (copy != 0)
            {

                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk394 = chain_rate;
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        effect->unk350 = 20.0f;
                        add_attack_window((Battle3C8390Object2*)effect, (s32)4, (float)50.0f, (float)64.0f);
                        self->unk2ec6 = 2;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot);
                    }
                }
            }

            if (has_failed)
            {
                if (effect != 0)
                {
                    effect->func_slot08(1);
                }

                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = effect;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
            self->unk570 = 2;
            func_004CCBE0(&self->unk90, &velocity);
            velocity.unk04 = 0;
            velocity.unk00 *= 75.0f;
            velocity.unk08 *= 75.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
            return;
        }
    default:
        break;
    case 2:
        Battle2BF720Object3* effect2 = self->unk2ec0;

        if (effect2 != 0)
        {
            bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded2)
            {
                if (effect2->unk5f6 != 0)
                {
                    skip_motion_movement((BattlePartSet*)self->unk1f0);
                    resume_motion((BattlePartSet*)self->unk1f0);
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)65.0f);
                    self->unk570 = 3;
                    self->unk571 = 0;
                    clear_vector((LibVector4*)&zero);
                    knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero, 0, 1);
                    battle_set_part_frame((BattlePartSet*)effect2->unk1f0, (float)65.0f);
                    battle_actor_turn_to_actor((BattleActor*)self, (BattleActor*)effect2->unk610, (float)0.0f);
                    s32 record2 = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                    settings.unk1c = 0;
                    void* effect_data = (void*)record2;
                    settings.unk18 = 0;
                    settings.unk10 = 0;
                    settings.unk14 = 0;
                    settings.unk04 = 3;
                    effect2 = (Battle2BF720Object3*)((u8*)effect2 + 0x600);
                    settings.unk08 = 4;
                    settings.unk0c = effect2;
                    settings.unk30 = 0;
                    settings.unk00 = (s32)effect_data;
                    settings.unk14 = (s32)&self->unk90;
                    settings.unk20 = self;
                    settings.unk24 = self;
                    create_effect_from_settings((Battle3AC3F0Object5*)&settings);
                    void* sequencer3 = (void*)self->unkbb8;

                    if (sequencer3 != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 20);
                        self->unkbb8 = 0;
                    }

                    self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)effect_data, (s32)8));
                    return;
                }

                goto block_37;
            }

            self->unk2ec0 = 0;
        }

    block_37:

        if (is_motion_held((BattlePartSet*)self->unk1f0))
        {
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            resume_motion((BattlePartSet*)self->unk1f0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)265.0f);
            self->unk570 = 5;
            self->unk571 = 0;
            clear_vector((LibVector4*)&zero2);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero2, 0, 1);

            if (effect2 != 0)
            {
                battle_set_part_frame((BattlePartSet*)effect2->unk1f0, (float)265.0f);
                self->unk2ec0 = 0;
            }

            void* sequencer4 = (void*)self->unkbb8;

            if (sequencer4 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 20);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (int)battle_start_sequencer(
                self, (void*)battle_get_indexed_entry(
                          (BattleIndexedData*)(void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)9));
            return;
        }

        break;
    case 3:
        Battle2BF720Object3* effect3 = self->unk2ec0;

        if (effect3 != 0)
        {
            bool is_loaded3 = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded3)
            {
                void* hit_actor = effect3->unk610;

                if (battle_actor_is_down((BattleActor*)hit_actor) || is_out_of_battle((const BattleObjectB84*)hit_actor) ||
                    is_actor_invincible((BattleActor*)hit_actor) != 0 || !is_last_ditch_target_held((Battle2BF560Object3*)self, (u8)0))
                {
                    skip_motion_movement((BattlePartSet*)self->unk1f0);
                    resume_motion((BattlePartSet*)self->unk1f0);
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)126.0f);
                    Battle2BF720Object3* effect4 = self->unk2ec0;

                    if (effect4 != 0)
                    {
                        bool is_loaded4 =
                            battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                        if (is_loaded4)
                        {
                            battle_set_part_frame((BattlePartSet*)effect4->unk1f0, (float)126.0f);
                        }

                        self->unk2ec0 = 0;
                        self->unk2ec6 = -1;
                        self->unk2ec4 = -1;
                        self->unk2ec8 = -1;
                    }

                    self->unk570 = 4;
                    return;
                }

                goto block_57;
            }

            self->unk2ec0 = 0;
        }

    block_57:

        if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < 126.0f)
        {
            self->unk570 = 4;
            return;
        }

        break;
    case 4:
        Battle2BF720Object3* effect5 = self->unk2ec0;

        if (effect5 != 0)
        {
            bool is_loaded5 = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded5)
            {
                void* hit_actor2 = effect5->unk610;

                if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < 170.0f)
                {
                    if (is_last_ditch_target_held((Battle2BF560Object3*)self, (u8)1))
                    {
                        if (g_battle->status->phase <= 4 && !get_actor_disable_flags((BattleActor*)hit_actor2) &&
                            is_actor_invincible((BattleActor*)hit_actor2) == 0 && !battle_actor_is_down((BattleActor*)hit_actor2) &&
                            !is_out_of_battle((const BattleObjectB84*)hit_actor2))
                        {
                            func_002AAA10((Battle2AAA10Object*)hit_actor2);
                        }
                        else if (battle_actor_is_down((BattleActor*)hit_actor2) || is_out_of_battle((const BattleObjectB84*)hit_actor2) ||
                                 is_actor_invincible((BattleActor*)hit_actor2) != 0)
                        {
                            skip_motion_movement((BattlePartSet*)self->unk1f0);
                            resume_motion((BattlePartSet*)self->unk1f0);
                            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)126.0f);
                            Battle2BF720Object3* effect6 = self->unk2ec0;

                            if (effect6 != 0)
                            {
                                bool is_loaded6 = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4,
                                                                          self->unk2ec8);

                                if (is_loaded6)
                                {
                                    battle_set_part_frame((BattlePartSet*)effect6->unk1f0, (float)126.0f);
                                }

                                self->unk2ec0 = 0;
                                self->unk2ec6 = -1;
                                self->unk2ec4 = -1;
                                self->unk2ec8 = -1;
                            }
                        }
                    }
                    else
                    {
                        skip_motion_movement((BattlePartSet*)self->unk1f0);
                        resume_motion((BattlePartSet*)self->unk1f0);
                        battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)126.0f);
                        Battle2BF720Object3* effect7 = self->unk2ec0;

                        if (effect7 != 0)
                        {
                            bool is_loaded7 =
                                battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                            if (is_loaded7)
                            {
                                battle_set_part_frame((BattlePartSet*)effect7->unk1f0, (float)126.0f);
                            }

                            self->unk2ec0 = 0;
                            self->unk2ec6 = -1;
                            self->unk2ec4 = -1;
                            self->unk2ec8 = -1;
                        }
                    }
                }
                else if (!battle_actor_is_down((BattleActor*)hit_actor2) && !is_out_of_battle((const BattleObjectB84*)hit_actor2) &&
                         is_actor_invincible((BattleActor*)hit_actor2) == 0)
                {
                    self->unk2ec0 = 0;
                    func_004CCBE0(&self->unk90, &throw_velocity);
                    throw_velocity.x *= 18.0f;
                    throw_velocity.y = -15.0f;
                    throw_velocity.z *= 18.0f;
                    battle_actor_set_state((Battle2A0720Object4*)hit_actor2, 6);
                    knock_back_actor((Battle2928D0Object2*)hit_actor2, (Battle2928D0Object3*)&throw_velocity, 1, 1);
                }
                else
                {
                    skip_motion_movement((BattlePartSet*)self->unk1f0);
                    resume_motion((BattlePartSet*)self->unk1f0);
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)126.0f);
                    Battle2BF720Object3* effect8 = self->unk2ec0;

                    if (effect8 != 0)
                    {
                        bool is_loaded8 =
                            battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                        if (is_loaded8)
                        {
                            battle_set_part_frame((BattlePartSet*)effect8->unk1f0, (float)126.0f);
                        }

                        self->unk2ec0 = 0;
                        self->unk2ec6 = -1;
                        self->unk2ec4 = -1;
                        self->unk2ec8 = -1;
                    }
                }
            }
            else
            {
                self->unk2ec0 = 0;
            }
        }

        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->unkcd1 = 0;
            void* sequencer5 = (void*)self->unkbb8;

            if (sequencer5 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer5, 3);
                self->unkbb8 = 0;
                return;
            }
        }

        break;
    case 5:
        if (self->unk571 == 0)
        {
            float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);

            if (!(frame < 270.0f))
            {
                func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)((void*)&self->unk60), (s32)2, self->unk520);

                if (!(frame < 295.0f))
                {
                    self->unk571 = 1;
                }
            }
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer6 = (void*)self->unkbb8;

            if (sequencer6 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer6, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleLastDitchEffect::~BattleLastDitchEffect()
{
}
