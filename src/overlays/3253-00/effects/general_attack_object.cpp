#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_owner.h"

class BattleActor;
class BattleGeneralAttack;
struct Battle3B5870Object;
struct Battle3C83D0Object3;
struct Battle3C83D0Object7;
struct Battle3C83D0Object8;
struct Battle3C83D0Object9;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

/** One range of animation frames in which an attack can hit. The flags say which of the values override the attack's own. */
struct BattleAttackWindow
{
    float knockback_forward;
    float knockback_up;
    s32 hit_sound;
    s32 knockback_power;
    s32 knockback_resistance;
    s32 down_chance;
    float start_frame;
    float end_frame;
    u8 override_flags;
    u8 shape_mask;
    u8 is_enabled;
    u8 unk23;
};

struct IndexedRecordTableOwnertext_003C1A40
{
    u8 unk00[0x450];
    BattleAttackWindow records[10];
};

struct Battle3C7E70Object3
{
    u8 unk00[0x334];
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x28];
    s32 power;
    u8 unk38c[0xC4];
    BattleAttackWindow windows[10];
    s32 window_count;
    u8 unk5bc;
    u8 window_index;
    s8 has_hit;
};

/**
 * @brief Apply the current hit window to an actor. The overrides only last for this hit.
 * @param self Attack to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void apply_attack_window_hit(Battle3C7E70Object3* self, void* origin, void* point, void* hit_actor)
{
    BattleActor* owner = self->unk338;
    BattleAttackWindow* window = &self->windows[self->window_index];

    if (window->override_flags & 0x20)
    {
        owner->unk543_bits.overrides_silent_hit = 1;
        owner->unk543_bits.silent_hit = 1;
    }

    if (window->override_flags & 1)
    {
        owner->unk541_bits.touches_ground = 1;
        float up = window->knockback_up;
        owner->knockback_forward = window->knockback_forward;
        owner->knockback_up = up;
    }

    if (window->override_flags & 2)
    {
        owner->unk541_bits.ignores_gravity = 1;
        owner->hit_sound = window->hit_sound;
    }

    if (window->override_flags & 4)
    {
        owner->unk542_bits.ignores_invincibility = 1;
        owner->knockback_power = (void*)window->knockback_power;
    }

    if (window->override_flags & 8)
    {
        owner->unk542_bits.overrides_silent_hit = 1;
        owner->knockback_resistance = (void*)window->knockback_resistance;
    }

    if (window->override_flags & 0x10)
    {
        owner->unk542_bits.silent_hit = 1;
        owner->unk5c8 = window->down_chance;
    }

    if (self->unk338 == 0)
    {
        func_115C20(323, D_3EA810, 0x18A97, 0, 0, 0, 0);
    }

    if (self->unk358 == -1)
    {
        func_115C20(324, D_3EA810, 0x18A98, 0, 0, 0, 0);
    }

    if (self->unk35c == -1)
    {
        func_115C20(325, D_3EA810, 0x18A98, 0, 0, 0, 0);
    }

    battle_apply_attack_hit(owner, hit_actor, point, self->unk358, self->unk35c, origin, self->power, 0, 0);
    self->has_hit = 1;
    owner->unk543_bits.overrides_silent_hit = 0;
    owner->unk541_bits.touches_ground = 0;
    owner->unk541_bits.ignores_gravity = 0;
    owner->unk542_bits.ignores_invincibility = 0;
    owner->unk542_bits.overrides_silent_hit = 0;
    owner->unk542_bits.silent_hit = 0;
}

/**
 * @brief Replace the chance to knock the target down for a range of hit windows.
 * @param attack Attack to change.
 * @param first First window.
 * @param last Last window, included.
 * @param chance Chance out of 255.
 */
void set_attack_windows_down_chance(s32 attack, s32 first, s32 last, s32 chance)
{
    s32 index = first;
    BattleAttackWindow* window = &((IndexedRecordTableOwnertext_003C1A40*)attack)->records[index];

    while (last >= index)
    {
        index++;
        window->override_flags |= 0x10;
        window->down_chance = chance;
        window++;
    }
}

