#include "overlays/3454-00/system/battle_init.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/data_read_manager.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/character_classes_create.h"
#include "overlays/3454-00/system/character_records.h"

class BattleEnemyActor;

struct Battle1E0EF0Object3;
struct Battle1E1020Object2;
struct Battle1E1180Object2;
struct Battle1E1180Object3;
struct Battle1E1180Object6;
struct Battle1E1320Object;
struct Battle1E1320Object3;
struct Battle1E1450Object6;
struct Battle1E1870Object11;
struct Battle1E1870Object14;
struct Battle1E1870Object17;
struct Battle1E2240Object;
struct Battle1E2240Object4;
struct Battle1E2240Object5;
struct Battle1E2330Object6;
struct Battle1E5920Object;
struct Battle1E5920Object10;
struct Battle1E5920Object8;
struct Battle1E5920Object9;
struct Battle242570Object5;
struct Battle242A20Object;
struct Battle2492C0Object6;
struct Battle249620Object;
struct Battle2584D0Object3;
struct Battle258A30Object3;
struct Battle258B00Object2;
class Battle273350Object2;
struct Battle28EC90Object2;

extern Battle1E5920Object* D_1B64F8;
extern u8 D_3DC210[];
extern u16 D_3DC220[];
extern u8 D_3DC2C0[];

s32 func_00100B00(u32 value0, s32 value1);

s32 func_0010CAA0(s32 value0);

void func_001E27A0(void* object0, s32 value1);

void func_001E2850(void* object0, s32 value1);

void func_001E2A00(void* object0, s32 value1);

void func_001E2AB0(void* object0, s32 value1);

void func_001E2CD0(void* object0, s32 value1);

void func_001E2D90(void* object0, s32 value1);

void func_001E2E70(void* object0, s32 value1);

void func_001E3090(void* object0, s32 value1);

void func_001E3150(void* object0, s32 value1);

void func_001E3230(void* object0, s32 value1);

void func_001E3430(void* object0, s32 value1);

void func_001E3500(void* object0, s32 value1);

void func_001E3600(void* object0, s32 value1);

void func_001E3800(void* object0, s32 value1);

void func_001E38D0(void* object0, s32 value1);

void func_001E39D0(void* object0, s32 value1);

void func_001E3C50(void* object0, s32 value1);

void func_001E3D20(void* object0, s32 value1);

void func_001E3E20(void* object0, s32 value1);

void func_001E40A0(void* object0, s32 value1);

void func_001E4190(void* object0, s32 value1);

void func_001E42B0(void* object0, s32 value1);

void func_001E4390(void* object0, s32 value1);

void func_001E45A0(void* object0, s32 value1);

void func_001E4700(void* object0, float value1);

void func_001E47E0(void* object0, float value1);

void func_001E4850(void* object0, s32 value1);

void func_001E4980(void* object0, s32 value1);

float func_001E4DC0(void* object0, s32 value1);

void func_001E4FF0(void* object0, s32 value1);

void func_001E5130(void* object0, s32 value1);

float func_001E5480(void* object0, s32 value1);

void func_001E56B0(void* object0, s32 value1);

void func_001E5750(void* object0, s32 value1);

void func_001E57F0(void* object0, s32 value1);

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
    Battle1E0EF0Object3* unkd0;
    u8 unkd4[0x3FC];
    s32 unk4d0;
    void* unk4d4;
    s32 unk4d8;
    s32 unk4dc;
};

struct Battle1E0EF0Object3
{
    u8 unk00[0x64];
    void* unk64;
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
        if (get_file_read_state((Battle258B00Object2*)self->unkd0->unk64, self->unk4d8) != 0)
        {
            return;
        }

        self->unk4d0 = take_file_read_data((Battle258A30Object3*)self->unkd0->unk64, self->unk4d8);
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

struct Battle1E1020Object3Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1E1020Object3
{
    u8 unk00[0x4A];
    union
    {
    u8 unk4a;
    Battle1E1020Object3Bits4a unk4a_bits;
    };
    u8 unk4b[0x85];
    Battle1E1020Object2* unkd0;
    u8 unkd4[0x400];
    s32 unk4d4;
    s32 unk4d8;
};

struct Battle1E1020Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x54];
    Battle2584D0Object3* unk64;
};

/**
 * @brief Choose one of five announcer voice files at random and queue its read.
 * @param self Battle setup.
 */
