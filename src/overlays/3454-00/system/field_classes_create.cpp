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
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;

class BattleEnemyActor;

struct Battle1E8DE0Object11;
struct Battle1E8DE0Object4;
struct Battle23DAE0Object6;
class Battle265080Object;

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
    BattleApp* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle1E8DE0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    BattleStatus* unk68;
};

struct Battle1E8DE0Object11
{
    u8 unk00[0x18];
    s32 unk18;
    LibCharacterRecord* unk1c[3];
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

struct Battle1E8DE0Object9
{
    s16 unk00[1];
    s16 unk02;
    s16 unk04;
    u8 unk06[0x2];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Create the stage for the battle's place, then the actors of the party, the battle kernel, the menu, the
 *        trophies and the notices. The game hangs here on purpose when a character is in the party twice.
 * @param self Battle setup.
 */
void create_stage_and_party(BattleSetup* self)
{
    Battle1E8DE0Object9 party_ids;
    BattleActor* actor;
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
    BattleStatus* status = ((Battle1E8DE0Object*)g_battle)->unk68;
    spare = operator new[]((battle_random() & 0xFF) + 8, 0);

    s32 stage = status->stage_id;

    switch (stage)
    {
    case 0:
    {
        void* memory = (void*)new (0) BattlePlainStage;

        new_stage = (BattleRockyField*)memory;
        break;
    }
    case 0x36:
    {
        void* memory = (void*)new (0) BattleColorCyclingStage;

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
        void* memory = (void*)new (0) BattleStage;

        new_stage = (BattleRockyField*)memory;
        break;
    }
    }

    self->app->stage_holder->set_stage((BattleStage*)new_stage);

    if ((resident_next_random_word() & 0x1FFFF) >= 0xD8A2)
    {
        self->app->kernel = new (0) BattleKernel;
    }

    spare2 = operator new[]((resident_next_random_word() & 0xFF) + 0x10, 0);
    characters = self->app->characters;
    battle_setup = (void*)(s32)self->files;
    has_controlled_id = 0;
    self->member_count = 0;
    Battle1E8DE0Object4* controlled_id_address = ((Battle1E8DE0Object*)g_battle)->unk04;
    settings = controlled_id_address;
    controlled_id_address = (Battle1E8DE0Object4*)((u8*)controlled_id_address + 0x21);
    controlled_id = controlled_id_address->unk00;

    for (s32 member = 0; member < 3; member++)
    {
        s16 character_id = ((Battle1E8DE0Object11*)self->app)->unk1c[member]->character_id;
        void* spare3 = 0;

        if (character_id != 0)
        {
            if ((u32)((s32)resident_input_get_seconds((const ResidentInputSystem*)(s32)resident_system_get_input((ResidentSystem*)(s32)resident_get_system())) & 0xF) >= 8)
            {
                spare3 = operator new[](battle_random() % 130 + 0x40, 0);
            }

            actor = (BattleActor*)create_party_actor(self, character_id);
            operator delete(spare3);
            actor->record = ((Battle1E8DE0Object11*)self->app)->unk1c[member];
            ((BattlePlayerActor*)actor)->set_player_equipment(self->app->party_equipment[member]);
            register_battle_actor((Battle273350Object2*)characters, (BattleEnemyActor*)actor, 0);
            s32 file_count = 0;

            for (s32 skill_index = 0; skill_index < 7; skill_index++)
            {
                if (((LibBattleSetup*)battle_setup)->get_file_key(skill_index + 3 + member * 7) != -1)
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
                has_controlled_id = 1;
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
            self->member_slots[self->member_count] = member;
            self->versus_fighters[self->member_count] = actor;
            self->member_file_counts[member] = file_count;
            self->member_count++;
            *(s16*)((u8*)&party_ids + member * 2) = character_id;
        }
        else
        {
            *(s16*)((u8*)&party_ids + member * 2) = -(member + 1);
            self->member_file_counts[member] = 0;
        }
    }

    if ((*(s16*)((u8*)&party_ids) == party_ids.unk02 || *(s16*)((u8*)&party_ids) == party_ids.unk04 || party_ids.unk02 == party_ids.unk04) &&
        ((Battle1E8DE0Object*)g_battle)->unk2c_bits.bit7 == 0)
    {
        self->is_halted = 1;

        while (1)
        {
        }
    }

    if (!has_controlled_id)
    {
        settings->unk21 = first_id;
        controlled_member = 0;
    }

    ((Battle1E8DE0Object*)g_battle)->unk68->controlled_member = controlled_member;
    operator delete(spare);

    if (self->app->kernel == 0)
    {
        self->app->kernel = new (0) BattleKernel;
    }

    BattleMenuControl* menu = new (0) BattleMenuControl;

    ((Battle1E8DE0Object11*)self->app)->unk8c = (s32)menu;
    operator delete(spare2);
    void* spare4 = operator new[]((s32)resident_random_below(0x40) + 0x10, 0);
    BattleStatus* status2 = ((Battle1E8DE0Object*)g_battle)->unk68;
    s32 trophies = (s32)operator new(0x114, 0);

    if (trophies != 0)
    {
        trophies = construct_battle_trophies((Battle23DAE0Object6*)trophies);
    }

    status2->trophies = (BattleTrophies*)trophies;
    g_update_list->append_node((void*)(s32)status2->trophies, -1);
    operator delete(spare4);
    BattleNoticePanel* notices = new (0) BattleNoticePanel;

    ((LibRenderer*)g_renderer)->append_node(notices, -1);
    ((Battle1E8DE0Object*)g_battle)->unk18->notices = notices;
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
