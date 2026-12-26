#include "overlays/3454-00/skills/gravity_bullet.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/gravity_bullet_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleGravityBulletEffect;

extern u8 D_160E50[];
extern u8 D_160E74[];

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
void* func_002D9510(Battle2D9510Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160E50;
    self->unk2a8 = (s32)D_160E74;
    self->unk464 = 0;
    self->unk460 = 0x401A7B96;
    self->unk478 = 1;
    return self;
}

/**
 * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
 */
void BattleMariaActor::update_gravity_bullet_skill()
{
    float marker;
    FieldVec4A direction;
    FieldVec4A start_position;
    FieldVec4A own_position;
    Battle2B2050Object2 flash_color;
    BattleGravityBulletEffect* current_effect;

    switch (action_step)
    {
    case 0:
        stop_maria_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        unkcc0 = 0;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, (u8)0);
        action_step++;
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 7));
        BattleGravityBulletEffect* made = new (0) BattleGravityBulletEffect;
        BattleGravityBulletEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->has_filters = 1;
            ((FieldVec4B*)&sound_emitter->orientation)->lib_quaternion_inverse_z_direction(&direction);
            effect->direction = direction;
            effect->takes_rotation_direction = 0;
            LibTransform* gun_node = (LibTransform*)control_joint3;

            if (!gun_node->matrix_ready)
            {
                gun_node->update_transform_matrix();
            }

            start_position.x = gun_node->transform.m[0][3];
            start_position.y = gun_node->transform.m[1][3];
            start_position.z = gun_node->transform.m[2][3];
            start_position.w = 1.0f;
            own_position = position;
            start_position.y = own_position.y - 122.0f;
            start_position.x += 60.0f * direction.x;
            start_position.z += 60.0f * direction.z;
            effect->position = start_position;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                effect->unk458[0] = 0;
                current_effect = (BattleGravityBulletEffect*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 4);
                effect->ground_effect_data[0] = battle_get_indexed_entry((BattleIndexedData*)ability_data, 3);
                effect->ground_effect_data[1] = (s32)current_effect;

                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    effect_slot = manager->add(effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_bonus;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 8), 0);
                        gravity_bullet_effect.pool = 2;
                        gravity_bullet_effect.slot = effect_slot;
                        gravity_bullet_effect.serial = manager->get_serial(2, effect_slot);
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

        gravity_bullet_effect.object = effect;
        break;
    case 1:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            current_effect = (BattleGravityBulletEffect*)gravity_bullet_effect.object;

            if (current_effect != 0)
            {
                current_effect->second_step = 1;
                current_effect->timer = 0;
                create_gravity_bullet_rings((BattleGravityBulletEffect*)current_effect);
            }

            action_step++;
            flash_color.unk00 = 200.0f;
            flash_color.unk04 = 32.0f;
            flash_color.unk0c = 128.0f;
            flash_color.unk08 = 200.0f;
            create_muzzle_flash((Battle2D6F30Object5*)&flash_color);
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
