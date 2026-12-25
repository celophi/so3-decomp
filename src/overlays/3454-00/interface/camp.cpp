#include "overlays/3454-00/interface/camp.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/interface/battle_camp.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;

class BattleEnemyActor;
class BattlePlayerActor;

struct Battle1DF530Object;
struct Battle220D50Object7;
class Battle2210E0Object2;
struct Battle2210E0Object3;
struct Battle2212A0Object;
struct Battle2217B0Object;
struct Battle221920Object;
struct Battle274730Object5;
struct Battle290CB0Object;

extern u8 D_15DA70[];

struct Battle220C30Object
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
};

/**
 * @brief Allocate the texture buffer for changing equipment, from the field heap, the packet heap or the low memory,
 *        whichever has room.
 * @param self Menu control.
 */
void allocate_menu_texture_buffer(Battle220C30Object* self)
{
    void* old_buffer = (void*)self->unk18;

    if (old_buffer != 0)
    {
        operator delete(old_buffer);
        self->unk18 = 0;
    }

    self->unk1c = 0;
    s32 buffer = 0;

    if (g_field_allocation_heap != 0)
    {
        buffer = (s32)resident_heap_allocate(g_field_allocation_heap, 0x455C8);
    }

    if (buffer != 0)
    {
        FlushCache(0);
        self->unk1c = (buffer + 0x7F) & ~0x7F;
        self->unk18 = buffer;
        return;
    }

    s32 packet_heap = g_battle->app->packet_heap;

    if (packet_heap != 0)
    {
        buffer = (s32)resident_heap_allocate((void*)packet_heap, 0x455C8);

        if (buffer != 0)
        {
            FlushCache(0);
            self->unk1c = (buffer + 0x7F) & ~0x7F;
            self->unk18 = buffer;
        }
    }

    if (buffer == 0)
    {
        s32 low_block = allocate_low_block((Battle1DF530Object*)g_battle->app, 0x45548, 0x80);

        if (low_block != 0)
        {
            FlushCache(0);
            self->unk1c = low_block;
            self->unk18 = low_block;
        }
    }
}

struct Battle220D50Object7Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle220D50Object7
{
    u8 unk00[0x7];
    union
    {
    u8 unk07;
    Battle220D50Object7Bits7 unk07_bits;
    };
    u8 unk08[0x6C];
    s32 unk74;
};

/**
 * @brief Let the party escape. The delay of each member grows with the level of the enemies compared to the party,
 *        and slow members need longer.
 * @param self Menu control.
 */
void start_escape(Battle2212A0Object* self)
{
    float base_delay;
    float walk_speed;
    float escape_delay;
    BattleCharacterManager* characters;
    s32 party_level;
    s32 enemy_level;
    s32 party_size;
    s32 enemy_size;
    s32 i;
    s32 index;
    BattleActor* actor;
    BattleActor* member;
    s32 member_level;
    s32 opponent_level;
    LibCharacterRecord* member_record;
    LibCharacterRecord* enemy_record;
    s32 delay;
    s32 party_effects;
    party_level = 0;
    enemy_level = 0;
    party_size = 0;
    enemy_size = 0;
    characters = g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        actor = (BattleActor*)*(s32*)((u8*)characters + i * 4 + 120);

        if (actor != 0 && !battle_actor_is_down(actor))
        {
            if (!(battle_get_side(actor, 0) & 0xFF))
            {
                member_record = actor->record;
                member_level = lib_character_level(member_record);

                party_level += member_level;
                party_size++;
            }
            else
            {
                enemy_record = actor->record;
                opponent_level = lib_character_level(enemy_record);

                enemy_level += opponent_level;
                enemy_size++;
            }
        }
    }

    if (party_size <= 0)
    {
        party_size = 1;
    }

    party_level /= party_size;

    if (enemy_size <= 0)
    {
        enemy_size = 1;
    }

    enemy_level /= enemy_size;
    delay = (enemy_level - party_level + 5) * 30;

    if (delay <= 0x36)
    {
        delay = 0x37;
    }
    else if (delay > 780)
    {
        delay = 780;
    }

    party_effects = ((Battle220D50Object7*)g_battle->status)->unk74;

    if (party_effects & 4)
    {
        delay = 6;
    }
    else
    {
        if (party_effects & 2)
        {
            delay -= delay / 3;
        }
        else if (party_effects & 1)
        {
            delay -= delay / 5;
        }
    }

    index = 0;
    base_delay = delay;

    do
    {
        member = (BattleActor*)*(s32*)((u8*)characters + 120);

        if (member != 0 && !battle_actor_is_down(member) && (battle_get_side(member, 0) & 0xFF) != 1)
        {
            walk_speed = member->walk_speed;

            if (walk_speed <= 0.9f)
            {
                escape_delay = base_delay + (70.0f + 60.0f * func_0010C8E0());
            }
            else if (walk_speed <= 1.05f)
            {
                escape_delay = base_delay + (25.0f + 45.0f * func_0010C8E0());
            }
            else
            {
                escape_delay = base_delay + 20.0f * func_0010C8E0();
            }

            if (escape_delay < 15.0f)
            {
                escape_delay = 15.0f;
            }

            member->escape_delay = escape_delay;
        }

        index++;
        characters = (BattleCharacterManager*)((u8*)characters + 4);
    } while (index < 0xB);

    ((Battle220D50Object7*)g_battle->status)->unk07_bits.bit6 = 1;
}

