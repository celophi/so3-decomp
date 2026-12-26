#include "overlays/3253-00/magic/item_effects_sub.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/characters/item_ball.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/magic/item_effect_base.h"
#include "overlays/3253-00/magic/item_effect_list.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;

struct Battle292EA0Object2;
class Battle294AA0Object3;
struct Battle2AEB40Object;
struct Battle374C70Object3;
struct Battle3776F0Object2;
struct Battle3B5F70Object;
struct Battle3C9480Object4;
struct BattleObjectB84;

extern u8 D_165850[];
extern u8 D_165874[];
extern u8 D_1658B8[];
extern u8 D_165A80[];
extern u8 D_165AA4[];
extern u8 D_165AE8[];
extern u8 D_165B00[];
extern u8 D_165B24[];
extern u8 D_165B68[];
extern u8 D_16BE80[];
extern u8 D_165C84[];

struct Battle3C9480Object4;

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

struct Battle374BB0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1E0];
    s32 unk49c;
};

/**
 * @brief Release the item effect.
 * @param self Item effect to work on.
 * @param flags Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00367F50(Battle374BB0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_165850;
        self->unk2a8 = (s32)D_165874;
        self->unk49c = (s32)D_1658B8;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_165C84;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_169344;
                func_003B0E50((Battle3B5F70Object*)self->unk290, 0);
                func_002B39A0((Battle2AEB40Object*)self, 0);
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle374C70Object2
{
    u8 unk00[0x78];
    Battle374C70Object3* unk78[47];
    s32 unk134;
    s32 unk138;

    s32 get_unk138() const
    {
        return unk138;
    }
};

struct Battle374C70Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;

    float get_unk520() const
    {
        return unk520;
    }

    u8 unk524[0x17C];
    float unk698;
};

class Battle374C70Object4
{
public:
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
    float unk10;
    float unk14;
    u8 unk18;
    u8 unk19[0x3];

    virtual void func_slot08(s32 value0, s32 value1);
};

/**
 * @brief Call the hit slot of an item blast for every actor inside its cylinder. The side filter can leave out one of the two sides.
 * @param area Center, radius, height and side filter of the blast.
 */
void hit_actors_in_item_range(Battle374C70Object4* area)
{
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A push;
    Battle374C70Object2* actors = (Battle374C70Object2*)g_battle->app->characters;
    s32 count = actors->unk134 + actors->get_unk138();
    s32 index = 0;

    while (index < count)
    {
        Battle374C70Object3* actor = actors->unk78[index];

        if (actor != 0)
        {
            if (area->unk18 != 1 || ((BattleActor*)actor)->is_enemy != 1)
            {
                if (area->unk18 != 2 || ((BattleActor*)actor)->is_enemy != 0)
                {
                    position = actor->unk60;
                    float top;
                    float lowest_y;
                    float actor_y;
                    top = area->unk04;
                    lowest_y = area->unk14;
                    actor_y = position.y;
                    lowest_y = top - lowest_y;

                    if (lowest_y <= actor_y)
                    {
                        lowest_y = actor->unk698;
                        actor_y -= lowest_y;

                        if (!(top < actor_y))
                        {
                            clear_vector((LibVector4*)&direction);
                            direction.x = position.x - area->unk00;
                            direction.z = position.z - area->unk08;
                            float distance = vector_length(&direction);

                            if (distance < area->unk10 + actor->get_unk520())
                            {
                                float scale = 1.0f / distance;
                                direction.x *= scale;
                                direction.y *= scale;
                                direction.z *= scale;
                                direction.w *= scale;
                                push = direction;
                                area->func_slot08((s32)actor, (s32)&direction);
                            }
                        }
                    }
                }
            }
        }

        index++;
    }
}

/**
 * @brief Change the HP and MP of an actor by an item and show the result.
 * @param origin Position of the effect. It is not used.
 * @param target Actor to change.
 * @param hp_change HP to add, or negative for damage.
 * @param mp_change MP to add, or negative for damage.
 * @param push Direction and strength of the push, or null.
 * @param reaction How the actor reacts to damage.
 * @param source Actor that used the item, or null.
 */
