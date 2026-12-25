#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_owner.h"

class BattleActor;
class BattleGeneralAttack;

struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle3B5870Object;
struct Battle3C83D0Object3;
struct Battle3C83D0Object7;
struct Battle3C83D0Object8;
struct Battle3C83D0Object9;

struct Battle3C7E70Object4
{
    float unk0;
    float unk4;
    s32 unk8;
    s32 unkc;
    s32 unk10;
    s32 unk14;
    float unk18;
    u8 unk1c[0x8];
    u8 unk24;
    u8 unk25[0x3];
};

struct Battle3C7E70Object3
{
    u8 unk00[0x334];
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0xC8];
    Battle3C7E70Object4 unk460[10];
    u8 unk5f0[0x5];
    u8 unk5f5;
    s8 unk5f6;
    s8 unk5f7;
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
    Battle3C7E70Object4* window = &self->unk460[self->unk5f5];
    Battle3C7E70Object4* overrides = window;

    if (window->unk24 & 0x20)
    {
        owner->unk543_bits.overrides_silent_hit = 1;
        owner->unk543_bits.silent_hit = 1;
    }

    if (overrides->unk24 & 1)
    {
        owner->unk541_bits.touches_ground = 1;
        float up = overrides->unk4;
        owner->knockback_forward = window->unk0;
        owner->knockback_up = up;
    }

    if (overrides->unk24 & 2)
    {
        owner->unk541_bits.ignores_gravity = 1;
        owner->hit_sound = overrides->unk8;
    }

    if (overrides->unk24 & 4)
    {
        owner->unk542_bits.ignores_invincibility = 1;
        owner->knockback_power = (void*)overrides->unkc;
    }

    if (overrides->unk24 & 8)
    {
        owner->unk542_bits.overrides_silent_hit = 1;
        owner->knockback_resistance = (void*)overrides->unk10;
    }

    if (overrides->unk24 & 0x10)
    {
        owner->unk542_bits.silent_hit = 1;
        owner->unk5c8 = overrides->unk14;
    }

    battle_apply_attack_hit(owner, hit_actor, point, self->unk358, self->unk35c, origin, self->unk390 * (self->unk394 * overrides->unk18), 0, 0);
    self->unk5f6 = 1;

    if ((s32)hit_actor == self->unk334)
    {
        self->unk5f7 = 1;
    }

    owner->unk543_bits.overrides_silent_hit = 0;
    owner->unk541_bits.touches_ground = 0;
    owner->unk541_bits.ignores_gravity = 0;
    owner->unk542_bits.ignores_invincibility = 0;
    owner->unk542_bits.overrides_silent_hit = 0;
    owner->unk542_bits.silent_hit = 0;
}

struct Battle3C80E0Object3
{
    u8 unk00[0x28];
};

struct Battle3C80E0Object2
{
    Battle3C80E0Object3 unk00[1];
};

struct Battle3C80E0Object
{
    u8 unk00[0x478];
    float unk478;
};

/**
 * @brief Scale the power of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param rate Power rate, one for full power.
 */
void set_attack_window_power_rate(Battle3C80E0Object2* self, s32 index, float rate)
{
    Battle3C80E0Object* window = (Battle3C80E0Object*)&self->unk00[index];
    window->unk478 = rate;
}

struct Battle3C8100Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0xC];
    u8 unk24;
    u8 unk25[0x3];
};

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
    Battle3C8100Object* window = (Battle3C8100Object*)(attack + index * 40 + 0x460);

    while (last >= index)
    {
        index++;
        window->unk24 |= 0x10;
        window->unk14 = chance;
        window++;
    }
}

struct Battle3C8150Object2
{
    u8 unk00[0x460];
    u8 unk460[400];
    s32 unk5f0;
};

struct Battle3C8150Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x10];
    u8 unk24;
    u8 unk25[0x3];
};

/**
 * @brief Use one knockback resistance for every hit window that was added.
 * @param self Attack to work on.
 * @param resistance Knockback resistance.
 */
