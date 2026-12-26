#include "overlays/3253-00/skills/gravity_bullet.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/gravity_bullet_object.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleGeneralAttack;
struct BattleIndexedData;

extern u8 D_15C450[];
extern u8 D_15C474[];

float func_004E7600(void* object0, void* object1);

/** @brief Destroy the object. */
BattleGravityBulletEffect::~BattleGravityBulletEffect()
{
}

struct Battle2D9510Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x10];
    s8 unk478;
};

/**
 * @brief Construct the bullet with its start speed and without an effect on the ground.
 * @param self Memory of the effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
/**
 * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
 * @param self Maria.
 */
void update_gravity_bullet_skill(BattleMariaActor* self)
{
    float marker;
    s32 particle_data;

    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->unkcc0 = 0;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (62, D_3E3C40) BattleDebugText, D_3E3C60);
        }

        BattleGravityBulletEffect* effect = new (67, D_3E3C40) BattleGravityBulletEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            effect->has_filters = 1;
            FieldVec4A direction;
            func_004E7600((void*)((s32)self->sound_emitter + 0x30), &direction);
            effect->direction = direction;
            effect->takes_rotation_direction = 0;
            Battle2B2050Object* gun_node = (Battle2B2050Object*)self->control_joint3;
            check_node(gun_node, 85, D_3E3C40);

            if (gun_node->unk61 == 0)
            {
                gun_node->func_slot60();
            }

            FieldVec4A position;
            position.x = gun_node->unk9c;
            position.y = gun_node->unkac;
            position.z = gun_node->unkbc;
            position.w = 1.0f;
            FieldVec4A own_position = self->position;
            position.y = own_position.y - 122.0f;
            position.x += 60.0f * direction.x;
            position.z += 60.0f * direction.z;
            effect->position = position;
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                effect->unk458[0] = 0;
                particle_data = battle_get_indexed_entry(data, 4);
                effect->smoke_model_data = battle_get_indexed_entry(data, 3);
                effect->smoke_particle_data = particle_data;

                if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->pool = 2;
                        has_failed = 0;
                        effect->slot = slot;
                        start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(data, 8), 0);
                        self->gravity_bullet_effect.pool = 2;
                        self->gravity_bullet_effect.slot = slot;
                        self->gravity_bullet_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (132, D_3E3C40) BattleDebugText, D_3E3C80);
        }

        self->gravity_bullet_effect.object = effect;
        break;
    }
    case 1:
        get_motion_marker(&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            BattleEffect* effect = self->gravity_bullet_effect.object;

            if (effect != 0)
            {
                effect->second_step = 1;
                effect->timer = 0;
                create_gravity_bullet_rings(effect);
            }

            self->action_step++;
            FieldVec4A color(200.0f, 32.0f, 200.0f, 128.0f);
            create_muzzle_flash(self, &color);
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
