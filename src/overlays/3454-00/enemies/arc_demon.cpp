#include "overlays/3454-00/enemies/arc_demon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;
struct ObjAE500;

struct Battle367A10Object2;
struct Battle3690E0Object6;

extern u8 D_3E11F0[];
extern u8 D_3E1200[];
extern u8 D_3E1210[];
extern u8 D_3E1220[];
extern u8 D_3E1230[];
extern u8 D_3E1240[];
extern u8 D_3E1320[];

s32 func_0010CAA0(s32 value0);

struct Battle367A10Object5
{
    FieldVec4A unk00;
    u8 unk10[0x68];
    Battle367A10Object2* unk78[1];
};

struct Battle367A10Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    u8 unk698[1];
};

struct Battle367A10Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x2A5A];
    float unk2fbc[1];
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within a radius of a point, each one again only after 30 ticks.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_arc_demon(Battle367A10Object4* self, Battle367A10Object5* position, float radius)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A actor_center;
    s32 i = 0;
    center = position->unk00;
    BattleState* battle = g_battle;
    position = (Battle367A10Object5*)battle->app->characters;

    while (i < 0xB)
    {
        Battle367A10Object2* actor = position->unk78[i];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !((BattleActor*)actor)->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            float time_left = self->unk2fbc[i];

            if (time_left <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center, (BattleActor*)actor, radius))
                {
                    actor_center = actor->unk60;
                    float height = *(float*)((u8*)actor + 0x698);
                    actor_center.y -= 0.5f * height;
                    contact = actor_center;
                    contact.x = center.x - contact.x;
                    contact.y = center.y - contact.y;
                    contact.z = center.z - contact.z;
                    contact.w = center.w;
                    func_004CF5E0(&contact);
                    vu0_scale_and_add_xyz(&contact, &contact, &actor_center, actor->unk520);
                    battle_apply_attack_hit(self, actor, &contact, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fbc[i] = 30.0f;
                }
            }
            else
            {
                self->unk2fbc[i] = time_left - D_1B6688;
            }
        }

        i++;
    }
}

struct Battle367BF0Object
{
    s32 unk00;

    s32 get_unk00() const
    {
    return unk00;
    }

    s32 unk04;
    u8 unk08;
    u8 unk09[0x3];
};

struct Battle367BF0Object2
{
    s32 unk00;

    s32 get_unk00() const
    {
    return unk00;
    }
};

/**
 * @brief Replace the hit windows of the attack by those of a table that lie in a part of the motion.
 * @param attack Attack to change.
 * @param first_frame Frame the windows must reach, or 0.
 * @param last_frame Last frame a window may start at, or 0.
 */
void BattleArcDemonActor::set_arc_demon_attack_windows(BattleGeneralAttack* attack, s32 first_frame, s32 last_frame)
{
    if (is_other_object(this->attack.get(), 0) != 0)
    {
        Battle367BF0Object* window = ((Battle367BF0Object*)D_3E1240);
        set_attack_windows_enabled(attack, 0);
        attack->window_count = 0;
        Battle367BF0Object2* first_window = (Battle367BF0Object2*)((Battle367BF0Object*)D_3E1240);
        s32 start_frame = first_window->get_unk00();

        if (((Battle367BF0Object*)D_3E1240)[0].unk00 >= 0)
        {
            do
            {
                if ((last_frame == 0 || last_frame >= start_frame) && (first_frame == 0 || window->unk04 >= first_frame))
                {
                    add_attack_window((Battle3C8390Object2*)attack, window->unk08, start_frame, window->unk04);
                }

                window++;
                start_frame = window->unk00;
            } while (start_frame >= 0);
        }
    }
}

struct Battle367D20Object
{
    s32 unk00;
};

struct Battle367D20Object2
{
    s32 unk00[4];
};

/**
 * @brief Pick a random character that is still standing.
 * @param unused Unused.
 * @return Character, or null.
 */
