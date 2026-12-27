#include "overlays/3454-00/characters/inline_methods.h"
#include "overlays/lib/animation_target_inlines.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/boss_dying_effect.h"
#include "overlays/3454-00/characters/item_ball.h"
#include "overlays/3454-00/characters/rock_emitter.h"
#include "overlays/3454-00/magic/item_effect_base.h"

class BattleActor;

class BattleEnemyActor;
class BattlePlayerActor;

class Battle2B0950Object2;
struct Battle3776F0Object2;

extern u8 D_15F5A0[];

/** @brief Nothing to update in every frame. */
void BattlePooledEffect::update()
{
}

/**
 * @brief Return the kind of update list these effects belong to.
 * @return Always 4.
 */
s32 BattlePooledEffect::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Count the live cells of the grid.
 * @return Number of live cells.
 */
s32 BattleImageModelOwner::count_live_cells()
{
    return count_live_image_cells(grid);
}

/**
 * @brief Test whether the grid still has a live cell.
 * @return Whether it has one.
 */
s32 BattleImageModelOwner::has_live_cells()
{
    return has_live_image_cell(grid);
}

/** @brief Empty hook of the model effects. */
void BattleEffectOwner::on_no_hit()
{
}

/** @brief Set one flag of a model effect. */
void BattleEffectOwner::on_hit_object()
{
    is_finished = 1;
}

/** @brief Set one flag of a model effect. */
void BattleEffectOwner::on_hit_ground()
{
    is_finished = 1;
}

/** @brief Set one flag of a model effect. */
void BattleEffectOwner::on_leave_field()
{
    is_finished = 1;
}

/**
 * @brief Always answer yes.
 * @param self Object to test.
 * @return Always 1.
 */
s32 func_002B0920(void* self)
{
    return 1;
}

struct N57Word14And178
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x160];
    u32 unk178;
};

/**
 * @brief Copy one stored word of an effect into another.
 * @param self Effect to change.
 */
void func_002B0930(N57Word14And178* self)
{
    self->unk14 = self->unk178;
}

/** @brief Empty hook of the effect owners. */
void BattleFlightState::update_homing(const FieldVec4A* position, const FieldVec4A* goal, FieldVec4A* direction)
{
}

class Battle2B0950Object2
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
};

void BattleTimedSparkEmitter::emit()
{
    ((Battle2B0950Object2*)model)->func_slotFC();
}

bool BattleTimedSparkEmitter::has_finished()
{
    return !has_live_cells();
}

/**
 * @brief Emit once per interval, and end when the lifetime is over or the battle ends.
 *
 * Once it has ended, the emitter is released as soon as it is empty.
 */
void BattleTimedEmitter::update()
{
    u8 pause_mask = this->pause_mask;
    BattleStatus* status = g_battle->status;

    if (!has_missing_bits(status->pause_flags, pause_mask))
    {
        if (is_ending == 0)
        {
            if (status->phase <= 4)
            {
                float interval_left = interval_timer - g_frame_ticks;
                interval_timer = interval_left;

                if (interval_left <= 0.0f)
                {
                    interval_timer = interval_left + interval;
                    emit();
                }

                if (!(lifetime < 0.0f))
                {
                    float age_now = age + g_frame_ticks;
                    age = age_now;

                    if (!(age_now < lifetime))
                    {
                        is_ending = 1;
                    }
                }
            }
            else
            {
                is_ending = 1;
            }
        }
        else if (has_finished())
        {
            release();
        }
    }
}

/** @brief Destroy the equipment change; it has nothing of its own to free. */
BattleEquipmentChange::~BattleEquipmentChange()
{
}

/**
 * @brief Test whether a point is below the ground of the height grid.
 * @param point Point to test.
 * @param height Receives the height of the ground.
 * @param depth Receives how deep links may sink into it.
 * @return 1 if it is, otherwise 0.
 */
s32 BattleStage::test(const FieldVec4A* point, float* height, float* depth)
{
    bool is_valid;

    if (!(ground_top <= point->y))
    {
        return 0;
    }

    LibHeightGridTransform* grid = height_grid;
    float ground = 0.0f;

    if (grid == 0)
    {
        is_valid = 0;
    }
    else
    {
        ground = lib_height_grid_sample(grid, reinterpret_cast<const LibVector4*>(point));

        if (grid->out_of_range == 0)
        {
            is_valid = 1;
        }
        else
        {
            is_valid = 0;
        }
    }

    if (is_valid && ground < point->y)
    {
        *height = ground;
        *depth = 0.39f;
        return 1;
    }

    return 0;
}

