#include "overlays/3253-00/magic/dark_circle_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/item_effect_list.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle391CC0Object;
class BattleActor;

struct Battle243E00Object2;
struct Battle294F80Object3;
class Battle294F80Object4;
class Battle3915D0Object4;

extern u8 D_3E9138[];

class Battle3915D0Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    Battle3915D0Object4* unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x36];
    s8 unk1e2;
    u8 unk1e3[0x39];
    FieldVec4A unk220;
    u8 unk230[0x10];
    FieldVec4A unk240;
    u8 unk250[0x54];
    s32 unk2a4;
    u8 unk2a8[0x9];
    s8 unk2b1;
    u8 unk2b2[0x3];
    s8 unk2b5;
    u8 unk2b6[0x2];
    s8 unk2b8;
    u8 unk2b9[0x7];
    s32 unk2c0;
};

class Battle3915D0Object2
{
public:
    u8 unk00[0x18];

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

class Battle3915D0Object3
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

class Battle3915D0Object4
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
    u8 unkb0[0x1DC];
    Battle3915D0Object4* unk28c;
};

/**
 * @brief Let a soul fly out of the body of an actor and into the circle. It first moves away from the middle; how sharply it turns depends on whether the actor
 * stands near the middle.
 * @param self Effect to work on.
 * @param actor Actor that loses its soul.
 */
void create_dark_circle_soul(BattleDarkCircleEffect* self, Battle3915D0Object4* actor)
{
    FieldVec4A goal;
    FieldVec4A start_position;
    FieldVec4A center;
    FieldVec4A direction;
    FieldVec4A turn_settings;
    FieldVec4A speed_settings;
    Battle3915D0Object* soul = (Battle3915D0Object*)new (160, D_3E9120) BattleGeneralFlightModel;

    if (soul != 0)
    {
        soul->unk174 = actor;
        soul->unk178 = (s32)self->unk338;
        ((Battle3915D0Object2*)&soul->unkd0)->func_slot2C();
        s32 attack_kind;
        s32 attack_index = self->attack_index;
        attack_kind = self->attack_kind;
        soul->unk198 = attack_kind;
        soul->unk19c = attack_index;
        soul->unk2b5 = 1;
        soul->unkd8 = 3;
        soul->unkdc = 50.0f;
        soul->unk2a4 = 0x3D888889;
        Battle3915D0Object3* center_node = (Battle3915D0Object3*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E9138);

        if (center_node->unk61 == 0)
        {
            center_node->func_slot60();
        }

        goal.x = center_node->unk9c;
        goal.y = center_node->unkac;
        goal.z = center_node->unkbc;
        goal.w = 1.0f;
        soul->unk2b1 = 1;
        soul->unk240 = goal;
        actor = actor->unk28c;

        if (actor->unk61 == 0)
        {
            actor->func_slot60();
        }

        start_position.x = actor->unk9c;
        start_position.y = actor->unkac;
        start_position.z = *(float*)((u8*)actor + 0xBC);
        start_position.w = 1.0f;
        soul->unk60 = start_position;
        center = self->position;
        clear_vector((LibVector4*)&direction);
        direction.x = start_position.x - center.x;
        direction.z = start_position.z - center.z;

        if (direction.x == 0.0f && direction.z == 0.0f)
        {
            direction.x = 1.0f - 2.0f * battle_random_fraction();
            direction.z = 1.0f - 2.0f * battle_random_fraction();
        }

        func_004EA000(&direction);
        soul->unkf0 = direction;
        soul->unk1e2 = 0;
        center.y = 0.0f;

        if (vector_distance(&center, &start_position) <= 250.0f)
        {
            turn_settings.x = 0.0f;
            turn_settings.y = 0.008726646f;
            turn_settings.z = 0.31415927f;
            turn_settings.w = 0.0f;
            speed_settings.x = 8.0f;
            speed_settings.y = 1.0f;
            speed_settings.z = 25.0f;
            speed_settings.w = 0.0f;
        }
        else
        {
            turn_settings.x = 0.0f;
            turn_settings.y = 0.0034906585f;
            turn_settings.z = 0.27925268f;
            turn_settings.w = 0.0f;
            speed_settings.x = 5.0f;
            speed_settings.y = 0.75f;
            speed_settings.z = 30.0f;
            speed_settings.w = 0.0f;
        }

        Battle3C9A30Object* flight = (Battle3C9A30Object*)&soul->unk220;
        flight->unk60 = 2;
        flight->unk50 = turn_settings;
        flight->unk78 = 1000.0f;
        flight->unk93 = 1;
        soul->unk220 = speed_settings;
        bool has_failed = 1;

        if (soul->func_slot50(battle_get_indexed_entry(self->spell_data, 3), 0, 0) & 0xFF)
        {
            void* effects = g_battle->app->effects;
            s32 slot = battle_add_effect((Battle243E90Object3*)effects, soul, 1, 2);

            if (slot >= 0)
            {
                soul->unk2b8 = 0;
                soul->unkd0 = 2;
                soul->unkd4 = slot;
                has_failed = 0;
                self->souls[self->soul_count].soul = (Battle391CC0Object*)soul;
                self->souls[self->soul_count].pool = 2;
                self->souls[self->soul_count].slot = slot;
                self->souls[self->soul_count].serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                self->soul_count++;
            }
        }

        if (has_failed)
        {
            soul->func_slot10();
            soul = 0;
            FlushCache(0);
        }
    }

    if (soul == 0)
    {
        battle_show_debug_text(new (238, D_3E9120) BattleDebugText, D_3E9150);
    }
}

/**
 * @brief Try to defeat every actor on the side of the target that stands within 1000 units of the circle. This is done from frame 200 to frame 340; each
 * defeated actor sends its soul into the circle.
 */
void BattleDarkCircleEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C38B0((Battle3C83D0Object6*)this);

        switch (unk36f)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 200.0f))
            {
                unk36f++;
                return;
            }

            break;
        case 1:
            FieldVec4A center = position;
            void* caster = unk338;
            u8 target_side = ((BattleActor*)this->target)->is_enemy;
            s32 index = 0;
            BattleCharacterManager* actors = g_battle->app->characters;

            do
            {
                void* actor = actors->actors[0];

                if (actor != 0 && target_side == ((BattleActor*)actor)->is_enemy && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&center, (BattleActor*)actor, 1000.0f) &&
                    (try_dark_circle_defeat((Battle294F80Object3*)actor, (Battle294F80Object4*)caster) & 0xFF) != 0)
                {
                    create_dark_circle_soul(this, (Battle3915D0Object4*)actor);
                    show_item_result(g_battle->app->item_effects, 0x164, (BattleActor*)actor, 0, 1, 0);
                }

                index++;
                actors = (BattleCharacterManager*)((u8*)actors + 4);
            } while (index < 0xB);

            if (!(battle_get_part_frame(&part_set) < 340.0f))
            {
                unk36f++;
            }

            break;
        }
    }
}
