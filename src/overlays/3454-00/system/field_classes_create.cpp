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
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;

class BattleEnemyActor;

struct Battle23DAE0Object6;

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Create the stage for the battle's place, then the actors of the party, the battle kernel, the menu, the
 *        trophies and the notices. The game hangs here on purpose when a character is in the party twice.
 */
void BattleSetup::create_stage_and_party()
{
    s16 party_ids[4];
    BattleActor* actor;
    void* spare;
    void* spare2;
    void* characters;
    LibBattleSetup* files;
    s32 controlled_id;
    s32 first_id;
    s32 controlled_member;
    bool has_controlled_id;
    LibSystemSettings* settings;
    BattleStage* new_stage;
    BattleStatus* status = g_battle->status;
    spare = operator new[]((battle_random() & 0xFF) + 8, 0);

    s32 stage_id = status->stage_id;

    switch (stage_id)
    {
    case 0:
    {
        BattleStage* stage = new (0) BattlePlainStage;
        new_stage = stage;
        break;
    }
    case 0x36:
    {
        BattleStage* stage = new (0) BattleColorCyclingStage;
        new_stage = stage;
        break;
    }
    case 2:
    case 4:
    case 5:
    case 6:
    case 0xD:
    case 0xF:
    case 0x2A:
        BattleRockyField* flat_stage = new (0) BattleRockyField(stage_id);

        new_stage = flat_stage;
        break;
    default:
    {
        BattleStage* stage = new (0) BattleStage;
        new_stage = stage;
        break;
    }
    }

    app->stage_holder->set_stage(new_stage);

    if ((resident_next_random_word() & 0x1FFFF) >= 0xD8A2)
    {
        app->kernel = new (0) BattleKernel;
    }

    spare2 = operator new[]((resident_next_random_word() & 0xFF) + 0x10, 0);
    characters = app->characters;
    files = this->files;
    has_controlled_id = false;
    member_count = 0;
    settings = g_battle->settings;
    controlled_id = settings->controlled_character_id;

    for (s32 member = 0; member < MEMBER_COUNT; member++)
    {
        s16 character_id = app->party_records[member]->character_id;
        void* spare3 = 0;

        if (character_id != 0)
        {
            if ((u32)(resident_input_get_seconds(resident_system_get_input(resident_get_system())) & 0xF) >= 8)
            {
                spare3 = operator new[](battle_random() % 130 + 0x40, 0);
            }

            actor = (BattleActor*)create_party_actor(this, character_id);
            operator delete(spare3);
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
            versus_fighters[member_count] = actor;
            member_file_counts[member] = file_count;
            member_count++;
            party_ids[member] = character_id;
        }
        else
        {
            party_ids[member] = -(member + 1);
            member_file_counts[member] = 0;
        }
    }

    if ((party_ids[0] == party_ids[1] || party_ids[0] == party_ids[2] || party_ids[1] == party_ids[2]) &&
        !g_battle->unk2c_bits.is_versus)
    {
        is_halted = 1;

        while (1)
        {
        }
    }

    if (!has_controlled_id)
    {
        settings->controlled_character_id = first_id;
        controlled_member = 0;
    }

    g_battle->status->controlled_member = controlled_member;
    operator delete(spare);

    if (app->kernel == 0)
    {
        app->kernel = new (0) BattleKernel;
    }

    BattleMenuControl* menu = new (0) BattleMenuControl;

    app->menu = menu;
    operator delete(spare2);
    void* spare4 = operator new[]((s32)resident_random_below(0x40) + 0x10, 0);
    BattleStatus* status2 = g_battle->status;
    s32 trophies = (s32)operator new(0x114, 0);

    if (trophies != 0)
    {
        trophies = construct_battle_trophies((Battle23DAE0Object6*)trophies);
    }

    status2->trophies = (BattleTrophies*)trophies;
    g_update_list->append_node(status2->trophies, -1);
    operator delete(spare4);
    BattleNoticePanel* notices = new (0) BattleNoticePanel;

    ((LibRenderer*)g_renderer)->append_node(notices, -1);
    g_battle->app->notices = notices;
    FlushCache(0);
}
#pragma pop

/**
 * @brief Get the equipment of an actor that has none.
 * @return Always zero.
 */
LibCharacterEquipment* BattleActor::get_equipment()
{
    return 0;
}