struct Battle2210E0Object3
{
    u8 unk00[0x78];
    Battle2210E0Object2* unk78[47];
    s32 unk134;
};

class Battle2210E0Object2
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

    virtual s32 func_slotB4();

    u8 unk04[0x55A];
    u8 unk55e;
    u8 unk55f[0x6D];
    s32 unk5cc;
    u8 unk5d0[0x5B4];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x15A];
    s8 unkce2;
};

/**
 * @brief Return the record of a character.
 * @param target Character.
 * @return Character record.
 */
static inline LibCharacterRecord* record_of(Battle2210E0Object2* target)
{
    return target->unkb84;
}

/**
 * @brief Work out which menu commands each party member can't use now, because of its state, ailments, fury or
 *        skills.
 * @param self Menu control.
 */
void update_blocked_commands(Battle2212A0Object* self)
{
    s32 party_count;
    s32 i;
    u8 blocked;
    Battle2210E0Object2* member;
    Battle2210E0Object3* characters;
    characters = (Battle2210E0Object3*)g_battle->app->characters;
    party_count = characters->unk134;

    for (i = 0; i < party_count; i++)
    {
        member = characters->unk78[i];
        u8 current_state = member->unk55e;
        blocked = 0;

        if ((current_state != 0 && current_state != 4) || battle_actor_is_down((BattleActor*)member) || character_flags(record_of(member)) & 0x36 ||
            member->unk5cc & 1 || 0.0625f * record_of(member)->scaled_fury <= 0.0f)
        {
            blocked |= 0xF;
        }

        if (can_enemy_cast((BattleEnemyActor*)(Battle290CB0Object*)member) == 0 || func_00290C00((BattlePlayerActor*)member))
        {
            blocked |= 1;
        }

        if (member->func_slotB4() == 0)
        {
            blocked |= 8;
        }

        member->unkce2 = blocked;
    }
}

struct Battle221250Object2
{
    u8 unk00[0x20];
    BattleMenuWindows* unk20;
};

struct Battle221250ObjectBase
{
    u8 unk00[0x10];
};

class Battle221250Object : public Battle221250ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);
};

/**
 * @brief Set up the menu's windows and put them into the update list.
 * @param self Menu control.
 * @param text_slot Resource slot of the battle texts.
 */
void create_menu_windows(Battle221250Object2* self, s32 text_slot)
{
    init_menu_windows(self->unk20, text_slot, 0xFFF861, 1);
    ((Battle221250Object*)g_update_list)->func_slot24((s32)self->unk20, -1);
}

struct Battle2212A0Menu
{
    u8 unk00[0x1338];
    void* unk1338;
    u8 unk133c[0x20];
    s32 unk135c;
    s32 unk1360;
    s32 unk1364;
    s32 unk1368;
    s32 unk136c;
    u8 unk1370[0xC];
    s16 unk137c;
    u8 unk137e[0x1D];
    u8 unk139b;
    u8 unk139c[0x5];
    u8 unk13a1;
    u8 unk13a2;
    u8 unk13a3;

    s32 is_open() const
    {
    return unk135c != 0;
    }

