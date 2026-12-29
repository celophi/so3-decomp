#include "overlays/3454-00/system/battle_init.h"
#include "align.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/character_classes_create.h"
#include "overlays/3454-00/system/character_records.h"

class BattleEnemyActor;

struct Battle1E1320Object3;
struct Battle1E1870Object11;
class BattleApp;

struct Battle1E1870Object17;
struct Battle1E2240Object;
class LibBattleSetup;

struct LibBattleSetupData;

struct Battle1E2330Object6;
struct Battle242570Object5;
struct Battle242A20Object;
class Battle273350Object2;
extern u8 D_3DC210[];
extern u16 D_3DC220[];
extern u8 D_3DC2C0[];

void func_001E4850(void* object0, s32 value1);

void func_001E4FF0(void* object0, s32 value1);

void* func_00242A20(Battle242A20Object* self);

struct Battle1E0EF0Object2Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1E0EF0Object2
{
    u8 unk00[0x4A];
    union
    {
    u8 unk4a;
    Battle1E0EF0Object2Bits4a unk4a_bits;
    };
    u8 unk4b[0x85];
    BattleApp* unkd0;
    u8 unkd4[0x3FC];
    s32 unk4d0;
    void* unk4d4;
    s32 unk4d8;
    s32 unk4dc;
};

/**
 * @brief Upload the announcer's voice file once it has been read, and free its buffer when the upload is done.
 * @param self Battle setup.
 */
void load_announcer_voice(Battle1E0EF0Object2* self)
{
    switch (self->unk4dc)
    {
    case 0:
        if (self->unkd0->file_reader->get_request_state(self->unk4d8) != 0)
        {
            return;
        }

        self->unk4d0 = self->unkd0->file_reader->take_data(self->unk4d8);
        self->unk4dc++;
        return;
    case 1:
        if (resident_sound_upload_file(g_sound, (void*)self->unk4d0, 7, 0) != 0)
        {
            self->unk4dc++;
            return;
        }

        break;
    case 2:
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 0)
        {
            operator delete(self->unk4d4);
            self->unk4d4 = 0;
            self->unk4a_bits.bit1 = 1;
            self->unk4dc++;
            g_battle->unk2d_bits.has_announcer_voice = 1;
        }

        break;
    }
}

/**
 * @brief Choose one of five announcer voice files at random and queue its read.
 * @param self Battle setup.
 */
void queue_announcer_voice(BattleSetup* self)
{
    s32 buffer;
    s32 file_id;
    u32 block_size;
    ResidentHeap* packet_heap;
    buffer = 0;
    packet_heap = g_battle->app->packet_heap;
    file_id = 0xD80;
    file_id += (s32)resident_random_below(5);

    if (packet_heap != 0)
    {
        block_size = (s32)resident_get_resource_size((const ResidentArchive*)(s32)g_resource_archive, file_id) + 0x80;

        if (self->app->used_packet_memory + block_size < 0x6C0000)
        {
            s32 block = (s32)resident_heap_allocate_top(packet_heap, block_size);

            if (block != 0)
            {
                FlushCache(0);
                self->announcer_voice_allocation = block;
                BattleApp* app = self->app;
                buffer = align_128(block);
                app->used_packet_memory += block_size;
            }
        }
    }

    if (buffer == 0)
    {
        probe_largest_free_block();
        buffer = self->app->allocate_high_block(resident_get_resource_size((const ResidentArchive*)(s32)g_resource_archive, file_id), 0x80);
        self->announcer_voice_allocation = buffer;
    }

    if (buffer != 0)
    {
        self->announcer_voice_request = self->app->file_reader->queue_request(file_id, buffer, 0, 0, 0, 0, 1, 1);
        self->is_announcer_requested = 1;
    }
}

struct Battle1E1180Object4
{
    u8 unk00[0x4C];
    s16 unk4c;
    u8 unk4e[0x42];
    float unk90;
    float unk94;
    u8 unk98[0x30];
    s32 unkc8;
    u8 unkcc[0x4];
    BattleApp* unkd0;
    u8 unkd4[0x1A0];
    s32 unk274[1];
    BattleActor* unk278[1];
};

