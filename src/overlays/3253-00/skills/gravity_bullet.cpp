#include "overlays/3253-00/skills/gravity_bullet.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/gravity_bullet_object.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/vector.h"

class Battle2B2050Object;
class BattleGeneralAttack;
struct BattleIndexedData;

/** @brief Destroy the object. */
BattleGravityBulletEffect::~BattleGravityBulletEffect()
{
}

/**
 * @brief Construct the bullet with its start speed and without an effect on the ground.
 * @param self Memory of the effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
/**
 * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
 */
void BattleMariaActor::update_gravity_bullet_skill()
{
    float marker;
    s32 particle_data;

    switch (action_step)
    {
    case 0:
    {
        stop_maria_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        unkcc0 = 0;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        motion_player.set_repeat(0);
        action_step++;

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 7));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (62, g_gravity_villet_cpp_name) BattleDebugText, g_gravity_villet_sequencer_text);
        }

        BattleGravityBulletEffect* effect = new (67, g_gravity_villet_cpp_name) BattleGravityBulletEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            effect->set_attack(2, ability);
            effect->has_filters = 1;
            FieldVec4A direction;
            ((FieldVec4B*)((void*)((s32)sound_emitter + 0x30)))->lib_quaternion_inverse_z_direction(&direction);
            effect->direction = direction;
            effect->takes_rotation_direction = 0;
            Battle2B2050Object* gun_node = (Battle2B2050Object*)control_joint3;
            check_node(gun_node, 85, g_gravity_villet_cpp_name);

            if (gun_node->unk61 == 0)
            {
                gun_node->func_slot60();
            }

            FieldVec4A position;
            position.x = gun_node->unk9c;
            position.y = gun_node->unkac;
            position.z = gun_node->unkbc;
            position.w = 1.0f;
            FieldVec4A own_position = this->position;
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
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->pool = 2;
                        has_failed = 0;
                        effect->slot = slot;
                        ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(data, 8), 0);
                        gravity_bullet_effect.pool = 2;
                        gravity_bullet_effect.slot = slot;
                        gravity_bullet_effect.serial = manager->get_serial(2, slot);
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
            battle_show_debug_text(new (132, g_gravity_villet_cpp_name) BattleDebugText, g_gravity_villet_object_text);
        }

        gravity_bullet_effect.object = effect;
        break;
    }
    case 1:
        motion_player.get_marker(&marker);

        if (!(marker < 1.0f))
        {
            BattleEffect* effect = gravity_bullet_effect.object;

            if (effect != 0)
            {
                effect->second_step = 1;
                effect->timer = 0;
                create_gravity_bullet_rings(effect);
            }

            action_step++;
            FieldVec4A color(200.0f, 32.0f, 200.0f, 128.0f);
            create_muzzle_flash(&color);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