void apply_item_change(s32 origin, BattleActor* target, s32 hp_change, s32 mp_change, void* push, s32 reaction, void* source)
{
    if (!battle_actor_is_down(target) && !is_out_of_battle((const BattleObjectB84*)target) && is_actor_invincible(target) == 0)
    {
        s32 heals = hp_change > 0;
        heals |= mp_change > 0 ? 2 : 0;

        if (hp_change > 99999)
        {
            hp_change = 99999;
        }

        if (mp_change > 99999)
        {
            mp_change = 99999;
        }

        if (hp_change < -99999)
        {
            hp_change = -99999;
        }

        if (mp_change < -99999)
        {
            mp_change = -99999;
        }

        apply_damage(target, hp_change, mp_change, heals, (FieldVec4A*)push, reaction, 0, 1, 1);
        BattleTrophies* trophies = g_battle->status->trophies;

        if (target->is_enemy == 0)
        {
            count_damage_taken(trophies, target, hp_change, mp_change);
        }
        else if (source != 0)
        {
            check_damage_trophies(trophies, hp_change, mp_change, 4, 0, (BattleActor*)source, target, &target->position,
                                  target->unk543_bits.is_countered != 0);
            target->unk543_bits.is_countered = 0;
        }

        BattleMagicScript* script = g_battle->app->item_effects;
        script->unk04 = target;
        react_to_item_damage(script, hp_change + mp_change);
        g_battle->app->result_actor = (BattleData_18_118*)g_battle->get_unk18()->item_effects->unk08;
    }
}

/** @brief Destroy the object. */
BattleItemTimedEffect::~BattleItemTimedEffect()
{
}

struct Battle375240ObjectBase
{
    u8 unk00[0xD0];
};

struct Battle375240ObjectBased0
{
    u8 unkd0[0x140];
    u8 unk210[1];
};

struct Battle375240Object : public Battle375240ObjectBase, public Battle375240ObjectBased0
{
};

/**
 * @brief Set the colors of the first two emitters and of the light.
 * @param self Item effect to work on.
 * @param first_color Color of the first emitter and of the light, or 0 to keep it.
 * @param second_color Color of the second emitter, or 0 to keep it.
 */
void set_item_effect_model_colors(Battle375240Object* self, void* first_color, void* second_color)
{
    set_item_effect_colors(self->unk210, (Battle3776F0Object2*)(Battle375240ObjectBased0*)self, (u32)first_color, second_color, 0);
}

/**
 * @brief Set the colors of the first two emitters and of the light. The emitters also get a second, fixed color.
 * @param receiver Item effect to work on.
 * @param first_color Color of the first emitter and of the light, or 0 to keep it.
 * @param second_color Color of the second emitter, or 0 to keep it.
 * @param unused Not used.
 */
void func_003685B0(u8* receiver, void* first_color, void* second_color, void* unused)
{
    u8* adjusted = receiver;

    if (adjusted != 0)
    {
        adjusted = adjusted + 0xD0;
    }

    set_item_effect_colors(receiver + 0x210, (Battle3776F0Object2*)adjusted, (u32)first_color, second_color, 1);
}

/** @brief Destroy the object. */
BattleItemFadingEffect::~BattleItemFadingEffect()
{
}

class Battle375380Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual void func_slot64(s32 value0, s32 value1);

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual s32 func_slot74(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1BC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
};

struct Battle375380ObjectLayout
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1BC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
    u8 unk4b4[0xC];
};

struct Battle375380ObjectLayoutInit : Battle375380ObjectLayout
{
    Battle375380ObjectLayoutInit()
    {
        func_003AE200(this);
    }

    ~Battle375380ObjectLayoutInit();
};

struct Battle375380ObjectLayoutMade : Battle375380ObjectLayoutInit
{
    Battle375380ObjectLayoutMade()
    {
        unk478 = 1;
        unk479 = 1;
        unk00 = (s32)D_16BE80;
        unk2a8 = (s32)D_165C84;
        unk49c = (s32)D_15EEC0;
        unk498 = 2;
        unk00 = (s32)D_165B00;
        unk2a8 = (s32)D_165B24;
        unk49c = (s32)D_165B68;
    }
};