s32 choose_random_character(s32 unused)
{
    Battle367D20Object2 candidates;
    s32 candidate_count = 0;
    s32 i = 0;
    BattleCharacterManager* characters = g_battle->app->characters;
    Battle367D20Object* next_candidate = (Battle367D20Object*)&candidates;

    do
    {
        void* actor = characters->actors[0];

        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !((BattleActor*)actor)->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            next_candidate->unk00 = (s32)actor;
            candidate_count++;
            next_candidate++;
        }

        i++;
        characters = (BattleCharacterManager*)((u8*)characters + 4);
    } while (i < 0xB);

    if (candidate_count == 0)
    {
        return 0;
    }

    return candidates.unk00[resident_random_below(candidate_count)];
}

struct Battle367E00Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[1168];
    float unk520;
};

/**
 * @brief Move the demon next to an actor and turn it to the actor, if the way is free.
 * @param actor Actor to appear at.
 * @param angle Side of the actor, from its front.
 * @return One if the demon was moved.
 */
u8 BattleArcDemonActor::move_arc_demon_beside_actor(Battle367E00Object* actor, float angle)
{
    FieldVec4A movement;
    FieldVec4A offset;
    FieldVec4A angles;
    void* rotation = actor->unk90;
    ((LibVector4*)&angles)->func_004CDA40((LibVector4*)rotation);
    func_004CC2D0(angle + angles.y, &offset);
    float actor_radius = actor->unk520;
    float distance = 50.0f + (radius + actor_radius);
    offset.y = 0.0f;
    offset.x = distance * offset.w;
    offset.z *= distance;
    vu0_shape_load_plane(actor->unk60, &offset, &position);
    vu0_store_moved_and_offset(&offset, &movement);

    if (test_movement(&movement, 1, 1) == 0)
    {
        position = offset;
        turn_to_actor((BattleActor*)actor, 0.0f);
        return 1;
    }

    return 0;
}

/**
 * @brief Start two more dark rings in the wave effect.
 * @param unused Unused.
 * @param waves Wave effect.
 */
void add_arc_demon_wave(s32 unused, void* waves)
{
    s32 index = ((BattleMultiWaveModel*)waves)->find_free_wave();
    ((BattleMultiWaveModel*)waves)->reset_wave(index);
    BattleWaveRing* rings = ((BattleMultiWaveModel*)waves)->reset_wave_ring(index);
    FieldVec4A start_size;
    clear_vector((LibVector4*)&start_size);
    FieldVec4A end_size;
    clear_vector((LibVector4*)&end_size);
    start_size.y = 500.0f;
    start_size.x = 500.0f;
    end_size.y = 2000.0f;
    end_size.x = 2000.0f;
    rings->alpha_speed = -500.0f;
    rings->alpha_acceleration = -120.0f;
    rings->radius = 100.0f;
    rings->height = 0;
    rings->color = 0x70000000;
    rings->velocity = start_size;
    rings->acceleration = end_size;
    start_size.y = 500.0f;
    start_size.x = 500.0f;
    end_size.y = 1500.0f;
    end_size.x = 1500.0f;
    rings[1].alpha_speed = -500.0f;
    rings[1].alpha_acceleration = -120.0f;
    rings[1].radius = 0;
    rings[1].height = 0;
    rings[1].color = 0x10000000;
    rings[1].velocity = start_size;
    rings[1].acceleration = end_size;
    ((BattleMultiWaveModel*)waves)->start_wave(index);
}

/**
 * @brief Create the wave effect that holds up to eight waves around the demon.
 * @param enemy Demon that owns it.
 * @return Wave effect, or null if it could not be created.
 */