struct Battle3C8150Object2
{
    u8 unk00[0x450];
    BattleAttackWindow windows[10];
    s32 window_count;
};

/**
 * @brief Use one knockback resistance for every hit window that was added.
 * @param self Attack to work on.
 * @param resistance Knockback resistance.
 */
void set_all_attack_windows_resistance(Battle3C8150Object2* self, s32 resistance)
{
    s32 window_count = self->window_count;
    BattleAttackWindow* window = self->windows;
    s32 index = 0;

    while (index < window_count)
    {
        window->override_flags |= 8;
        window->knockback_resistance = resistance;
        window++;
        index++;
    }
}

/**
 * @brief Replace the chance that a hit knocks the target down.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param chance Chance out of 255.
 */
void set_attack_window_down_chance(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 chance)
{
    BattleAttackWindow* window = &self->records[index];
    window->override_flags |= 0x10;
    window->down_chance = chance;
}

/**
 * @brief Replace the knockback resistance that the target's record would give.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param resistance Knockback resistance.
 */
void set_attack_window_knockback_resistance(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 resistance)
{
    BattleAttackWindow* window = &self->records[index];
    window->override_flags |= 0x08;
    window->knockback_resistance = resistance;
}

/**
 * @brief Replace the knockback power that the attacker's record would give.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param power Knockback power.
 */
void set_attack_window_knockback_power(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 power)
{
    BattleAttackWindow* window = &self->records[index];
    window->override_flags |= 0x04;
    window->knockback_power = power;
}

/**
 * @brief Replace the hit sound of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param sound Sound to play on a hit.
 */
void set_attack_window_sound(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 sound)
{
    BattleAttackWindow* window = &self->records[index];
    window->override_flags |= 0x02;
    window->hit_sound = sound;
}

/**
 * @brief Replace the knockback of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param forward Push away from the hit.
 * @param up Push upward.
 */
void set_attack_window_knockback(IndexedRecordTableOwnertext_003C1A40* self, s32 index, float forward, float up)
{
    BattleAttackWindow* window = &self->records[index];
    window->override_flags |= 0x01;
    window->knockback_forward = forward;
    window->knockback_up = up;
}

/**
 * @brief Make the hits of one window of an attack silent.
 * @param attack Attack that owns the windows.
 * @param index Index of the window.
 */
void make_hit_window_silent(IndexedRecordTableOwnertext_003C1A40* attack, s32 index)
{
    BattleAttackWindow* window = &attack->records[index];
    window->override_flags |= 0x20;
}

struct Battle3C8350Object
{
    u8 unk00[0x450];
    BattleAttackWindow windows[10];
};

/**
 * @brief Turn all ten hit windows on or off.
 * @param self Attack to work on.
 * @param enabled Nonzero to let the windows hit.
 */
void set_attack_windows_enabled(Battle3C8350Object* self, u8 enabled)
{
    BattleAttackWindow* window = self->windows;

    for (s32 i = 0; i < 10; i++)
    {
        window->is_enabled = enabled;
        window++;
    }
}

struct Battle3C8390Object2
{
    u8 unk00[0x450];
    BattleAttackWindow windows[10];
    s32 window_count;
};

/**
 * @brief Add a window of animation frames in which the attack can hit.
 * @param self Attack to work on.
 * @param shape_mask Shapes of the attack that are tested, one bit each.
 * @param start_frame First frame that hits.
 * @param end_frame Last frame that hits.
 * @return Index of the window.
 */
s32 add_attack_window(Battle3C8390Object2* self, s32 shape_mask, float start_frame, float end_frame)
{
    if (self->window_count >= 10)
    {
        func_115C20(165, D_3EA810, 0x18A96, 0, 0, 0, 0);
    }

    s32 index = self->window_count;
    BattleAttackWindow* window = &self->windows[index];
    self->window_count++;
    window->start_frame = start_frame;
    window->end_frame = end_frame;
    window->override_flags = 0;
    window->shape_mask = shape_mask;
    window->is_enabled = 1;
    return index;
}

