#include "overlays/3253-00/enemies/ghostly_hag.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle270480Object4;
struct Battle33DF60Object20;
struct Battle33DF60Object21;
struct Battle33DF60Object26;
struct Battle33DF60Object28;

extern float D_3DE020[];
extern const char D_3E76E0[];
extern u8 D_3E5C40[];
extern u8 D_3E5C50[];
extern u8 D_3E5C70[];
extern u8 D_3E76D8[];

struct Battle33DF60Effect
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x230];
    u8 unk290[0xA4];
    s32 unk334;
    u8 unk338[0x118];
    FieldVec4A unk460;
    u8 unk470[0x78];
    float unk4e8;
    u8 unk4ec[0xC];
    s8 unk4f8;
    s8 unk4f9;
};

struct Battle33DF60Slot
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle33DF60Effect* unk0c;
};

struct Battle33DF60Object19
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x3C];
    u8 unk90[352];
    u8 unk1f0[0x37A];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x106];
    float unk678;
    u8 unk67c[0x500];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x70];
    Battle33DF60Object26* unkbf8[2283];
    u8 unk2fa4_old[0x10];
    Battle33DF60Slot unk2fa4[4];
};

struct Battle33DF60Object26
{
    u8 unk00[0x20];
    u16 unk20;
    u16 unk22;
    u16 unk24;
};

struct Battle33DF60Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

class Battle33DF60Object4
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

struct Battle33DF60Object20
{
    u8 unk00[0x78];
    Battle33DF60Object21* unk78[1];
};

struct Battle33DF60Object21
{
    u8 unk00[0xB84];
    Battle33DF60Object28* unkb84;
};

struct Battle33DF60Object28
{
    u8 unk00[0x2];
    s16 unk02;
};

float func_004E8EE0(void* object0, const void* object1);

void set_model_render_mode(Battle270480Object4* self, u8 value);

