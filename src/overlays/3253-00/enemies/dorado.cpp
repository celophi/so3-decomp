#include "overlays/3253-00/enemies/dorado.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"

struct Battle338840Slots
{
    Battle338840Object12* unk00[8];
    u8 unk20[0x3];
    u8 unk23;
};

class Battle338840Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x58];
    Battle27C5C0Object* unk58;
    u8 unk5c[0x190];
    Battle338840Slots unk1f0;
    u8 unk214[0x54];
    s32 unk268;
    u8 unk26c[0x2FE];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x8D];
    s32 unk600;
    u8 unk604[0x578];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[2279];
    u8 unk2f94_old[0x10];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle338840Object3* unk2fa0;
};

struct Battle338840Object12
{
    u8 unk00[0x202];
    s8 unk202;
};

struct Battle338840Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle338840Object8
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle338840Object3
{
    u8 unk00[0x5C];
    Battle338840Object13* unk58;
    u8 unk5c[0x10];
    FieldVec4A unk70;
    u8 unk80[0x2E0];
    s32 unk360;
    u8 unk364[0x38];
    s8 unk3a9;
    u8 unk39d_old[0x13];
};

struct Battle338840Object13
{
    u8 unk00[0x208];
    s32 unk208;
};

struct Battle338840Object6
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle338840Object9
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/**
 * @brief Rush at the nearest opponents, one after another.
 * @param self Enemy.
 * @param rush_count Number of rushes.
 */
void update_dorado_rush(Battle338840Object4* self, s32 rush_count)
{
    FieldVec4A position;
    FieldVec4A position2;
    Battle338840Object8 direction;
    Battle338840Object9 direction2;

    if (g_battle->status->phase >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->func_slot20(40, 0.0f, 0, 0);
        Battle338840Slots* slots = &self->unk1f0;
        slots->unk00[slots->unk23]->unk202 = 1;
        self->unk570++;
        self->unk571 = 0;
        break;
    case 1:
        Battle338840Object2* timing = (Battle338840Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)&self->unk1f0) < (float)(u32)timing->unk02))
        {
            get_direction_between_nodes(self, self->unk58, (Battle27C5C0Object2*)self->unkb88->sound_emitter, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to((BattleActor*)self, &direction, 0.1f);
            clear_vector((LibVector4*)&position);
            clear_vector((LibVector4*)&position2);
            position2.w = 1.0f;
            self->unk2fa0 =
                (Battle338840Object3*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E5F58, (Battle27BD10Object4*)&position,
                                                                (Battle27BD10Object5*)&position2, 0, (Battle27BD10Object6*)&self->unk2f94, -1.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            if (is_other_object(self->unk2fa0, 0) != 0)
            {
                s32 named48 = self->unk268;
                position.x = 0.75f;
                position.y = 0.57f;
                position.z = 1.07f;
                self->unk2fa0->unk70 = position;
                self->unk2fa0->unk58->unk208 = named48;
                resident_sound_play_at(g_sound, 0x1D6, (ResidentSoundEmitter*)self->unk2fa0->unk58, 0, 0, 0x7F, 0x7D0);
            }

            self->unk570++;
        }

        break;
    case 2:
        Battle338840Object6* timing2 = (Battle338840Object6*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)&self->unk1f0) <= (float)(u32)timing2->unk04))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle338840Object3* effect = self->unk2fa0;

            if (is_other_object(effect, 0) != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
                self->unk2fa0 = 0;
            }
        }

        if (battle_get_part_frame((BattlePartSet*)&self->unk1f0) < (float)(u32)timing2->unk02)
        {
            if (self->unk571 >= rush_count)
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 0);
            }
            else
            {
                void* world = g_battle->app->characters;
                find_nearest_actor((BattleCharacterManager*)world, (Battle273110Object4*)self, (Battle273110Object5*)&self->unkb88,
                                   (character_flags(self->unkb84) & 0x10) != 0);
                BattleActor* opponent = self->unkb88;

                if (opponent == 0)
                {
                    self->unk570 = 100;
                    battle_actor_set_state((Battle2A0720Object4*)self, 0);
                }
                else
                {
                    get_direction_between_nodes(self, self->unk58, (Battle27C5C0Object2*)opponent->sound_emitter, (FieldVec4A*)&direction2);
                    direction2.unk04 = 0;
                    battle_actor_turn_to((BattleActor*)self, &direction2, 0.5f);
                    self->unk600 = 0;
                    self->unk570 = 1;
                    self->unk571++;
                }
            }
        }

        break;
    }

    test_attack_hits((Battle2916B0Object4*)self);
}

/**
 * @brief Fade out the effect.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleDoradoActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleDoradoActor::on_model_created()
{
    switch (record->character_id)
    {
    case 6:
        variant = 0;
        break;
    case 0x7A:
        variant = 1;
        break;
    case 0x7B:
        variant = 2;
        break;
    case 0x7C:
        variant = 3;
        break;
    case 0x7D:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