struct FieldWord14And338
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x320];
    u32 unk338;
};

/**
 * @brief Copy one stored word of an effect into another.
 * @param self Effect to change.
 */
void func_002B0D70(FieldWord14And338* self)
{
    self->unk14 = self->unk338;
}

/** @brief Destroy the field; its members free themselves. */
BattleRockyField::~BattleRockyField()
{
}

/** @brief Set one value of a screen filter to 8. */
void BattleNoiseFilter::set_default_draw_bucket()
{
    draw_bucket = 8;
}

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(1)
#pragma auto_inline on
/** @brief Free the owned array and leave the global table of these effects. */
BattleAttackBall::~BattleAttackBall()
{
    if (shape_buffer != 0)
    {
        delete[] shape_buffer;
        shape_buffer = 0;
    }

    unregister_ball(this);
}

/** @brief Destroy the ball; its bases free everything. */
BattleItemBall::~BattleItemBall()
{
}

/** @brief Destroy the rock; its bases free everything. */
BattleFallingRock::~BattleFallingRock()
{
}
#pragma pop

/**
 * @brief Hand the colors of an item to the parts of an item effect.
 * @param receiver Effect to change.
 * @param color Color value that is passed on.
 * @param source Second value that is passed on.
 * @param unused Not used.
 */
void func_002B0EF0(u8* receiver, void* color, void* source, void* unused)
{
    u8* adjusted = receiver;

    if (adjusted != 0)
    {
        adjusted = adjusted + 0x290;
    }

    set_item_effect_colors(receiver + 0x460, (Battle3776F0Object2*)adjusted, (u32)color, source, 1);
}

/** @brief Set one value of a filter or an effect to 8. */
void BattleFrameFilter::set_default_draw_bucket()
{
    draw_bucket = 8;
}

/** @brief Let the effect end once the boss has shrunk away. */
void BattleBossDyingEffect::release()
{
    is_finished = 1;
}

struct Battle2B0F50Object
{
    s32 unk00;
};

/**
 * @brief Destroy a list object that has nothing of its own to free.
 * @param self Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B0F50(Battle2B0F50Object* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F5A0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2B0FE0Object
{
    u8 unk00[0x4];
    u8 unk04;
};

/**
 * @brief Set one flag of a model object.
 * @param self Object to change.
 */
void func_002B0FE0(Battle2B0FE0Object* self)
{
    self->unk04 = 0x1;
}

/** @brief Destroy the limits; they have nothing of their own to free. */
BattleActorLimits::~BattleActorLimits()
{
}

/** @brief Return the kind of update list the object belongs to. */
s32 BattleActorLimits::get_default_list_kind()
{
    return (s16)list_kind;
}

/** @brief Most characters have no effect that follows their ability. */
void BattlePlayerActor::func_slot30(void*)
{
}

/**
 * @brief Return the first flags of the item a character uses.
 * @return Flags of the item.
 */
u32 BattlePlayerActor::get_player_used_item_flags() const
{
    return used_item_flags;
}

/**
 * @brief Return the second flags of the item a character uses.
 * @return Flags of the item.
 */
u32 BattlePlayerActor::get_player_used_item_flags2() const
{
    return used_item_flags2;
}

/**
 * @brief Return the special effects of a character's running chain.
 * @return One bit for each effect.
 */
u32 BattlePlayerActor::get_player_chain_flags() const
{
    return chain_flags;
}

/**
 * @brief Return the ability a character uses.
 * @return Ability number.
 */
u8 BattlePlayerActor::get_player_active_ability() const
{
    return ability;
}

/**
 * @brief Return whether an ability of the character has something placed on the field.
 * @return Nonzero if it has.
 */
u8 BattlePlayerActor::func_002B10E0() const
{
    return has_placed_object;
}

/**
 * @brief Return whether a character's ability is running.
 * @return Nonzero if it is.
 */
u8 BattlePlayerActor::is_player_ability_active() const
{
    return ability_active;
}

/**
 * @brief Return how many attacks a character has chained.
 * @return Number of attacks.
 */
u8 BattlePlayerActor::get_player_chain_count() const
{
    return chain_count;
}

/**
 * @brief Always answer 0; no actor has another answer.
 * @return Always 0.
 */
s32 BattlePlayerActor::func_002B1110()
{
    return 0;
}

/**
 * @brief Members of the party carry no items to drop.
 * @return Always 0.
 */
s32 BattleActor::get_drop_item(s32)
{
    return 0;
}

/**
 * @brief Members of the party have no chance to drop an item.
 * @return Always 0.
 */
s32 BattleActor::get_drop_chance(s32)
{
    return 0;
}