void queue_announcer_voice(Battle1E1020Object3* self)
{
    s32 buffer;
    s32 file_id;
    u32 block_size;
    s32 packet_heap;
    buffer = 0;
    packet_heap = g_battle->app->packet_heap;
    file_id = 0xD80;
    file_id += func_0010CAA0(5);

    if (packet_heap != 0)
    {
        block_size = func_0011C8C0(D_1B65E4, file_id) + 0x80;

        if (self->unkd0->unk0c + block_size < 0x6C0000)
        {
            s32 block = func_001135B0(packet_heap, block_size);

            if (block != 0)
            {
                func_00121FE0(0);
                self->unk4d4 = block;
                Battle1E1020Object2* app = self->unkd0;
                buffer = (block + 0x7F) & ~0x7F;
                app->unk0c += block_size;
            }
        }
    }

    if (buffer == 0)
    {
        probe_largest_free_block();
        buffer = allocate_high_block((Battle1DF2F0Object*)self->unkd0, func_0011C8C0(D_1B65E4, file_id), 0x80);
        self->unk4d4 = buffer;
    }

    if (buffer != 0)
    {
        self->unk4d8 = queue_file_read(self->unkd0->unk64, file_id, buffer, 0, 0, 0, 0, 1, 1);
        self->unk4a_bits.bit0 = 1;
    }
}

struct Battle1E1180Object
{
    u8 unk00[0x58];
    float unk58;

    float get_unk58() const
    {
    return unk58;
    }

    u8 unk5c[0xC];
    BattleStatus* unk68;
};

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
    Battle1E1180Object6* unkd0;
    u8 unkd4[0x1A0];
    s32 unk274[1];
    Battle1E1180Object3* unk278[1];
};

struct Battle1E1180Object6
{
    u8 unk00[0x78];
    Battle1E1180Object2* unk78;
};

struct Battle1E1180Object2
{
    u8 unk00[0x50];
    float unk50;
    u8 unk54[0x1B3];
    s8 unk207;
    u8 unk208[0x1];
    s8 unk209;
};

struct Battle1E1180Object3Bits540
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle1E1180Object3
{
    u8 unk00[0x540];
    union
    {
    u8 unk540;
    Battle1E1180Object3Bits540 unk540_bits;
    };
};

/**
 * @brief Show each fighter of a versus battle for a while before it starts, and tell the camera when all have been
 *        shown.
 * @param self Battle setup.
 */