/**
 * @brief Start the blast of an item that damages everybody near the target, friends too. Its size and its damage come from the kind.
 * @param self Item effect player.
 * @param kind Three sizes of HP damage, then three of MP damage, then three of both.
 * @param hp_damage HP that every actor in reach loses.
 * @param mp_damage MP that every actor in reach loses.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void start_item_blast_on_all(BattleMagicScript* self, s32 kind, s32 hp_damage, s32 mp_damage)
{
    s32 animation_data;
    s32 color;
    Battle375380Object* blast = (Battle375380Object*)new (171, D_3E8170) Battle375380ObjectLayoutMade;

    if (blast != 0)
    {
        color = 0;

        switch (kind % 3)
        {
        case 0:
            animation_data = battle_get_indexed_entry(self->unk00, 0x16);
            break;
        case 1:
            animation_data = battle_get_indexed_entry(self->unk00, 0x17);
            break;
        case 2:
            animation_data = battle_get_indexed_entry(self->unk00, 0x18);
            break;
        }

        s32 damage_kind = kind / 3;

        switch (damage_kind)
        {
        case 0:
            color = 0x80FF0F0B;
            break;
        case 1:
        case 2:
            color = 0x80FF0FFF;
            break;
        }

        if (blast->func_slot74(battle_get_indexed_entry(self->unk00, 0x15), animation_data, (s32)self->unk04, kind % 3, damage_kind) != 0)
        {
            blast->func_slot64(color, color);
            blast->unk4a4 = hp_damage;
            blast->unk4a8 = mp_damage;
            blast->unk4b0 = (s32)self->unk08;
            resident_sound_play_at(g_sound, 382, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
            return;
        }

        if (blast != 0)
        {
            blast->func_slot08(1);
        }
    }
}

struct Battle375600Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1E0];
    s32 unk49c;
};

/**
 * @brief Release the item effect.
 * @param self Item effect to work on.
 * @param flags Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00368930(Battle375600Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_165B00;
        self->unk2a8 = (s32)D_165B24;
        self->unk49c = (s32)D_165B68;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_165C84;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_169344;
                func_003B0E50((Battle3B5F70Object*)self->unk290, 0);
                func_002B39A0((Battle2AEB40Object*)self, 0);
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle3756C0Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual void func_slot64(s32 value0, s32 value1);

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual s32 func_slot74(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1BC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
};

struct Battle3756C0ObjectLayout
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1BC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
    u8 unk4b4[0xC];
};

struct Battle3756C0ObjectLayoutInit : Battle3756C0ObjectLayout
{
    Battle3756C0ObjectLayoutInit()
    {
        func_003AE200(this);
    }

    ~Battle3756C0ObjectLayoutInit();
};

struct Battle3756C0ObjectLayoutMade : Battle3756C0ObjectLayoutInit
{
    Battle3756C0ObjectLayoutMade()
    {
        unk478 = 1;
        unk479 = 1;
        unk00 = (s32)D_16BE80;
        unk2a8 = (s32)D_165C84;
        unk49c = (s32)D_15EEC0;
        unk498 = 2;
        unk00 = (s32)D_165B00;
        unk2a8 = (s32)D_165B24;
        unk49c = (s32)D_165B68;
        unk00 = (s32)D_165A80;
        unk2a8 = (s32)D_165AA4;
        unk49c = (s32)D_165AE8;
    }
};

/**
 * @brief Start the blast of an item that damages the enemies near the target. Its size and its damage come from the kind.
 * @param self Item effect player.
 * @param kind Three sizes of HP damage, then three of MP damage, then three of both.
 * @param hp_damage HP that every enemy in reach loses.
 * @param mp_damage MP that every enemy in reach loses.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void start_item_blast_on_enemies(BattleMagicScript* self, s32 kind, s32 hp_damage, s32 mp_damage)
{
    s32 animation_data;
    s32 state6;
    s32 first_color;
    s32 second_color;
    s32 entry;
    animation_data = state6;
    Battle3756C0Object* blast = (Battle3756C0Object*)new (122, D_3E8170) Battle3756C0ObjectLayoutMade;

    if (blast != 0)
    {
        first_color = 0;
        second_color = 0;

        switch (kind % 3)
        {
        case 0:
            entry = battle_get_indexed_entry(self->unk00, 0x1A);
            animation_data = entry;
            break;
        case 1:
            entry = battle_get_indexed_entry(self->unk00, 0x1B);
            animation_data = entry;
            break;
        case 2:
            entry = battle_get_indexed_entry(self->unk00, 0x1C);
            animation_data = entry;
            break;
        }

        s32 damage_kind = kind / 3;

        switch (damage_kind)
        {
        case 0:
            first_color = 0x80FF0F0B;
            second_color = 0x80FF413D;
            break;
        case 1:
            first_color = 0x800F0FFF;
            second_color = 0x803D41FF;
            break;
        case 2:
            first_color = 0x80FF0FFF;
            second_color = 0x80FF41FF;
            break;
        }

        if (blast->func_slot74(battle_get_indexed_entry(self->unk00, 0x19), animation_data, (s32)self->unk04, kind % 3, damage_kind) != 0)
        {
            blast->func_slot64(first_color, second_color);
            blast->unk4a4 = hp_damage;
            blast->unk4a8 = mp_damage;
            blast->unk4b0 = (s32)self->unk08;
            resident_sound_play_at(g_sound, 432, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
            return;
        }

        if (blast != 0)
        {
            blast->func_slot08(1);
        }
    }
}

struct Battle375980Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1E0];
    s32 unk49c;
};

/**
 * @brief Release the item effect.
 * @param self Item effect to work on.
 * @param flags Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00368CB0(Battle375980Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_165A80;
        self->unk2a8 = (s32)D_165AA4;
        self->unk49c = (s32)D_165AE8;

        if (self != 0)
        {
            self->unk00 = (s32)D_165B00;
            self->unk2a8 = (s32)D_165B24;
            self->unk49c = (s32)D_165B68;

            if (self != 0)
            {
                self->unk00 = (s32)D_16BE80;
                self->unk2a8 = (s32)D_165C84;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16F580;
                    self->unk2a8 = (s32)D_169344;
                    func_003B0E50((Battle3B5F70Object*)self->unk290, 0);
                    func_002B39A0((Battle2AEB40Object*)self, 0);
                }
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle375A70Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot74(s32 value0, s32 value1, void* value2, s32 value3, s32 value4);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
};

struct Battle375A70ObjectLayout
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1BC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x10];
};

struct Battle375A70ObjectLayoutInit : Battle375A70ObjectLayout
{
    Battle375A70ObjectLayoutInit()
    {
        func_003AE200(this);
    }

    ~Battle375A70ObjectLayoutInit();
};

struct Battle375A70ObjectLayoutMade : Battle375A70ObjectLayoutInit
{
    Battle375A70ObjectLayoutMade()
    {
        unk478 = 1;
        unk479 = 1;
        unk00 = (s32)D_16BE80;
        unk2a8 = (s32)D_165C84;
        unk49c = (s32)D_15EEC0;
        unk498 = 2;
        unk00 = (s32)D_165850;
        unk2a8 = (s32)D_165874;
        unk49c = (s32)D_1658B8;
    }
};

/**
 * @brief Start the blast of an item that poisons or stuns the enemies near the target.
 * @param self Item effect player.
 * @param kind Three sizes that poison, then three that stun.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void start_item_status_blast(BattleMagicScript* self, s32 kind)
{
    s32 state2;
    s32 entry;
    s32 animation_data = state2;
    Battle375A70Object* blast = (Battle375A70Object*)new (81, D_3E8170) Battle375A70ObjectLayoutMade;

    if (blast != 0)
    {
        switch (kind)
        {
        case 0:
            entry = battle_get_indexed_entry(self->unk00, 30);
            animation_data = entry;
            break;
        case 1:
            entry = battle_get_indexed_entry(self->unk00, 0x1F);
            animation_data = entry;
            break;
        case 2:
            entry = battle_get_indexed_entry(self->unk00, 0x20);
            animation_data = entry;
            break;
        case 3:
            entry = battle_get_indexed_entry(self->unk00, 30);
            animation_data = entry;
            break;
        case 4:
            entry = battle_get_indexed_entry(self->unk00, 0x1F);
            animation_data = entry;
            break;
        case 5:
            entry = battle_get_indexed_entry(self->unk00, 0x20);
            animation_data = entry;
            break;
        }

        if (blast->func_slot74(battle_get_indexed_entry(self->unk00, 0x1D), animation_data, self->unk04, kind % 3, kind / 3) != 0)
        {
            resident_sound_play_at(g_sound, 0x17F, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
            return;
        }

        if (blast != 0)
        {
            blast->func_slot08(1);
        }
    }
}

class Battle375C80Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot7C(s32 value0, void* value1);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
    u8 unk480[0x54];
    s32 unk4e4;
    u8 unk4e8[0x8];
    float unk4f0;
    float unk4f4;
    s32 unk4f8;
};

class Battle375C80Object2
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
};

struct Battle375C80Object3
{
    u8 unk00[0x8];
    float unk08;
    u8 unk0c[0xC];
    float unk18;
    u8 unk1c[0xC];
    float unk28;
};

/**
 * @brief Add a vector to another one.
 * @param vector Vector to change.
 * @param other Vector to add.
 * @return The sum.
 */