struct Battle3C83D0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x3F];
    Battle3C83D0Object8* unk2e4;
    u8 unk2e8[0x4C];
    Battle3C83D0Object7* unk334;
    u8 unk338[0x55];
    u8 unk399;
    u8 unk39a[0x3];
    s8 unk39d;
    u8 unk39e[0xA];
    u8 unk3a9;
    u8 unk3aa[0x27];
    BattleShapeLines* shape_lines;
    u8 unk3c8[0x88];
    BattleAttackWindow windows[10];
    s32 window_count;
    u8 unk5f4;
    s8 window_index;
    u8 has_hit;
    u8 unk5f8;
    u8 unk5f9;
};

struct Battle3C83D0Object
{
    u8 unk00[0x68];
    Battle3C83D0Object9* unk68;
};

struct Battle3C83D0Object9
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
};

struct Battle3C83D0Object7
{
    u8 unk00[0x6A0];
    float unk698;
};

struct Battle3C83D0Object8
{
    Battle3C83D0Object3* unk00[1];
};

struct Battle3C83D0Object3
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

class Battle3C83D0Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Test the hit windows against the frame of the animation, and end the attack with the animation. */
void BattleGeneralAttack::update()
{
    Battle3C83D0Object6* self = (Battle3C83D0Object6*)this;
    float frame;
    bool has_ended;
    s32 can_hit;
    BattleAttackWindow* window;
    s32 index;
    Battle3C83D0Object7* target;
    void* parts;
    u8 ignored_pauses;
    Battle3C83D0Object9* status;
    ignored_pauses = self->unk2a4;
    status = ((Battle3C83D0Object*)g_battle)->unk68;

    if (has_missing_bits(status->unk02, ignored_pauses) || status->unk01 >= 9)
    {
        return;
    }

    BattleEffect::update();
    battle_update_shape_lines(self->shape_lines);
    has_ended = 0;

    if (self->unk3a9 == 0)
    {
        if (self->unk5f8 == 0 || !battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            parts = self->unk1f0;
            frame = 0.0f;

            if (parts != 0)
            {
                frame = battle_get_part_frame((BattlePartSet*)parts);
            }

            can_hit = ((Battle3C83D0Object*)g_battle)->unk68->unk01 < 5;
            window = self->windows;
            index = 0;

            do
            {
                if (window != 0 && window->is_enabled != 0 && !(frame < window->start_frame))
                {
                    if (can_hit != 0)
                    {
                        FieldVec4A hit_origin = self->unk60;
                        target = self->unk334;

                        if (target != 0)
                        {
                            hit_origin.y -= 0.5f * target->unk698;
                        }

                        self->window_index = index;
                        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_origin, self->unk5f4, window->shape_mask);
                    }

                    if (!(frame < window->end_frame))
                    {
                        window->is_enabled = 0;
                    }
                }

                index++;
                window++;
            } while (index < 10);
        }
        else
        {
            reset_parts(self->unk2e4, self->unk399);
            has_ended = 1;
        }
    }
    else
    {
        reset_parts(self->unk2e4, self->unk399);
        has_ended = 1;
    }

    if (has_ended && !has_live_particles((Battle3B5CC0Object7*)self->unk290))
    {
        self->unk39d = 1;

        if (self->unk5f9 != 0)
        {
            ((Battle3C83D0Object5*)self->unk290)->func_slot0C();
        }
    }
}

struct Battle3C8640Object
{
    u8 unk00[0x38E];
    s8 unk39a;
    u8 unk39b[0xB9];
    s8 unk458;
    u8 unk459[0x173];
    s8 unk5f4;
};

/**
 * @brief Load the attack so that it can hit several actors.
 * @param self Attack to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the attack.
 * @return Whether loading worked.
 */
u8 load_general_attack(Battle3C8640Object* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    self->unk458 = 0;
    self->unk39a = 2;
    self->unk5f4 = 3;
    return (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF) != 0;
}

/** @brief Create an attack without hit windows. */
BattleGeneralAttack::BattleGeneralAttack()
{
    BattleAttackWindow* window = (BattleAttackWindow*)unk460;

    for (s32 i = 0; i < 10; i++)
    {
        window->is_enabled = 0;
        window++;
    }

    window_count = 0;
    window_index = 0;
    has_hit = 0;
    ends_with_animation = 1;
    releases_at_end = 1;
}