void* create_arc_demon_waves(void* enemy)
{
    BattleArcDemonActor* self = (BattleArcDemonActor*)enemy;
    BattleMultiWaveModel* waves = (BattleMultiWaveModel*)operator new(0xA60, 0);

    if (waves != 0)
    {
        waves = (BattleMultiWaveModel*)func_003A1AD0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        waves->segment_count = 0x10;
        bool is_added = 0;

        if (waves->allocate_waves(8) != 0)
        {
            FieldVec4A position = self->position;
            waves->set_translation_vector((const LibVector4*)&position);
            waves->end_mode = 0;
            waves->end_limit = 0.0f;
            waves->follows_ground = 1;

            if (waves->owner_slot08() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    waves->pool = 2;
                    waves->slot = slot;
                }
            }
        }

        if (!is_added)
        {
            waves->destroy();
            waves = 0;
            FlushCache(0);
        }
    }

    return waves;
}

class Battle368120Object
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

/**
 * @brief Make two red rings below a node of the attack.
 * @param unused Unused.
 * @param attack Attack that has the node.
 * @param spread Height difference of the first ring.
 */
void create_arc_demon_ripple(s32 unused, BattleGeneralAttack* attack, float spread)
{
    FieldVec4A size;
    FieldVec4A end_size;
    FieldVec4A position;
    BattleMultiWaveSettings particles;
    Battle368120Object* node = (Battle368120Object*)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3A70);

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    position.x = node->unk9c;
    position.y = node->unkac;
    position.z = node->unkbc;
    position.w = 1.0f;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    particles.rings[0].alpha_speed = -200.0f;
    particles.rings[0].alpha_acceleration = -120.0f;
    particles.rings[0].radius = spread;
    particles.rings[0].height = 0;
    particles.rings[0].color = 0x700000FF;
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 2000.0f;
    particles.rings[1].alpha_speed = -200.0f;
    particles.rings[1].alpha_acceleration = -120.0f;
    particles.rings[1].radius = 0.0f;
    particles.rings[1].height = 0;
    particles.rings[1].color = 0x100000FF;
    particles.rings[0].velocity = size;
    particles.rings[0].acceleration = end_size;
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 1500.0f;
    particles.rings[1].velocity = size;
    particles.rings[1].acceleration = end_size;
    particles.position = position;
    particles.position.y = -15.0f;
    particles.segment_count = 0x24;
    particles.texture_region = -1;
    particles.end_mode = 0;
    particles.end_limit = 0;
    (s32) battle_create_multi_wave(&particles, 1, 0);
}

struct Battle368280Object2Base
{
    u8 unk00[0x18];
};

class Battle368280Object2 : public Battle368280Object2Base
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
};

struct Battle368280Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle368280Object5
{
    FieldVec4A unk00;
};

struct Battle368280Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    BattleEffect* unk0c;
};

/**
 * @brief Create an effect for the demon and place it.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
void* BattleArcDemonActor::create_arc_demon_effect(Battle368280Object3* records, FieldVec4A* position, Battle368280Object5* rotation, s32 parent,
                              Battle368280Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    BattleEffect* effect;
    s32 slot;
    s32 pool;
    bool has_time_limit;
    s32 animation_index;
    void* records_table;
    s32 animation_data;
    void* effects;
    effect = (BattleEffect*)operator new(0x460, 0);

    if (effect != 0)
    {
        effect = (BattleEffect*)func_003B3430(effect);
    }

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->target = (void*)((s32)target);
        effect->attacker = this;
        ((Battle368280Object2*)&effect->pool)->func_slot2C();
        effect->emitter_count = records->unk08;

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->model->linked = (LibEntryManager*)parent;
        }

        if (duration < 0.0f)
        {
            has_time_limit = 1;
        }
        else if (duration == 0.0f)
        {
            has_time_limit = 0;
            effect->end_mode = 3;
            effect->end_limit = 0.0f;
        }
        else
        {
            effect->end_mode = 1;
            has_time_limit = 1;
            effect->end_limit = duration;
        }

        effect->unk458[0] = has_time_limit;
        effect->ends_itself = 1;
        effect->waits_for_particles = 1;
        effect->has_filters = 1;

        if (position != 0)
        {
            effect->position = (*position);
        }

        if (rotation != 0)
        {
            effect->rotation = rotation->unk00;
        }

        animation_index = records->unk04;
        records_table = &effect_records;
        animation_data = animation_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records_table, animation_index) : 0;

        if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00)), animation_data, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, pool);

            if (slot >= 0)
            {
                effect->pool = pool;
                effect->slot = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            delete effect;

            effect = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = pool;
        handle->unk0c = effect;
    }

    return effect;
}

struct Battle368500Object2
{
    u8 unk00[0x58];
    LibTransform* unk58;
};

/**
 * @brief Set the opacity to reach and how fast.
 * @param self Enemy that acts.
 * @param goal Opacity to reach.
 * @param duration Ticks it takes.
 */