/**
 * @brief Show each fighter of a versus battle for a while before it starts, and tell the camera when all have been
 *        shown.
 * @param self Battle setup.
 */
void update_versus_camera(Battle1E1180Object4* self)
{
    if (!(((BattleState*)g_battle)->status->pause_flags & 8))
    {
        BattleCamera* camera = (BattleCamera*)self->unkd0->camera;
        s32 actor = self->unk274[self->unkc8];

        switch (self->unk4c)
        {
        case 0:
            camera->display_scale = 0.018f;
            ((BattleCamera*)camera)->set_camera_actor(actor);
            ((BattleCamera*)camera)->set_camera_mode(8, 1);
            camera->closeup_kind = 7;
            self->unk4c++;
            break;
        case 1:
            float blend = camera->display_scale;

            if (blend < 1.0f)
            {
                blend += 0.04f;

                if (!(blend <= 1.0f))
                {
                    blend = 1.0f;
                }

                camera->display_scale = blend;
            }

            float elapsed = self->unk90 + ((BattleState*)g_battle)->get_frame_ticks();
            self->unk90 = elapsed;

            if (!(elapsed < self->unk94) && !(blend < 1.0f))
            {
                BattleActor* next_actor;

                if (self->unkc8 > 1 || (next_actor = self->unk278[self->unkc8]) == 0)
                {
                    camera->is_intro_over = 1;
                    self->unk4c++;
                    return;
                }

                if (next_actor->can_appear != 0)
                {
                    self->unk90 = 0.0f;
                    self->unkc8++;
                    self->unk4c = 0;
                }
            }

            break;
        }
    }
}

struct Battle1E1320Object2
{
    u8 unk00[0xD0];
    Battle1E1320Object3* unkd0;
    u8 unkd4[0x4];
    LibBattleSetup* unkd8;
    u8 unkdc[0x130];
    u8* unk20c[1];
};

struct Battle1E1320Object3
{
    u8 unk00[0xC];
    s32 unk0c;

    void release(u32 size)
    {
    size -= 0x80;
    unk0c = unk0c - size;
    }
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/** Resident allocation header containing its two ownership markers. */
struct Battle1E1320Header
{
    u8 unk00[6];
    u16 marker;
    u8 unk08[0x14];
    s32 tag;
};

/**
 * @brief Free the first loaded file, in the order of a table, that lies in the packet heap. This makes room when a
 *        track pool cannot be created.
 * @param self Battle setup.
 */
void release_packet_heap_file(Battle1E1320Object2* self)
{
    for (u32 order = 0; order < 0x18; order++)
    {
        s32 file_index = D_3DC2C0[order];
        s32 file_buffer = (self->unkd8)->get_file_buffer(file_index);

        if ((self->unkd8)->file_buffer_owned(file_index) && file_buffer != 0)
        {
            u8* allocation = self->unk20c[file_index];
            Battle1E1320Header* block_header = (Battle1E1320Header*)((u8*)allocation - 0x20);

            if (block_header->tag == 0x4D655279 && block_header->marker == 0x4058)
            {
                self->unkd0->release(resident_get_resource_size(g_resource_archive, (self->unkd8)->get_file_key(file_index)));
                operator delete(self->unk20c[file_index]);
                self->unk20c[file_index] = 0;
                (self->unkd8)->set_file_buffer(file_index, 0, (self->unkd8)->file_buffer_owned(file_index));
                return;
            }
        }
    }
}
#pragma pop

/**
 * @brief When the bonus gauge is full, show the bonuses that are in effect. After 5, 10 and 15 battles won with a
 *        full gauge one more bonus is turned on first, chosen at random from the missing ones.
 * @param self Battle setup; unused.
 */
void announce_battle_bonus(void* self)
{
    s32 missing_bonuses[4];
    LibProtectedValues* bonus_values = g_battle->get_bonus_values();

    if (g_battle->get_bonus_values()->get_large_value() >= 6400 && g_battle->status->unk08_bits.has_bonus_gauge)
    {
        s32 won_battle_count = bonus_values->get_small_value();
        s32 needed_count = 0;

        if (won_battle_count == 5)
        {
            needed_count = 3;
        }

        if (won_battle_count == 10)
        {
            needed_count = 2;
        }

        if (won_battle_count == 15)
        {
            needed_count = 1;
        }

        if (needed_count > 0)
        {
            s32 bonus_flags = bonus_values->get_checked_word();
            memset(missing_bonuses, 0, sizeof(missing_bonuses));
            s32 missing_count = 0;

            for (s32 bonus = 0; bonus < 4; bonus++)
            {
                if (!(bonus_flags & 1))
                {
                    missing_bonuses[missing_count++] = 1 << bonus;
                }

                bonus_flags = (u32)bonus_flags >> 1;
            }

            if (needed_count == missing_count)
            {
                if (missing_count >= 2)
                {
                    for (s32 i = 0; i < 25; i++)
                    {
                        s32 other = resident_random_below(missing_count);
                        s32 swapped = missing_bonuses[other];
                        missing_bonuses[other] = missing_bonuses[0];
                        missing_bonuses[0] = swapped;
                    }
                }

                bonus_values->set_checked_word(missing_bonuses[0] | bonus_values->get_checked_word());
            }
        }

        void* announcement = operator new(0x1A0, 0);

        if (announcement != 0)
        {
            announcement = func_00242A20((Battle242A20Object*)announcement);
        }

        if (announcement != 0)
        {
            init_bonus_announcement((Battle242570Object5*)announcement, 0);
            ((LibRenderer*)g_renderer)->insert_node_after(g_renderer, announcement, -1);
        }

        return;
    }

    g_battle->status->unk09_bits.has_announced_bonus = 1;
}

struct Battle1E1630Object
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
    u8 unk05[0x3];
    u16 unk08[6];
};