void set_all_attack_windows_resistance(Battle3C8150Object2* self, s32 resistance)
{
    s32 window_count = self->unk5f0;
    Battle3C8150Object* window = (Battle3C8150Object*)self->unk460;
    s32 index = 0;

    while (index < window_count)
    {
        window->unk24 |= 8;
        window->unk10 = resistance;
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
    IndexedRecordOwnertext_003C1A40* window = &self->records[index];
    window->flags24 |= 0x10;
    window->value14 = chance;
}

/**
 * @brief Replace the knockback resistance that the target's record would give.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param resistance Knockback resistance.
 */
void set_attack_window_knockback_resistance(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 resistance)
{
    IndexedRecordOwnertext_003C1A40* window = &self->records[index];
    window->flags24 |= 0x08;
    window->value10 = resistance;
}

/**
 * @brief Replace the knockback power that the attacker's record would give.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param power Knockback power.
 */
void set_attack_window_knockback_power(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 power)
{
    IndexedRecordOwnertext_003C1A40* window = &self->records[index];
    window->flags24 |= 0x04;
    window->value0C = power;
}

/**
 * @brief Replace the hit sound of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param sound Sound to play on a hit.
 */
void set_attack_window_sound(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 sound)
{
    IndexedRecordOwnertext_003C1A40* window = &self->records[index];
    window->flags24 |= 0x02;
    window->value08 = sound;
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
    IndexedRecordOwnertext_003C1A40* window = &self->records[index];
    window->flags24 |= 0x01;
    window->first = forward;
    window->second = up;
}

/**
 * @brief Make the hits of one window of an attack silent.
 * @param attack Attack that owns the windows.
 * @param index Index of the window.
 */
void make_hit_window_silent(IndexedRecordTableOwnertext_003C1A40* attack, s32 index)
{
    IndexedRecordOwnertext_003C1A40* window = &attack->records[index];
    window->flags24 |= 0x20;
}

struct Battle3C8350Object
{
    u8 unk00[0x460];
    u8 unk460[1];
};

struct Battle3C8350Object2
{
    u8 unk00[0x26];
    s8 unk26;
    u8 unk27[0x1];
};

/**
 * @brief Turn all ten hit windows on or off.
 * @param self Attack to work on.
 * @param enabled Nonzero to let the windows hit.
 */
void set_attack_windows_enabled(Battle3C8350Object* self, s8 enabled)
{
    Battle3C8350Object2* window = (Battle3C8350Object2*)self->unk460;

    for (s32 i = 0; i < 10; i++)
    {
        window->unk26 = enabled;
        window++;
    }
}

struct Battle3C8390Entry
{
    float unk00;
    float unk04;
    float unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    u8 unk0f[0x19];
};

struct Battle3C8390Object2
{
    u8 unk00[0x478];
    Battle3C8390Entry unk478[9];
    u8 unk5e0[0x10];
    s32 unk5f0;
};

/**
 * @brief Add a window of animation frames in which the attack can hit. Its power rate starts at one.
 * @param self Attack to work on.
 * @param shape_mask Shapes of the attack that are tested, one bit each.
 * @param start_frame First frame that hits.
 * @param end_frame Last frame that hits.
 * @return Index of the window.
 */
s32 add_attack_window(Battle3C8390Object2* self, s32 shape_mask, float start_frame, float end_frame)
{
    s32 index = self->unk5f0;
    Battle3C8390Entry* window = &self->unk478[index];
    self->unk5f0 = index + 1;
    window->unk00 = 1.0f;
    window->unk04 = start_frame;
    window->unk08 = end_frame;
    window->unk0c = 0;
    window->unk0d = shape_mask;
    window->unk0e = 1;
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
    u8 unk338[0x61];
    u8 unk399;
    u8 unk39a[0x3];
    s8 unk39d;
    u8 unk39e[0xB];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[404];
    u8 unk5f4;
    s8 unk5f5;
    u8 unk5f6[0x2];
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

struct Battle3C83D0Object2
{
    u8 unk00[0x1C];
    float unk1c;
    float unk20;
    u8 unk24[0x1];
    u8 unk25;
    u8 unk26;
    u8 unk27[0x1];
};

struct Battle3C83D0Object7
{
    u8 unk00[0x698];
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
    Battle3C83D0Object2* window;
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

    func_003B2750((Battle3B2750Object11*)self);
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
            window = (Battle3C83D0Object2*)self->unk460;
            index = 0;

            do
            {
                if (window != 0 && window->unk26 != 0 && !(frame < window->unk1c))
                {
                    if (can_hit != 0)
                    {
                        FieldVec4A hit_origin = self->unk60;
                        target = self->unk334;

                        if (target != 0)
                        {
                            hit_origin.y -= 0.5f * target->unk698;
                        }

                        self->unk5f5 = index;
                        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_origin, self->unk5f4, window->unk25);
                    }

                    if (!(frame < window->unk20))
                    {
                        window->unk26 = 0;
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
    u8 unk00[0x39A];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x19B];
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

struct Battle3C8680Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x344];
    s32 unk5f0;
    u8 unk5f4[0x1];
    s8 unk5f5;
    s8 unk5f6;
    s8 unk5f7;
    s8 unk5f8;
    s8 unk5f9;
};

/**
 * @brief Create an attack without hit windows.
 * @param object Memory of the new object.
 */
void* func_003C8680(void* object)
{
    Battle3C8680Object* self = (Battle3C8680Object*)object;
    func_003B3430(self);
    self->unk00 = (s32)D_170160;
    self->unk2a8 = (s32)D_170184;
    set_attack_windows_enabled((Battle3C8350Object*)self, 0);
    self->unk5f0 = 0;
    self->unk5f5 = 0;
    self->unk5f6 = 0;
    self->unk5f7 = 0;
    self->unk5f8 = 1;
    self->unk5f9 = 1;
    return self;
}