static inline void start_fade(BattleArcDemonActor* self, float goal, float duration)
{
    if (goal != self->target_opacity)
    {
        self->target_opacity = goal;
        self->fade_speed = ee_abs(goal - self->opacity) / duration;
    }
}

/** @brief Run skill 3: vanish, appear next to a random character and strike, three to five times. */
void BattleArcDemonActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    while (true)
    {
        switch (action_step)
        {
        case 0:
            enemy_play_voice(0x16A1);
            action_counter2 = func_0010CAA0(3) + 3;
            action_step++;
        case 1:
            set_motion(40, 0.0f, 0, 0);
            FieldVec4A center = position;
            float height = this->height;
            center.y -= 0.5f * height;
            Battle368500Object2* effect =
                (Battle368500Object2*)create_arc_demon_effect((Battle368280Object3*)D_3E1230, &center, 0, (s32)model, 0, 0.0f);

            if (effect != 0)
            {
                resident_sound_play_at(g_sound, 0x233, effect->unk58, 0, 0, 0x7F, -0x7D0);
            }

            start_fade(this, 0.0f, 10.0f);

            if (invincibility_timer < 20.0f)
            {
                invincibility_timer = 20.0f;
            }

            action_step++;
            break;
        case 2:
            void* own_rotation = &this->rotation;
            this->attack.object = (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E11F0, 4, (Battle27BF90Object7*)(s32)&position,
                                                                                   (Battle27BF90Object8*)(s32)own_rotation, (s32)model,
                                                                                   (Battle27BF90Object9*)&this->attack.slot, 20.0f);
            action_step++;
            break;
        case 3:
            if (opacity == 0.0f)
            {
                s32 has_moved = 0;
                void* actor = (void*)choose_random_character((s32)this);
                s32 try_count = 0;

                if (actor != 0)
                {
                    while (try_count < 5)
                    {
                        if ((move_arc_demon_beside_actor((Battle367E00Object*)actor, 6.2831855f * battle_random_fraction()) & 0xFF) == 1)
                        {
                            has_moved = 1;
                            has_moved &= 0xFF;
                            break;
                        }

                        actor = (void*)choose_random_character((s32)this);
                        try_count++;
                    }
                }

                if (!(has_moved & 0xFF))
                {
                    action_counter2 = 0xFF;
                }

                start_fade(this, 1.0f, 10.0f);

                action_step++;
            }

            break;
        case 4:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 28.0f))
            {
                BattleGeneralAttack* attack = this->attack.get();

                if (is_other_object(attack, 0) != 0)
                {
                    s32 node = func_00473390(attack->model, D_3E2F58);

                    if (node != 0)
                    {
                        resident_sound_play_at(g_sound, 0x1D8, (LibTransform*)node, 0, 0, 0x7F, 0);
                    }
                }

                action_step++;
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                u8 strikes_left = action_counter2;

                if (strikes_left != 0xFF)
                {
                    action_counter2 = strikes_left - 1;

                    if ((strikes_left - 1) & 0xFF)
                    {
                        action_step = 1;
                        part_index = -1;
                        continue;
                    }

                    this->attack.object = 0;
                }
            }

            break;
        }

        break;
    }


    enemy_update_action();
}

struct Battle368980Object4
{
    u8 unk00[0xA56];
    s8 unka56;
};