/**
 * @brief Read an enemy's behavior settings from its file, splitting each packed id into a kind and a number.
 * @param self Battle setup; unused.
 * @param data Packed settings with their count in front, or null.
 * @param enemy Enemy that receives them.
 */
void read_behavior_settings(void* self, u8* data, BattleGiantBatActor* enemy)
{
    if (data == 0 || enemy == 0)
    {
        return;
    }

    s32 count = *(s32*)data;
    data += 4;
    bool has_second_kind = 0;

    for (s32 index = 0; index < count; index++)
    {
        BattleBehavior entry;
        memset(&entry, 0, sizeof(entry));
        Battle1E1630Object* record = (Battle1E1630Object*)data;
        u16 value00 = record->unk00;
        entry.condition = value00 >> 0xC;
        entry.threshold = value00 & 0xFFF;
        BattleBehaviorChoice* pair = entry.choices;
        entry.duration = record->unk02;
        entry.unk01 = record->unk04;
        u16* ids = record->unk08;

        data += 0x14;

        for (s32 choice = 0; choice < 6; choice++, ids++, pair++)
        {
            u8 kind = *ids >> 0xC;

            if (kind == 2)
            {
                has_second_kind = 1;
            }

            pair->chance = *data++;
            pair->action = kind;
            pair->value = *ids & 0xFFF;
        }

        enemy->behaviors[index] = entry;
        data += 2;
    }

    enemy->has_skills = has_second_kind;
}

struct Battle1E17F0Object
{
    u8 unk00[0xE];
    u8 unk0e;
    u8 unk0f[0x71];
};

struct Battle1E17F0Object3
{
    u8 unk00[0x58A];
    s16 unk58a;
    u8 unk58c[0x66C];
    Battle1E17F0Object* unkbf8[1];
};

/**
 * @brief Enter the action records of an actor's file into its table, each under its own index. At most 36 are
 *        taken.
 * @param self Battle setup; unused.
 * @param table Table of action records, or null.
 * @param actor Actor, or null.
 */
void register_action_data(void* self, BattleDataFile* table, Battle1E17F0Object3* actor)
{
    if (table == 0 || actor == 0)
    {
        return;
    }

    s32 record_count = table->unk0;
    Battle1E17F0Object* record = (Battle1E17F0Object*)table->unk4;

    if (record_count > 0x24)
    {
        record_count = 0x24;
    }

    actor->unk58a = record_count;

    for (s32 index = 0; index < record_count; index++)
    {
        if (record != 0)
        {
            actor->unkbf8[record->unk0e] = record;
            record++;
        }
    }
}