void update_versus_camera(Battle1E1180Object4* self)
{
    if (!(((Battle1E1180Object*)g_battle)->unk68->pause_flags & 8))
    {
        Battle1E1180Object2* camera = self->unkd0->unk78;
        s32 actor = self->unk274[self->unkc8];

        switch (self->unk4c)
        {
        case 0:
            camera->unk50 = 0.018f;
            set_camera_actor((Battle249620Object*)camera, actor);
            set_camera_mode((Battle2492C0Object6*)camera, 8, 1);
            camera->unk207 = 7;
            self->unk4c++;
            break;
        case 1:
            float blend = camera->unk50;

            if (blend < 1.0f)
            {
                blend += 0.04f;

                if (!(blend <= 1.0f))
                {
                    blend = 1.0f;
                }

                camera->unk50 = blend;
            }

            float elapsed = self->unk90 + ((Battle1E1180Object*)g_battle)->get_unk58();
            self->unk90 = elapsed;

            if (!(elapsed < self->unk94) && !(blend < 1.0f))
            {
                Battle1E1180Object3* next_actor;

                if (self->unkc8 > 1 || (next_actor = self->unk278[self->unkc8]) == 0)
                {
                    camera->unk209 = 1;
                    self->unk4c++;
                    return;
                }

                if (next_actor->unk540_bits.bit2 != 0)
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
    Battle1E1320Object* unk20c[1];
};

struct Battle1E1320Object
{
    u8 unk00;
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

        if (!!(self->unkd8)->file_buffer_owned(file_index) && file_buffer != 0)
        {
            Battle1E1320Object* allocation = self->unk20c[file_index];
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

struct Battle1E1450Object
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x54];
    Battle1E1450Object6* unk68;
};

struct Battle1E1450Object6Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1E1450Object6Bits9
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1E1450Object6
{
    u8 unk00[0x8];
    union
    {
    u8 unk08;
    Battle1E1450Object6Bits8 unk08_bits;
    };
    union
    {
    u8 unk09;
    Battle1E1450Object6Bits9 unk09_bits;
    };
};

struct Battle1E1450Object2
{
    s32 unk00;
};

struct Battle1E1450Object3
{
    s32 unk00;
};

struct Battle1E1450Object7
{
    u8 unk00[0x1];
};

struct Battle1E1450Object5
{
    Battle1E1450Object7 unk00[16];
};

/**
 * @brief When the bonus gauge is full, show the bonuses that are in effect. After 5, 10 and 15 battles won with a
 *        full gauge one more bonus is turned on first, chosen at random from the missing ones.
 * @param self Battle setup; unused.
 */
void announce_battle_bonus(void* self)
{
    Battle1E1450Object5 missing_bonuses;
    void* bonus_values = ((Battle1E1450Object*)g_battle)->unk10;

    if (func_003F5D40(((Battle1E1450Object*)g_battle)->unk10) >= 0x1900 && ((Battle1E1450Object*)g_battle)->unk68->unk08_bits.bit5 != 0)
    {
        s32 won_battle_count = func_003F5CC0(bonus_values);
        s32 needed_count = 0;

        if (won_battle_count == 5)
        {
            needed_count = 3;
        }

        if (won_battle_count == 10)
        {
            needed_count = 2;
        }

        if (won_battle_count == 0xF)
        {
            needed_count = 1;
        }

        if (needed_count > 0)
        {
            s32 bonus_flags = func_003F5C40(bonus_values);
            memset(&missing_bonuses, 0, 0x10);
            s32 missing_count = 0;
            s32 bonus_index = 0;
            Battle1E1450Object2* next_missing = (Battle1E1450Object2*)&missing_bonuses;

            do
            {
                if (!(bonus_flags & 1))
                {
                    missing_count++;
                    next_missing->unk00 = 1 << bonus_index;
                    next_missing++;
                }

                bonus_index++;
                bonus_flags = (u32)bonus_flags >> 1;
            } while (bonus_index < 4);

            if (needed_count == missing_count)
            {
                if (missing_count >= 2)
                {
                    s32 shuffle = 0;

                    do
                    {
                        Battle1E1450Object3* other = (Battle1E1450Object3*)(func_0010CAA0(missing_count) * 4);
                        other = (Battle1E1450Object3*)&missing_bonuses.unk00[(s32)other];
                        shuffle++;
                        s32 swapped = other->unk00;
                        other->unk00 = *(s32*)((u8*)&missing_bonuses);
                        *(s32*)((u8*)&missing_bonuses) = swapped;
                    } while (shuffle < 0x19);
                }

                func_003F5C80(bonus_values, *(s32*)((u8*)&missing_bonuses) | func_003F5C40(bonus_values));
            }
        }

        void* announcement = (void*)func_00100AC0(0x1A0, 0);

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

    ((Battle1E1450Object*)g_battle)->unk68->unk09_bits.bit0 = 1;
}

struct Battle1E1630Object
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
    u8 unk05[0x3];
    u16 unk08[6];
};

struct Battle1E1630Object4Bits540
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1E1630Pair
{
    u8 unk00;
    u8 unk01;
    s16 unk02;
};

struct Battle1E1630Object3
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
    u16 unk04;
    Battle1E1630Pair unk06[6];
};

struct Battle1E1630Object4
{
    u8 unk00[0x540];
    union
    {
    u8 unk540;
    Battle1E1630Object4Bits540 unk540_bits;
    };
    u8 unk541[0x7D7];
    Battle1E1630Object3 unkd18[1];
};

/**
 * @brief Read an enemy's behavior settings from its file, splitting each packed id into a kind and a number.
 * @param self Battle setup; unused.
 * @param data Packed settings with their count in front, or null.
 * @param enemy Enemy that receives them.
 */
void read_behavior_settings(void* self, u8* data, Battle1E1630Object4* enemy)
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
        Battle1E1630Object3 entry;
        memset(&entry, 0, sizeof(entry));
        Battle1E1630Object* record = (Battle1E1630Object*)data;
        u16 value00 = record->unk00;
        entry.unk00 = value00 >> 0xC;
        entry.unk04 = value00 & 0xFFF;
        Battle1E1630Pair* pair = entry.unk06;
        entry.unk02 = record->unk02;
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

            pair->unk00 = *data++;
            pair->unk01 = kind;
            pair->unk02 = *ids & 0xFFF;
        }

        enemy->unkd18[index] = entry;
        data += 2;
    }

    enemy->unk540_bits.bit7 = has_second_kind;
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
void register_action_data(void* self, BattleData_68_84* table, Battle1E17F0Object3* actor)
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
    Battle1E1870Object14* unkd0;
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

struct Battle1E1870Object3
{
    u8 unk00[0x10310];
    u8 unk10310;
};

struct Battle1E1870Object14
{
    u8 unk00[0x34];
    LibCharacterRecord* unk34[15];
    void* unk70;
    u8 unk74[0x4];
    Battle1E1870Object17* unk78;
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
    void* spare = (void*)func_00100B00(func_0010CAA0(120) + 20, 0);
    s32 type = (u16)id;
    type = (u16)type;
    BattleEnemyActor* unit = create_enemy_by_id(self, type);
    unit->record = entry;
    func_00100B40(spare);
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