/** @brief Run skill 1: let four balls appear and send each at a random opponent. */
void BattleGhostlyHagActor::update_skill_1()
{
    Battle33DF60Object19* self = (Battle33DF60Object19*)this;
    FieldVec4A color;
    FieldVec4A joint_position;
    FieldVec4A rotation;
    FieldVec4A color2;
    s32 candidates[11];
    FieldVec4A roll;
    FieldVec4A ball_offset;

    if (g_battle->status->phase >= 5)
    {
        for (s32 i = 0; i < 4; i++)
        {
            self->unk2fa4[i].unk0c = 0;
        }

        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
    {
        Battle33DF60Object3* timing = (Battle33DF60Object3*)&self->unkbf8[self->unk561]->unk20;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            clear_vector((LibVector4*)&color);
            Battle33DF60Object4* bone = (Battle33DF60Object4*)func_004A0B70(self->unk50, D_3E76D8);

            if (bone == 0)
            {
                func_115C20(200, D_3E76E0, 0x18A89, 0, 0, 0, 0);
            }

            if (bone->unk61 == 0)
            {
                bone->func_slot60();
            }

            for (s32 i = 0; i < 4; i++)
            {
                joint_position.x = bone->unk9c;
                joint_position.y = bone->unkac;
                joint_position.z = bone->unkbc;
                joint_position.y -= 15.0f * i;
                joint_position.w = 1.0f;
                ball_offset.y = D_3DE020[i];
                ball_offset.x = 0.0f;
                ball_offset.z = 0.0f;
                ball_offset.w = 1.0f;
                FieldVec4A* angles = &ball_offset;
                func_004E8EE0(&rotation, angles);
                vu0_quaternion_multiply_assign((FieldVec4B*)&rotation, (FieldVec4B*)self->unk90);
                self->unk2fa4[i].unk0c = (Battle33DF60Effect*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)D_3E5C50, 500.0f,
                                                                                         (Battle27B490Object7*)&joint_position, (Battle27B490Object8*)&rotation,
                                                                                         &color, (Battle27B490Object9*)&self->unk2fa4[i]);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa4[i].unk08, self->unk2fa4[i].unk00,
                                            self->unk2fa4[i].unk04) == 0)
                {
                    self->unk2fa4[i].unk00 = -1;
                    self->unk2fa4[i].unk04 = -1;
                    self->unk2fa4[i].unk08 = -1;
                    self->unk2fa4[i].unk0c = 0;
                }

                if (is_other_object(self->unk2fa4[i].unk0c, 0) != 0)
                {
                    self->unk2fa4[i].unk0c->unk4f8 = 0;
                    set_model_render_mode((Battle270480Object4*)self->unk2fa4[i].unk0c, 2);
                    battle_effect_body_set_color((Battle270810Object6*)self->unk2fa4[i].unk0c, &color);
                    Battle33DF60Effect* effect = self->unk2fa4[i].unk0c;
                    effect->unk4e8 = 30.0f;
                    effect->unk4f9 = 1;
                    set_hit_flash((Battle3B4160Object*)self->unk2fa4[i].unk0c->unk290, 2, 0);
                }
            }

            self->unk678 = 0.0f;
            self->unk570++;
        }

        break;
    }
    case 1:
    {
        float alpha;

        if (self->unk678 < 30.0f)
        {
            alpha = self->unk678 / 30.0f;
            self->unk678 += g_frame_ticks;
        }
        else
        {
            self->unk570++;
            alpha = 1.0f;
        }

        color2.x = 1.0f;
        color2.y = 1.0f;
        color2.z = 1.0f;
        color2.w = alpha;

        for (s32 i = 0; i < 4; i++)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa4[i].unk08, self->unk2fa4[i].unk00, self->unk2fa4[i].unk04) ==
                0)
            {
                self->unk2fa4[i].unk00 = -1;
                self->unk2fa4[i].unk04 = -1;
                self->unk2fa4[i].unk08 = -1;
                self->unk2fa4[i].unk0c = 0;
            }

            if (is_other_object(self->unk2fa4[i].unk0c, 0) != 0)
            {
                battle_effect_body_set_color((Battle270810Object6*)self->unk2fa4[i].unk0c, &color2);
            }
        }

        if ((s32)battle_get_part_frame((BattlePartSet*)self->unk1f0) % 10 == 0)
        {
            resident_sound_play_at(g_sound, 0x168, (ResidentSoundEmitter*)(func_004A0B70(self->unk50, D_3E76D8)), 0, 0, 70, -0x1388);
        }

        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    {
        Battle33DF60Object3* timing = (Battle33DF60Object3*)&self->unkbf8[self->unk561]->unk20;
        s32 i = self->unk570 - 2;

        float start = (float)(u32)timing->unk04 + 6.0f * i;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < start))
        {
            BattleState* world = g_battle;
            Battle33DF60Object20* pool = (Battle33DF60Object20*)world->app->characters;
            u32 count = 0;
            s32 side = (read_character_flags(self->unkb84) & 0x10) == 0 ? 0 : 1;

            for (s32 j = 0; j < 11; j++)
            {
                Battle33DF60Object21* member = pool->unk78[j];

                if (member != 0 && side == member->unkb84->unk02 && !battle_actor_is_down((BattleActor*)member) &&
                    !is_out_of_battle((const BattleObjectB84*)member))
                {
                    candidates[count++] = (s32)member;
                }
            }

            if (count != 0)
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa4[i].unk08, self->unk2fa4[i].unk00,
                                            self->unk2fa4[i].unk04) == 0)
                {
                    self->unk2fa4[i].unk00 = -1;
                    self->unk2fa4[i].unk04 = -1;
                    self->unk2fa4[i].unk08 = -1;
                    self->unk2fa4[i].unk0c = 0;
                }

                if (is_other_object(self->unk2fa4[i].unk0c, 0) != 0)
                {
                    s32 chosen = candidates[battle_random() % count];
                    Battle33DF60Effect* effect = self->unk2fa4[i].unk0c;
                    effect->unk334 = chosen;
                    init_flight_homing((FlightHoming*)&self->unk2fa4[i].unk0c->unk460, 2, (FieldVec4A*)D_3E5C70, 65535.0f);
                    Battle33DF60Effect* effect2 = self->unk2fa4[i].unk0c;
                    effect2->unk4f8 = 1;
                    roll.x = 30.0f + 20.0f * battle_random_fraction();
                    roll.y = 0.0f;
                    roll.z = roll.x;
                    resident_sound_play_at(g_sound, 0x1D3, self->unk2fa4[i].unk0c->unk58, 0, 0, 0x7F, 0);
                    Battle33DF60Effect* effect3 = self->unk2fa4[i].unk0c;
                    effect3->unk460 = roll;
                    self->unk2fa4[i].unk0c = 0;
                }
            }

            self->unk570++;
        }
        else if ((s32)battle_get_part_frame((BattlePartSet*)self->unk1f0) % 10 == 0)
        {
            resident_sound_play_at(g_sound, 0x168, (ResidentSoundEmitter*)(func_004A0B70(self->unk50, D_3E76D8)), 0, 0, 70, -0x1388);
        }

        break;
    }
    }

    ((BattleEnemyActor*)self)->BattleEnemyActor::update_skill_1();
}

/** @brief Run the long attack. */
void BattleGhostlyHagActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5C40, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);
            action_step++;
            break;
        default:
            if (!!battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
            {
                attack.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/** @brief Update the hag like any other enemy. */
void BattleGhostlyHagActor::update()
{
    if (flag546 != 0)
    {
        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief Fade out the balls and the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleGhostlyHagActor::on_state_change(u8 new_state, u8 previous_state)
{
    for (s32 i = 0; i < 4; i++)
    {
        BattleEffect* effect = flights[i].get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            flights[i].object = 0;
            unk2fe4[i] = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the balls. */
void BattleGhostlyHagActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x41:
        variant = 0;
        break;
    case 0x18E:
        variant = 1;
        break;
    case 0x18F:
        variant = 2;
        break;
    case 400:
        variant = 3;
        break;
    case 0x191:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