struct Battle1E1870Object2Bits8
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1E1870Object2
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05;
    u8 unk06[0x2];
    union
    {
    u8 unk08;
    Battle1E1870Object2Bits8 unk08_bits;
    };
    u8 unk09[0x3];
    s16 unk0c;
    u8 unk0e[0x6E];
    s32 unk7c;
};

struct Battle1E1870Object9Bits49
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E1870Object9
{
    u8 unk00[0x49];
    union
    {
    u8 unk49;
    Battle1E1870Object9Bits49 unk49_bits;
    };
    u8 unk4a[0x8];
    s16 unk52;
    u8 unk54[0x30];
    s16 unk84[38];
    BattleApp* unkd0;
    u8 unkd4[0x14];
    Battle1E1870Object11* unke8;
    u8 unkec[0x344];
    FieldVec4A unk430[8];
    float unk4b0[8];
};

struct Battle1E1870Object11
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02[0xA];
    u16 unk0c[8];
    u8 unk1c[8][2];
};

struct Battle1E1870Object17
{
    u8 unk00[0x14C];
    BattleEnemyActor* unk14c;

    /**
     * @brief Set the unit when there is one.
     * @param unit The unit.
     */
    void set_unit(BattleEnemyActor* unit)
    {
    if (unit != 0)
    {
        unk14c = unit;
    }
    }
};

struct Battle1E1870Object10
{
    s16 unk00;
    s16 unk02;
};

extern Battle1E1870Object10 D_3DC2A0[];

/**
 * @brief Create a unit for an entry.
 * @param self Battle units.
 * @param id Unit type.
 * @param entry Entry the unit belongs to; its type is set.
 * @return The new unit.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline BattleEnemyActor* create_unit(Battle1E1870Object9* self, s32 id, LibCharacterRecord* entry)
{
    void* spare = operator new[]((s32)resident_random_below(120) + 20, 0);
    s32 type = (u16)id;
    type = (u16)type;
    BattleEnemyActor* unit = create_enemy_by_id(self, type);
    unit->record = entry;
    operator delete(spare);
    entry->character_id = type;
    return unit;
}

/**
 * @brief Create the enemies of the chosen formation, mark bosses and the enemy that the camera introduces, and
 *        place them for the kind of encounter.
 * @param self Battle setup.
 */
