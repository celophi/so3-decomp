#include "overlays/3454-00/system/field_classes_create.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/color_cycling_field.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/interface/battle_collection_counter.h"
#include "overlays/3454-00/interface/battle_kernel.h"
#include "overlays/3454-00/interface/camp.h"
#include "overlays/3454-00/system/character_classes_create.h"

class BattleActor;

class BattleEnemyActor;

struct Battle1E8DE0Object10;
struct Battle1E8DE0Object11;
struct Battle1E8DE0Object12;
struct Battle1E8DE0Object2;
struct Battle1E8DE0Object4;
class Battle1E8DE0Object5;
struct Battle220570Object;
struct Battle221920Object2;
struct Battle23DAE0Object6;
class Battle265080Object;
struct Battle266080Object2;
struct Battle2689C0Object2;
struct Battle277AB0Object;

s32 func_00100B00(u32 value0, s32 value1);

s32 func_0010CAA0(s32 value0);

struct Battle1E8DE0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1E8DE0Object
{
    u8 unk00[0x4];
    Battle1E8DE0Object4* unk04;
    u8 unk08[0x10];
    Battle1E8DE0Object10* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle1E8DE0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle1E8DE0Object2* unk68;
};

struct Battle1E8DE0Object2
{
    s8 unk00;
    u8 unk01[0x3];
    u8 unk04;
    u8 unk05[0xEB];
    s32 unkf0;
};

struct Battle1E8DE0Object8Bits49
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1E8DE0Object8
{
    u8 unk00[0x49];
    union
    {
    u8 unk49;
    Battle1E8DE0Object8Bits49 unk49_bits;
    };
    u8 unk4a[0xA];
    s16 unk54;
    u8 unk56[0x4];
    s16 unk5a[6];
    s16 unk66[53];
    Battle1E8DE0Object11* unkd0;
    u8 unkd4[0x4];
    s32 unkd8;
    u8 unkdc[0x198];
    Battle1E8DE0Object5* unk274[1];
};

struct Battle1E8DE0Object11
{
    u8 unk00[0x18];
    s32 unk18;
    Battle1E8DE0Object12* unk1c[3];
    s32 unk28[17];
    Battle265080Object* unk6c;
    s32 unk70;
    u8 unk74[0x18];
    s32 unk8c;
};

struct Battle1E8DE0Object4
{
    u8 unk00;
    u8 unk01[0x20];
    s8 unk21;
};

struct Battle1E8DE0Object12
{
    s16 unk00;
};

struct Battle1E8DE0Object5Bits540
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

class Battle1E8DE0Object5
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

    virtual s32 func_slotA0();

    u8 unk04[0x53C];
    union
    {
    u8 unk540;
    Battle1E8DE0Object5Bits540 unk540_bits;
    };
    u8 unk541[0x43];
    s16 unk584;
    u8 unk586[0x5FE];
    Battle1E8DE0Object12* unkb84;
};

struct Battle1E8DE0Object9
{
    s16 unk00[1];
    s16 unk02;
    s16 unk04;
    u8 unk06[0x2];
};