struct Battle368980Object5
{
    float unk00;
    float unk04;
};

/** @brief Run skill 2: make a large attack at the target with waves and rings around the demon, for 440 ticks. */
void BattleArcDemonActor::update_skill_2()
{
    float marker;
    FieldVec4A attack_position;
    FieldVec4A attack_rotation;
    FieldVec4A angles;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        skill_sequencer = (s32)start_actor_sequencer((void*)battle_get_indexed_entry(&effect_records, (s32)0x24));
        action_step++;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            skill_time = 0.0f;
            BattleActor* opponent = this->target;

            if (opponent != 0)
            {
                attack_position = opponent->position;
                angles = position;
                func_004CEE30(&angles, &this->target->position, 0.0f);
                angles.x = 0.0f;
                lib_quaternion_from_euler((FieldVec4B*)&attack_rotation, (float*)&angles);
                BattleActor* opponent2 = this->target;
                angles.x = opponent2->position.x - position.x;
                angles.y = opponent2->position.y - position.y;
                angles.z = opponent2->position.z - position.z;
                angles.w = opponent2->position.w;
                angles.y = 0.0f;
                func_004CF5E0(&angles);
                vu0_move_along_xyz(&attack_position, &attack_position, &angles, -400.0f);
            }
            else
            {
                attack_position = position;
                attack_rotation = rotation;
            }

            this->attack.object = (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E1220, (s32)4, (Battle27BF90Object7*)&attack_position, (Battle27BF90Object8*)&attack_rotation, (s32)model,
                (Battle27BF90Object9*)&this->attack.slot, (float)20.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_equal((s32)attack, 0))
            {
                action_step++;
            }
            else
            {
                attack->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, (s32)0x25), (s32)0);
                BattleGeneralAttack* attack2 = this->attack.object;
                BattleSequencer* sequencer = attack2->sequencer;

                if (sequencer != 0)
                {
                    s32 node = (s32)lib_find_named_entry((LibEntryManager*)attack2->model, (char*)D_3E3A70);

                    if (node != 0)
                    {
                        sequencer->transform = (LibTransform*)node;
                        sequencer->owns_transform = 0;
                    }
                }

                set_arc_demon_attack_windows(this->attack.get(), (s32)0, (s32)120);
                loop_motion_section((s32)1, (s32)1, (s32)1, (s32)0);
                loops_endlessly = 1;
                this->waves = (Battle368980Object4*)create_arc_demon_waves(this);
                action_timer = 10.0f;
                memset(unk2fbc, 0, 0x2C);
            }
        }

        break;
    case 2:
        Battle368980Object4* waves = this->waves;

        if (waves != 0)
        {
            if (!(action_timer < 10.0f))
            {
                add_arc_demon_wave((s32)this, waves);
                action_timer -= 10.0f;
            }

            action_timer += g_frame_ticks;
        }

        hit_actors_near_arc_demon((Battle367A10Object4*)this, (Battle367A10Object5*)(void*)(s32)&position, (float)150.0f);

        if (invincibility_timer < 5.0f)
        {
            invincibility_timer = 5.0f;
        }

        float time = skill_time + g_frame_ticks;
        skill_time = time;

        if (is_other_object(this->attack.get(), 0) != 0)
        {
            u8 ripple_count = action_counter3;
            Battle368980Object5* ripple = (Battle368980Object5*)((s32)D_3E1320 + ripple_count * 8);

            if (!(time < ripple->unk00))
            {
                action_counter3 = ripple_count + 1;

                create_arc_demon_ripple((s32)this, this->attack.get(), ripple->unk04);
            }
        }

        if (action_counter2 == 0 && !(time < 120.0f))
        {
            set_arc_demon_attack_windows(this->attack.get(), (s32)120, (s32)0);
            action_counter2 = 1;
        }

        if (!(time < 440.0f))
        {
            action_step++;
            stop_motion_section_loop((ObjAE500*)this);
            Battle368980Object4* waves2 = this->waves;

            if (waves2 != 0)
            {
                waves2->unka56 = 1;
                this->waves = 0;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->attack.object = 0;
        }

        break;
    }

    enemy_update_action();
}