static inline FieldVec4A add_to(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    return vector;
}

/**
 * @brief Scale a copy of a vector.
 * @param vector Vector to scale.
 * @param scale Scale.
 * @return Scaled vector.
 */
static inline FieldVec4A scaled(const FieldVec4A& vector, float scale)
{
    FieldVec4A result = vector;
    return scale_vector(result, scale);
}

/**
 * @brief Read the vertical axis of the first pad's right stick.
 * @param pads Pads.
 * @return Axis, or zero while the sticks are disabled.
 */
static inline s32 get_right_stick_y(const BattlePads* pads)
{
    if (pads->pads[0].sticks_disabled != 0)
    {
        return 0;
    }

    return pads->pads[0].right_y;
}

/**
 * @brief Throw a battle sphere from above the actor in the direction it faces. The right stick gives the ball its spin.
 * @param player Item effect player.
 * @param thrower Actor that throws.
 * @param unused Not used.
 * TODO: My guess is that the value from the right stick is a spin; it is only passed on to the ball.
 */
void throw_item_ball(BattleMagicScript* player, BattleActor* thrower, s32 unused)
{
    FieldVec4A position;
    FieldVec4A velocity;
    float* velocity_z;
    float* velocity_y;
    FieldVec4A moved;
    Battle375C80Object* ball = (Battle375C80Object*)new (38, D_3E8170) BattleItemBall;
    position = thrower->position;
    position.y -= 100.0f;
    Battle375C80Object2* node = (Battle375C80Object2*)thrower->sound_emitter;

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    Battle375C80Object3* matrix = (Battle375C80Object3*)node->func_slot64();
    velocity_y = &velocity.y;
    velocity_z = &velocity.z;
    velocity.x = matrix->unk08;
    *velocity_y = matrix->unk18;
    *velocity_z = matrix->unk28;
    FieldVec4A step = scaled(velocity, 150.0f);
    moved = add_to(position, step);
    float spin = 31.415928f * get_right_stick_y(g_battle->pads) / -80.0f;
    *velocity_y -= 0.2f;
    velocity.x *= 1500.0f;
    *velocity_y *= 1500.0f;
    *velocity_z *= 1500.0f;
    velocity.w *= 1500.0f;
    FieldVec4A start_velocity = velocity;

    if (ball != 0)
    {
        if (ball->func_slot7C(0, thrower) != 0)
        {
            launch_item_ball((BattleItemBall*)ball, &position, &velocity, spin);
            ball->unk4e4 = player->unk08->get_used_item_flags();
        }
        else if (ball != 0)
        {
            ball->func_slot08(1);
        }
    }
}

struct Battle376050Object7
{
    u8 unk00[0x290];
    u8 unk290[0x1D8];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    u8 unk498[0x8];
    s8 unk4a0;
    u8 unk4a1[0x3];
    s32 unk4a4;
};

/**
 * @brief Put the state of the item on an actor. The kind of the effect picks one of two states.
 * @param self Item effect to work on.
 * @param target Actor that was hit.
 * TODO: My guess is that the two states are freezing and stunning.
 */
void func_00369280(Battle376050Object7* self, void* target)
{
    if (self->unk4a4 == 0)
    {
        poison_actor((Battle292EA0Object2*)target, 0);
        BattleMagicScript* script = g_battle->app->item_effects;
        *(s32*)&script->unk04 = (s32)target;
        react_to_item_damage(script, 0);
    }
    else
    {
        stun_actor((Battle294AA0Object3*)target, 0, 0);
    }
}