    s32 get_choice() const
    {
    return unk136c;
    }

    void open(s32 flags)
    {
    func_0044B190(unk1338, 320.0f, 170.0f);
    unk1364 = 1;
    unk135c = 1;
    unk1360 = 0;
    g_battle->app->kernel->unkf4_bits.can_switch_member = 0;
    unk139b = flags;
    unk13a1 = 0;
    unk13a2 = 0;
    unk13a3 = 0;
    }
};

struct Battle2212A0Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    void* unk18;
    u8 unk1c[0x4];
    Battle2212A0Menu* unk20;
};

void start_cast_on_target(BattleActor* self, s32 value, s32 value2);

void queue_notice(void* self, s32 value, s32 value2, s32 value3);

/**
 * @brief Return a character of the list.
 * @param list Character list.
 * @param index Position in the list.
 * @return Character, or 0.
 */
static inline BattleActor* get_actor(BattleCharacterManager* list, s32 index)
{
    return list->actors[index];
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Open the battle menu, wait until it closes, and carry out what was chosen: use an item, cast symbology,
 *        taunt, scan or escape.
 * @param self Menu control.
 */
void update_menu_control(Battle2212A0Object* self)
{
    if (g_battle->status->pause_flags & 0x28)
    {
        return;
    }

    switch (self->unk14)
    {
    case 0:
        break;
    case 1:
        if (!self->unk20->is_open())
        {
            allocate_menu_texture_buffer((Battle220C30Object*)self);
            update_blocked_commands(self);
            s32 flags = 0;
            s32 used_commands = g_battle->status->unk07_bits.commands_on_cooldown;

            if (used_commands & 1)
            {
                flags |= 2;
            }

            if (used_commands & 2)
            {
                flags |= 8;
            }

            if (self->unk18 == 0 || used_commands & 4)
            {
                flags |= 4;
            }

            if (g_battle->status->unk07_bits.is_escaping || g_battle->status->unk08_bits.is_escape_disabled)
            {
                flags |= 0x20;
            }

            flags |= (u8)g_battle->disabled_menu_commands;
            self->unk20->open(flags);
            self->unk14++;
        }

        break;
    case 2:
    {
        Battle2212A0Menu* menu = self->unk20;

        if (menu->unk13a1 != 0)
        {
            if (menu->unk13a2 != 0)
            {
                switch (menu->unk1368)
                {
                case 1:
                {
                    BattleActor* actor = get_actor(g_battle->get_unk18()->characters, g_battle->status->controlled_member);

                    if (prepare_item_use((Battle274730Object5*)actor, menu->unk137c) != 0)
                    {
                        g_battle->status->unk07_bits.commands_on_cooldown |= 1;
                        battle_actor_set_state((Battle2A0720Object4*)actor, 9);
                    }
                    else
                    {
                        resident_sound_play(((ResidentSound*)D_1B65F8), 3, 0, 0, 0x7F, 0x40, 0);
                    }

                    break;
                }
                case 0:
                {
                    BattleActor* actor = get_actor(g_battle->get_unk18()->characters, g_battle->status->controlled_member);
                    s32 skill;
                    s32 ignored;
                    s32 ignored2;
                    s32 ignored3;
                    func_00408EA0((void*)actor->get_equipment(), actor->record->character_id, menu->unk136c, &skill, &ignored2, &ignored, &ignored3, 0);
                    start_cast_on_target(actor, g_battle->app->kernel->item_target, skill);
                    break;
                }
                case 3:
                {
                    BattleActor* actor = get_actor(g_battle->get_unk18()->characters, g_battle->status->controlled_member);
                    s32 choice = menu->get_choice();

                    if (choice == 0)
                    {
                        battle_actor_set_state((Battle2A0720Object4*)actor, 0x11);
                        BattleTrophies* trophies = g_battle->status->trophies;

                        if (trophies != 0 && trophies->is_disabled == 0)
                        {
                            trophies->taunt_count++;
                            s32 taunt_number = trophies->taunt_count + 0x277;

                            switch (trophies->battle_id)
                            {
                            case 0xE8:
                                if (taunt_number >= 0x281 && !IS_TROPHY_DONE(trophies, 0x3C87))
                                {
                                    award_trophy_at(trophies, 0x3C87, &actor->position, 0x1C0, 0x222, 2);
                                }

                                break;
                            case 0xFC:
                                break;
                            case 0xFE:
                                if (taunt_number >= 0x281 && !IS_TROPHY_DONE(trophies, 0x3C86))
                                {
                                    award_trophy_at(trophies, 0x3C86, &actor->position, 0x1C0, 0x222, 2);
                                }

                                break;
                            }
                        }
                    }
                    else if (choice == 1)
                    {
                        queue_notice(g_battle->app->notices, g_battle->app->kernel->item_target, 1, -1);
                    }

                    if (choice == 0 || choice == 1)
                    {
                        g_battle->status->unk07_bits.commands_on_cooldown |= 2;
                    }

                    break;
                }
                case 5:
                    start_escape(self);
                    break;
                }
            }

            operator delete(self->unk18);
            self->unk18 = 0;
            g_battle->status->requested_pause_flags &= ~2;
            self->unk14 = 0;
        }

        break;
    }
    }
}
#pragma pop

struct Battle2217B0Object2
{
    s32 unk00;
    u8 unk04[0x14];
    void* unk18;
    u8 unk1c[0x4];
    Battle2217B0Object* unk20;
};

struct Battle2217B0Object
{
    u8 unk00[0x1338];
    s32 unk1338;
    s32 unk133c;
    s32 unk1340;
    s32 unk1344;
    s32 unk1348;
    s32 unk134c;
};

/**
 * @brief Destroy the menu control with its windows and its texture buffer.
 * @param self Menu control, may be null.
 * @param free_memory Above zero to free the memory as well.
 * @return The menu control.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 destroy_menu_control(Battle2217B0Object2* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15DA70;
        lib_object_detach_owner(self->unk20);
        Battle2217B0Object* windows = self->unk20;
        void* commands = (void*)windows->unk1338;

        if (commands != 0)
        {
            lib_callback_transform_detach((LibCallbackTransform*)commands);
        }

        s32 list = windows->unk133c;

        if (list != 0)
        {
            lib_callback_transform_detach((LibCallbackTransform*)((list + 0x20)));
        }

        s32 tactical_window = windows->unk1340;

        if (tactical_window != 0)
        {
            lib_callback_transform_detach((LibCallbackTransform*)((tactical_window + 0x20)));
        }

        s32 equipment_list = windows->unk1344;

        if (equipment_list != 0)
        {
            lib_callback_transform_detach((LibCallbackTransform*)((equipment_list + 0x20)));
        }

        s32 item_list = windows->unk1348;

        if (item_list != 0)
        {
            lib_callback_transform_detach((LibCallbackTransform*)((item_list + 0x20)));
        }

        s32 tooltip = windows->unk134c;

        if (tooltip != 0)
        {
            lib_callback_transform_detach((LibCallbackTransform*)((tooltip + 0x20)));
        }

        resident_enqueue_object(g_resident_release_queues, self->unk20);
        operator delete(self->unk18);
        self->unk18 = 0;
        g_battle->status->requested_pause_flags &= ~2;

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

    return (s32)self;
}

struct Battle221920Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s32 unk18;
    s32 unk1c;
    Battle221920Object* unk20;
};

struct Battle221920Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0x1390];
};

// TODO: this one only matches with common subexpressions off; I haven't worked out what the original did.
#pragma push
#pragma opt_common_subs off

struct Battle221920ObjectInit : Battle221920Object
{
    Battle221920ObjectInit()
    {
    }

    ~Battle221920ObjectInit();
};

struct Battle221920ObjectMade : Battle221920ObjectInit
{
    Battle221920ObjectMade()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15BE60;
    unk0e = 0;
    unk0f = 0;
    unk10 = 0;
    unk00 = (s32)D_15DA90;
    }
};

/**
 * @brief Construct the menu control and its windows object, with the menu closed.
 * @param self Menu control.
 * @return The menu control.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_menu_control(Battle221920Object2* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15DA70;
    self->unk14 = 0;
    self->unk15 = 0;
    self->unk16 = 0;
    self->unk17 = 0;
    Battle221920Object* windows = new (0) Battle221920ObjectMade;

    self->unk20 = windows;
    self->unk1c = 0;
    self->unk18 = 0;
    return self;
}
#pragma pop
