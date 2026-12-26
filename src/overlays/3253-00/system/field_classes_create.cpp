#include "overlays/3253-00/system/field_classes_create.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/color_cycling_field.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/interface/battle_collection_counter.h"
#include "overlays/3253-00/interface/battle_kernel.h"
#include "overlays/3253-00/interface/camp.h"
#include "overlays/3253-00/system/character_classes_create.h"

class BattleActor;

class BattleEnemyActor;

struct Battle220570Object;
struct Battle221920Object2;
struct Battle23DAE0Object6;
class Battle265080Object;
struct Battle266080Object2;
struct Battle277AB0Object;

/** The battle app's copies of the party's records and equipment. */
struct BattlePartyRecords
{
    u8 unk00[0x1C];
    LibCharacterRecord* records[3];
    void* equipment[3];
};

/** The battle setup's fields that place the party. */
struct Battle1E8DE0Object8
{
    u8 unk00[0x50];
    s16 member_count;
    u8 unk52[0x4];
    s16 member_file_counts[6];
    s16 member_slots[43];
    BattleData_18* app;
    u8 unkbc[0x4];
    LibBattleSetup* files;
};

/**
 * @brief Create the stage for the battle's place, then the actors of the party, the battle kernel, the menu, the
 *        trophies and the notices.
 * @param self Battle setup.
 */
void create_stage_and_party(Battle1E8DE0Object8* self)
{
    BattleActor* actor;
    void* characters;
    LibBattleSetup* files;
    s32 controlled_id;
    s32 first_id;
    s32 controlled_member;
    bool has_controlled_id;
    BattleData_4* settings;
    void* field;
    s32 stage = g_battle->status->stage_id;

    if (stage < 0 || stage >= 0x36)
    {
        func_115C20(45, D_3DFA50, 0x186CA, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    switch (stage)
    {
    case 0:
    {
        void* memory = operator new(0x1E0, 55, D_3DFA50);

        if (memory != 0)
        {
            memory = func_00270090((Battle266080Object2*)memory);
        }

        field = memory;
        break;
    }
    case 2:
    case 4:
    case 5:
    case 6:
    case 0xD:
    case 0xF:
    case 0x2A:
        field = new (65, D_3DFA50) BattleRockyField(stage);
        break;
    default:
        field = operator new(0x1E0, 69, D_3DFA50);

        if (field != 0)
        {
            field = (void*)construct_battle_height_grid((Battle266080Object2*)field);
        }

        break;
    }

    set_current_stage((Battle265080Object*)self->app->stage_holder, (s32)field);
    characters = self->app->characters;
    files = self->files;
    has_controlled_id = false;
    self->member_count = 0;
    settings = g_battle->settings;
    controlled_id = settings->unk21;

    for (s32 member = 0; member < 3; member++)
    {
        s16 character_id = ((BattlePartyRecords*)self->app)->records[member]->character_id;

        if (character_id != 0)
        {
            actor = (BattleActor*)create_party_actor(self, character_id);
            actor->record = ((BattlePartyRecords*)self->app)->records[member];
            set_player_equipment((Battle277AB0Object*)actor, (LibCharacterEquipment*)((BattlePartyRecords*)self->app)->equipment[member]);
            register_battle_actor((Battle273350Object2*)characters, (BattleEnemyActor*)actor, 0);
            s32 file_count = 0;

            for (s32 skill_index = 0; skill_index < 7; skill_index++)
            {
                if (files->get_file_key(skill_index + 3 + member * 7) != -1)
                {
                    file_count++;
                }
            }

            s16 party_index = self->member_count;

            if (party_index == 0)
            {
                first_id = character_id;
            }

            if (controlled_id == character_id)
            {
                controlled_member = (s16)party_index;
                has_controlled_id = true;
            }

            for (s32 ability = 0; ability < 0x20; ability++)
            {
                if (func_004093B0((void*)actor->get_equipment(), actor->record->character_id, ability, 0, 0, 0, 0, 0) != 0)
                {
                    actor->unk540_bits.ignores_gravity = 1;
                    break;
                }
            }

            actor->voice_set = member;
            self->member_slots[self->member_count] = member;
            self->member_file_counts[member] = file_count;
            self->member_count++;
        }
        else
        {
            self->member_file_counts[member] = 0;
        }
    }

    if (!has_controlled_id)
    {
        settings->unk21 = first_id;
        controlled_member = 0;
    }

    g_battle->status->controlled_member = controlled_member;

    if (self->app->kernel == 0)
    {
        void* kernel = operator new(0xD0, 2199, D_3DFA28);

        if (kernel != 0)
        {
            kernel = construct_battle_kernel((Battle220570Object*)kernel);
        }

        self->app->kernel = (BattleKernel*)kernel;
    }

    void* menu = operator new(0x24, 2203, D_3DFA28);

    if (menu != 0)
    {
        menu = construct_menu_control((Battle221920Object2*)menu);
    }

    self->app->menu = (BattleMenuControl*)menu;
    BattleStatus* status = g_battle->status;
    void* trophies = operator new(0x100, 2215, D_3DFA28);

    if (trophies != 0)
    {
        trophies = (void*)construct_battle_trophies((Battle23DAE0Object6*)trophies);
    }

    status->trophies = (BattleTrophies*)trophies;
    g_update_list->append_node(status->trophies, -1);
    BattleNoticePanel* notices = new (2223, D_3DFA28) BattleNoticePanel;
    ((LibRenderer*)g_renderer)->append_node(notices, -1);
    g_battle->app->notices = notices;
    func_0013DAA0(0);
}

/**
 * @brief Get the equipment of an actor that has none.
 * @return Always zero.
 */
s32 BattleActor::get_equipment()
{
    return 0;
}
