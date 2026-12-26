#include "overlays/3253-00/skills/tri_funnel_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/3253-00/effects/general_flight_object.h"

struct Battle270480Object4;
struct Battle3ADD30Object;
struct Battle3B4160Object;
struct Battle3B5A00Object;
struct Battle3C6640Object;

/**
 * @brief Read the actor that the attacks of an actor go to.
 *
 * The member that the player controls uses the target of the target cursor.
 *
 * @param actor Actor that attacks.
 * @return Its target, or null.
 */
static inline BattleActor* get_attack_target(BattleActor* actor)
{
    BattleState* battle = g_battle;

    s32 member = battle->status->controlled_member;

    if (actor->battle_slot == member)
    {
        return battle->app->kernel->targets;
    }

    return actor->target;
}

/**
 * @brief Shoot a laser from the bee at an actor.
 * @param self Bee.
 * @param target Actor to shoot at.
 */
void shoot_tri_funnel_laser(BattleTriFunnelBee* self, BattleActor* target)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A angles;
    BattleGeneralLaser* laser = new (1214, D_3E2B00) BattleGeneralLaser;

    if (laser != 0)
    {
        laser->target = target;
        laser->unk338 = self->unk338;
        static_cast<BattleEffectOwner&>(*laser).link_owner();
        set_effect_origin(laser, self->attack_kind, self->attack_index);
        laser->stretches = 1;
        laser->max_length = 400.0f;
        laser->inverse_max_length = 0.0025f;
        set_hit_flash((Battle3B4160Object*)&laser->unk290, 1, 0);
        laser->speed = 100.0f;
        laser->range = 800.0f;
        laser->ray_radius = 160.0f;
        laser->step_count = 2;
        LibTransform* muzzle_node = self->weapon_node;

        if (muzzle_node == 0)
        {
            func_115C20(1231, D_3E2B00, 0x18A89, 0, 0, 0, 0);
        }

        if (!muzzle_node->matrix_ready)
        {
            muzzle_node->update_transform_matrix();
        }

        position.x = muzzle_node->transform.m[0][3];
        position.y = muzzle_node->transform.m[1][3];
        position.z = muzzle_node->transform.m[2][3];
        position.w = 1.0f;
        direction = self->direction;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &direction, 0.0f);
        func_004E8EE0(&laser->rotation, &angles);
        vu0_move_along_xyz(&position, &position, &direction, 80.0f);
        u8 has_failed = 1;
        laser->position = position;

        if (laser->load((void*)battle_get_indexed_entry(self->record, 9), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                laser->unk290 = 2;
                laser->unk294 = slot;
            }
        }

        if (has_failed)
        {
            laser->destroy();
            laser = 0;
            FlushCache(0);
        }
    }

    if (laser == 0)
    {
        battle_show_debug_text(new (1282, D_3E2B00) BattleDebugText, D_3E2B20);
    }

    s32 sound_slot = find_free_sound_slot((Battle3B5A00Object*)&self->unk290);

    if (sound_slot >= 0)
    {
        set_effect_sound(*self, sound_slot, play_sound_at_emitter(self->sound_emitter, 0x16D, 0x7F));
    }
}

/** @brief Find the node the bee shoots from and reserve two sounds. */
void BattleTriFunnelBee::on_model_created()
{
    weapon_node = (LibTransform*)lib_find_named_entry(model, (char*)D_3E2B38);
    allocate_sound_slots((Battle3B5AC0Object2*)&unk290, 2);
}

/**
 * @brief Get a random number from a range.
 * @param low Lowest number.
 * @param range Size of the range.
 * @return The number.
 */
static inline float random_from(float low, float range)
{
    return low + range * battle_random_unit();
}

/**
 * @brief Get a random part of the angle an object can turn in this frame.
 * @param speed Largest angle per tick.
 * @return The angle.
 */
static inline float random_turn(float speed)
{
    return speed * D_1B66B4 * battle_random_unit();
}

/**
 * @brief Return true with the given chance.
 * @param chance Chance from 0 to 1.
 * @return Whether the chance came true.
 */
static inline bool is_lucky(float chance)
{
    return battle_random_unit() < chance;
}

/**
 * @brief Get the position of an effect.
 * @param effect Effect to read.
 * @return Its position.
 */
static inline FieldVec4A* get_effect_position(BattleEffect* effect)
{
    return &effect->position;
}

