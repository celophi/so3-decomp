#include "overlays/3253-00/enemies/yuanti.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/system/battle_setup.h"

extern const char D_3E7B08[];
extern const char D_3E7B20[];

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

class BattleEnemyActor;
struct Obj27E060;

extern u8 D_3E5370[];

struct Battle351F70Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleYuantiActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x38];
};

/** @brief Run skill 1: breathe on the characters between two markers of the motion. */
void BattleYuantiActor::update_skill_1()
{
    float marker;
    float marker2;
    Battle351F70Object3 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        this->effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5370, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                     (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        void* effect = (void*)(s32)this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            loop_motion_section((BattleActor*)effect, 3, 3, 3, 0);
        }

        loop_motion_section(this, 3, 3, 3, 0);
        action_step++;
        break;
    case 1:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 3.0f))
        {
            BattleIndexedData* records = &effect_records;
            action_step++;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x16), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x13);
            settings.unk124 = this;
            settings.unk12c = 0x12;
            settings.unk128 = 1;
            this->breath = battle_create_breath(this, &settings, (s32)control_joint3, 2, 1, 250.0f);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x17));
            }

            if (this->breath == 0)
            {
                battle_show_debug_text(new (154, D_3E7B08) BattleDebugText, D_3E7B20);
            }
        }

        break;
    case 2:
        get_motion_marker(&part_set, &marker2);

        if (!(marker2 < 4.0f))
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

/**
 * @brief Handle a state change: stop the breath and let the effect of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleYuantiActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleEffect* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            this->effect.object = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleYuantiActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x43:
        variant = 0;
        break;
    case 0x196:
        variant = 1;
        break;
    case 0x197:
        variant = 2;
        break;
    case 0x198:
        variant = 3;
        break;
    case 0x199:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