    if (g_battle->status->encounter_kind == 2)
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
    void* spare = (void*)func_00100B00(battle_random() % 90 + 10, 0);
    s32 enemy_count = 0;
    bool is_timed_guard = false;
    // TODO: The two steps through one variable are a guess, they are needed for its stack slot
    Battle1E1870Object2* status = (Battle1E1870Object2*)g_battle;
    status = (Battle1E1870Object2*)((BattleState*)status)->status;

    if (status->unk0c == 0x100 && ((Battle1E1870Object3*)D_1B64F8)->unk10310 <= 0)
    {
        is_timed_guard = true;
    }

    void* characters = self->unkd0->unk70;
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

        LibCharacterRecord* record = self->unkd0->unk34[enemy_count];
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

            if (setup_flags & 0x100 && ((id & 0xFFFF) == 0x256 || (id & 0xFFFF) == 0x257 || (id & 0xFFFF) == 0x272 || (id & 0xFFFF) == 0x273))
            {
                is_guarded = true;
            }
            else if (setup_flags & 0x200 && ((id & 0xFFFF) == 0x258 || (id & 0xFFFF) == 0x259 || (id & 0xFFFF) == 0x274 || (id & 0xFFFF) == 0x275))
            {
                is_guarded = true;
            }
            else if (setup_flags & 0x400 && ((id & 0xFFFF) == 0x252 || (id & 0xFFFF) == 0x253 || (id & 0xFFFF) == 0x26E || (id & 0xFFFF) == 0x26F))
            {
                is_guarded = true;
            }
            else if (setup_flags & 0x800 && ((id & 0xFFFF) == 0x254 || (id & 0xFFFF) == 0x255 || (id & 0xFFFF) == 0x270 || (id & 0xFFFF) == 0x271))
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
            enemy->unk540_bits.touches_ground = 1;
        }

        if (is_introduced)
        {
            self->unkd0->unk78->set_unit(enemy);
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

            enemy->unk546_bits.ignores_invincibility = 1;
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

    func_00100B40(spare);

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
    case 1:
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
    case 2:
        self->unk49_bits.bit2 = only_some_drop;

        for (s32 index = 0; index < enemy_count; index++)
        {
            self->unk430[index].x += 1500.0f;

            if (!only_some_drop || drops_in[index] != 0)
            {
                float height = 1500.0f * func_0010C8E0();
                self->unk430[index].y -= 1200.0f + height;
            }
        }

        break;
    case 3:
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

struct Battle1E2240Object3
{
    u8 unk00[0x7C];
    u16 unk7c;
    u16 unk7e;
    u16 unk80;
    u16 unk82;
    s16 unk84[16];
    s32 unka4;
    u8 unka8[0x30];
    Battle1E2240Object4* unkd8;
    u8 unkdc[0xC];
    Battle1E2240Object* unke8;
};

struct Battle1E2240Object
{
    u32 unk00;
    u8 unk04[0x4];
    u16 unk08;
    u16 unk0a;
    u16 unk0c;
    u16 unk0e;
};

struct Battle1E2240Object4
{
    u8 unk00[0x790];
    Battle1E2240Object5* unk790;
};

struct Battle1E2240Object5
{
    u8 unk00[0xD4];
    s32 unkd4;
};

struct Battle1E2240Object2
{
    u16 unk00;
};

/**
 * @brief Find the battle's formation in the encounter file and list the different enemy kinds that it needs, at
 *        most four.
 * @param self Battle setup.
 * @param encounter Encounter file.
 */
void choose_formation(Battle1E2240Object3* self, Battle1E2240Object* encounter)
{
    self->unk7c = encounter->unk08;
    self->unk7e = encounter->unk0a;
    self->unk80 = encounter->unk0c;
    self->unk82 = encounter->unk0e;
    u32 formation_count = encounter->unk00;
    u32 formation_index = 0;
    encounter = (Battle1E2240Object*)((u8*)encounter + 4);

    while (formation_index < formation_count)
    {
        if (*(u8*)&encounter->unk00 == self->unkd8->unk790->unkd4)
        {
            break;
        }

        formation_index++;
        encounter = (Battle1E2240Object*)((u8*)encounter + 0x2C);
    }

    self->unke8 = encounter;
    Battle1E2240Object2* enemy_entry = (Battle1E2240Object2*)&encounter->unk0c;
    s32 slot = 0;

    do
    {
        s32 packed_id = enemy_entry->unk00;
        s32 enemy_id = packed_id & 0xFFF;

        if (packed_id != 0)
        {
            s32 kind_index = 0;
            Battle1E2240Object3* setup_words = self;

            do
            {
                if (*(s16*)((u8*)setup_words + 0x84) == enemy_id)
                {
                    break;
                }

                kind_index++;
                setup_words = (Battle1E2240Object3*)((u8*)setup_words + 2);
            } while (kind_index < 4);

            if (kind_index >= 4)
            {
                *(s16*)((u8*)self + self->unka4 * 2 + 0x84) = enemy_id;
                self->unka4++;
            }
        }

        slot++;
        enemy_entry++;
    } while (slot < 8);
}

struct Battle1E2330Object3
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    u32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    float unk28;
    u8 unk2c[0x8];
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    u8 unk64[0xC];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7a;
    s16 unk7c;
    s16 unk7e;
    s16 unk80;
    u8 unk82[0x2];
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
};