void create_enemies(Battle1E1870Object9* self)
{
    u8 drops_in[8];
    bool only_some_drop = false;

    if (g_battle->status->encounter_kind == BATTLE_ENCOUNTER_AMBUSH)
    {
        if ((resident_next_random_word() & 0xFFFF) < 18000)
        {
            drops_in[0] = 1;
            drops_in[1] = 0;
            only_some_drop = true;

            for (s32 index = 2; index < 8; index++)
            {
                if ((resident_next_random_word() & 0xFFFF) < 32700)
                {
                    drops_in[index] = 1;
                }
                else
                {
                    drops_in[index] = 0;
                }
            }
        }
        else
        {
            for (s32 index = 7; index >= 0; index--)
            {
                drops_in[index] = 1;
            }
        }
    }
    else
    {
        for (s32 index = 7; index >= 0; index--)
        {
            drops_in[index] = 0;
        }
    }

    Battle1E1870Object11* formation = self->unke8;
    u8 choice_chance = formation->unk01;
    probe_block(0x6000);
    void* spare = operator new[](battle_random() % 90 + 10, 0);
    s32 enemy_count = 0;
    bool is_timed_guard = false;
    // TODO: The two steps through one variable are a guess, they are needed for its stack slot
    Battle1E1870Object2* status = (Battle1E1870Object2*)g_battle;
    status = (Battle1E1870Object2*)((BattleState*)status)->status;

    if (status->unk0c == 0x100 && g_game_state->item_types[526].inventory_count <= 0)
    {
        is_timed_guard = true;
    }

    void* characters = self->unkd0->characters;
    bool has_boss = false;

    const u16* enemy_ids = formation->unk0c;
    const u8(*positions)[2] = formation->unk1c;

    for (s32 slot = 0; slot < 8; slot++, positions++)
    {
        u16 id = enemy_ids[slot];

        if (id == 0)
        {
            continue;
        }

        LibCharacterRecord* record = self->unkd0->enemy_records[enemy_count];
        bool is_guarded = false;
        bool is_boss = false;
        bool is_introduced = false;

        if (id & 0x8000)
        {
            is_boss = has_boss = true;
        }

        if (id & 0x4000)
        {
            is_introduced = true;
        }

        id = (u16)id & 0xFFF;
        s32 kind_index;

        for (kind_index = 0; kind_index < 4; kind_index++)
        {
            if (self->unk84[kind_index] == id)
            {
                break;
            }
        }

        if (kind_index > 3)
        {
            continue;
        }

        BattleEnemyActor* enemy = create_unit(self, id, record);

        if (g_battle->status->stage_id == 0x36)
        {
            s32 setup_flags = g_battle->status->setup_flags;

            if (setup_flags & BATTLE_SETUP_GUARD_ENEMIES_0 && ((id & 0xFFFF) == 0x256 || (id & 0xFFFF) == 0x257 || (id & 0xFFFF) == 0x272 || (id & 0xFFFF) == 0x273))
            {
                is_guarded = true;
            }
            else if (setup_flags & BATTLE_SETUP_GUARD_ENEMIES_1 && ((id & 0xFFFF) == 0x258 || (id & 0xFFFF) == 0x259 || (id & 0xFFFF) == 0x274 || (id & 0xFFFF) == 0x275))
            {
                is_guarded = true;
            }
            else if (setup_flags & BATTLE_SETUP_GUARD_ENEMIES_2 && ((id & 0xFFFF) == 0x252 || (id & 0xFFFF) == 0x253 || (id & 0xFFFF) == 0x26E || (id & 0xFFFF) == 0x26F))
            {
                is_guarded = true;
            }
            else if (setup_flags & BATTLE_SETUP_GUARD_ENEMIES_3 && ((id & 0xFFFF) == 0x254 || (id & 0xFFFF) == 0x255 || (id & 0xFFFF) == 0x270 || (id & 0xFFFF) == 0x271))
            {
                is_guarded = true;
            }
        }

        self->unk430[enemy_count].x = (*positions)[0] * 40;
        self->unk430[enemy_count].y = 0.0f;
        self->unk430[enemy_count].z = (*positions)[1] * 40;
        self->unk4b0[enemy_count] = 1.5707964f;

        if (is_boss)
        {
            enemy->resists_status_effects = 1;
        }

        if (is_introduced)
        {
            ((Battle1E1870Object17*)self->unkd0->camera)->set_unit(enemy);
            self->unk49_bits.bit6 = 1;
        }

        enemy->target_choice_chance = choice_chance;

        if (is_timed_guard)
        {
            if (enemy->invincibility_timer < 743991.7f)
            {
                enemy->invincibility_timer = 743991.7f;
            }
        }

        if (is_guarded)
        {
            if (enemy->invincibility_timer < 741237.1f)
            {
                enemy->invincibility_timer = 741237.1f;
            }

            enemy->ignores_invincibility = 1;
        }

        register_battle_actor((Battle273350Object2*)characters, enemy, 1);

        if (drops_in[enemy_count] != 0)
        {
            enemy->enters_by_falling = 1;
        }

        enemy_count++;
    }

    if (has_boss)
    {
        if (status->unk0c != 0x100)
        {
            status->unk08_bits.bit3 = 1;
        }

        status->unk08_bits.bit2 = 1;
    }

    operator delete(spare);

    if (enemy_count <= 1)
    {
        if (only_some_drop)
        {
            only_some_drop = false;
        }

        u8& mode = g_battle->status->encounter_kind;

        if (mode == 3)
        {
            mode = 1;
        }
    }

    switch (g_battle->status->encounter_kind)
    {
    case BATTLE_ENCOUNTER_REAR_ATTACK:
    {
        float left = 3.4028235e38f;
        float right = -3.4028235e38f;

        for (s32 index = 0; index < enemy_count; index++)
        {
            float enemy_x = self->unk430[index].x;

            if (enemy_x < left)
            {
                left = enemy_x;
            }

            if (enemy_x > right)
            {
                right = enemy_x;
            }
        }

        float width = right - left;

        for (s32 index = 0; index < enemy_count; index++)
        {
            self->unk430[index].x = 3000.0f + (left - (self->unk430[index].x - left - width));
            self->unk4b0[index] = 4.712389f;
        }

        break;
    }
    case BATTLE_ENCOUNTER_AMBUSH:
        self->unk49_bits.bit2 = only_some_drop;

        for (s32 index = 0; index < enemy_count; index++)
        {
            self->unk430[index].x += 1500.0f;

            if (!only_some_drop || drops_in[index] != 0)
            {
                float height = 1500.0f * resident_random_fraction();
                self->unk430[index].y -= 1200.0f + height;
            }
        }

        break;
    case BATTLE_ENCOUNTER_SURROUNDED:
        for (s32 index = 0; index < enemy_count; index++)
        {
            self->unk430[index].x = D_3DC2A0[index].unk00;
            self->unk430[index].z = D_3DC2A0[index].unk02;

            if (index & 1)
            {
                self->unk4b0[index] = 4.712389f;
            }
        }

        break;
    }

    self->unk52 = enemy_count;
}
#pragma pop