/**
 * @brief Enemies have no effect that follows an ability.
 */
void BattleEnemyActor::func_002B1140()
{
}

/**
 * @brief Enemies never add an extra attack to a hit.
 * @return Always 0.
 */
s32 BattleEnemyActor::func_002B1150()
{
    return 0;
}

/**
 * @brief Enemies never answer a hit with an extra attack.
 * @return Always 0.
 */
s32 BattleEnemyActor::func_002B1160()
{
    return 0;
}

/**
 * @brief Return whether an enemy gives no experience and money.
 * @return Nonzero if it gives none.
 */
u8 BattleEnemyActor::is_enemy_reward_withheld() const
{
    return withholds_reward;
}

/**
 * @brief Decode the money an enemy gives.
 * @return Amount of money.
 */
s32 BattleEnemyActor::get_money()
{
    s32 mask = encoding_key & 0x83410F5C;
    return encoded_money ^ mask;
}

/**
 * @brief Enemies use no items, so there are no item flags.
 * @return Always 0.
 */
s32 BattleActor::get_used_item_flags()
{
    return 0;
}

/**
 * @brief Enemies use no items, so there are no second item flags.
 * @return Always 0.
 */
s32 BattleActor::get_used_item_flags2()
{
    return 0;
}

/**
 * @brief Enemies were never controlled by a player.
 * @return Always 0.
 */
s32 BattleActor::was_player_controlled()
{
    return 0;
}

/**
 * @brief Enemies have no tactical skills.
 * @return Always 0.
 */
s32 BattleActor::has_tactical_skill()
{
    return 0;
}

/**
 * @brief Enemies chain no attacks.
 * @return Always 0.
 */
s32 BattleActor::get_chain_count()
{
    return 0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

struct FieldListResult
{
    u32 unk00;
    s32 count;
    u64* values;
};

struct FieldListReceiver
{
    virtual void slot00() = 0;

    virtual void slot04() = 0;

    virtual void slot08() = 0;

    virtual void slot0C() = 0;

    virtual void slot10() = 0;

    virtual void slot14() = 0;

    virtual void slot18() = 0;

    virtual void slot1C() = 0;

    virtual void slot20() = 0;

    virtual void slot24() = 0;

    virtual FieldListResult* getList() = 0;
};

/**
 * @brief Return whether an image model still has a live cell.
 * @param model Image model to read.
 * @return 1 if it has, otherwise 0.
 */
s32 has_live_image_cell(void* model)
{
    FieldListReceiver* source = (FieldListReceiver*)model;
    FieldListResult* mask = source->getList();

    if (mask != 0)
    {
        s32 count = mask->count;
        u64* words = mask->values;
        s32 i = 0;

        while (i < count)
        {
            if (*words != 0)
            {
                return 1;
            }

            i++;
            words++;
        }
    }

    return 0;
}

struct FieldBitsetResult
{
    s32 count;
    u32 unk04;
    u64* words;
};

/**
 * @brief Count the live cells of an image model.
 * @param model Image model to read.
 * @return Number of cells.
 */
s32 count_live_image_cells(void* model)
{
    FieldListReceiver* source = (FieldListReceiver*)model;
    FieldBitsetResult* mask = (FieldBitsetResult*)source->getList();

    if (mask == 0)
    {
        return 0;
    }

    s32 count = mask->count;
    s32 set_count = 0;
    u32 index = 0;

    while ((s32)index < count)
    {
        if ((mask->words[index >> 6] >> (index & 0x3F)) & 1)
        {
            set_count++;
        }

        index++;
    }

    return set_count;
}

/**
 * @brief Test whether a particle is below the ground.
 * @param transform Transform of the particle's grid.
 * @param position Particle position.
 * @param color Not used.
 * @param travel Not used.
 * @param limit End limit of the grid. Only 0 asks for the test against the ground.
 * @return Whether it is, or true for any other limit.
 */
bool BattleGridCollider::collide(const LibVector4* transform, const LibVector4* position, const void* color, const void* travel, float limit)
{
    FieldVec4A registers[7];
    FieldVec4A world_position;
    bool is_below;

    if (limit == 0.0f)
    {
        vu0_save_particle_registers(registers);
        vu0_apply_matrix((void*)transform, (void*)position, &world_position);

        if (!(g_ground_top <= world_position.y))
        {
            is_below = false;
        }
        else
        {
            is_below = g_battle_ground->ground_height_at((const FieldVec4B*)&world_position, 0) < world_position.y;
        }

        vu0_restore_particle_registers(registers);
        return is_below;
    }

    return true;
}