/** @brief Run skill 1: make an attack with a second hit window and a sequence of its own. */
void BattleArcDemonActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        this->attack.object = 0;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E1210, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        void* attack = (void*)(s32)this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[1];
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
            void* attack2 = (void*)(s32)this->attack.object;
            ((BattleGeneralAttack*)attack2)->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 0x23), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            this->attack.object = 0;
        }

        break;
    }

    enemy_update_action();
}

class Battle3690E0Object4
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(s32 value0);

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

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[853];
    u8 skips_state_update : 1;
    u8 has_vanished : 1;
    u8 unk545_2 : 1;
    u8 aligns_to_model : 1;
    u8 is_landing : 1;
    u8 fades_when_blocking_view : 1;
    u8 snaps_to_standing : 1;
    u8 was_restarted : 1;
    u8 unk546[0x1B];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x127];
    float unk698;
    u8 unk69c[0x1C];
    float unk6b8;
    u8 unk6bc[0x4CC];
    Battle367E00Object* unkb88;
    u8 unkb8c[0x6C];
    Battle3690E0Object6* unkbf8[2282];
    s32 unk2fa0;
    u8 unk2fa4[0x4];
    float unk2fa8;
    float unk2fac;
    float unk2fb0;
    u8 unk2fb4[0x34];
    u8 unk2fe8;
};

struct Battle3690E0Object6
{
    u8 unk00[0x28];
    u8 unk28[2];
    u16 unk2a;
};

struct Battle3690E0Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

/**
 * @brief Set the opacity to reach and how fast.
 * @param self Enemy that acts.
 * @param goal Opacity to reach.
 * @param duration Ticks it takes.
 */
static inline void start_fade(Battle3690E0Object4* self, float goal, float duration)
{
    if (goal != self->unk2fac)
    {
        self->unk2fac = goal;

        if (duration > 1.0f)
        {
            self->unk2fb0 = ee_abs(goal - self->unk2fa8) / duration;
        }
        else
        {
            self->unk2fb0 = 100.0f;
        }
    }
}

/** @brief Run the special attack: vanish and appear behind the target. If that worked, go on with attack 0. */
void BattleArcDemonActor::update_special_attack_1()
{
    Battle3690E0Object4* self = (Battle3690E0Object4*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
        self->unk2fa0 = 0;
    }

    switch (self->unk570)
    {
    case 0:
        FieldVec4A center = self->unk60;
        float height = self->unk698;
        center.y -= 0.5f * height;
        Battle368500Object2* effect = (Battle368500Object2*)((BattleArcDemonActor*)self)->create_arc_demon_effect((Battle368280Object3*)D_3E1230,
                                                                                    &center, 0, self->unk50, 0, 0.0f);

        if (effect != 0)
        {
            resident_sound_play_at(g_sound, 0x233, effect->unk58, 0, 0, 0x7F, -0x7D0);
        }

        ((BattleActor*)self)->store_model_direction();
        float vanish_time = (float)(u32)self->unkbf8[self->unk561]->unk2a;

        start_fade(self, 0.0f, vanish_time);

        if (self->unk6b8 < 15.0f + vanish_time)
        {
            self->unk6b8 = 15.0f + vanish_time;
        }

        self->unk2fe8 = 0;
        self->unk570++;
    case 1:
        Battle3690E0Object3* timing = (Battle3690E0Object3*)self->unkbf8[self->unk561]->unk28;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            self->unk570++;

            if (((BattleArcDemonActor*)self)->move_arc_demon_beside_actor(self->unkb88, 3.1415927f))
            {
                start_fade(self, 1.0f, 15.0f);

                self->func_slot84(0);
                battle_actor_set_state((Battle2A0720Object4*)self, 5);
                self->func_slot128();
                self->unk2fe8 = 1;
            }
            else
            {
                start_fade(self, 1.0f, 15.0f);

                self->unk570 = 100;
                self->unk2fe8 = 2;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0) && self->unk2fe8 == 2)
        {
            self->unk545_2 = 1;
            self->aligns_to_model = 1;
        }

        break;
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
}