struct Battle1E2240Object
{
    u32 unk00;
    u8 unk04[0x4];
    u16 unk08;
    u16 unk0a;
    u16 unk0c;
    u16 unk0e;
};

/**
 * @brief Find the battle's formation in the encounter file and list the different enemy kinds that it needs, at
 *        most four.
 * @param self Battle setup.
 * @param encounter Encounter file.
 */
void choose_formation(BattleSetup* self, Battle1E2240Object* encounter)
{
    self->formation_kinds[0] = encounter->unk08;
    self->formation_kinds[1] = encounter->unk0a;
    self->formation_kinds[2] = encounter->unk0c;
    self->formation_kinds[3] = encounter->unk0e;
    u32 formation_count = encounter->unk00;
    u32 formation_index = 0;
    encounter = (Battle1E2240Object*)((u8*)encounter + 4);

    while (formation_index < formation_count)
    {
        if (*(u8*)&encounter->unk00 == self->files->buffer->formation)
        {
            break;
        }

        formation_index++;
        encounter = (Battle1E2240Object*)((u8*)encounter + 0x2C);
    }

    self->formation = encounter;
    u16* enemy_entry = (u16*)&encounter->unk0c;
    s32 slot = 0;

    do
    {
        s32 packed_id = *enemy_entry;
        s32 enemy_id = packed_id & 0xFFF;

        if (packed_id != 0)
        {
            s32 kind_index = 0;
            BattleSetup* setup_words = self;

            do
            {
                if (*(s16*)((u8*)setup_words + 0x84) == enemy_id)
                {
                    break;
                }

                kind_index++;
                setup_words = (BattleSetup*)((u8*)setup_words + 2);
            } while (kind_index < 4);

            if (kind_index >= 4)
            {
                *(s16*)((u8*)self + self->enemy_kind_count * 2 + 0x84) = enemy_id;
                self->enemy_kind_count++;
            }
        }

        slot++;
        enemy_entry++;
    } while (slot < 8);
}

struct Battle1E2330Object6
{
    u8 unk00[0x34];
    LibCharacterRecord* unk34[1];
};

/**
 * @brief Allocate the eight character records for the enemies in a random order and set every value in them to
 *        zero.
 * @param self Battle setup.
 */