struct Battle1E2330Object4
{
    u8 unk00[0xD0];
    Battle1E2330Object6* unkd0;
};

struct Battle1E2330Object6
{
    u8 unk00[0x34];
    Battle1E2330Object3* unk34[1];
};

/**
 * @brief Allocate the eight character records for the enemies in a random order and set every value in them to
 *        zero.
 * @param self Battle setup.
 */
void create_enemy_records(Battle1E2330Object4* self)
{
    s32 order[8];
    void* spare;
    s32 index;
    s32 shuffle;
    Battle1E2330Object3* record;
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
        record = (Battle1E2330Object3*)operator new(0xC4, 0);
        memset(record, 0, 0xC4);
        record->unka8 = resident_next_random_word();
        s32 salt = record->unka8;
        record->unk84 = salt ^ (record->unk04 ^ (record->unk06 + salt));
        record->unk88 = record->unka8 ^ (record->unk0c ^ (record->unk08 + record->unka8));
        record->unk8c = record->unka8 ^ (record->unk18 ^ (record->unk10 + record->unk14));
        record->unk90 = record->unka8 ^ (record->unk24 ^ (record->unk1c + record->unk20));
        record->unk94 = record->unka8 ^ (record->unk3c ^ (record->unk34 + record->unk38));
        record->unk98 = record->unka8 ^ (record->unk48 ^ (record->unk40 + record->unk44));
        record->unk9c = record->unka8 ^ (record->unk54 ^ (record->unk4c + record->unk50));
        record->unka0 = record->unka8 ^ (record->unk60 ^ (record->unk58 + record->unk5c));
        record->unka4 = record->unka8 ^ (record->unk74 ^ (record->unk70 + record->unk72));
        record->unkb0 = record->unka8 ^ (record->unk7a ^ (record->unk76 + record->unk78));
        record->unkac = record->unka8 ^ (record->unk80 ^ (record->unk7c + record->unk7e));
        lib_character_set_character_id(record, 0);
        lib_character_set_stat_limit_type(record, 0);
        lib_character_set_flags((LibCharacterRecord*)record, 0);
        func_001E57F0(record, 0);
        func_001E5750(record, 0);
        func_001E56B0(record, 0);
        func_001E5480(record, 0);
        func_001E5130(record, 0);
        func_001E4FF0(record, 0);
        func_001E4DC0(record, 0);
        func_001E4980(record, 0);
        func_001E4850(record, 0);
        func_001E47E0(record, 0.0f);
        func_001E4700(record, 0.0f);
        func_001E46A0(record, 0.0f);
        func_001E45A0(record, 0);
        func_001E4390(record, 0);
        func_001E42B0(record, 0);
        func_001E4190(record, 0);
        func_001E40A0(record, 0);
        func_001E3E20(record, 0);
        func_001E3D20(record, 0);
        func_001E3C50(record, 0);
        func_001E39D0(record, 0);
        func_001E38D0(record, 0);
        func_001E3800(record, 0);
        func_001E3600(record, 0);
        func_001E3500(record, 0);
        func_001E3430(record, 0);
        func_001E3230(record, 0);
        func_001E3150(record, 0);
        func_001E3090(record, 0);
        func_001E2E70(record, 0);
        func_001E2D90(record, 0);
        func_001E2CD0(record, 0);
        func_001E2AB0(record, 0);
        func_001E2A00(record, 0);
        func_001E2850(record, 0);
        func_001E27A0(record, 0);
        record->unk00 = 0;
        record->unk02 = 1;
        self->unkd0->unk34[slot_order[index]] = record;
    }

    FlushCache(0);
    operator delete(spare);
}
