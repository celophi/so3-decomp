#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3454-00/characters/color_cycling_field.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/interface/battle_collection_counter.h"
#include "overlays/3253-00/interface/battle_kernel.h"
#include "overlays/3253-00/interface/camp.h"
#include "overlays/3253-00/system/character_classes_create.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;

class BattleEnemyActor;

struct Battle221920Object2;
struct Battle23DAE0Object6;

/**
 * @brief Create the stage for the battle's place, then the actors of the party, the battle kernel, the menu, the
 *        trophies and the notices.
 */
void BattleSetup::create_stage_and_party()
{
    BattleActor* actor;
    void* characters;
    LibBattleSetup* files;
    s32 controlled_id;
    s32 first_id;
    s32 controlled_member;
    bool has_controlled_id;
    LibSystemSettings* settings;
    BattleStage* field;
    s32 stage = g_battle->status->stage_id;

    if (stage < 0 || stage >= 0x36)
    {
        debug_report_error(45, g_field_classes_create_cpp_name, 0x186CA, 0, 0, 0, 0);
        debug_show_errors(g_display);
    }

    switch (stage)
    {
    case 0:
        field = new (55, g_field_classes_create_cpp_name) BattlePlainStage;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 0xD:
    case 0xF:
    case 0x2A:
        field = new (65, g_field_classes_create_cpp_name) BattleRockyField(stage);
        break;
    default:
        field = new (69, g_field_classes_create_cpp_name) BattleStage;
        break;
    }

    app->stage_holder->set_stage(field);
    characters = app->characters;
    files = this->files;
    has_controlled_id = false;
    member_count = 0;
    settings = g_battle->settings;
    controlled_id = settings->controlled_character_id;

    for (s32 member = 0; member < MEMBER_COUNT; member++)
    {
        s16 character_id = app->party_records[member]->character_id;

        if (character_id != 0)
        {
            actor = (BattleActor*)create_party_actor(this, character_id);
            actor->record = app->party_records[member];
            ((BattlePlayerActor*)actor)->set_player_equipment(app->party_equipment[member]);
            register_battle_actor((Battle273350Object2*)characters, (BattleEnemyActor*)actor, 0);
            s32 file_count = 0;

            for (s32 file = 0; file < FILES_PER_MEMBER; file++)
            {
                if (files->get_file_key(file + LibBattleSetup::FILE_FIRST_MEMBER + member * FILES_PER_MEMBER) != -1)
                {
                    file_count++;
                }
            }

            s16 party_index = member_count;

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
                if (((LibCharacterEquipment*)actor->get_equipment())->get_skill_mastery(actor->record->character_id, ability, 0, 0, 0, 0, 0) != 0)
                {
                    actor->has_skills = 1;
                    break;
                }
            }

            actor->voice_set = member;
            member_slots[member_count] = member;
            member_file_counts[member] = file_count;
            member_count++;
        }
        else
        {
            member_file_counts[member] = 0;
        }
    }

    if (!has_controlled_id)
    {
        settings->controlled_character_id = first_id;
        controlled_member = 0;
    }

    g_battle->status->controlled_member = controlled_member;

    if (app->kernel == 0)
    {
        app->kernel = new (2199, g_init_cpp_name) BattleKernel;
    }

    void* menu = operator new(0x24, 2203, g_init_cpp_name);

    if (menu != 0)
    {
        menu = construct_menu_control((Battle221920Object2*)menu);
    }

    app->menu = (BattleMenuControl*)menu;
    BattleStatus* status = g_battle->status;
    void* trophies = operator new(0x100, 2215, g_init_cpp_name);

    if (trophies != 0)
    {
        trophies = (void*)construct_battle_trophies((Battle23DAE0Object6*)trophies);
    }

    status->trophies = (BattleTrophies*)trophies;
    g_update_list->append_node(status->trophies, -1);
    BattleNoticePanel* notices = new (2223, g_init_cpp_name) BattleNoticePanel;
    ((LibRenderer*)g_renderer)->append_node(notices, -1);
    g_battle->app->notices = notices;
    FlushCache(0);
}

/**
 * @brief Get the equipment of an actor that has none.
 * @return Always zero.
 */
LibCharacterEquipment* BattleActor::get_equipment()
{
    return 0;
}