/** @brief Run a normal attack. Attack 0 follows a node, attack 6 has a sequence of its own. */
void BattleArcDemonActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }
    }

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object = ((BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E11F0, 4, (Battle27BF90Object7*)&position,
                                                                                    (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                    (Battle27BF90Object9*)&this->attack.slot, 20.0f));

            BattleGeneralAttack* target2 = this->attack.get();

            if (is_other_object(target2, 0) != 0)
            {
                target2->shape_follows_node = 1;
                target2->shape_node = lib_find_named_entry((LibEntryManager*)target2->model, (char*)D_3E3860);
            }

            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 28.0f))
            {
                BattleGeneralAttack* attack2 = this->attack.get();

                if (is_other_object(attack2, 0) != 0)
                {
                    s32 node = (s32)lib_find_named_entry((LibEntryManager*)attack2->model, (char*)D_3E2F58);

                    if (node != 0)
                    {
                        resident_sound_play_at(g_sound, 0x1D8, (LibTransform*)node, 0, 0, 0x7F, 0);
                    }
                }

                action_step++;
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object = ((BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E1200, 4, (Battle27BF90Object7*)&position,
                                                                                    (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                    (Battle27BF90Object9*)&this->attack.slot, 20.0f));

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 0x22), 0);
            }

            action_step++;
            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    enemy_update_action();
}

/**
 * @brief Handle a state change: let the attack fade, become visible again and end the waves and the sequence.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleArcDemonActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    s32 old_state = previous_state;

    if (old_state == 0xD)
    {
        if (move_result == 0 && target_opacity != 1.0f)
        {
            target_opacity = 1.0f;
            fade_speed = ee_abs(1.0f - opacity) / 15.0f;
        }
    }
    else if (old_state == 0xC)
    {
        Battle368980Object4* waves = this->waves;

        if (waves != 0)
        {
            waves->unka56 = 1;
            this->waves = 0;
        }

        if (target_opacity != 1.0f)
        {
            target_opacity = 1.0f;
            fade_speed = ee_abs(1.0f - opacity) / 10.0f;
        }

        void* sequencer2 = (void*)skill_sequencer;

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 0);
            skill_sequencer = 0;
        }
    }

    ((BattleEnemyActor*)((Obj27E060*)this))->reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Update the demon and move its opacity to the goal. */
void BattleArcDemonActor::update()
{
    s32 new_mode;

    if (is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase < 9)
        {
            float opacity = this->opacity;
            float opacity_goal = target_opacity;

            if (opacity != opacity_goal)
            {
                if (!(opacity_goal <= opacity))
                {
                    opacity += fade_speed * g_frame_ticks;
                    opacity = ee_min(opacity, opacity_goal);
                }
                else if (opacity_goal < opacity)
                {
                    opacity -= fade_speed * g_frame_ticks;
                    opacity = ee_max(opacity, opacity_goal);
                }

                this->opacity = opacity;
                FieldVec4A color = this->scale;
                color.w = opacity;
                battle_effect_body_set_color((Battle270810Object6*)this, &color);

                if (!(opacity < 1.0f))
                {
                    new_mode = 0;
                }
                else
                {
                    new_mode = 2;
                }

                u8 render_mode = new_mode;

                if (render_mode != current_render_mode)
                {
                    set_model_render_mode(render_mode);
                    current_render_mode = render_mode;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleArcDemonActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x18:
        variant = 0;
        break;
    case 0xD6:
        variant = 1;
        break;
    case 0xD7:
        variant = 2;
        break;
    case 0xD8:
        variant = 3;
        break;
    case 0xD9:
        variant = 4;
        break;
    case 0x25D:
        variant = 5;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