/**
 * @brief Set the four parts of a color.
 * @param color Color to change.
 * @param x Red.
 * @param y Green.
 * @param z Blue.
 * @param w Opacity.
 */
static inline void set_color(FieldVec4A* color, float x, float y, float z, float w)
{
    color->x = x;
    color->y = y;
    color->z = z;
    color->w = w;
}

/**
 * @brief Get the length of a vector without its height.
 * @param vector Vector to measure.
 * @return The length.
 */
static inline float ground_length(const FieldVec4A& vector)
{
    float x = vector.x;
    float z = vector.z;
    return ee_sqrt(x * x + z * z);
}

/**
 * @brief Update the bee.
 *
 * It flies around its owner and shoots a laser at the target now and then. When its time is over it flies away and fades.
 *
 */
void BattleTriFunnelBee::update()
{
    FieldVec4A direction;

    if (g_battle->status->phase > 5 || this->is_ending != 0)
    {
        if (this->state != 1)
        {
            this->state = 1;
            this->timer = 0.0f;
            get_departure_point(departure_point, this, get_effect_position(this), 2000.0f, random_from(400.0f, 600.0f));
        }
    }

    if (has_missing_bits(g_battle->status->pause_flags, this->unk2a4))
    {
        return;
    }

    BattleEffect::update();
    float time = this->timer;
    this->timer = time + g_frame_ticks;

    switch (this->state)
    {
    case 0:
        this->attack_timer += g_frame_ticks;

        if (this->attack_timer >= 35.0f)
        {
            bool fired = false;

            if (this->attack_timer >= 75.0f || is_lucky(0.02f))
            {
                BattleActor* target = get_attack_target((BattleActor*)unk338);

                if (target != 0)
                {
                    FieldVec4A start = this->position;
                    FieldVec4A offset = target->position;
                    offset.x -= start.x;
                    offset.z -= start.z;

                    if (ground_length(offset) - target->radius <= 800.0f)
                    {
                        const FieldVec4A* position = &target->position;
                        direction = *position;
                        float height = target->height;
                        direction.y -= 0.5f * height;
                        vu0_subtract_xyz(&direction, &direction, &start);
                        func_004EA000(&direction);
                        this->direction = direction;
                        shoot_tri_funnel_laser(this, target);
                        this->attack_timer = 0.0f;
                        fired = true;
                    }
                }
            }

            if (!fired)
            {
                FieldVec4A goal;
                FieldVec4A origin = this->position;
                goal = ((BattleActor*)unk338)->position;
                float height = ((BattleActor*)unk338)->height;
                goal.y -= 100.0f + height;
                FieldVec4A away;
                away.x = goal.x - origin.x;
                away.z = goal.z - origin.z;
                away.y = 0.0f;
                func_004EA000(&away);
                goal.x += 400.0f * away.x;
                goal.z += 400.0f * away.z;
                direction = this->direction;
                float turn = random_turn(0.20943952f);
                turn_direction_by_yaw_pitch(&this->position, &goal, (Battle3AE190Object*)&direction, turn, turn);
                this->direction = direction;
                FieldVec4A moved;
                const FieldVec4A* place = &this->position;
                vu0_move_along_xyz(&moved, place, &direction, 15.0f * g_frame_ticks);
                this->position = moved;
            }

            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &direction, 0.0f);
            func_004E8EE0(&rotation, &angles);
        }

        if (time >= this->duration)
        {
            this->state = 1;
            this->timer = 0.0f;
            get_departure_point(departure_point, this, get_effect_position(this), 2000.0f, random_from(400.0f, 600.0f));
        }

        break;
    case 1:
        FieldVec4A heading = this->direction;
        float step = 0.08726646f * g_frame_ticks;
        turn_direction_by_yaw_pitch(&this->position, departure_point, (Battle3AE190Object*)&heading, step, step);
        this->direction = heading;
        FieldVec4A rotation;
        clear_vector((LibVector4*)&rotation);
        func_004E9850(&rotation, &heading, 0.0f);
        func_004E8EE0(&this->rotation, &rotation);
        const FieldVec4A* place2 = &this->position;
        const FieldVec4A* direction2 = &heading;
        vu0_move_along_xyz(&this->position, place2, direction2, 15.0f * g_frame_ticks);

        switch (unk36d)
        {
        case 0:
            if (time >= 30.0f)
            {
                set_model_render_mode((Battle270480Object4*)this, 2);
                unk36d = 1;
                this->timer = 0.0f;
            }

            break;
        case 1:
            FieldVec4A color;
            set_color(&color, 1.0f, 1.0f, 1.0f, ee_max(1.0f - 0.033333335f * time, 0.0f));
            battle_effect_body_set_color((Battle270810Object6*)this, &color);

            if (time >= 30.0f)
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleTriFunnelBee::~BattleTriFunnelBee()
{
}

/**
 * @brief Let a bomb of the ball fall.
 * @param self Bomb.
 * @return Nonzero once it has reached the ground, or if it has no model.
 */
s32 update_tri_funnel_bomb(BattleTriFunnelBomb* self)
{
    BattleModelEffect* model = self->model;

    if (model != 0)
    {
        FieldVec4A position = *(FieldVec4A*)&((LibTransform*)model->sound_emitter)->translation;
        FieldVec4A direction = self->direction;
        float seconds = 0.016666668f * self->fall_time;
        float step = 5.0f * g_frame_ticks;
        position.x += direction.x * step;
        position.y += 50.0f * seconds * seconds;
        position.z += direction.z * step;
        self->position = position;
        ((LibTransform*)self->model->sound_emitter)->set_translation_vector((LibVector4*)&position);
        self->fall_time += g_frame_ticks;
        float ground = get_ground_height(&position);

        if (position.y < ground)
        {
            self->position.y = ground;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Give a bomb its model, at a third of its size.
 * @param self Bomb.
 * @return Nonzero if the model could be made.
 */
s32 load_tri_funnel_bomb_model(BattleTriFunnelBomb* self)
{
    FieldVec4A size;
    BattleModelEffect* model = new (883, D_3E2B00) BattleModelEffect;

    if (model != 0 && model->load((void*)self->model_data, 0, 0))
    {
        self->model = model;
        size.x = 0.33333334f;
        size.w = 1.0f;
        size.y = 0.33333334f;
        size.z = 0.33333334f;
        ((LibTransform*)model->sound_emitter)->set_scale_vector((LibVector4*)&size);
        ((LibTransform*)model->sound_emitter)->set_translation_vector((LibVector4*)&self->position);
    }

    if (model == 0)
    {
        battle_show_debug_text(new (895, D_3E2B00) BattleDebugText, D_3E2B40);
    }

    return 1;
}

/** @brief Delete the model of the bomb. */
BattleTriFunnelBomb::~BattleTriFunnelBomb()
{
    delete model;

    model = 0;
    FlushCache(0);
}

/** @brief Find the node of the ball that its bombs belong to. */
void BattleTriFunnelBall::on_model_created()
{
    weapon_node = (LibTransform*)func_4A0B70((u32)model, D_3E2B38);
}

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/**
 * @brief Get a sine wave that repeats once per second.
 * @param time Time in ticks.
 * @return Value from -1 to 1.
 */
static inline float wave(float time)
{
    s32 rounds = 0.016666668f * time;
    return func_004E70B0(0.10471976f * (time - 60.0f * rounds));
}

/**
 * @brief Update the ball and its bombs.
 *
 * It bobs above the target and drops bombs, which explode on the ground. When its time is over it flies away. With a small chance it drops four bombs at once
 * then.
 *
 */
void BattleTriFunnelBall::update()
{
    FieldVec4A base_position;
    FieldVec4A direction;
    FieldVec4A goal;
    FieldVec4A offset;
    FieldVec4A bomb_direction;
    FieldVec4A zero;
    FieldVec4A bomb_direction2;
    Battle2B17D0Object5 sine_cosine;
    FieldVec4A color;
    FieldVec4A angles;
    FieldVec4A flat_direction;

    if (g_battle->status->phase > 5 || this->is_ending != 0)
    {
        if (this->state != 1)
        {
            this->state = 1;
            this->timer = 0.0f;
            get_departure_point(departure_point, this, get_effect_position(this), (random_from(400.0f, 1000.0f)), (float)1000.0f);
        }
    }

    if (!has_missing_bits(g_battle->status->pause_flags, this->unk2a4))
    {
        BattleEffect::update();
        float time = this->timer;
        this->timer = time + g_frame_ticks;
        base_position = this->base_position;
        direction = this->direction;

        switch (this->state)
        {
        case 0:
            BattleActor* target = get_attack_target((BattleActor*)unk338);
            bool has_target = 1;

            if (target == 0)
            {
                target = (BattleActor*)unk338;
                has_target = 0;
            }

            goal = target->position;
            float height = target->height;
            goal.y -= 100.0f + height;
            turn_direction_toward(&this->position, &goal, (Battle3ADD30Object*)&direction,
                                  (g_frame_ticks * (0.08726646f + 0.05235988f * battle_random_fraction())), 0);
            this->direction = direction;
            const void* current_position = &this->position;
            vu0_move_along_xyz(&base_position, current_position, &direction, 10.0f * g_frame_ticks);

            if (goal.y <= base_position.y)
            {
                direction.y = -0.1f;
                func_004EA000(&direction);
                this->direction = direction;
            }

            this->attack_timer += g_frame_ticks;

            if (!(this->attack_timer < 60.0f) || (!(this->attack_timer < 25.0f) && is_lucky(0.02f)))
            {
                const FieldVec4A* position = &target->position;
                offset = *position;
                offset.x -= base_position.x;
                offset.z -= base_position.z;

                if (ee_sqrt(offset.x * offset.x + offset.z * offset.z) <= 350.0f && has_target)
                {
                    BattleTriFunnelBomb* bomb = new (606, D_3E2B00) BattleTriFunnelBomb;

                    if (bomb != 0)
                    {
                        bomb_direction = direction;
                        bomb_direction.y = 0.0f;
                        func_004EA000(&bomb_direction);
                        bomb->direction = bomb_direction;
                        bomb->target = target;
                        bomb->position = base_position;
                        bomb->model_data = battle_get_indexed_entry(this->record, 5);

                        if (load_tri_funnel_bomb_model(bomb))
                        {
                            if (first_bomb != 0)
                            {
                                first_bomb->previous = bomb;
                                bomb->next = first_bomb;
                            }

                            first_bomb = bomb;
                            attack_timer = 0.0f;
                        }
                        else
                        {
                            delete bomb;
                            FlushCache(0);
                        }
                    }
                }
            }

            if (!(time < this->duration))
            {
                this->state = 1;
                this->timer = 0.0f;
                get_departure_point(departure_point, this, get_effect_position(this), (random_from(400.0f, 1000.0f)), (float)1000.0f);

                if ((battle_random() & 0xFFFF) <= 640 && has_target)
                {
                    clear_vector((LibVector4*)&zero);
                    s32 j = 0;

                    while (j < 4)
                    {
                        BattleTriFunnelBomb* bomb2 = new (648, D_3E2B00) BattleTriFunnelBomb;

                        if (bomb2 != 0)
                        {
                            bomb_direction2 = direction;
                            float angle = battle_get_angle_between(&zero, &bomb_direction2, 0);
                            angle += 1.5707964f * j;
                            func_004E6CF0(angle, &sine_cosine);
                            bomb_direction2.y = 0.0f;
                            bomb_direction2.x = sine_cosine.unk08;
                            bomb_direction2.z = sine_cosine.unk0c;
                            func_004EA000(&bomb_direction2);
                            bomb2->direction = bomb_direction2;
                            bomb2->target = target;
                            bomb2->position = base_position;
                            bomb2->model_data = battle_get_indexed_entry(this->record, 5);

                            if (load_tri_funnel_bomb_model(bomb2))
                            {
                                if (first_bomb != 0)
                                {
                                    first_bomb->previous = bomb2;
                                    bomb2->next = first_bomb;
                                }

                                first_bomb = bomb2;
                            }
                            else
                            {
                                delete bomb2;
                                FlushCache(0);
                            }
                        }

                        j++;
                    }
                }
            }

            break;
        case 1:
            turn_direction_toward(&this->position, departure_point, (Battle3ADD30Object*)&direction, (0.08726646f * g_frame_ticks), 0);
            this->direction = direction;
            const void* current_position2 = &this->position;
            vu0_move_along_xyz(&base_position, current_position2, &direction, 10.0f * g_frame_ticks);

            switch (unk36d)
            {
            case 0:
                if (!(time < 30.0f))
                {
                    set_model_render_mode((Battle270480Object4*)this, 2);
                    unk36d = 1;
                    this->timer = 0.0f;
                }

                break;
            case 1:
                set_color(&color, 1.0f, 1.0f, 1.0f, ee_max(1.0f - 0.033333335f * time, 0.0f));
                battle_effect_body_set_color((Battle270810Object6*)this, &color);

                if (!(time < 30.0f))
                {
                    this->is_finished = 1;
                }

                break;
            }

            break;
        }

        clear_vector((LibVector4*)&angles);
        flat_direction = direction;
        flat_direction.y = 0.01f;
        func_004E9850(&angles, &flat_direction, 0.0f);
        func_004E8EE0(&rotation, &angles);
        this->base_position = base_position;
        float height = wave(time);
        base_position.y += 10.0f * (wave(time - g_frame_ticks) - height);
        this->position = base_position;
        s32 bomb_count;
        BattleTriFunnelBomb* current_bomb = this->first_bomb;
        bomb_count = 0;
        bool has_deleted = 0;

        while (current_bomb != 0)
        {
            BattleTriFunnelBomb* next_bomb = (BattleTriFunnelBomb*)current_bomb->next;
            bomb_count++;

            if (update_tri_funnel_bomb(current_bomb) != 0)
            {
                BattleTriFunnelBomb* previous_bomb = (BattleTriFunnelBomb*)current_bomb->previous;

                if (previous_bomb != 0)
                {
                    previous_bomb->next = next_bomb;
                }
                else
                {
                    this->first_bomb = next_bomb;
                }

                if (next_bomb != 0)
                {
                    next_bomb->previous = previous_bomb;
                }

                if (g_battle->status->phase <= 5)
                {
                    BattleClass1702F0* explosion = new (794, D_3E2B00) BattleClass1702F0;

                    if (explosion != 0)
                    {
                        BattleIndexedData* record = this->record;
                        s32 source = battle_get_indexed_entry(record, 8);
                        source = battle_copy_aligned(source, battle_get_indexed_entry(record, 9) - source);
                        bool has_failed = 1;

                        if (source != 0)
                        {
                            explosion->position = current_bomb->position;
                            explosion->target = current_bomb->target;
                            explosion->unk338 = this->unk338;
                            static_cast<BattleEffectOwner&>(*explosion).link_owner();
                            set_effect_origin(explosion, this->attack_kind, this->attack_index);
                            explosion->unk458[0] = 0;

                            if (explosion->load((void*)battle_get_indexed_entry(record, 6), battle_get_indexed_entry(record, 7), source, 1) & 0xFF)
                            {
                                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, 1, 2);

                                if (slot >= 0)
                                {
                                    has_failed = 0;
                                    explosion->hit_mode = 2;
                                    explosion->unk290 = 2;
                                    explosion->unk294 = slot;
                                }
                            }
                        }

                        if (has_failed)
                        {
                            explosion->destroy();
                            explosion = 0;
                            FlushCache(0);
                        }
                    }

                    if (explosion == 0)
                    {
                        battle_show_debug_text(new (826, D_3E2B00) BattleDebugText, D_3E2B60);
                    }
                }

                delete current_bomb;

                has_deleted = 1;
            }

            current_bomb = next_bomb;
        }

        if (has_deleted)
        {
            FlushCache(0);
        }

        if (this->is_finished != 0 && bomb_count == 0)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
}

/** @brief Destroy the object. */
BattleTriFunnelBall::~BattleTriFunnelBall()
{
    BattleTriFunnelBomb* bomb = first_bomb;

    while (bomb != 0)
    {
        BattleTriFunnelBomb* next_bomb = (BattleTriFunnelBomb*)bomb->next;
        delete bomb;
        bomb = next_bomb;
    }

    first_bomb = 0;
}

class Battle2C2A70Object
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual s32 func_slot1C();

        u8 unk04[0x10];
        s32 unk14;
        s32 unk18;
        u8 unk1c[0x14];
        FieldVec4A unk30;
        FieldVec4A unk40;
        s32 unk50;
        s32 unk54;
        s32 unk58;
        s32 unk5c;
        float unk60;
        u8 unk64[0xC];
        u8 unk70[64];
        u8 unkb0[68];
        float unkf4;
};

struct Battle2C2A70Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

/**
 * @brief Shoot from the fish at an actor.
 * @param self Fish.
 * @param target Actor to shoot at.
 *
 * TODO: My guess is that the shot is a moving wall of light, drawn as two layers.
 */
void shoot_tri_funnel_wave(BattleTriFunnelFish* self, BattleActor* target)
{
    Battle2C2A70Object* shot = (Battle2C2A70Object*)operator new(0x110, 419, D_3E2B00);

    if (shot != 0)
    {
        shot = (Battle2C2A70Object*)(s32)func_003C1F60((Battle3C6640Object*)shot);
    }

    if (shot != 0)
    {
        shot->unk54 = (s32)target;
        shot->unk50 = (s32)self->unk338;
        s32 index = self->attack_index;
        shot->unk58 = self->attack_kind;
        shot->unk5c = index;
        shot->unk60 = 20.0f;
        shot->unk40 = self->direction;
        FieldVec4A position;
        shot->unk30 = position = self->position;
        FieldVec4A size;
        size.x = 50.0f;
        size.y = 50.0f;
        size.z = 220.0f;
        FieldVec4A offset;
        clear_vector((LibVector4*)&offset);
        Battle2C2A70Params first;
        first.unk00 = size;
        first.unk10 = offset;
        first.unk20 = -10.0f;
        first.unk24 = -80.0f;
        first.unk28 = 30.0f;
        first.unk2c = 10.0f;
        first.unk30 = 0x80808080;
        Battle2C2A70Params second;
        second.unk00 = size;
        second.unk10 = offset;
        second.unk20 = -10.0f;
        second.unk24 = -80.0f;
        second.unk28 = 15.0f;
        second.unk2c = 0.0f;
        second.unk30 = 0x80808080;
        copy_wave_layer((Battle2C2A70Params*)shot->unk70, &first);
        copy_wave_layer((Battle2C2A70Params*)shot->unkb0, &second);
        shot->unkf4 = 10.0f;
        bool has_failed = 1;

        if (shot->func_slot1C() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                shot->unk14 = 2;
                shot->unk18 = slot;
            }
        }

        if (has_failed)
        {
            shot->func_slot10();
            shot = 0;
            FlushCache(0);
        }
    }

    if (shot == 0)
    {
        battle_show_debug_text(new (469, D_3E2B00) BattleDebugText, D_3E2B80);
    }
}

/**
 * @brief Copy the settings of one layer of a shot.
 * @param self Layer to fill.
 * @param source Layer to copy.
 * @return The filled layer.
 */
void* copy_wave_layer(Battle2C2A70Params* self, Battle2C2A70Params* source)
{
    FieldVec4A size = self->unk00 = source->unk00;
    FieldVec4A offset = self->unk10 = source->unk10;
    self->unk20 = source->unk20;
    self->unk24 = source->unk24;
    self->unk28 = source->unk28;
    self->unk2c = source->unk2c;
    self->unk30 = source->unk30;
    return self;
}

/** @brief Find the node of the fish that its shots belong to. */
void BattleTriFunnelFish::on_model_created()
{
    weapon_node = (LibTransform*)func_4A0B70((u32)model, D_3E2B38);
}

/**
 * @brief Update the fish.
 *
 * It swims around its owner. When the owner enters one of the states 6, 7 and 16 it chases the target and shoots at it. When its time is over it falls down
 * spinning.
 *
 *
 * TODO: My guess is that these are the states of a hurt or helpless owner.
 */
void BattleTriFunnelFish::update()
{

    if (g_battle->status->phase > 5 || this->is_ending != 0)
    {
        if (this->state != 1)
        {
            this->state = 1;
            this->timer = 0.0f;
            FieldVec4A level = this->direction;
            level.y = 0.0f;
            func_004EA000(&level);
            this->direction = level;
        }
    }

    if (has_missing_bits(g_battle->status->pause_flags, this->unk2a4))
    {
        return;
    }

    BattleModelEffect::update();
    float time = this->timer;
    this->timer = time + g_frame_ticks;

    switch (this->state)
    {
    case 0:
        this->attack_timer -= g_frame_ticks;

        if (this->attack_timer <= 30.0f)
        {
            BattleActor* target;
            float speed;
            bool chasing = false;
            FieldVec4A goal;

            if (this->is_chasing == 0)
            {
                target = (BattleActor*)unk338;
                speed = 5.0f * g_frame_ticks;
                goal = target->position;
                goal.x += 250.0f - 500.0f * battle_random_fraction();
                float height = target->height;
                goal.y -= 0.5f * height;
                goal.z += 250.0f - 500.0f * battle_random_fraction();

                if (this->attack_timer <= 0.0f)
                {
                    if (((BattleActor*)unk338)->state == 6 || ((BattleActor*)unk338)->state == 7 || ((BattleActor*)unk338)->state == 0x10)
                    {
                        this->is_chasing = 1;
                    }
                }
            }
            else
            {
                target = get_attack_target((BattleActor*)unk338);

                if (target != 0)
                {
                    chasing = true;
                    speed = 20.0f * g_frame_ticks;
                    goal = target->position;
                    float height = target->height;
                    goal.y -= 0.5f * height;
                }
                else
                {
                    target = (BattleActor*)unk338;
                    speed = 5.0f * g_frame_ticks;
                    goal = target->position;
                    goal.x += 250.0f - 500.0f * battle_random_fraction();
                    float height = target->height;
                    goal.y -= 0.5f * height;
                    goal.z += 250.0f - 500.0f * battle_random_fraction();
                    this->is_chasing = 0;
                }
            }

            FieldVec4A direction = this->direction;
            this->turn_timer += g_frame_ticks;

            if (this->turn_timer >= 12.0f)
            {
                this->turn_timer -= 12.0f;
                turn_direction_toward(&this->position, &goal, (Battle3ADD30Object*)&direction, (float)1.3089969f, (s32)1);
                this->direction = direction;
            }

            FieldVec4A place;
            vu0_move_along_xyz(&place, &this->position, &direction, speed);

            if (place.y <= target->height)
            {
                direction.y = 0.1f;
                func_004EA000(&direction);
                this->direction = direction;
            }

            float ground = get_ground_height(&place) - 20.0f;

            if (ground <= place.y)
            {
                place.y = ground;
                direction.y = -0.1f;
                func_004EA000(&direction);
                this->direction = direction;
            }

            this->position = place;

            if (chasing)
            {
                const FieldVec4A* position = &target->position;
                FieldVec4A offset = *position;
                offset.x -= place.x;
                offset.z -= place.z;

                float radius = target->radius;
                float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);

                if (distance - radius <= 200.0f)
                {
                    this->is_chasing = 0;
                    this->attack_timer = 60.0f;
                    vu0_subtract_xyz(&direction, &goal, &place);
                    func_004EA000(&direction);
                    this->direction = direction;
                    shoot_tri_funnel_wave(this, target);
                }
            }

            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &direction, 0.0f);
            func_004E8EE0(&rotation, &angles);
        }

        if (time >= this->duration)
        {
            this->state = 1;
            this->timer = 0.0f;
            FieldVec4A level = this->direction;
            level.y = 0.0f;
            func_004EA000(&level);
            this->direction = level;
        }

        break;
    case 1:
        FieldVec4A place = this->position;
        FieldVec4A angles = place;
        float speed = 5.0f * g_frame_ticks;
        float seconds = 0.016666668f * time;
        FieldVec4A direction = this->direction;
        float drop = 6.0f - 50.0f * seconds * seconds;
        place.x += direction.x * speed;
        place.y -= drop;
        place.z += direction.z * speed;
        this->position = place;
        func_004E9850(&angles, &place, 0.0f);
        angles.z += 0.2617994f * time;
        func_004E8EE0(&rotation, &angles);

        if (get_ground_height(&place) <= place.y - 20.0f)
        {
            static_cast<BattleEffectOwner&>(*this).release();
            func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)(&place), (s32)1, (float)5.0f);
            return;
        }

        switch (unk36d)
        {
        case 0:
            if (time >= 30.0f)
            {
                set_model_render_mode((Battle270480Object4*)this, 2);
                unk36d = 1;
            }

            break;
        case 1:
            time -= 30.0f;
            FieldVec4A color;
            color.w = ee_max(1.0f - 0.033333335f * time, 0.0f);
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);

            if (time >= 30.0f)
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleTriFunnelFish::~BattleTriFunnelFish()
{
}

/**
 * @brief Get a point far behind an object and above it.
 * @param out Output point.
 * @param effect_owner Part of the effect whose direction is used.
 * @param position Position of the object.
 * @param distance Distance behind it.
 * @param height Height above it.
 */
void get_departure_point(void* out, const BattleEffectOwner* effect_owner, const FieldVec4A* position, float distance, float height)
{
    vu0_load_pair_and_factors((void*)position, (void*)&effect_owner->direction, distance, height);
    vu0_mulaw_xz_acc_vf1_one_msubx_xz_vf5_vf2_vf3x_subx_y_vf5_vf1_vf4x();
    vu0_store_vf5(out);
}