void create_enemy_records(BattleSetup* self)
{
    s32 order[8];
    void* spare;
    s32 index;
    s32 shuffle;
    LibCharacterRecord* record;
    s32* slot_order;
    shuffle = 0;
    order[7] = 7;
    slot_order = order;
    order[0] = 0;
    order[6] = 6;
    order[5] = 5;
    order[4] = 4;
    order[3] = 3;
    order[2] = 2;
    order[1] = 1;

    for (; shuffle < 0x37; shuffle++)
    {
        s32 other = resident_random_below(8);
        s32 swapped = order[0];
        order[0] = order[other];
        order[other] = swapped;
    }

    spare = operator new[](resident_random_below(50) + 20, 0);

    for (index = 0; index < 8; index++)
    {
        record = (LibCharacterRecord*)operator new(0xC4, 0);
        memset(record, 0, 0xC4);
        record->checksum_salt = resident_next_random_word();
        s32 salt = (s32)record->checksum_salt;
        record->level_checksum = salt ^ (record->encoded_level ^ (record->encoded_base_level + salt));
        record->flags_experience_checksum = (s32)record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + (s32)record->checksum_salt));
        record->hp_checksum = (s32)record->checksum_salt ^ ((s32)record->encoded_hp ^ ((s32)record->encoded_base_hp + (s32)record->encoded_max_hp));
        record->mp_checksum = (s32)record->checksum_salt ^ ((s32)record->encoded_mp ^ ((s32)record->encoded_base_mp + (s32)record->encoded_max_mp));
        record->attack_checksum = (s32)record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));
        record->defense_checksum = (s32)record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));
        record->agility_checksum = (s32)record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));
        record->hit_checksum = (s32)record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
        record->knockback_power_checksum = (s32)record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power));
        record->knockback_resistance_checksum = (s32)record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance));
        record->critical_rate_checksum = (s32)record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate));
        lib_character_set_character_id(record, 0);
        lib_character_set_stat_limit_type(record, 0);
        lib_character_set_flags((LibCharacterRecord*)record, 0);
        lib_character_set_level((LibCharacterRecord*)record, 0);
        lib_character_set_base_level((LibCharacterRecord*)record, 0);
        lib_character_set_experience((LibCharacterRecord*)record, 0);
        lib_character_set_hp((LibCharacterRecord*)record, 0);
        ((LibCharacterRecord*)record)->lib_character_set_max_hp(0);
        func_001E4FF0(record, 0);
        lib_character_set_mp((LibCharacterRecord*)record, 0);
        ((LibCharacterRecord*)record)->lib_character_set_max_mp(0);
        func_001E4850(record, 0);
        ((LibCharacterRecord*)record)->lib_character_set_fury(0.0f);
        ((LibCharacterRecord*)record)->lib_character_set_max_fury(0.0f);
        func_001E46A0(record, 0.0f);
        lib_character_set_attack((LibCharacterRecord*)record, 0);
        lib_character_set_effective_attack((LibCharacterRecord*)record, 0);
        lib_character_set_base_attack((LibCharacterRecord*)record, 0);
        lib_character_set_defense((LibCharacterRecord*)record, 0);
        lib_character_set_base_defense((LibCharacterRecord*)record, 0);
        lib_character_set_effective_defense((LibCharacterRecord*)record, 0);
        lib_character_set_agility((LibCharacterRecord*)record, 0);
        lib_character_set_base_agility((LibCharacterRecord*)record, 0);
        lib_character_set_effective_agility((LibCharacterRecord*)record, 0);
        lib_character_set_hit((LibCharacterRecord*)record, 0);
        lib_character_set_base_hit((LibCharacterRecord*)record, 0);
        lib_character_set_effective_hit((LibCharacterRecord*)record, 0);
        lib_character_set_intelligence((LibCharacterRecord*)record, 0);
        lib_character_set_base_intelligence((LibCharacterRecord*)record, 0);
        lib_character_set_effective_intelligence((LibCharacterRecord*)record, 0);
        lib_character_set_knockback_power((LibCharacterRecord*)record, 0);
        lib_character_set_base_knockback_power((LibCharacterRecord*)record, 0);
        lib_character_set_effective_knockback_power((LibCharacterRecord*)record, 0);
        lib_character_set_knockback_resistance((LibCharacterRecord*)record, 0);
        lib_character_set_base_knockback_resistance((LibCharacterRecord*)record, 0);
        lib_character_set_effective_knockback_resistance((LibCharacterRecord*)record, 0);
        lib_character_set_critical_rate((LibCharacterRecord*)record, 0);
        lib_character_set_effective_critical_rate((LibCharacterRecord*)record, 0);
        lib_character_set_base_critical_rate((LibCharacterRecord*)record, 0);
        record->character_id = 0;
        record->stat_limit_type = 1;
        ((Battle1E2330Object6*)self->app)->unk34[slot_order[index]] = record;
    }

    FlushCache(0);
    operator delete(spare);
}