struct Battle1E8DE0Object10
{
    u8 unk00[0x110];
    s32 unk110;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Create the stage for the battle's place, then the actors of the party, the battle kernel, the menu, the
 *        trophies and the notices. The game hangs here on purpose when a character is in the party twice.
 * @param self Battle setup.
 */
void create_stage_and_party(Battle1E8DE0Object8* self)
{
    Battle1E8DE0Object9 party_ids;
    Battle1E8DE0Object5* actor;
    void* spare;
    void* spare2;
    void* characters;
    void* battle_setup;
    s32 controlled_id;
    s32 first_id;
    s32 controlled_member;
    bool has_controlled_id;
    Battle1E8DE0Object4* settings;
    BattleRockyField* new_stage;
    Battle1E8DE0Object2* status = ((Battle1E8DE0Object*)g_battle)->unk68;
    spare = (void*)func_00100B00((battle_random() & 0xFF) + 8, 0);

    s32 stage = status->unk04;

    switch (stage)
    {
    case 0:
    {
        void* memory = (void*)func_00100AC0(0x200, 0);

        if (memory != 0)
        {
            memory = (void*)(s32)func_00268B10((Battle266080Object2*)memory);
        }

        new_stage = (BattleRockyField*)memory;
        break;
    }
    case 0x36:
    {
        void* memory = (void*)func_00100AC0(0x220, 0);

        if (memory != 0)
        {
            memory = (void*)construct_color_cycling_field((Battle2689C0Object2*)memory);
        }

        new_stage = (BattleRockyField*)memory;
        break;
    }
    case 2:
    case 4:
    case 5:
    case 6:
    case 0xD:
    case 0xF:
    case 0x2A:
        BattleRockyField* flat_stage = new (0) BattleRockyField(stage);

        new_stage = flat_stage;
        break;
    default:
    {
        void* memory = (void*)func_00100AC0(0x200, 0);

        if (memory != 0)
        {
            memory = (void*)construct_battle_height_grid((Battle266080Object2*)memory);
        }

        new_stage = (BattleRockyField*)memory;
        break;
    }
    }

    set_current_stage(self->unkd0->unk6c, (s32)new_stage);

    if ((resident_next_random_word() & 0x1FFFF) >= 0xD8A2)
    {
        void* kernel = (void*)func_00100AC0(0x110, 0);

        if (kernel != 0)
        {
            kernel = (void*)(s32)construct_battle_kernel((Battle220570Object*)kernel);
        }

        self->unkd0->unk18 = (s32)kernel;
    }

    spare2 = (void*)func_00100B00((resident_next_random_word() & 0xFF) + 0x10, 0);
    characters = (void*)self->unkd0->unk70;
    battle_setup = (void*)self->unkd8;
    has_controlled_id = 0;
    self->unk54 = 0;
    Battle1E8DE0Object4* controlled_id_address = ((Battle1E8DE0Object*)g_battle)->unk04;
    settings = controlled_id_address;
    controlled_id_address = (Battle1E8DE0Object4*)((u8*)controlled_id_address + 0x21);
    controlled_id = controlled_id_address->unk00;

    for (s32 member = 0; member < 3; member++)
    {
        s16 character_id = self->unkd0->unk1c[member]->unk00;
        void* spare3 = 0;

        if (character_id != 0)
        {
            if ((u32)(func_0011DF70(func_001012D0(func_0010D8E0())) & 0xF) >= 8)
            {
                spare3 = (void*)func_00100B00(battle_random() % 130 + 0x40, 0);
            }

            actor = (Battle1E8DE0Object5*)create_party_actor(self, character_id);
            func_00100B40(spare3);
            actor->unkb84 = self->unkd0->unk1c[member];
            set_player_equipment((Battle277AB0Object*)actor, (LibCharacterEquipment*)self->unkd0->unk28[member]);
            register_battle_actor((Battle273350Object2*)characters, (BattleEnemyActor*)actor, 0);
            s32 file_count = 0;

            for (s32 skill_index = 0; skill_index < 7; skill_index++)
            {
                if (((LibBattleSetup*)battle_setup)->get_file_key(skill_index + 3 + member * 7) != -1)
                {
                    file_count++;
                }
            }

            s16 party_index = self->unk54;

            if (party_index == 0)
            {
                first_id = character_id;
            }

            if (controlled_id == character_id)
            {
                controlled_member = (s16)party_index;
                has_controlled_id = 1;
            }

            for (s32 ability = 0; ability < 0x20; ability++)
            {
                if (func_00408EA0((void*)actor->func_slotA0(), actor->unkb84->unk00, ability, 0, 0, 0, 0, 0) != 0)
                {
                    actor->unk540_bits.bit7 = 1;
                    break;
                }
            }

            actor->unk584 = member;
            self->unk66[self->unk54] = member;
            self->unk274[self->unk54] = actor;
            self->unk5a[member] = file_count;
            self->unk54++;
            *(s16*)((u8*)&party_ids + member * 2) = character_id;
        }
        else
        {
            *(s16*)((u8*)&party_ids + member * 2) = -(member + 1);
            self->unk5a[member] = 0;
        }
    }

    if ((*(s16*)((u8*)&party_ids) == party_ids.unk02 || *(s16*)((u8*)&party_ids) == party_ids.unk04 || party_ids.unk02 == party_ids.unk04) &&
        ((Battle1E8DE0Object*)g_battle)->unk2c_bits.bit7 == 0)
    {
        self->unk49_bits.bit5 = 1;

        while (1)
        {
        }
    }

    if (!has_controlled_id)
    {
        settings->unk21 = first_id;
        controlled_member = 0;
    }

    ((Battle1E8DE0Object*)g_battle)->unk68->unk00 = controlled_member;
    func_00100B40(spare);

    if (self->unkd0->unk18 == 0)
    {
        void* late_kernel = (void*)func_00100AC0(0x110, 0);

        if (late_kernel != 0)
        {
            late_kernel = (void*)(s32)construct_battle_kernel((Battle220570Object*)late_kernel);
        }

        self->unkd0->unk18 = (s32)late_kernel;
    }

    void* menu = (void*)func_00100AC0(0x24, 0);

    if (menu != 0)
    {
        menu = (void*)(s32)construct_menu_control((Battle221920Object2*)menu);
    }

    self->unkd0->unk8c = (s32)menu;
    func_00100B40(spare2);
    void* spare4 = (void*)func_00100B00(func_0010CAA0(0x40) + 0x10, 0);
    Battle1E8DE0Object2* status2 = ((Battle1E8DE0Object*)g_battle)->unk68;
    s32 trophies = func_00100AC0(0x114, 0);

    if (trophies != 0)
    {
        trophies = construct_battle_trophies((Battle23DAE0Object6*)trophies);
    }

    status2->unkf0 = trophies;
    g_update_list->append_node((void*)status2->unkf0, -1);
    func_00100B40(spare4);
    BattleNoticePanel* notices = new (0) BattleNoticePanel;

    ((LibRenderer*)g_renderer)->append_node(notices, -1);
    ((Battle1E8DE0Object*)g_battle)->unk18->unk110 = (s32)notices;
    func_00121FE0(0);
}
#pragma pop

/**
 * @brief Get the equipment of an actor that has none.
 * @return Always zero.
 */
s32 BattleActor::get_equipment()
{
    return 0;
}
