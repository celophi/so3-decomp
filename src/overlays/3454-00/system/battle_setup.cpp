#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_voice_queue.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/hit_mark_effect.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/tail_line_object.h"
#include "overlays/3454-00/interface/background_decompress.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/camp.h"
#include "overlays/3454-00/interface/data_read_manager.h"
#include "overlays/3454-00/interface/encounter_banner.h"
#include "overlays/3454-00/magic/item_effects.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/battle_init.h"
#include "overlays/3454-00/system/character_records.h"
#include "overlays/3454-00/system/data_utility.h"
#include "overlays/3454-00/system/field_classes_create.h"
#include "overlays/3454-00/system/inline_methods.h"
#include "overlays/3454-00/system/packet_helpers.h"

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle1E9510Object2;
struct Battle1E9510Object5;
struct Battle1E9510Object7;
struct Battle1E9510Object8;
struct Battle1E96B0Object14;
struct Battle1E96B0Object17;
struct Battle1E96B0Object18;
struct Battle1E96B0Object19;
struct Battle1E96B0Object3;
class Battle1E96B0Object4;
struct Battle1E96B0Object8;
struct Battle1E9F30Object;
struct Battle1E9F30Object2;
class Battle1E9F30Object3;
struct Battle1E9F30Object5;
struct Battle1E9F30Object6;
struct Battle1EA1A0Object10;
struct Battle1EA1A0Object24;
struct Battle1EA1A0Object25;
struct Battle1EA1A0Object26;
struct Battle1EA1A0Object28;
struct Battle1EA1A0Object32;
struct Battle1EA1A0Object6;
struct Battle1EAFE0Object2;
struct Battle1EAFE0Object8;
struct Battle1EB870Object;
struct Battle1EB870Object2;
class Battle1EBBB0Object18;
struct Battle1EBBB0Object19;
struct Battle1EBBB0Object21;
struct Battle1EBBB0Object22;
struct Battle1EBBB0Object23;
struct Battle1EBBB0Object26;
struct Battle1EBBB0Object3;
struct Battle1EBBB0Object4;
struct Battle1EBBB0Object8;
struct Battle1EC700Object10;
struct Battle1EC700Object2;
struct Battle1EC700Object4;
struct Battle1EC700Object7;
struct Battle1EC700Object8;
struct Battle1EC700Object9;
struct Battle1ECB40Object;
struct Battle1ECB40Object10;
struct Battle1ECB40Object2;
struct Battle1ECB40Object8;
struct Battle1ECB40Object9;
struct Battle1ED0E0Object2;
struct Battle1ED0E0Object3;
struct Battle1ED0E0Object4;
struct Battle1ED230Object3;
struct Battle1ED3E0Object13;
struct Battle1ED3E0Object2;
struct Battle1ED3E0Object3;
struct Battle1ED3E0Object4;
struct Battle1ED3E0Object5;
struct Battle1ED3E0Object6;
struct Battle1ED3E0Object9;
struct Battle1EE070Object7;
struct Battle1F2470Object;
struct Battle221250Object2;
struct Battle2439A0Object2;
struct Battle243BA0Object;
struct Battle249640Object;
struct Battle257BE0Object3;
struct Battle264D20Object;
struct Battle264D20Object2;
struct Battle265BD0Object5;
class Battle265BD0Object6;
struct Battle3779E0Object;
struct Battle3A6210Object10;
struct Battle3AF3F0Object2;
struct Battle3BD070Object2;
struct Battle3BD070Object3;
class Battle3BD940Object;
struct ObjAAAA0;

extern u8 D_15BC80[];
extern u8 D_15BEB0[];
extern s16 D_1B606C[2];
extern u16 D_1B6070[4];
extern u8 D_1B6078[2];
extern u8 D_1B607C[2][2];
extern u8 D_1B6080[4][2];
extern Battle1E5920Object* D_1B64F8;
extern s32 D_1B6524;
extern s32 D_1B6624;
extern BootTrackPool<BootPooledFloatCurveTrack>* g_float_curve_track_pool;
extern BootTrackPool<BootPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern BootTrackPool<BootPooledFloatTrack>* g_float_track_pool;
extern BootTrackPool<BootPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern BootTrackPool<BootPooledQuaternionTrack>* g_quaternion_track_pool;
extern BootTrackPool<BootPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;
extern BootTrackPool<BootPooledVectorCurveTrack>* g_vector_curve_track_pool;
extern BootTrackPool<BootPooledVectorTrack>* g_vector_track_pool;

s32 func_00100B00(u32 value0, s32 value1);

s32 func_0010CAA0(s32 value0);

s32 func_0010EB90(s32 value0, s32 value1, s32 value2, s32 value3);

s32 func_0010F250(s32 value0, s32 value1);

s32 func_00112610(s32 value0, s32 value1);

s32 func_0011F9D0(s32 value0);

void func_00120050(s32 value0);

void* func_00243BA0(Battle243BA0Object* self);

void func_003F1160(void* object0, u8 value1, float value2, float value3);

s32 func_003F4AD0(void* object0, s32 value1);

void func_00408090();

s32 func_0042F420(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

s32 func_00465520(void* object0, void* object1);

struct Battle1E9510Object6
{
    u8 unk00[0x2];
};

struct Battle1E9510Object5
{
    Battle1E9510Object6 unk00[12];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x34];
    s16 unk54;
    s16 unk56;
    u8 unk58[0x2];
    s16 unk5a[3];
    s16 unk60[56];
    Battle1E9510Object7* unkd0;
    u8 unkd4[0x8];
    ResidentSoundBankSet* unkdc;
};

struct Battle1E9510Object
{
    u8 unk00[0x10C];
    Battle1E7F00Object7* unk10c;
    u8 unk110[0x74];
    s32 unk184;
};

struct Battle1E9510Object7
{
    u8 unk00[0x1C];
    Battle1E9510Object8* unk1c[21];
    Battle1E9510Object2* unk70;
};

struct Battle1E9510Object8
{
    s16 unk00;
};

struct Battle1E9510Object2
{
    u8 unk00[0x78];
    BattleActor* unk78;
};

struct Battle1E9510Object4
{
    u8 unk00[0x5A];
    s16 unk5a;
};

/**
 * @brief Set up the next member of the party once its files are loaded. After the last one, start the party's
 *        actors and upload the sound banks.
 * @param self Battle setup.
 */
void set_up_next_party_member(Battle1E9510Object5* self)
{
    s32 member = self->unk1c;

    if (self->unk5a[member] - 1 < self->unk60[member])
    {
        Battle1E9510Object* member_files = (Battle1E9510Object*)(member * 7);
        member_files = (Battle1E9510Object*)((u8*)member_files + 3);
        member_files = (Battle1E9510Object*)((s32)member_files * 4);
        member_files = (Battle1E9510Object*)((s32)member_files + (s32)self);
        set_up_actor((Battle1E7F00Object12*)self, member_files->unk10c, member_files->unk184, 0, self->unk56, self->unkd0->unk1c[member]->unk00, member, 0);
        self->unk56++;

        if (self->unk56 >= self->unk54)
        {
            if (g_battle->unk2c_bits.is_versus == 0)
            {
                Battle1E9510Object2* group = self->unkd0->unk70;
                s32 index = 0;

                do
                {
                    BattleActor* actor = group->unk78;

                    if (actor != 0 && battle_get_side(actor, 0) == 0)
                    {
                        actor->start_downed();
                    }

                    index++;
                    group = (Battle1E9510Object2*)((u8*)group + 4);
                } while (index < 0xB);
            }

            g_battle->status->phase = 2;
            resident_sound_bank_set_upload(self->unkdc);
            self->unk18++;
            self->unk1c = 0;
            return;
        }

        s32 next_member = member + 1;

        if (next_member < 3)
        {
            Battle1E9510Object4* counts = (Battle1E9510Object4*)&self->unk00[next_member];

            do
            {
                if (counts->unk5a > 0)
                {
                    self->unk1c = next_member;
                    return;
                }

                next_member++;
                counts = (Battle1E9510Object4*)((u8*)counts + 2);
            } while (next_member < 3);
        }
    }
}

struct Battle1E96B0Object8Bits48
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E96B0Object8Bits49
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle1E96B0Object8
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x28];
    union
    {
    u8 unk48;
    Battle1E96B0Object8Bits48 unk48_bits;
    };
    union
    {
    u8 unk49;
    Battle1E96B0Object8Bits49 unk49_bits;
    };
    u8 unk4a[0x4];
    s16 unk4e;
    u8 unk50[0x2];
    s16 unk52;
    s16 unk54;
    u8 unk56[0x2];
    s16 unk58;
    s16 unk5a[17];
    s16 unk7c[14];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    u8 unkb8[0x18];
    Battle1E96B0Object14* unkd0;
    u8 unkd4[0xA0];
    s32 unk174[34];
    Battle1E96B0Object4* unk1fc[129];
    FieldVec4A unk400[3];
};

struct Battle1E96B0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1E96B0ObjectBits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1E96B0Object
{
    u8 unk00[0x4];
    BattleData_4* unk04;
    u8 unk08[0x10];
    Battle1E96B0Object17* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle1E96B0ObjectBits2c unk2c_bits;
    };
    union
    {
    u8 unk2d;
    Battle1E96B0ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    Battle1E96B0Object18* unk68;
};

struct Battle1E96B0Object18Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1E96B0Object18
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05;
    u8 unk06[0x2];
    union
    {
    u8 unk08;
    Battle1E96B0Object18Bits8 unk08_bits;
    };
    u8 unk09[0x4B];
    u16 unk54;
    u8 unk56[0x10];
    u16 unk66;
};

struct Battle1E96B0Object17Bits1e4
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1E96B0Object17
{
    u8 unk00[0x1E4];
    union
    {
    u8 unk1e4;
    Battle1E96B0Object17Bits1e4 unk1e4_bits;
    };
};

struct Battle1E96B0Object14
{
    u8 unk00[0x34];
    Battle1E96B0Object19* unk34[15];
    Battle1E96B0Object3* unk70;
};

struct Battle1E96B0Object19
{
    s16 unk00;
};

struct Battle1E96B0Object3
{
    u8 unk00[0x78];
    Battle1E96B0Object4* unk78[11];
};

class Battle1E96B0Object4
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0xB14];
    LibCharacterRecord* unkb84;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Move a rate into the range that the game uses.
 * @param rate Rate, a multiple of ten.
 * @return Rate from 0x27 to 0x153.
 */
static inline s32 clamp_rate(s32 rate)
{
    rate += 0x27;

    if (rate > 0x153)
    {
        rate = 0x153;
    }
    else if (rate < 0x27)
    {
        rate = 0x27;
    }

    return rate;
}

/**
 * @brief Set a point.
 * @param point Receives the coordinates.
 * @param x X coordinate.
 * @param y Y coordinate.
 * @param z Z coordinate.
 */
static inline void set_point(FieldVec4A& point, float x, float y, float z)
{
    point.y = y;
    point.x = x;
    point.z = z;
    point.w = 1.0f;
}

/**
 * @brief Set up one enemy once the enemy files are loaded. After the last one, place the party, choose up to two
 *        members that speak at the start and work out the bonus rate from the difference between the average
 *        levels.
 * @param self Battle setup.
 */
void set_up_next_enemy(Battle1E96B0Object8* self)
{
    if (self->unk48_bits.bit7 != 0)
    {
        s32 enemy_index = self->unk58;

        if (enemy_index == 0 && ((Battle1E96B0Object*)g_battle)->unk68->unk05 != 0 && self->unk49_bits.bit2 == 0)
        {
            void* banner = (void*)func_00100AC0(0x120, 0);

            if (banner != 0)
            {
                banner = (void*)(s32)func_00243BA0((Battle243BA0Object*)banner);
            }

            if (banner != 0 && init_encounter_banner((Battle2439A0Object2*)banner) != 0)
            {
                ((LibRenderer*)g_renderer)->append_node(banner, -1);
            }

            ((Battle1E96B0Object*)g_battle)->unk18->unk1e4_bits.bit3 = 1;
        }

        s16 enemy_id = self->unkd0->unk34[enemy_index]->unk00;

        for (s32 kind_index = 0; kind_index < 4; kind_index++)
        {
            if (self->unk7c[kind_index] == enemy_id && enemy_id != 0)
            {
                void* enemy_file = (void*)self->unk174[kind_index];
                set_up_actor((Battle1E7F00Object12*)self, (Battle1E7F00Object7*)enemy_file, (s32)enemy_file, 1, enemy_index, (s16)enemy_id, -1, 1);
                break;
            }
        }

        enemy_index++;

        if (enemy_index >= self->unk52)
        {
            self->unk98 = 0;
            self->unk9c = 0;

            if (((Battle1E96B0Object*)g_battle)->unk2c_bits.bit7 == 0)
            {
                self->unk48_bits.bit6 = 1;
            }

            Battle1E96B0Object3* characters = self->unkd0->unk70;

            for (s32 index = 0; index < 11; index++)
            {
                Battle1E96B0Object4* actor = characters->unk78[index];

                if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 1)
                {
                    actor->func_slot80();
                    self->unk9c += lib_character_level(actor->unkb84);
                }
            }

            for (s32 place = 0; place < 3; place++)
            {
                float x;
                float z;

                if (((Battle1E96B0Object*)g_battle)->unk2c_bits.bit7 != 0)
                {
                    const u8* grid_position;

                    if (((Battle1E96B0Object*)g_battle)->unk2d_bits.bit3 + ((Battle1E96B0Object*)g_battle)->unk2d_bits.bit5 < 3)
                    {
                        grid_position = D_1B607C[place];
                    }
                    else
                    {
                        grid_position = D_1B6080[place];
                    }

                    x = grid_position[0] * 40;
                    z = grid_position[1] * 40;

                    if (((Battle1E96B0Object*)g_battle)->unk68->unk04 == 0x1F &&
                        ((Battle1E96B0Object*)g_battle)->unk2d_bits.bit3 + ((Battle1E96B0Object*)g_battle)->unk2d_bits.bit5 < 3)
                    {
                        z += 2800.0f;
                    }
                }
                else
                {
                    func_00408600(((Battle1E96B0Object*)g_battle)->unk04->unk20, place, &x, &z);
                }

                switch (((Battle1E96B0Object*)g_battle)->unk68->unk05)
                {
                case 1:
                    x -= 4000.0f;
                    break;
                case 2:
                case 3:
                    x -= 3000.0f;
                    break;
                }

                float place_x = self->unka8 + self->unkb0 / 10000.0f * x;
                float place_z = self->unkac - self->unkb4 / 10000.0f * z;
                set_point(self->unk400[place], place_x, 0.0f, place_z);
            }

            s32 speakers[3];
            s32 speaker_count = 0;
            s32 party_index = 0;

            for (s32 index2 = 0; index2 < 11; index2++)
            {
                Battle1E96B0Object4* actor = characters->unk78[index2];

                if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
                {
                    actor->unk60 = self->unk400[party_index];
                    party_index++;
                    self->unk98 += lib_character_level(actor->unkb84);

                    if (!battle_actor_is_down((BattleActor*)actor))
                    {
                        speakers[speaker_count++] = index2;
                    }
                }
            }

            if (self->unk54 != 0)
            {
                self->unk98 /= self->unk54;
            }

            if (self->unk52 != 0)
            {
                self->unk9c /= self->unk52;
            }

            if (speaker_count >= 2)
            {
                for (s32 shuffle = 0; shuffle < 18; shuffle++)
                {
                    s32 other = func_0010CAA0(speaker_count);
                    s32 swapped = speakers[0];
                    speakers[0] = speakers[other];
                    speakers[other] = swapped;
                }

                speaker_count = 2;
            }

            s32 level_rate = self->unk9c - self->unk98;

            if (level_rate <= 0)
            {
                level_rate *= 250;
            }
            else if (level_rate < 40)
            {
                level_rate *= 65;
            }
            else
            {
                level_rate = (level_rate - 40) * 30 + 0xA28;
            }

            level_rate = level_rate / 25 + 100;

            if (level_rate < 0)
            {
                level_rate = 0;
            }

            if (level_rate > 300)
            {
                level_rate = 300;
            }

            s32 bonus_rate;
            Battle1E96B0Object* battle = ((Battle1E96B0Object*)g_battle);

            if (battle->unk68->unk08_bits.bit5 == 0)
            {
                level_rate = 0;
            }

            bonus_rate = clamp_rate(level_rate / 10 * 10);
            u16 rate_key = ((bonus_rate & 0xFF) << 8) + ((u8)resident_next_random_word() & 0xFF);
            battle->unk68->unk54 = bonus_rate ^ rate_key;
            battle->unk68->unk66 = rate_key;

            for (s32 speaker = 0; speaker < speaker_count; speaker++)
            {
                self->unk1fc[speaker] = characters->unk78[speakers[speaker]];
            }

            self->unk4e = speaker_count;
            self->unk48_bits.bit5 = 1;

            for (s32 member = 0; member < 3; member++)
            {
                if (self->unk5a[member] > 0)
                {
                    self->unk1c = member;
                    self->unk18++;
                    return;
                }
            }

            return;
        }

        self->unk58 = enemy_index;
    }
}
#pragma pop

struct Battle1E9F30Object5
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x8C];
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    u8 unkb8[0x18];
    Battle1E9F30Object* unkd0;
    u8 unkd4[0x3C];
    Battle1E9F30Object2* unk110;
    u8 unk114[0x16D];
    u8 unk281;
};

struct Battle1E9F30Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x54];
    Battle1E9F30Object6* unk6c;
    u8 unk70[0x74];
    s32 unke4;
    u8 unke8[0x8];
    BattleGroundDust* unkf0;
};

struct Battle1E9F30Object2
{
    u8 unk00[0x6];
    u16 unk06;
    u8 unk08[0xC];
    u32 unk14;
};

struct Battle1E9F30Object6
{
    u8 unk00[0x78];
    Battle1E9F30Object3* unk78;
};

class Battle1E9F30Object3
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

    u8 unk04[0x1B0];
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
    u8 unk1c4[0x2C];
    s8 unk1f0;
};

/**
 * @brief Set the stage up once its file is loaded, keep its limits and create the effects that belong to the
 *        ground.
 * @param self Battle setup.
 */
void set_up_stage(Battle1E9F30Object5* self)
{
    FieldVec4A light_values;
    u32 packed_values;

    if (self->unk281 == 4)
    {
        void* clut_changer = (void*)func_00100AC0(0xC, 0);

        if (clut_changer != 0)
        {
            clut_changer = (void*)(s32)func_003AF3F0((Battle3AF3F0Object2*)clut_changer);
        }

        self->unkd0->unke4 = (s32)clut_changer;
        Battle1E9F30Object* app = self->unkd0;
        Battle1E9F30Object2* stage_file = self->unk110;
        Battle1E9F30Object3* stage = app->unk6c->unk78;
        func_00265BD0((Battle265BD0Object5*)stage, (s32)stage_file, app->unk14, (s32)g_update_list, D_1B6624, D_1B6628, (Battle265BD0Object6*)g_renderer);
        stage->func_slot40();
        stage->unk1f0 = 1;
        self->unka8 = stage->unk1b4;
        self->unkac = stage->unk1c0;
        self->unkb0 = stage->unk1b8 - stage->unk1b4;
        self->unkb4 = stage->unk1c0 - stage->unk1bc;
        announce_battle_bonus(self);

        s32 entry_count = stage_file->unk06;

        if (stage_file == 0)
        {
            packed_values = -1;
        }
        else if (1 >= entry_count)
        {
            packed_values = -1;
        }
        else
        {
            packed_values = stage_file->unk14;
        }

        float first_value = (float)(packed_values & 0xFF);
        s32 second_byte = (packed_values >> 8) & 0xFF;
        light_values.x = first_value;
        float second_value = (float)(u32)second_byte;
        s32 third_byte = (packed_values >> 0x10) & 0xFF;
        light_values.y = second_value;
        float third_value = (float)(u32)third_byte;
        s32 fourth_byte = (packed_values >> 0x18) & 0xFF;
        light_values.z = third_value;
        light_values.w = (float)(u32)fourth_byte;
        BattleGroundDust* ground_effect = new (0) BattleGroundDust;

        self->unkd0->unkf0 = ground_effect;
        start_ground_dust((Battle3BD070Object2*)self->unkd0->unkf0, (Battle3BD070Object3*)&light_values);
        self->unk18++;
    }
}

/**
 * @brief Do nothing; the version for sequencers that need nothing here.
 * @param object Sequencer; unused.
 */
void func_001EA190(void* object)
{
}

struct Battle1EA1A0Object6Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1EA1A0Object6
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x28];
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47[0x2];
    union
    {
    u8 unk49;
    Battle1EA1A0Object6Bits49 unk49_bits;
    };
    u8 unk4a[0x22];
    s16 unk6c[8];
    u8 unk7c[0x54];
    Battle1EA1A0Object26* unkd0;
    u8 unkd4[0x4];
    Battle1EA1A0Object28* unkd8;
    u8 unkdc[0x10];
    void* unkec[8];
    u8 unk10c[0x100];
    void* unk20c[24];
    s32 unk26c;
    u8 unk270[0x10];
    u8 unk280;
    u8 unk281[0x17];
    u8 unk298;
};

struct Battle1EA1A0Object26
{
    u8 unk00[0x1C];
    s16* unk1c[17];
    void* unk60;
    u8 unk64[0x4];
    void* unk68;
    u8 unk6c[0x20];
    Battle221250Object2* unk8c;
    u8 unk90[0x84];
    Battle3779E0Object* unk114;
};

struct Battle1EA1A0Object2Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1EA1A0Object2
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle1EA1A0Object2Bits2c unk2c_bits;
    };
    u8 unk2d[0x2];
    u8 unk2f;
    u8 unk30[0x38];
    Battle1EA1A0Object25* unk68;
};

struct Battle1EA1A0Object3
{
    u8 unk00[0x110];
    u8 unk110;
};

struct Battle1EA1A0Object28
{
    u8 unk00[0x790];
    Battle1EA1A0Object32* unk790;
};

struct Battle1EA1A0Object32
{
    u8 unk00[0x66F];
    u8 unk66f;
};

struct Battle1EA1A0Object25
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u16 unk5a;
    u16 unk5c;
    u8 unk5e[0x22];
    void* unk80;
    Battle1EA1A0Object24* unk84;
    u8 unk88[0x4];
    void* unk8c;
    void* unk90;
    void* unk94;
    u8 unk98[0x6C];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    Battle1EA1A0Object10* unk114;
};

struct Battle1EA1A0Object33
{
    s32 unk00;
    s32 unk04;
};

struct Battle1EA1A0Object24
{
    u8 unk00[0x6];
    u16 unk06;
    Battle1EA1A0Object33 unk08[1];
};

struct Battle1EA1A0Object27
{
    s16 unk00;
    s16 unk02;
    u8 unk04[0x4];
    s32 unk08;
    u8 unk0c[0x14];
    u64 unk20;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
struct Battle1EA1A0Object10
{
    Battle1EA1A0Object24* unk00;
    s32 unk04;

    Battle1EA1A0Object10()
    {
    unk00 = 0;
    unk04 = 0;
    }

    ~Battle1EA1A0Object10();
};

struct Battle1EA1A0Reader
{
    Battle1EA1A0Object24* data;
    s32 count;

    void set(Battle1EA1A0Object24* value)
    {
    data = value;
    count = value->unk06;
    }

    void* find_entry(s32 index)
    {
    if (data == 0)
    {
        return 0;
    }

    if (index < 0 || index >= count)
    {
        return 0;
    }

    // TODO: the two casts keep the pointer apart from the index; I haven't worked out what the original did.
    Battle1EA1A0Object24* table = (Battle1EA1A0Object24*)(s32)data;
    table = (Battle1EA1A0Object24*)(u32)table;
    s32 offset = table->unk08[index].unk00;

    if (offset == 0)
    {
        return 0;
    }

    return (u8*)data + offset;
    }

    s32 entry_type(s32 index)
    {
    if (data == 0)
    {
        return -1;
    }

    if (index < 0 || index >= count)
    {
        return -1;
    }

    return ((Battle1EA1A0Object33*)data)[index + 1].unk04;
    }
};

/**
 * @brief Find the texture header inside an image file.
 * @param image Image file.
 * @return The header.
 */
static inline Battle1EA1A0Object27* texture_header(BattleData_68_84* image)
{
    u8* base = image->unk10;
    return (Battle1EA1A0Object27*)(base + image->unk1c);
}

/**
 * @brief Find the texture's pixels inside an image file.
 * @param image Image file.
 * @return The pixels.
 */
static inline u8* texture_pixels(BattleData_68_84* image)
{
    u8* base = image->unk10;
    return base + ((Battle1EA1A0Object27*)(base + image->unk1c))->unk08;
}

/**
 * @brief Round an address up to 128 bytes.
 * @param block Address.
 * @return The rounded address.
 */
static inline s32 align_block(s32 block)
{
    return (block + 0x7F) & ~0x7F;
}

/**
 * @brief Allocate a block from a heap, or with allocate_high_block when there is none.
 * @param heap Heap, or zero.
 * @param self Object whose battle object allocates.
 * @param size Size in bytes.
 * @return The block, or zero.
 */
static inline s32 allocate_block(s32 heap, Battle1EA1A0Object6* self, u32 size)
{
    if (heap != 0)
    {
        return func_001135B0(heap, size);
    }

    return allocate_high_block((Battle1DF2F0Object*)self->unkd0, size, 0x80);
}

/**
 * @brief Upload the battle's common sounds and unpack the common file: images, item effects, magic data, messages
 *        and the faces of the three party members, which are put together into one texture.
 * @param self Battle setup.
 */
void load_common_file(Battle1EA1A0Object6* self)
{
    if (self->unk280 == 4)
    {
        Battle1EA1A0Object28* battle_setup = self->unkd8;
        void* decompressor = self->unkd0->unk60;
        Battle1EA1A0Reader common_archive;
        common_archive.set((Battle1EA1A0Object24*)(s32)((LibBattleSetup*)battle_setup)->get_file_buffer(0));

        if (self->unk45 == 0)
        {
            if (!((Battle1EA1A0Object2*)g_battle)->unk2c_bits.bit7)
            {
                s32 sound_file;

                if (self->unk26c != 0 && self->unk298 == 4 && self->unk46 == 0)
                {
                    sound_file = (s32)((LibBattleSetup*)battle_setup)->get_file_buffer(0x18);
                    self->unk46 = 2;
                    self->unk49_bits.bit0 = 1;
                }
                else
                {
                    sound_file = (s32)common_archive.find_entry(6);
                }

                if (func_0010EB90((s32)((Battle1EA1A0Object3*)D_1B65F8), sound_file, 7, 0) != 0)
                {
                    self->unk45++;
                }
            }
            else
            {
                ((Battle1EA1A0Object2*)g_battle)->unk2f = self->unkd8->unk790->unk66f;
                self->unk45 = 0xFF;
            }
        }
        else if (self->unk45 == 1)
        {
            Battle1EA1A0Object3* sound_system = ((Battle1EA1A0Object3*)D_1B65F8);
            func_0010F250((s32)sound_system, 0);

            if (sound_system->unk110 == 0)
            {
                ((Battle1EA1A0Object2*)g_battle)->unk2f = self->unkd8->unk790->unk66f;
                self->unk45++;
            }
        }

        s32 unpacked_files[8];

        switch (self->unk44)
        {
        case 0:
            for (s32 index = 0; index < 8; index++)
            {
                if ((common_archive.entry_type(index) & 0xFF00) == 0x6800)
                {
                    BattleData_68_84* packed_file = (BattleData_68_84*)common_archive.find_entry(index);
                    s32 allocation = func_00100B00(packed_file->unk08 + 0x80, 0);
                    func_00121FE0(0);
                    self->unkec[index] = (void*)allocation;
                    unpacked_files[index] = align_block(allocation);
                    self->unk6c[index] =
                        queue_decompression((Battle257BE0Object3*)decompressor, (s32)common_archive.find_entry(index), unpacked_files[index], 0, 0);
                }
            }

            self->unk44++;
            break;
        case 1:
        {
            s32 finished_count = 0;

            for (s32 index = 0; index < 8; index++)
            {
                if ((common_archive.entry_type(index) & 0xFF00) != 0x6800 || get_decompression_state((s32)decompressor, self->unk6c[index]) == 0)
                {
                    finished_count++;
                }
            }

            if (finished_count >= 8 && self->unk45 >= 2)
            {
                for (s32 index = 0; index < 8; index++)
                {
                    if ((common_archive.entry_type(index) & 0xFF00) == 0x6800)
                    {
                        unpacked_files[index] = take_decompressed_data((s32)decompressor, self->unk6c[index]);
                    }
                }

                self->unk44 = 0xFF;
            }

            break;
        }
        }

        if (self->unk44 == 0xFF)
        {
            for (s32 index = 0; index < 2; index++)
            {
                if (func_003F4AD0(battle_setup, D_1B6078[index]) != 0 && self->unk20c[D_1B6078[index]] != 0 && (index != 1 || self->unk49 & 1))
                {
                    func_00100B40(self->unk20c[D_1B6078[index]]);
                    self->unk20c[D_1B6078[index]] = 0;
                    func_003F4BC0(battle_setup, D_1B6078[index], 0, func_003F4AD0(battle_setup, D_1B6078[index]));
                }
            }

            s32 packet_heap = ((Battle1EA1A0Object2*)g_battle)->unk18->packet_heap;

            for (s32 index = 0; index < 8; index++)
            {
                switch (index)
                {
                case 0:
                {
                    Battle1EA1A0Object25* status = ((Battle1EA1A0Object2*)g_battle)->unk68;
                    status->unk80 = self->unkec[index];
                    status->unk84 = (Battle1EA1A0Object24*)unpacked_files[index];
                    Battle1EA1A0Reader archive;
                    archive.set((Battle1EA1A0Object24*)unpacked_files[index]);
                    func_00456D60(status->unk8c, archive.find_entry(6));
                    func_00456D60(status->unk90, archive.find_entry(7));
                    func_00456D60(status->unk94, archive.find_entry(0x41));
                    status->unk114 = new (0) Battle1EA1A0Object10;
                    Battle1EA1A0Object24* common_models = (Battle1EA1A0Object24*)archive.find_entry(13);
                    Battle1EA1A0Object10* model_table = status->unk114;
                    model_table->unk00 = common_models;
                    model_table->unk04 = common_models->unk06;
                    void* magic = self->unkd0->unk68;

                    for (s32 index2 = 0; index2 < 29; index2++)
                    {
                        set_magic_file_table((Battle264D20Object*)magic, index2, (Battle264D20Object2*)archive.find_entry(index2 + 15));
                    }

                    set_item_effect_data(self->unkd0->unk114, archive.find_entry(0x3F));
                    break;
                }
                case 1:
                {
                    s32 resource = lib_load_resource_slot(g_field_runtime, (void*)unpacked_files[index]);
                    ((Battle1EA1A0Object2*)g_battle)->unk68->unk110 = resource;
                    create_menu_windows(self->unkd0->unk8c, resource);
                    break;
                }
                case 2:
                {
                    Battle1EA1A0Object25* status = ((Battle1EA1A0Object2*)g_battle)->unk68;
                    status->unk10c = lib_load_resource_slot(g_field_runtime, (void*)unpacked_files[index]);
                    break;
                }
                case 3:
                {
                    Battle1EA1A0Object25* status = ((Battle1EA1A0Object2*)g_battle)->unk68;
                    status->unk108 = lib_load_resource_slot(g_field_runtime, (void*)unpacked_files[index]);
                    break;
                }
                case 4:
                {
                    Battle1EA1A0Object25* status = ((Battle1EA1A0Object2*)g_battle)->unk68;
                    status->unk104 = func_00465520(g_field_runtime, (void*)unpacked_files[index]);
                    break;
                }
                case 5:
                {
                    Battle1EA1A0Object25* status = ((Battle1EA1A0Object2*)g_battle)->unk68;
                    upload_battle_texture((u32)unpacked_files[index], (s32)self->unkec[index], 0x2C, (u16)status->unk56, (u16)status->unk58, 0, 0, 0, 0, 0, 0);
                    break;
                }
                case 7:
                {
                    Battle1EA1A0Reader archive;
                    archive.set((Battle1EA1A0Object24*)unpacked_files[index]);
                    BattleData_68_84* image_file = (BattleData_68_84*)archive.find_entry(0);
                    Battle1EA1A0Object27* header;
                    Battle1EA1A0Object27* picture_header;
                    s32 image_size = (s32)texture_pixels(image_file) - (s32)image_file + 0x80;
                    s32 allocation;

                    if (packet_heap != 0)
                    {
                        allocation = func_001135B0(packet_heap, (u32)image_size + 0x4880);
                    }
                    else
                    {
                        allocation = allocate_high_block((Battle1DF2F0Object*)self->unkd0, (u32)image_size + 0x4880, 0x80);
                    }

                    BattleData_68_84* image_copy = (BattleData_68_84*)align_block(allocation);
                    func_00121FE0(0);
                    memcpy(image_copy, (void*)image_file, (u32)image_size);
                    u8* image_base = image_copy->unk10;
                    header = (Battle1EA1A0Object27*)(image_base + image_copy->unk1c);
                    picture_header = (Battle1EA1A0Object27*)(image_base + header->unk08);

                    for (s32 index2 = 0; index2 < 3; index2++)
                    {
                        s32 character_id = *self->unkd0->unk1c[index2];

                        if (character_id != 0)
                        {
                            BattleData_68_84* face_file = (BattleData_68_84*)archive.find_entry(character_id - 1);
                            u8* face_pixels = texture_pixels(face_file);
                            s32 face_allocation = allocate_block(packet_heap, self, image_size + 0x80);

                            s32 face_copy = align_block(face_allocation);
                            func_00121FE0(0);
                            memcpy((void*)face_copy, (void*)face_file, (u32)image_size);
                            upload_battle_texture(face_copy, face_allocation, 0x1B, 0,
                                                  (u16)(((Battle1EA1A0Object2*)g_battle)->unk68->unk5c + index2 * 0x100 / 64), 0, 0, 0, 0, 0, 0);
                            u32* source_row = (u32*)(face_pixels + 0x80);
                            u32* target_row = (u32*)((u8*)image_copy + image_size) + index2 * 18;

                            for (s32 y = 0; y < 72; y++)
                            {
                                for (s32 x = 0; x < 18; x++)
                                {
                                    target_row[x] = *source_row++;
                                }

                                target_row += 64;
                            }
                        }
                    }

                    picture_header->unk20 = (picture_header->unk20 & ~(0x3FULL << 48)) | 4ULL << 48;
                    header->unk00 = 0x100;
                    header->unk02 = 0x48;
                    u16 palette_address = ((Battle1EA1A0Object2*)g_battle)->unk68->unk5c;
                    upload_battle_texture((s32)image_copy, allocation, 0x1B, (u16)(((Battle1EA1A0Object2*)g_battle)->unk68->unk5a), 0, 0, 0, 0, 0, 0, 0);
                    s32 extra_allocation;
                    s32 extra_copy;
                    BattleData_68_84* extra_file;
                    s32 extra_size;
                    extra_file = (BattleData_68_84*)archive.find_entry(10);
                    extra_size = (s32)texture_pixels(extra_file) - (s32)extra_file + 0x80;

                    if (packet_heap != 0)
                    {
                        extra_allocation = func_001135B0(packet_heap, (u32)extra_size + 0x80);
                    }
                    else
                    {
                        extra_allocation = allocate_high_block((Battle1DF2F0Object*)self->unkd0, (u32)extra_size + 0x80, 0x80);
                    }

                    extra_copy = (extra_allocation + 0x7F) & ~0x7F;
                    func_00121FE0(0);
                    memcpy((void*)extra_copy, (void*)extra_file, (u32)extra_size);
                    upload_battle_texture(extra_copy, extra_allocation, 0x1B, 0, (u16)(palette_address + 12), 0, 0, 0, 0, 0, 0);
                    break;
                }
                }

                if (index != 0 && index != 5 && index != 6)
                {
                    func_00100B40(self->unkec[index]);
                    self->unkec[index] = 0;
                }
            }

            self->unk18++;
        }
    }
}
#pragma pop

struct Battle1EAFE0Object8Bits48
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1EAFE0Object8
{
    u8 unk00[0x44];
    u8 unk44;
    u8 unk45[0x3];
    union
    {
    u8 unk48;
    Battle1EAFE0Object8Bits48 unk48_bits;
    };
    u8 unk49[0x17];
    s16 unk60[14];
    s16 unk7c[4];
    s16 unk84[16];
    s32 unka4;
    u8 unka8[0x14];
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0xC];
    Battle1EAFE0Object2* unkd0;
    u8 unkd4[0x4];
    void* unkd8;
    u8 unkdc[0x30];
    s32 unk10c[30];
    s32 unk184[34];
    void* unk20c[29];
    u8 unk280[30];
    u8 unk29e[0x2];
    s32 unk2a0[26];
    s32 unk308[30];
    s32 unk380[30];
};

struct Battle1EAFE0Object2Bits1e4
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1EAFE0Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x50];
    void* unk60;
    void* unk64;
    u8 unk68[0x17C];
    union
    {
    u8 unk1e4;
    Battle1EAFE0Object2Bits1e4 unk1e4_bits;
    };

    /**
     * @brief Take a released block off the total.
     * @param size Size of the block with its header.
     */
    void release(s32 size)
    {
    size -= 0x80;
    unk0c -= size;
    }
};

struct Battle1EAFE0Object10
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle1EAFE0Object3
{
    u8 unk00[0x6];
    u16 count;
    Battle1EAFE0Object10 entries[1];
};

struct Battle1EAFE0Header
{
    u8 unk00[6];
    u16 marker;
    u8 unk08[0x14];
    s32 tag;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Find an entry of an archive.
 * @param archive Archive, or null.
 * @param count Number of entries.
 * @param index Entry to find.
 * @return The entry's data, or null.
 */
static inline void* find_entry(Battle1EAFE0Object3* archive, s32 count, s32 index)
{
    if (archive == 0)
    {
        return 0;
    }

    if (index < 0 || index >= count)
    {
        return 0;
    }

    if (archive->entries[index].unk00 == 0)
    {
        return 0;
    }

    return (u8*)archive + archive->entries[index].unk00;
}

/**
 * @brief Free a slot's block.
 * @param self Object that holds the slots.
 * @param owner Object that the block belongs to.
 * @param slot Slot to free.
 * @param entry Entry that gets the result.
 */
static inline void release_slot(Battle1EAFE0Object8* self, void* owner, s32 slot, s32 entry)
{
    if (func_003F4AD0(owner, slot) != 0)
    {
        Battle1EAFE0Header* header = (Battle1EAFE0Header*)((u8*)self->unk20c[slot] - 0x20);

        if (header->tag == 0x4D655279 && header->marker == 0x4058)
        {
            self->unkd0->release(func_0011C8C0(D_1B65E4, ((LibBattleSetup*)owner)->get_file_key(slot)));
        }

        func_00100B40(self->unk20c[slot]);
        self->unk20c[slot] = 0;
        func_003F4BC0(owner, entry, 0, func_003F4AD0(owner, slot));
    }
}

/**
 * @brief Move every file of the battle one step on: read, unpack, ready. The encounter file also decides which
 *        enemies are created and which of its entries are unpacked.
 * @param self Battle setup.
 */
void update_file_loading(Battle1EAFE0Object8* self)
{
    s32 read_count = 0;
    s32 ready_count = 0;
    s32 started_count = 0;

    for (s32 file_index = 0; file_index < 30; file_index++)
    {
        Battle1EAFE0Object2* app = self->unkd0;
        u8& file_state = self->unk280[file_index];
        void* battle_setup = self->unkd8;
        void* file_reader = app->unk64;
        void* decompressor = app->unk60;

        switch (file_state)
        {
        case 0:
            break;
        case 1:
            if (get_file_read_state((Battle258B00Object2*)file_reader, self->unk2a0[file_index]) == 0)
            {
                func_003F4BC0(battle_setup, file_index, take_file_read_data((Battle258A30Object3*)file_reader, self->unk2a0[file_index]), 1);
                self->unkc0 -= func_0011C8C0(D_1B65E4, ((LibBattleSetup*)battle_setup)->get_file_key(file_index));
                self->unkbc--;
                file_state++;
            }

            break;
        case 2:
            if (file_index == 0 || file_index == 0x18)
            {
                file_state = 4;
            }
            else if (file_index == 2)
            {
                Battle1EAFE0Object3* encounter_archive = (Battle1EAFE0Object3*)(s32)((LibBattleSetup*)battle_setup)->get_file_buffer(2);
                s32 entry_count = encounter_archive->count;
                choose_formation((Battle1E2240Object3*)self, (Battle1E2240Object*)(find_entry(encounter_archive, entry_count, 0)));
                s32 kind_count = 0;
                self->unk280[26] = 4;
                self->unk280[27] = 4;
                self->unk280[28] = 4;
                self->unk280[29] = 4;

                for (s32 kind = 0; kind < self->unka4; kind++)
                {
                    for (s32 index = 0; index < 4; index++)
                    {
                        if (self->unk7c[index] != 0 && self->unk84[kind] == self->unk7c[index])
                        {
                            if (find_entry(encounter_archive, entry_count, index + 1) != 0)
                            {
                                kind_count++;
                                self->unk280[index + 26] = 2;
                            }
                            else
                            {
                                self->unk84[kind] = 0;
                                self->unkd0->unk1e4_bits.bit0 = 1;
                            }

                            break;
                        }
                    }
                }

                self->unka4 = kind_count;

                if (kind_count <= 0)
                {
                    file_state = 4;
                    self->unk48_bits.bit7 = 1;
                    func_00100B40(self->unk20c[2]);
                    self->unk20c[2] = 0;
                    func_003F4BC0(battle_setup, file_index, 0, func_003F4AD0(battle_setup, 2));
                }
                else
                {
                    create_enemies((Battle1E1870Object9*)self);
                    file_state = 4;
                }
            }
            else
            {
                if (started_count > 4)
                {
                    continue;
                }

                started_count++;
                BattleData_68_84* packed_file;

                if (file_index >= 26)
                {
                    Battle1EAFE0Object3* encounter_archive = (Battle1EAFE0Object3*)(s32)((LibBattleSetup*)battle_setup)->get_file_buffer(2);
                    s32 entry_count = encounter_archive->count;
                    packed_file = (BattleData_68_84*)find_entry(encounter_archive, entry_count, file_index - 25);
                }
                else
                {
                    packed_file = (BattleData_68_84*)(s32)((LibBattleSetup*)battle_setup)->get_file_buffer(file_index);
                }

                void* spare_block;

                for (s32 index = 0; index < 3; index++)
                {
                    spare_block = (void*)allocate_low_block((Battle1DF530Object*)g_battle->app, D_1B6070[index] << 10, 0x80);

                    if (spare_block != 0)
                    {
                        break;
                    }
                }

                s32 unpacked_block = allocate_low_block((Battle1DF530Object*)g_battle->app, packed_file->unk08, 0x80);

                if (spare_block != 0)
                {
                    func_00100B40(spare_block);
                }

                if (unpacked_block == 0)
                {
                    if ((self->unk380[file_index] >= 3 && file_index > 25) || (self->unk380[file_index] >= 9 && file_index >= 3 && file_index <= 0x17))
                    {
                        if (g_battle->app->packet_heap != 0)
                        {
                            unpacked_block = (s32)resident_heap_allocate((void*)(g_battle->app->packet_heap), packed_file->unk08 + 0x80);
                        }
                    }
                }

                if (unpacked_block != 0)
                {
                    func_00121FE0(0);
                    self->unk308[file_index] = queue_decompression((Battle257BE0Object3*)decompressor, (s32)packed_file, (unpacked_block + 0x7F) & ~0x7F, 0, 1);
                    file_state++;

                    if (file_index >= 26)
                    {
                        g_battle->status->enemy_file_allocations[file_index - 26] = unpacked_block;
                    }
                    else
                    {
                        self->unk184[file_index] = unpacked_block;
                    }
                }
                else
                {
                    self->unk380[file_index]++;

                    if (file_index <= 25 && self->unk380[file_index] >= 6)
                    {
                        self->unk48_bits.bit4 = 0;
                        file_state = 0;
                        release_slot(self, battle_setup, file_index, file_index);
                    }
                }
            }

            break;
        case 3:
            if (get_decompression_state((s32)decompressor, self->unk308[file_index]) == 0)
            {
                self->unk10c[file_index] = take_decompressed_data((s32)decompressor, self->unk308[file_index]);
                s32 released_slot = -1;

                if (file_index >= 26)
                {
                    s32 entry_count = 0;

                    for (s32 index = 0; index < 4; index++)
                    {
                        if (self->unk10c[index + 26] != 0)
                        {
                            entry_count++;
                            g_battle->status->enemy_files[index] = self->unk10c[index + 26];
                        }
                    }

                    if (entry_count >= self->unka4)
                    {
                        released_slot = 2;
                        self->unk48_bits.bit7 = 1;
                    }
                }
                else
                {
                    released_slot = file_index;
                }

                if (released_slot >= 0)
                {
                    release_slot(self, battle_setup, released_slot, file_index);

                    if (file_index >= 3 && file_index <= 0x17)
                    {
                        self->unk60[(file_index - 3) / 7]++;
                    }
                }

                file_state = 4;
            }

            break;
        default:
            ready_count++;
            break;
        }

        if (file_state >= 2)
        {
            read_count++;
        }
    }

    if (read_count >= 26)
    {
        self->unk48_bits.bit2 = 1;
    }

    if (ready_count >= 30 && self->unk44 == 0xFF)
    {
        self->unk48_bits.bit3 = 1;
    }
}
#pragma pop

struct Battle1EB870Object2Bits48
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1EB870Object2Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1EB870Object2
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x20];
    union
    {
    u8 unk48;
    Battle1EB870Object2Bits48 unk48_bits;
    };
    union
    {
    u8 unk49;
    Battle1EB870Object2Bits49 unk49_bits;
    };
    u8 unk4a;
    u8 unk4b[0x85];
    Battle1EB870Object* unkd0;
    u8 unkd4[0x4];
    s32 unkd8;
    u8 unkdc[0x130];
    s32 unk20c[2];
    s32 unk214;
    u8 unk218[0x68];
    u8 unk280[32];
    s32 unk2a0[1];
};

struct Battle1EB870Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x54];
    s32 unk64;
};

/**
 * @brief Queue the reads of the battle files that are not in memory yet, at most five per call. A versus battle
 *        also queues the announcer's voice.
 * @param self Battle setup.
 */
void queue_battle_files(Battle1EB870Object2* self)
{
    if (g_battle->unk2c_bits.is_versus != 0 && !(self->unk4a & 1))
    {
        queue_announcer_voice((Battle1E1020Object3*)self);
    }

    void* battle_setup = (void*)self->unkd8;
    s32 handled_count = 0;
    s32 file_reader;
    s32 queued_count;
    file_reader = self->unkd0->unk64;
    queued_count = 0;

    for (s32 file_index = 0; file_index < 0x1A; file_index++)
    {
        if (self->unk280[file_index] > 0)
        {
            handled_count++;
        }
        else
        {
            s32 file_key = ((LibBattleSetup*)battle_setup)->get_file_key(file_index);

            if (file_key != -1)
            {
                if (((LibBattleSetup*)battle_setup)->get_file_buffer(file_index) == 0 && file_index != 0x19)
                {
                    if (queued_count <= 4)
                    {
                        queued_count++;
                        u32 block_size;
                        s32 block;
                        s32 buffer;
                        s32 packet_heap;
                        packet_heap = g_battle->app->packet_heap;
                        buffer = 0;

                        if (packet_heap != 0)
                        {
                            block_size = resident_get_resource_size(g_resource_archive, file_key) + 0x80;

                            if (self->unkd0->unk0c + block_size < 0x6C0000)
                            {
                                block = (s32)resident_heap_allocate_top((ResidentHeap*)packet_heap, block_size);

                                if (block != 0)
                                {
                                    FlushCache(0);
                                    self->unk20c[file_index] = block;
                                    Battle1EB870Object* app = self->unkd0;
                                    buffer = (block + 0x7F) & ~0x7F;
                                    app->unk0c += block_size;
                                }
                            }
                        }

                        if (buffer == 0)
                        {
                            probe_largest_free_block();
                            buffer = allocate_high_block((Battle1DF2F0Object*)self->unkd0, resident_get_resource_size(g_resource_archive, file_key), 0x80);
                            self->unk20c[file_index] = buffer;
                        }

                        if (buffer != 0)
                        {
                            self->unk2a0[file_index] = queue_file_read((Battle2584D0Object3*)file_reader, file_key, buffer, 0, 0, 0, 0, 1, 1);
                            self->unk280[file_index] = 1;
                            handled_count++;
                        }
                    }
                }
                else
                {
                    if (file_index == 0x19)
                    {
                        self->unk280[file_index] = 4;
                    }
                    else
                    {
                        self->unk280[file_index] = 2;
                    }

                    handled_count++;
                }
            }
            else
            {
                self->unk280[file_index] = 4;

                if (g_battle->unk2c_bits.is_versus != 0 && file_index == 2)
                {
                    self->unk48_bits.bit7 = 1;
                    void* encounter_allocation = (void*)self->unk214;

                    if (encounter_allocation != 0)
                    {
                        operator delete(encounter_allocation);
                        self->unk214 = 0;
                    }

                    ((LibBattleSetup*)battle_setup)->set_file_buffer(file_index, 0, ((LibBattleSetup*)battle_setup)->file_buffer_owned(2));
                }

                handled_count++;
            }
        }
    }

    if (handled_count >= 0x1A)
    {
        if (self->unk24 <= 3)
        {
            self->unk49_bits.bit1 = 1;
        }

        self->unk48_bits.bit4 = 1;
    }
}

struct Battle1EBBB0Object19Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1EBBB0Object19Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1EBBB0Object19
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x1F];
    s8 unk47;
    u8 unk48[0x1];
    union
    {
    u8 unk49;
    Battle1EBBB0Object19Bits49 unk49_bits;
    };
    union
    {
    u8 unk4a;
    Battle1EBBB0Object19Bits4a unk4a_bits;
    };
    u8 unk4b[0x49];
    float unk94;
    u8 unk98[0x34];
    s32 unkcc;
    Battle1EBBB0Object26* unkd0;
    u8 unkd4[0x4];
    Battle1EBBB0Object21* unkd8;
    s32 unkdc;
    u8 unke0[0x4];
    Battle1EBBB0Object18* unke4;
};

struct Battle1EBBB0ObjectBits2c
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EBBB0ObjectBits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1EBBB0Object
{
    Battle1EBBB0Object8* unk00;
    BattleData_4* unk04;
    u8 unk08[0x8];
    BattleData_10* unk10;
    Battle1EBBB0Object4* unk14;
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle1EBBB0ObjectBits2c unk2c_bits;
    };
    union
    {
    u8 unk2d;
    Battle1EBBB0ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    Battle1EBBB0Object22* unk68;
};

struct Battle1EBBB0Object22Bits8
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1EBBB0Object22Bits9
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1EBBB0Object22
{
    s8 unk00;
    u8 unk01[0x3];
    u8 unk04;
    u8 unk05;
    u8 unk06[0x2];
    union
    {
    u8 unk08;
    Battle1EBBB0Object22Bits8 unk08_bits;
    };
    union
    {
    u8 unk09;
    Battle1EBBB0Object22Bits9 unk09_bits;
    };
    u8 unk0a[0x2];
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    u8 unk14[0x64];
    s32 unk78;
    s32 unk7c;
    u8 unk80[0x1C];
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x18];
    float unkbc;
    u8 unkc0[0x3C];
    s32 unkfc;
};

struct Battle1EBBB0Object21
{
    u8 unk00[0x790];
    Battle1EBBB0Object3* unk790;
};

struct Battle1EBBB0Object3Bits673
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle1EBBB0Object3
{
    u8 unk00[0xD0];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x588];
    s16 unk668;
    s16 unk66a;
    s16 unk66c;
    u8 unk66e;
    u8 unk66f[0x2];
    u8 unk671;
    u8 unk672;
    union
    {
    u8 unk673;
    Battle1EBBB0Object3Bits673 unk673_bits;
    };
};

struct Battle1EBBB0Object24
{
    u16 unk00[15];
};

extern Battle1EBBB0Object24 D_3DC1F0;

struct Battle1EBBB0Object4
{
    u8 unk00[0x4];
    u8 unk04[1];
};

struct Battle1EBBB0Object8Pad
{
    s32 unk00;
    u8 unk04[0xC];
    s32 unk10;
    u8 unk14[0x30];
};

struct Battle1EBBB0Object8
{
    u8 unk00[0x14];
    Battle1EBBB0Object8Pad unk14[2];
};

struct Battle1EBBB0Object26
{
    u8 unk00[0x1C];
    Battle1EBBB0Object23* unk1c[3];
    void* unk28[3];
    u8 unk34[0xD4];
    void* unk108;
    void* unk10c;
};

struct Battle1EBBB0Object16
{
    u8 unk00[0x11724];
    u16 unk11724;
};

struct Battle1EBBB0Object23
{
    s16 unk00;
    u8 unk02[0x2A];
    float unk2c;
    float unk30;
};

class Battle1EBBB0Object18
{
public:
    virtual void func_slot08(Battle1EBBB0Object23* value0, void* value1);
};

/**
 * @brief Set the battle's time value from seconds, in sixtieths of a second.
 * @param battle Battle data.
 * @param seconds Seconds.
 */
static inline void set_time(Battle1EBBB0Object* battle, s16 seconds)

{
    battle->unk68->unkbc = 60.0f * seconds;
}

/**
 * @brief Read one bit of a flag table.
 * @param flags Table.
 * @param index Flag.
 * @return Whether it's set.
 */
static inline bool get_flag(Battle1EBBB0Object4* flags, s32 index)
{
    return (flags->unk04[index / 8] & (1 << (index % 8))) ? true : false;
}

/**
 * @brief Set one bit of a flag table to a value.
 * @param flags Table.
 * @param index Flag.
 * @param value Zero or one.
 */
static inline void set_flag(Battle1EBBB0Object4* flags, s32 index, s32 value)
{
    flags->unk04[index / 8] = (flags->unk04[index / 8] & ~(1 << (index % 8))) | (value << (index % 8));
}

/**
 * @brief Test the finished flag of a checked block.
 * @param block Block.
 * @return False when the checksum is wrong or the flag is clear.
 */
static inline bool is_finished(BattleData_4* block)
{
    if (block->unk184 != (func_00457470((block->unk186 * 0x25) & 0xFFFF, &block->unkd4, (u8*)&block->unk184 - &block->unkd4) & 0xFFFF))
    {
        return false;
    }

    return (block->unkd4 ^ 0xD7) != 0;
}

/**
 * @brief Read the buttons that both of a pad's button masks have set.
 * @param pads Pads.
 * @param index Pad.
 * @return Button bits.
 */
static inline s32 held_buttons(Battle1EBBB0Object8* pads, s32 index)
{
    return pads->unk14[index].unk00 & pads->unk14[index].unk10;
}

/**
 * @brief Store a value limited to its range and masked with a random key.
 * @param battle Battle data.
 * @param value Value.
 */
static inline void set_first_value(Battle1EBBB0Object* battle, s32 value)
{
    value += 0xEB2;

    if (value > 0x98A531)
    {
        value = 0x98A531;
    }
    else if (value < 0xEB2)
    {
        value = 0xEB2;
    }

    s32 key = (resident_next_random_word() & 0xFFFF) + ((resident_next_random_word() % 0x18) << 16);
    battle->unk68->unk9c = value ^ key;
    battle->unk68->unkfc = key;
}

/**
 * @brief Store a value limited to its range and masked with a fixed key.
 * @param battle Battle data.
 * @param value Value.
 */
static inline void set_second_value(Battle1EBBB0Object* battle, s32 value)
{
    value += 0x22D1;

    if (value > 0x98B950)
    {
        value = 0x98B950;
    }
    else if (value < 0x22D1)
    {
        value = 0x22D1;
    }

    value ^= 0xC843D;
    battle->unk68->unka0 = value;
    battle->unk68->unk78 = value ^ 0xF3CA49;
}

static inline void set_range(Battle1EBBB0Object23* sound, float value)
{
    value *= 16.0f;
    value = ee_max(value, 0.0f);
    value = ee_min(value, 1600.0f);
    value *= 0.0625f;
    float limit = 0.0625f * sound->unk2c;

    if (value > limit)
    {
        value = limit;
    }

    sound->unk30 = 16.0f * value;
}

/**
 * @brief Read what kind of battle this is from the battle setup, choose its music, start tutorial or versus mode,
 *        and create the records of the party and the enemies.
 * @param self Battle setup.
 */
void read_battle_settings(Battle1EBBB0Object19* self)
{
    Battle1EBBB0Object21* battle_setup;
    Battle1EBBB0Object22* status;
    Battle1EBBB0Object4* flags;
    battle_setup = self->unkd8;
    status = ((Battle1EBBB0Object*)g_battle)->unk68;
    status->unk04 = battle_setup->unk790->unkd8;
    status->unk05 = battle_setup->unk790->unk66e;
    status->unk7c = battle_setup->unk790->unkdc;
    status->unk0c = battle_setup->unk790->unkd0;
    status->unk12 = battle_setup->unk790->unkd4;
    status->unk09_bits.bit3 = battle_setup->unk790->unk673_bits.bit3;
    status->unk09_bits.bit2 = battle_setup->unk790->unk673_bits.bit2;
    status->unk09_bits.bit4 = battle_setup->unk790->unk673_bits.bit4;
    status->unk09_bits.bit5 = battle_setup->unk790->unk673;
    s32 music_id = battle_setup->unk790->unk668;
    Battle1EBBB0Object24 music_ids = D_3DC1F0;

    if (status->unk7c & 0x80)
    {
        ((Battle1EBBB0Object*)g_battle)->unk2c_bits.bit7 = 1;
        ((Battle1EBBB0Object*)g_battle)->unk2d_bits.bit3 = battle_setup->unk790->unk671;
        ((Battle1EBBB0Object*)g_battle)->unk2d_bits.bit5 = battle_setup->unk790->unk672;
        set_time(((Battle1EBBB0Object*)g_battle), battle_setup->unk790->unk66c);

        s32 other_player_count = battle_setup->unk790->unk672;

        if (battle_setup->unk790->unk671 + other_player_count >= 3)
        {
            self->unk94 = 60.0f;
        }
        else
        {
            self->unk94 = 85.0f;
        }

        BattleData_4* settings = ((Battle1EBBB0Object*)g_battle)->unk04;
        flags = ((Battle1EBBB0Object*)g_battle)->unk14;

        if (is_finished(settings))
        {
            for (s32 index = 0; index < 2; index++)
            {
                set_flag(flags, index + 0x361, 1);
            }
        }

        s32 music_choices[32];
        s32 choice_count = 0;

        for (u32 index = 0; index < 15; index++)
        {
            if (get_flag(flags, index + 0x35E))
            {
                music_choices[choice_count++] = music_ids.unk00[index];
            }
        }

        if (choice_count > 0)
        {
            Battle1EBBB0Object8* battle_pads = ((Battle1EBBB0Object*)g_battle)->unk00;
            s32 held = held_buttons(battle_pads, 0);

            if (battle_setup->unk790->unk671 >= 2)
            {
                held |= held_buttons(battle_pads, 1);
            }

            if ((held & 0xF00) || (resident_next_random_word() & 0xFFFF) < 0x2BB2)
            {
                music_id = music_choices[func_0010CAA0(choice_count)];
            }
        }
    }
    else
    {
        Battle1EBBB0Object4* flags = ((Battle1EBBB0Object*)g_battle)->unk14;
        bool is_music_marked = false;

        if (status->unk7c & 2)
        {
            if (func_00112610(D_1B65F8, -1))
            {
                for (u32 index = 0; index < 15; index++)
                {
                    if (func_00112610(D_1B65F8, music_ids.unk00[index]))
                    {
                        set_flag(flags, index + 0x35E, 1);
                        is_music_marked = true;
                        break;
                    }
                }
            }
        }

        if (!is_music_marked)
        {
            for (u32 index = 0; index < 15; index++)
            {
                if (music_id == music_ids.unk00[index])
                {
                    set_flag(flags, index + 0x35E, 1);
                    break;
                }
            }
        }

        set_flag(flags, status->unk04 + 800, 1);
        self->unk4a_bits.bit1 = 1;
    }

    status->unk0e = music_id;

    if (((Battle1EBBB0Object*)g_battle)->unk2c_bits.bit7)
    {
        status->unk08_bits.bit5 = 0;
    }
    else
    {
        if (*(s32*)((u8*)func_00101440(func_00101290(func_0010D8E0()), 5) + 0x874) == 0xF7)
        {
            status->unk08_bits.bit3 = 0;
            ((Battle1EBBB0Object*)g_battle)->unk2c_bits.bit6 = 1;
        }
        else if (status->unk7c & 0x40)
        {
            status->unk08_bits.bit3 = 1;
        }

        func_00408090();
        status->unk08_bits.bit5 = 1;
    }

    self->unk49_bits.bit3 = 1;

    if (battle_setup->unk790->unk66a >= 0 || ((Battle1EBBB0Object*)g_battle)->unk2c_bits.bit7)
    {
        if (battle_setup->unk790->unk66a >= 0)
        {
            status->unk10 = battle_setup->unk790->unk66a;
            ((Battle1EBBB0Object*)g_battle)->unk2c_bits.bit2 = 1;
            self->unkd0->unk108 = new (0) BattleTutorial;
            self->unk47 = 1;
            status->unk08_bits.bit5 = 1;
            self->unk49_bits.bit3 = 0;
        }

        void* saved_values = (void*)func_00100B00(0x18, 0);
        memcpy(saved_values, (void*)(((Battle1EBBB0Object*)g_battle)->unk10->unk00 + (((Battle1EBBB0Object*)g_battle)->unk10->unk04 ^ 0x4E92)), 0x18);
        self->unkd0->unk10c = saved_values;
        func_003F5E00(((Battle1EBBB0Object*)g_battle)->unk10);
    }

    if (status->unk7c & 2)
    {
        self->unk49_bits.bit1 = 0;
        self->unk24 = 4;
    }

    void* spare = (void*)func_00100B00((((Battle1EBBB0Object16*)D_1B64F8)->unk11724 + 30) % 75 + 16, 0);
    copy_party_records((Battle1E5920Object5*)self);
    create_enemy_records((Battle1E2330Object4*)self);
    func_00100B40(spare);

    for (s32 index = 0; index < 3; index++)
    {
        Battle1EBBB0Object23* record = self->unkd0->unk1c[index];
        void* equipment = self->unkd0->unk28[index];

        if (record != 0 && equipment != 0 && record->unk00 != 0)
        {
            if (self->unke4 != 0)
            {
                self->unke4->func_slot08(record, equipment);
            }

            set_range(record, 100.0f);
        }
    }

    status->unk00 = 0;
    func_00120050(self->unkdc);
    set_first_value(((Battle1EBBB0Object*)g_battle), 0);
    set_second_value(((Battle1EBBB0Object*)g_battle), 0);

    if ((void*)((Battle1EBBB0Object*)g_battle)->unk18->packet_heap != 0)
    {
        self->unkcc = (s32)resident_heap_allocate(((void*)((Battle1EBBB0Object*)g_battle)->unk18->packet_heap), (s32)0xE0000);
    }
}

/**
 * @brief Do nothing; called for each party member with its record and equipment.
 * @param object Object; unused.
 */
void func_001EC6F0(void* object)
{
}

struct Battle1EC700ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1EC700Object
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle1EC700ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    BattleStatus* unk68;
};

struct Battle1EC700Object4Bits48
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1EC700Object4Bits49
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EC700Object4
{
    u8 unk00[0x34];
    s32 unk34;
    u8 unk38[0x10];
    union
    {
    u8 unk48;
    Battle1EC700Object4Bits48 unk48_bits;
    };
    union
    {
    u8 unk49;
    Battle1EC700Object4Bits49 unk49_bits;
    };
    u8 unk4a[0x4];
    s16 unk4e;
    s16 unk50;
    u8 unk52[0x46];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x30];
    Battle1EC700Object7* unkd0;
    u8 unkd4[0xC];
    Battle1EC700Object2* unke0;
    u8 unke4[0x118];
    Battle1EC700Object8* unk1fc[2];
    s32 unk204[125];
    s32 unk3f8[1];
};

struct Battle1EC700Object7
{
    u8 unk00[0x54];
    s32 unk54[4];
    s32 unk64;
    u8 unk68[0x10];
    Battle1EC700Object9* unk78;
};

struct Battle1EC700Object5
{
    u8 unk00[1];
    s8 unk01;
    u8 unk02[0x2];
};

struct Battle1EC700Object8
{
    u8 unk00[0xB84];
    Battle1EC700Object10* unkb84;
};

struct Battle1EC700Object10
{
    s16 unk00;
};

struct Battle1EC700Object2
{
    s32 unk00;
    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x8];
    float unk24;
    s32 unk28[4];
    s32 unk38[4];
    Battle1EC700Object8* unk48[12];
    s32 unk78[1];
    u8 unk7c[0x10];
};

struct Battle1EC700Object9
{
    u8 unk00[0x209];
    u8 unk209;
};

/**
 * @brief Queue a file when fewer than four are queued.
 * @param target Object with the queue.
 * @param file File.
 * @param data The file's data.
 * @param owner Owner to store with it.
 */
static inline void add_entry(Battle1EC700Object2* target, s32 file, s32 data, Battle1EC700Object8* owner)
{
    if (target->unk14 <= 3)
    {
        target->unk28[target->unk14] = file;
        target->unk38[target->unk14] = data;
        target->unk48[target->unk14] = owner;
        target->unk78[target->unk14] = 0;
        target->unk14++;
    }
}

static inline bool is_enabled(Battle1EC700Object4* self)
{
    if (((Battle1EC700Object*)g_battle)->unk68->encounter_kind != 0)
    {
        if (self->unk49_bits.bit2 != 0 && ((Battle1EC700Object*)g_battle)->unk68->encounter_kind == 2)
        {
            return false;
        }

        return true;
    }

    return false;
}

/**
 * @brief Load the lines that up to two party members say at the start of the battle, and start their queue when the
 *        camera is ready. A versus battle has no such lines.
 * @param self Battle setup.
 */
void load_start_voices(Battle1EC700Object4* self)
{
    Battle1EC700Object5 is_queued;

    if (((Battle1EC700Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        for (s32 index = 0; index < 2; index++)
        {
            func_00100B40((void*)self->unkd0->unk54[index]);
            self->unkd0->unk54[index] = 0;
        }

        self->unk34 = 2;
        self->unk49_bits.bit4 = 1;
        return;
    }

    s32 step = self->unk34;
    void* file_reader = (void*)self->unkd0->unk64;

    switch (step)
    {
    case 0:
        if (self->unk48_bits.bit5 != 0)
        {
            *((u8*)&is_queued) = 0;
            s32 queued_count = 0;
            is_queued.unk01 = 0;

            for (s32 speaker = 0; speaker < self->unk4e; speaker++)
            {

                s32 file_id = func_0042F420(self->unk1fc[speaker]->unkb84->unk00, self->unk98, self->unk9c, speaker, !!is_enabled(self));
                s32 buffer = self->unkd0->unk54[speaker];

                if (buffer != 0)
                {
                    *((u8*)&is_queued + speaker) = 1;
                    self->unk3f8[speaker] = queue_file_read((Battle2584D0Object3*)file_reader, file_id, buffer, 0, 0, 0, 0, 1, 1);
                    self->unk204[speaker] = buffer;
                    queued_count++;
                    self->unk49_bits.bit4 = 1;
                }
                else
                {
                    self->unk50++;
                }
            }

            if (queued_count > 0)
            {
                BattleStartVoiceQueue* queue = new (0) BattleStartVoiceQueue;

                self->unke0 = (Battle1EC700Object2*)queue;
                g_update_list->append_node(self->unke0, -1);
                self->unk34++;
            }
            else
            {
                self->unk34 = 2;
            }

            for (s32 speaker2 = 0; speaker2 < 2; speaker2++)
            {
                if (*((u8*)&is_queued + speaker2) == 0)
                {
                    func_00100B40((void*)self->unkd0->unk54[speaker2]);
                    self->unkd0->unk54[speaker2] = 0;
                }
            }
        }

        break;
    case 1:
        for (s32 speaker3 = 0; speaker3 < self->unk4e; speaker3++)
        {
            if (self->unk204[speaker3] != 0)
            {
                s32 request = self->unk3f8[speaker3];

                if (get_file_read_state((Battle258B00Object2*)file_reader, request) == 0)
                {
                    s32 voice_buffer = self->unk204[speaker3];
                    s32 voice_file = take_file_read_data((Battle258A30Object3*)file_reader, request);
                    add_entry(self->unke0, voice_file, voice_buffer, self->unk1fc[speaker3]);
                    self->unk50++;
                    self->unk204[speaker3] = 0;
                }
            }
        }

        Battle1EC700Object9* camera = self->unkd0->unk78;

        if (self->unk4e <= self->unk50)
        {
            if (self->unk49_bits.bit6 == 0 || camera->unk209 != 0)
            {
                self->unke0->unk18 = 1;
                self->unk34++;
                return;
            }
        }

        break;
    default:
        self->unk49_bits.bit4 = 1;
        break;
    }
}

struct Battle1ECB40Object8Bits48
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 4;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ECB40Object8Bits49
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ECB40Object8
{
    u8 unk00[0x48];
    union
    {
    u8 unk48;
    Battle1ECB40Object8Bits48 unk48_bits;
    };
    union
    {
    u8 unk49;
    Battle1ECB40Object8Bits49 unk49_bits;
    };
    u8 unk4a[0xA];
    s16 unk54;
    u8 unk56[0x62];
    float unkb8;
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0xC];
    Battle1ECB40Object9* unkd0;
    Battle1ECB40Object10* unkd4;
};

struct Battle1ECB40Object10
{
    u8 unk00[0x798];
    Battle1ECB40Object* unk798;
};

struct Battle1ECB40Object
{
    u8 unk00[0xF9];
    u8 unkf9;
};

struct Battle1ECB40Object9
{
    u8 unk00[0x78];
    Battle1ECB40Object2* unk78;
};

struct Battle1ECB40Object2
{
    u8 unk00[0x1F4];
    float unk1f4;
    u8 unk1f8[0x10];
    s8 unk208;
};

struct Battle1ECB40Object3Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1ECB40Object3
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle1ECB40Object3Bits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
    u8 unk5c[0xC];
    BattleStatus* unk68;
};

/**
 * @brief Create an object's two draw packets.
 * @param packets Receives the packets.
 * @param quadwords Size of each packet.
 * @return False when one couldn't be allocated.
 */
static inline bool create_packets(LibPacketBuffer** packets, s32 quadwords)
{
    for (s32 i = 0; i < 2; i++, packets++)
    {
        *packets = new (0) LibPacketBuffer(quadwords);

        if (*packets == 0)
        {
            return false;
        }
    }

    FlushCache(0);
    return true;
}

/**
 * @brief Prepare the object for drawing.
 * @param object Object to prepare.
 * @return False when its packets couldn't be allocated.
 */
static inline bool start(BattleClass15BFF0* object)
{
    if (!create_packets(object->packets, 0x6C))
    {
        return false;
    }

    object->unkbe = 1;
    init_sprite_tag((GsGifTag*)object->sprite_tag);
    object->offset_x = 0;
    object->offset_y = -18.0f;
    object->unk104 = 0;
    return true;
}

/**
 * @brief Get the object that the effect plays on.
 * @param self Object that holds it.
 * @return The object.
 */
static inline Battle1ECB40Object* get_target(Battle1ECB40Object8* self)
{
    return self->unkd4->unk798;
}

/**
 * @brief Start the screen transition into the battle once the first actors are ready, choose the opening of the
 *        camera, and count the transition's time down. A versus battle also gets its start banner.
 * @param self Battle setup.
 */
void update_battle_transition(Battle1ECB40Object8* self)
{
    if (self->unk48_bits.bit6 != 0 && self->unk48_bits.bit0 == 0)
    {
        s32 warp_mode;
        BattleClass15BFF0* versus_banner;
        s32 extra_members;
        Battle1ECB40Object* screen_warp = get_target(self);
        extra_members = self->unk54 - 1;
        s32 random_choice = 0;
        float duration;
        float rate;

        if (screen_warp->unkf9 == 0)
        {
            if ((u16)resident_next_random_word() > 0x8000)
            {
                random_choice = 1;
            }

            warp_mode = D_1B606C[random_choice];

            if (random_choice == 0)
            {
                duration = 12.0f + 2.0f * extra_members;
                rate = 16.0f + 2.0f * extra_members;
            }
            else
            {
                duration = 10.0f + 1.5f * extra_members;
                rate = 16.0f + 1.5f * extra_members;
            }
        }
        else
        {
            warp_mode = 0;
            duration = 12.0f + 3.0f * extra_members;
            rate = 16.0f + 3.0f * extra_members;
        }

        Battle1ECB40Object2* camera = self->unkd0->unk78;
        float camera_rate = self->unkc0 / 35000 + 20;
        camera_rate *= 0.01f;
        camera_rate += 0.045f * self->unkbc;

        if (camera_rate < 0.38f)
        {
            camera_rate = 0.38f;
        }

        if (camera_rate > 0.8f)
        {
            camera_rate = 0.8f;
        }

        camera->unk1f4 = camera_rate;
        s32 opening_kind;

        if (((Battle1ECB40Object3*)g_battle)->unk2c_bits.bit7 == 0)
        {
            switch (((Battle1ECB40Object3*)g_battle)->unk68->encounter_kind)
            {
            case 1:
                opening_kind = 1;
                break;
            case 3:
                opening_kind = 2;
                break;
            case 2:
                opening_kind = 3;
                break;
            default:
                if (self->unk49_bits.bit6 != 0)
                {
                    opening_kind = 4;
                }
                else
                {
                    opening_kind = 0;
                }

                break;
            }
        }
        else
        {
            opening_kind = 5;
            self->unk49_bits.bit7 = 1;
        }

        camera->unk208 = opening_kind;

        if (((Battle1ECB40Object3*)g_battle)->unk2c_bits.bit7 != 0)
        {
            versus_banner = new (0) BattleClass15BFF0;

            if (versus_banner != 0 && start(versus_banner))
            {
                ((LibRenderer*)g_renderer)->append_node(versus_banner, -1);
            }
        }

        func_003F1160(screen_warp, warp_mode, duration, rate);

        if (duration > rate)
        {
            self->unkb8 = duration;
        }
        else
        {
            self->unkb8 = rate;
        }

        self->unkb8 -= 3.0f;
        ((Battle1ECB40Object3*)g_battle)->unk68->phase = 1;
        func_00112400(D_1B65F8, 0x1B3, 0, 0, 0x7F, 0x40, 0);
        self->unk48_bits.bit0 = 1;
    }

    if (self->unk48_bits.bit0 != 0 && self->unk48_bits.bit1 == 0 && !(((Battle1ECB40Object3*)g_battle)->unk68->pause_flags & 8))
    {
        self->unkb8 -= ((Battle1ECB40Object3*)g_battle)->unk58;

        if (self->unkb8 <= 0.0f)
        {
            self->unk48_bits.bit1 = 1;
        }
    }
}

struct Battle1ED0E0Object2
{
    u8 unk00[0x46];
    u8 unk46;
    u8 unk47[0x91];
    Battle1ED0E0Object3* unkd8;
    u8 unkdc[0x190];
    s32 unk26c;
    u8 unk270[0x28];
    u8 unk298;
};

struct Battle1ED0E0Object3
{
    u8 unk00[0x790];
    Battle1ED0E0Object4* unk790;
};

struct Battle1ED0E0Object4
{
    u8 unk00[0x66F];
    u8 unk66f;
};

/**
 * @brief Upload the battle's own sound file, if it has one, and free its buffer when the upload is done.
 * @param self Battle setup.
 */
void load_battle_sound_bank(Battle1ED0E0Object2* self)
{
    switch (self->unk46)
    {
    case 0:
        if (((LibBattleSetup*)self->unkd8)->get_file_key(0x18) != -1)
        {
            if (self->unk298 == 4 && resident_sound_upload_file(g_sound, (void*)(((LibBattleSetup*)self->unkd8)->get_file_buffer(0x18)), 7, 0) != 0)
            {
                self->unk46++;
                goto block_15;
            }
        }
        else
        {
            self->unk46 = 2;
        block_15:;
        }

        break;
    case 1:
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 0)
        {
            if (!!((LibBattleSetup*)self->unkd8)->file_buffer_owned(0x18))
            {
                void* file_allocation = (void*)self->unk26c;

                if (file_allocation != 0)
                {
                    operator delete(file_allocation);
                    self->unk26c = 0;
                    ((LibBattleSetup*)self->unkd8)->set_file_buffer(0x18, 0, ((LibBattleSetup*)self->unkd8)->file_buffer_owned(0x18));
                }
            }

            g_battle->unk2f = self->unkd8->unk790->unk66f;
            self->unk46++;
            goto block_15;
        }

        break;
    }
}

struct Battle1ED230Object3Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1ED230Object3
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x21];
    union
    {
    u8 unk49;
    Battle1ED230Object3Bits49 unk49_bits;
    };
    u8 unk4a[0x8E];
    LibBattleSetup* unkd8;
    u8 unkdc[0x194];
    void* unk270;
};

/**
 * @brief Read how far the music has got.
 * @param sound Sound system.
 * @param disabled Whether music is disabled.
 * @return Music position, zero before it starts, or one when music is disabled.
 */
static inline s32 music_position(ResidentSound* sound, u8 disabled)
{
    if (disabled)
    {
        return 1;
    }

    return sound->current_music >= 0 ? sound->music_progress : 0;
}

/**
 * @brief Read the sound system's byte at offset 0x452.
 * @param sound Sound system.
 * @param disabled Whether music is disabled.
 * @return The byte, or zero when music is disabled.
 */
static inline u8 music_waiting(ResidentSound* sound, u8 disabled)
{
    if (disabled)
    {
        return 0;
    }

    return sound->unk452;
}

/**
 * @brief Stop the current music, play the battle's own and free its file buffer once it has started.
 * @param self Battle setup.
 */
void start_battle_music(Battle1ED230Object3* self)
{
    switch (self->unk24)
    {
    case 0:
        if (resident_sound_is_music_playing(g_sound, -1) != 0)
        {
            self->unk24++;
        }
        else
        {
            self->unk24 += 2;
            goto play;
        }

        break;
    case 1:
        if (resident_sound_stop_music(g_sound, 0, -1) != 0)
        {
            self->unk24++;
        }

        break;
    case 2:
    play:
        {
            BattleStatus* status = g_battle->status;
            s32 music_buffer = (s32)(self->unkd8)->get_file_buffer(0x19);

            if (resident_sound_play_music(g_sound, status->music_id, 1, 0, music_buffer) != 0)
            {
                self->unk24++;
            }

            break;
        }
    case 3:
    {
        ResidentSound* sound = g_sound;
        u8 disabled = sound->music_disabled;

        if (music_position(sound, disabled) <= 0 || music_waiting(sound, disabled) != 0)
        {
            break;
        }

        func_00100B40(self->unk270);
        self->unk270 = 0;
        func_003F4BC0(self->unkd8, 0x19, 0, func_003F4AD0(self->unkd8, 0x19));
        self->unk49_bits.bit1 = 0;
        self->unk24++;
    }

    break;
    }
}

struct StateEntryF5E10
{
    u8 unk00[4];
    u8 unk04;
    u8 unk05[7];
};

struct StateF5E10
{
    u8 unk0000[0x3000];
    StateEntryF5E10 entries[4];
};

struct StateF5E60
{
    u8 unk0000[0x2F90];
    s32 unk2F90;
    s32 unk2F94;
    u8 unk2F98[0xC];
    s32 unk2FA4;
    u8 unk2FA8[0xC];
    s32 unk2FB4;
    u8 unk2FB8[0xC];
    s32 unk2FC4;
    s32 unk2FC8;
    u8 unk2FCC[8];
    s32 unk2FD4;
};

struct Battle1ED3E0Object12Bits48
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ED3E0Object12Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ED3E0Object12Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle1ED3E0Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x14];
    s32 unk18;
    u8 unk1c[0x8];
    s32 unk24;
    u8 unk28[0xC];
    s32 unk34;
    u8 unk38[0xE];
    u8 unk46;
    u8 unk47;
    union
    {
    u8 unk48;
    Battle1ED3E0Object12Bits48 unk48_bits;
    };
    union
    {
    u8 unk49;
    Battle1ED3E0Object12Bits49 unk49_bits;
    };
    union
    {
    u8 unk4a;
    Battle1ED3E0Object12Bits4a unk4a_bits;
    };
    u8 unk4b[0x7];
    s16 unk52;
    s16 unk54;
    s16 unk56;
    u8 unk58[0x34];
    float unk8c;
    u8 unk90[0x34];
    s32 unkc4;
    u8 unkc8[0x4];
    void* unkcc;
    Battle1ED3E0Object5* unkd0;
    Battle1ED3E0Object13* unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    u8 unke0[0x4];
    void* unke4;
};

struct Battle1ED3E0Object5
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x48];
    s32 unk64;
    u8 unk68[0x8];
    Battle1ED3E0Object9* unk70;
    u8 unk74[0x4];
    Battle1ED3E0Object6* unk78;
    u8 unk7c[0x4];
    s32 unk80;
    void* unk84[2];
    s32 unk8c;
    u8 unk90[0xC];
    s32 unk9c;
    u8 unka0[0x20];
    s32 unkc0;
    u8 unkc4[0x24];
    s32 unke8;
};

struct Battle1ED3E0Object13
{
    u8 unk00[0x798];
    Battle1ED3E0Object2* unk798;
};

struct Battle1ED3E0Object2
{
    u8 unk00[0xA4];
    Battle1ED3E0Object3* unka4;
    u8 unka8[0x40];
    float unke8;
};

struct Battle1ED3E0Object3
{
    u8 unk00[0x2B8];
    float unk2b8;
};

struct Battle1ED3E0Object9
{
    u8 unk00[0x78];
    Battle1ED3E0Object4* unk78[1];
};

struct Battle1ED3E0Object4Bits540
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1ED3E0Object4Bits544
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1ED3E0Object4
{
    u8 unk00[0x540];
    union
    {
    u8 unk540;
    Battle1ED3E0Object4Bits540 unk540_bits;
    };
    u8 unk541[0x3];
    union
    {
    u8 unk544;
    Battle1ED3E0Object4Bits544 unk544_bits;
    };
    u8 unk545[0x63F];
    LibCharacterRecord* unkb84;
};

struct Battle1ED3E0Object6
{
    u8 unk00[0x1D4];
    float unk1d4;
    u8 unk1d8[0x31];
    u8 unk209;
};

/**
 * @brief Set an object's volume and that of its voice.
 * @param target Object.
 * @param volume New volume.
 */
static inline void set_volume(Battle1ED3E0Object2* target, float volume)
{
    target->unke8 = volume;

    Battle1ED3E0Object3* voice = target->unka4;

    if (voice != 0)
    {
        voice->unk2b8 = volume;
    }
}

/**
 * @brief Keep a distance within two limits.
 * @param value Distance.
 * @param low Smallest result.
 * @param high Largest result.
 * @return The limited distance.
 */
static inline float clamp_distance(float value, float low, float high)
{
    if (value < low)
    {
        value = low;
    }
    else if (value > high)
    {
        value = high;
    }

    return value;
}

/**
 * @brief Store a character's fury, limited to the maximum.
 * @param record Character record.
 * @param fury Fury.
 */
static inline void store_fury(LibCharacterRecord* record, float fury)
{
    fury = clamp_fury(fury);
    float limit = character_max_fury(record);

    if (!(fury <= limit))
    {
        fury = limit;
    }

    record->scaled_fury = 16.0f * fury;
}

/**
 * @brief Run the battle's setup for one frame: load files, create the track pools, the stage and the actors, play
 *        the transition, music and voices, then create the HUD. When all is ready the battle kernel starts and the
 *        setup deletes itself.
 * @param self Battle setup.
 */
void update_battle_setup(Battle1ED3E0Object12* self)
{
    if (self->unk48_bits.bit4 == 0 && self->unk18 >= 2 && self->unk49_bits.bit1 == 0)
    {
        queue_battle_files((Battle1EB870Object2*)self);
    }

    if (self->unk48_bits.bit3 == 0 && self->unk18 >= 2)
    {
        update_file_loading((Battle1EAFE0Object8*)self);
    }

    switch (self->unk18)
    {
    case 0:
        probe_block(0x6000);
        read_battle_settings((Battle1EBBB0Object19*)self);
        create_stage_and_party((Battle1E8DE0Object8*)self);
        self->unk18++;
        break;

    case 1:
    {
        probe_block(0x6000);
        s32 pool_index = 0;

        do
        {
            s32 is_created;

            switch (pool_index)
            {
            case 0:
                is_created = (u8)field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 0x73A);
                break;

            case 1:
                is_created = (u8)init_float_quaternion_track_pool(g_float_quaternion_track_pool, 0x582);
                break;

            case 2:
                is_created = (u8)init_quaternion_curve_track_pool(g_quaternion_curve_track_pool, 890);
                break;

            case 3:
                is_created = (u8)field_packed_track_pool_init(g_quaternion_track_pool, 620);
                break;

            case 4:
                is_created = (u8)field_hermite_track_pool_init(g_float_curve_track_pool, 570);
                break;

            case 5:
                is_created = (u8)field_vector_track_pool_init(g_vector_track_pool, 490);
                break;

            case 6:
                is_created = (u8)init_slerp_quaternion_track_pool(g_slerp_quaternion_track_pool, 0x285);
                break;

            default:
                is_created = (u8)field_scalar_track_pool_init(g_float_track_pool, 480);
                break;
            }

            if (is_created == 0)
            {
                release_packet_heap_file((Battle1E1320Object2*)self);
            }
            else
            {
                pool_index++;
            }
        } while (pool_index < 8);

        self->unk18++;
        break;
    }

    case 2:
        load_common_file((Battle1EA1A0Object6*)self);
        break;

    case 3:
        set_up_stage((Battle1E9F30Object5*)self);
        break;

    case 4:
        set_up_next_enemy((Battle1E96B0Object8*)self);
        break;

    case 5:
        set_up_next_party_member((Battle1E9510Object5*)self);
        break;

    case 6:
    {
        Battle1ED3E0Object9* characters = self->unkd0->unk70;
        s32 ready_count = 0;

        for (s32 index = 0; index < 0xB; index++)
        {
            Battle1ED3E0Object4* actor = characters->unk78[index];

            if (actor != 0 && actor->unk540_bits.bit3 != 0)
            {
                ready_count++;
            }
        }

        if (ready_count >= self->unk54 + self->unk52)
        {
            self->unk18++;
        }

        break;
    }

    case 7:
    {
        Battle1ED3E0Object6* intro_camera = self->unkd0->unk78;

        if (self->unk24 >= 4 && self->unk34 >= 2 && self->unk48_bits.bit1 != 0 && intro_camera->unk209 != 0 && func_0011F9D0(self->unkdc) == 0 &&
            self->unk46 >= 2 && self->unk4a_bits.bit1 != 0 && self->unk49_bits.bit3 != 0)
        {
            g_battle->status->phase = 3;
            Battle1ED3E0Object5* app = self->unkd0;
            Battle1ED3E0Object6* camera = app->unk78;
            follow_actor_with_camera((Battle249640Object*)camera, (BattleActor*)app->unk70->unk78[g_battle->status->controlled_member]);
            camera->unk1d4 = clamp_distance(500.0f + 1.8f * self->unk8c, 1000.0f, 2200.0f);
            probe_block(0x6000);
            BattleClass15C5A0* radar = new (0) BattleClass15C5A0;

            self->unkd0->unk80 = (s32)radar;
            ((LibRenderer*)g_renderer)->append_node((void*)self->unkd0->unk80, -1);
            BattleState* battle = g_battle;
            s32 panel_count = 1;
            s32 first_player;

            if (battle->unk2c_bits.is_versus == 0)
            {
                first_player = -1;
            }
            else
            {
                first_player = 0;
                panel_count = battle->unk2d_bits.player_count;
            }

            for (s32 index = 0; index < panel_count; index++)
            {
                BattleClass15C630* distance_panel = new (0) BattleClass15C630(first_player + index);

                self->unkd0->unk84[index] = distance_panel;
                ((LibRenderer*)g_renderer)->append_node(self->unkd0->unk84[index], -1);
            }

            BattleCooldownIcons* cooldown_icons = new (0) BattleCooldownIcons;

            self->unkd0->unk9c = (s32)cooldown_icons;
            ((LibRenderer*)g_renderer)->append_node((void*)self->unkd0->unk9c, -1);
            g_update_list->append_node((void*)self->unkd0->unk8c, -1);
            void* hit_marks = (void*)func_00100AC0(0x10, 0);

            if (hit_marks != 0)
            {
                hit_marks = (void*)(s32)func_003A6210((Battle3A6210Object10*)hit_marks);
            }

            self->unkd0->unke8 = (s32)hit_marks;
            void* tail_lines = (void*)func_00100AC0(0x10, 0);

            if (tail_lines != 0)
            {
                tail_lines = (void*)(s32)func_003BD940((Battle3BD940Object*)tail_lines);
            }

            self->unkd0->unkc0 = (s32)tail_lines;

            if (self->unk49_bits.bit5 != 0)
            {
                while (1)
                {
                }
            }

            func_00121FE0(0);
            self->unk18++;
        }

        break;
    }

    default:
    {
        g_update_list->insert_node_after((void*)(s32)g_update_list, (void*)self->unkd0->unk18, -1);

        if (g_battle->status->encounter_kind == 2 && self->unk49_bits.bit2 != 0)
        {
            void* banner_storage = (void*)func_00100AC0(0x120, 0);

            if (banner_storage != 0)
            {
                banner_storage = func_00243BA0((Battle243BA0Object*)banner_storage);
            }

            void* banner = banner_storage;

            if (banner != 0 && init_encounter_banner((Battle2439A0Object2*)banner) != 0)
            {
                ((LibRenderer*)g_renderer)->append_node(banner, -1);
            }

            g_battle->app->unk1e4_bits.has_advantage_banner = 1;
        }

        if (g_battle->status->encounter_kind == 2)
        {
            Battle1ED3E0Object9* characters = self->unkd0->unk70;

            for (s32 index = 0; index < 0xB; index++)
            {
                Battle1ED3E0Object4* actor = characters->unk78[index];

                if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 1)
                {
                    actor->unk544_bits.bit7 = 0;
                }
            }
        }

        Battle1ED3E0Object9* characters2 = self->unkd0->unk70;

        for (s32 index = 0; index < 0xB; index++)
        {
            Battle1ED3E0Object4* actor = characters2->unk78[index];

            if (actor != 0)
            {
                if (battle_get_side((BattleActor*)actor, 0) == 0)
                {
                    if (g_battle->status->encounter_kind != 0)
                    {
                        store_fury(actor->unkb84, 0.0f);
                        delay_fury_recovery((ObjAAAA0*)actor, 60.0f);
                    }
                }
                else
                {
                    LibCharacterRecord* enemy_record = actor->unkb84;

                    if (g_battle->status->party_effects & 0x200)
                    {
                        store_fury(enemy_record, character_fury(enemy_record) - 5.0f);
                        delay_fury_recovery((ObjAAAA0*)actor, 15.0f);
                    }

                    if (g_battle->status->party_effects & 0x400)
                    {
                        store_fury(enemy_record, character_fury(enemy_record) - 10.0f);
                        delay_fury_recovery((ObjAAAA0*)actor, 15.0f);
                    }
                }
            }
        }

        BattleState* battle = g_battle;
        BattleStatus* status = battle->status;
        BattleTrophies* trophies = (BattleTrophies*)(s32)status->trophies;

        if (trophies != 0)
        {
            start_battle_trophies(trophies, status->battle_id, status->unk12, func_003F5CC0(battle->bonus_values));
        }

        func_00100B40(self->unkcc);
        func_00100B40(self->unke4);
        func_004D65C0(self);
        self->func_slot10();
        return;
    }
    }

    if (g_battle->unk2c_bits.is_versus != 0 && self->unk48_bits.bit6 == 0 && self->unk18 >= 5 && self->unk56 > 0 && self->unk4a_bits.bit1 != 0)
    {
        self->unk48_bits.bit6 = 1;
    }

    if (self->unk49_bits.bit1 != 0)
    {
        start_battle_music((Battle1ED230Object3*)self);
    }

    update_battle_transition((Battle1ECB40Object8*)self);

    if (g_battle->unk2c_bits.is_versus != 0 && self->unk49_bits.bit7 != 0)
    {
        update_versus_camera((Battle1E1180Object4*)self);
    }

    if (self->unk18 >= 2)
    {
        load_battle_sound_bank((Battle1ED0E0Object2*)self);
        load_start_voices((Battle1EC700Object4*)self);

        if (g_battle->unk2c_bits.is_versus != 0 && self->unk4a & 1)
        {
            load_announcer_voice((Battle1E0EF0Object2*)self);
        }
    }

    void* file_reader = (void*)self->unkd0->unk64;

    switch (self->unk47)
    {
    case 0:
        break;

    case 1:
        if (self->unk49_bits.bit4 != 0)
        {
            s32 tutorial_buffer = allocate_high_block((Battle1DF2F0Object*)self->unkd0, func_0011C8C0(D_1B65E4, 0x11E0), 0x80);

            if (tutorial_buffer != 0)
            {
                self->unkc4 = queue_file_read((Battle2584D0Object3*)file_reader, 0x11E0, tutorial_buffer, 0, 0, 0, 0, 1, 1);
                self->unk47++;
            }
        }

        break;

    case 2:
        if (get_file_read_state((Battle258B00Object2*)file_reader, self->unkc4) == 0)
        {
            g_battle->tutorial_resource = take_file_read_data((Battle258A30Object3*)file_reader, self->unkc4);
            self->unk47++;
            self->unk49_bits.bit3 = 1;
        }

        break;
    }

    if (self->unk48_bits.bit1 == 0)
    {
        if (self->unk18 >= 2 && g_battle->status->pause_flags & 8)
        {
            set_volume(self->unkd4->unk798, 0.0f);
            return;
        }
        else
        {
            set_volume(self->unkd4->unk798, g_battle->frame_ticks);
        }
    }
}

struct Battle1EE070Object8Bits48
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EE070Object8Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EE070Object8Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1EE070Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s8 unk44;
    s8 unk45;
    s8 unk46;
    s8 unk47;
    union
    {
    u8 unk48;
    Battle1EE070Object8Bits48 unk48_bits;
    };
    union
    {
    u8 unk49;
    Battle1EE070Object8Bits49 unk49_bits;
    };
    union
    {
    u8 unk4a;
    Battle1EE070Object8Bits4a unk4a_bits;
    };
    u8 unk4b[0x1];
    s16 unk4c;
    s16 unk4e;
    s16 unk50;
    s16 unk52;
    u8 unk54[0x2];
    s16 unk56;
    s16 unk58;
    u8 unk5a[0x6];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6a;
    u8 unk6c[0x10];
    s16 unk7c;
    s16 unk7e;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8a;
    s32 unk8c;
    s32 unk90;
    u8 unk94[0xC];
    s32 unka0;
    s32 unka4;
    u8 unka8[0x14];
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0x4];
    s32 unkc8;
    s32 unkcc;
    Battle1DF7C0Object* unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    s32 unke0;
    Battle1EE070Object7* unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    u8 unk10c[120];
    u8 unk184[120];
    s32 unk1fc;
    s32 unk200;
    s32 unk204;
    s32 unk208;
    u8 unk20c[0x68];
    s32 unk274;
    s32 unk278;
    s32 unk27c;
    u8 unk280[256];
    u8 unk380[336];
    s32 unk4d0;
    s32 unk4d4;
    u8 unk4d8[0x4];
    s32 unk4dc;
};

struct Battle1EE070Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle1EE070Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle1EE070Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle1EE070Object4
{
    s8 unk00;
    s8 unk01;
    s8 unk02;
    s8 unk03;
    s8 unk04;
    s8 unk05;
};

struct Battle1EE070Object5
{
    u8 unk00[0x8A4];
    s32 unk8a4;
};

struct Battle1EE070Object6
{
    s32 unk00;
    u8 unk04[0x208];
};

struct Battle1EE070Object7
{
    s32 unk00;

    Battle1EE070Object7()
    {
    unk00 = (s32)D_15BC80;
    }

    ~Battle1EE070Object7();
};

/**
 * @brief Construct the battle setup: clear its steps, take over the files that the field has already loaded and
 *        count what is left to read.
 * @param self Storage.
 * @param app Battle app.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_battle_setup(Battle1EE070Object8* self, Battle1DF7C0Object* app)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BEB0;
    self->unkd0 = app;
    self->unkbc = 0;
    self->unkc0 = 0;
    self->unk14 = 0;
    self->unk24 = 0;
    self->unk34 = 0;
    Battle1EE070Object* retry_counts = (Battle1EE070Object*)self->unk380;
    self->unk18 = 0;
    s32 index = 0;
    self->unk28 = 0;
    self->unk38 = 0;
    self->unk1c = 0;
    self->unk2c = 0;
    self->unk3c = 0;
    self->unk20 = 0;
    self->unk30 = 0;
    self->unk40 = 0;
    self->unk48_bits.bit0 = 0;
    self->unk48_bits.bit1 = 0;
    self->unk48_bits.bit2 = 0;
    self->unk48_bits.bit3 = 0;
    self->unk48_bits.bit4 = 0;
    self->unk48_bits.bit5 = 0;
    self->unk48_bits.bit6 = 0;
    self->unk48_bits.bit7 = 0;
    self->unk49_bits.bit0 = 0;
    self->unk49_bits.bit2 = 0;
    self->unk49_bits.bit3 = 0;
    self->unk49_bits.bit4 = 0;
    self->unk49_bits.bit6 = 0;
    self->unk49_bits.bit5 = 0;
    self->unk49_bits.bit7 = 0;
    self->unk4a_bits.bit0 = 0;
    self->unk4a_bits.bit1 = 0;
    self->unk4c = 0;
    self->unk4e = 0;
    self->unk50 = 0;
    self->unk204 = 0;
    self->unk1fc = 0;
    self->unk208 = 0;
    self->unk200 = 0;

    do
    {
        retry_counts->unk00 = 0;
        retry_counts->unk04 = 0;
        index += 6;
        retry_counts->unk08 = 0;
        retry_counts->unk0c = 0;
        retry_counts->unk10 = 0;
        retry_counts->unk14 = 0;
        retry_counts++;
    } while (index < 30);

    Battle1EE070Object2* files = (Battle1EE070Object2*)self->unk10c;
    Battle1EE070Object3* allocations = (Battle1EE070Object3*)self->unk184;
    Battle1EE070Object4* file_states = (Battle1EE070Object4*)self->unk280;
    s32 index2 = 0;

    do
    {
        allocations->unk00 = 0;
        files->unk00 = 0;
        index2 += 6;
        file_states->unk00 = 0;
        allocations->unk04 = 0;
        files->unk04 = 0;
        file_states->unk01 = 0;
        allocations->unk08 = 0;
        files->unk08 = 0;
        file_states->unk02 = 0;
        allocations->unk0c = 0;
        files->unk0c = 0;
        file_states->unk03 = 0;
        allocations->unk10 = 0;
        files->unk10 = 0;
        file_states->unk04 = 0;
        allocations->unk14 = 0;
        files->unk14 = 0;
        allocations++;
        file_states->unk05 = 0;
        files++;
        file_states++;
    } while (index2 < 30);

    self->unk60 = 0;
    self->unk62 = 0;
    self->unk64 = 0;
    self->unkec = 0;
    self->unkf0 = 0;
    self->unkf4 = 0;
    self->unkf8 = 0;
    self->unkfc = 0;
    self->unk100 = 0;
    self->unk104 = 0;
    self->unk108 = 0;
    self->unk84 = 0;
    self->unk7c = 0;
    self->unk86 = 0;
    self->unk7e = 0;
    self->unk88 = 0;
    self->unk80 = 0;
    self->unk8a = 0;
    self->unk82 = 0;
    self->unk52 = 0;
    self->unk44 = 0;
    self->unk45 = 0;
    self->unk46 = 0;
    self->unk47 = 0;
    self->unk56 = 0;
    self->unk58 = 0;
    self->unk8c = 0;
    self->unkd4 = resident_find_entry((resident_get_entry_table(resident_get_system())), 6);
    void* battle_setup = (void*)(self->unkd4 + 4);
    self->unkd8 = (s32)battle_setup;
    Battle1EE070Object5* field_resources = (Battle1EE070Object5*)resident_find_entry((resident_get_entry_table(resident_get_system())), 5);
    app->unkbc = field_resources->unk8a4;
    self->unkdc = field_resources->unk8a4;
    D_1B6524 = self->unkdc;

    for (s32 file_index = 0; file_index < 0x1A; file_index++)
    {
        s32 file_buffer = ((LibBattleSetup*)battle_setup)->get_file_buffer(file_index);
        Battle1EE070Object6* file_allocation = (Battle1EE070Object6*)(file_index * 4);
        file_allocation = (Battle1EE070Object6*)((s32)self + (s32)file_allocation);
        file_allocation++;
        file_allocation->unk00 = file_buffer;
        ((LibBattleSetup*)battle_setup)
            ->set_file_buffer(file_index, (file_buffer + 0x7F) & ~0x7F, ((LibBattleSetup*)battle_setup)->file_buffer_owned(file_index));
    }

    for (s32 file_index2 = 0; file_index2 < 0x1A; file_index2++)
    {
        s32 file_key = ((LibBattleSetup*)battle_setup)->get_file_key(file_index2);

        if (file_key != -1 && ((LibBattleSetup*)battle_setup)->get_file_buffer(file_index2) == 0 && file_index2 != 0x19)
        {
            self->unkc0 += resident_get_resource_size(g_resource_archive, file_key);
            self->unkbc++;
        }
    }

    if (((LibBattleSetup*)battle_setup)->get_file_buffer(0x19) != 0)
    {
        self->unk49_bits.bit1 = 0;
    }
    else
    {
        self->unk49_bits.bit1 = 1;
    }

    self->unk274 = 0;
    self->unk66 = 0;
    self->unk278 = 0;
    self->unk68 = 0;
    self->unk27c = 0;
    self->unk6a = 0;
    self->unkc8 = 0;
    self->unk90 = 0;
    self->unke0 = 0;
    self->unke8 = 0;
    self->unkcc = 0;
    self->unka4 = 0;
    self->unka0 = 0;
    probe_block(0x6000);
    Battle1EE070Object7* member_hook = new (0) Battle1EE070Object7;

    self->unke4 = member_hook;
    self->unk4d0 = 0;
    self->unk4d4 = 0;
    self->unk4dc = 0;
    return self;
}

struct Battle1EE5A0Save
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

struct Battle1EE5A0Actor
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Store the base HP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base HP, limited first.
 */
static inline void set_base_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_base_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the maximum HP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum HP, limited first.
 */
static inline void set_max_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_max_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));

    if (value < static_cast<s32>(lib_character_get_hp(record)))
    {
        lib_character_set_hp(record, value);
    }
}

/**
 * @brief Store the current HP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current HP, limited first.
 */
static inline void set_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value > decoded_max_hp(record))
    {
        value = decoded_max_hp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the base MP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base MP, limited first.
 */
static inline void set_base_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E4CC0(record, value);
    record->encoded_base_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the maximum MP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum MP, limited first.
 */
static inline void set_max_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E4CC0(record, value);
    record->encoded_max_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));

    if (value < static_cast<s32>(lib_character_get_mp(record)))
    {
        lib_character_set_mp(record, value);
    }
}

/**
 * @brief Store the current MP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current MP, limited first.
 */
static inline void set_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E4CC0(record, value);

    if (value > decoded_max_mp(record))
    {
        value = decoded_max_mp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the base attack, when the checksum holds.
 * @param record Record to change.
 * @param value Base attack, limited first.
 */
static inline void set_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the effective attack and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective attack, limited first.
 */
static inline void set_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);

        if (value < lib_character_get_attack(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the current attack, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current attack, limited first.
 */
static inline void set_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);

        if (value > static_cast<s32>(record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the base defense, when the checksum holds.
 * @param record Record to change.
 * @param value Base defense, limited first.
 */
static inline void set_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = limit_by_type_above(record, value, 9999, 9999, 99999, 99999);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the effective defense and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective defense, limited first.
 */
static inline void set_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);

        if (value < lib_character_get_defense(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the current defense, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current defense, limited first.
 */
static inline void set_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > static_cast<s32>(record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the base HIT, when the checksum holds.
 * @param record Record to change.
 * @param value Base HIT, limited first.
 */
static inline void set_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective HIT and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective HIT, limited first.
 */
static inline void set_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < lib_character_get_hit(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the current HIT, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current HIT, limited first.
 */
static inline void set_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the base agility, when the checksum holds.
 * @param record Record to change.
 * @param value Base agility, limited first.
 */
static inline void set_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the effective agility and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective agility, limited first.
 */
static inline void set_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = func_001E3BE0(record, value);
        record->encoded_effective_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the current agility, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current agility, limited first.
 */
static inline void set_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the base intelligence, when the checksum holds.
 * @param record Record to change.
 * @param value Base intelligence, limited first.
 */
static inline void set_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective intelligence and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective intelligence, limited first.
 */
static inline void set_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < record->lib_character_get_intelligence())
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the current intelligence, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current intelligence, limited first.
 */
static inline void set_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Read the difficulty from the game's option block, after validating its checksum.
 * @param options Option block.
 * @return Difficulty, or zero for a failed checksum.
 */
static inline u8 read_difficulty(const Battle1EE5A0Save* options)
{
    if (options->unka4 != (func_00457470(options->unka6, options->unk26, (const u8*)&options->unka4 - options->unk26) & 0xFFFF))
    {
        return 0;
    }

    return options->unk28;
}

/**
 * @brief Change an enemy's battle values for the difficulty of the game. Difficulty 1 leaves them as they are. HP,
 *        MP, attack and defense are at least one afterwards.
 * @param self Battle setup; unused.
 * @param enemy Enemy.
 */
void scale_enemy_for_difficulty(void* self, Battle1EE5A0Actor* enemy)
{
    LibCharacterRecord* record = enemy->unkb84;
    s32 stat;

    switch (read_difficulty((Battle1EE5A0Save*)g_battle->settings))
    {
    case 0:
    {
        stat = character_max_hp(record) * 7 / 10;
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        stat = character_max_mp(record) * 7 / 10;
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        stat = character_effective_attack(record) * 75 / 100;
        set_base_attack(record, stat);
        set_effective_attack(record, stat);
        set_attack(record, stat);

        stat = character_effective_defense(record) * 8 / 10;
        set_base_defense(record, stat);
        set_effective_defense(record, stat);
        set_defense(record, stat);

        stat = character_effective_agility(record) * 8 / 10;
        set_base_agility(record, stat);
        set_effective_agility(record, stat);
        set_agility(record, stat);

        stat = character_effective_intelligence(record) * 8 / 10;
        set_base_intelligence(record, stat);
        set_effective_intelligence(record, stat);
        set_intelligence(record, stat);
        break;
    }

    case 1:
        return;

    case 2:
    {
        stat = character_max_hp(record) * 15 / 10;
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        stat = character_max_mp(record) * 15 / 10;
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        stat = character_effective_attack(record) * 14 / 10;
        set_base_attack(record, stat);
        set_effective_attack(record, stat);
        set_attack(record, stat);

        stat = character_effective_defense(record) * 14 / 10;
        set_base_defense(record, stat);
        set_effective_defense(record, stat);
        set_defense(record, stat);

        stat = character_effective_hit(record) + 80;
        set_base_hit(record, stat);
        set_effective_hit(record, stat);
        set_hit(record, stat);

        stat = character_effective_agility(record) + 90;
        set_base_agility(record, stat);
        set_effective_agility(record, stat);
        set_agility(record, stat);

        stat = character_effective_intelligence(record) * 13 / 10;
        set_base_intelligence(record, stat);
        set_effective_intelligence(record, stat);
        set_intelligence(record, stat);
        break;
    }

    case 3:
    {
        float rate = 1.8f + 2.5f * (character_max_hp(record) / 5000000.0f);
        rate = ee_min_tied(rate, 3.0f);
        stat = (s32)(rate * character_max_hp(record));
        set_base_hp(record, stat);
        set_max_hp(record, stat);
        set_hp(record, stat);

        rate = 1.8f + 2.5f * (character_max_mp(record) / 500000.0f);
        rate = ee_min_tied(rate, 3.0f);
        stat = (s32)(rate * character_max_mp(record));
        set_base_mp(record, stat);
        set_max_mp(record, stat);
        set_mp(record, stat);

        rate = 1.8f + 2.0f * (character_effective_attack(record) / 3200.0f);
        rate = ee_min_tied(rate, 2.5f);
        stat = (s32)(rate * character_effective_attack(record));
        set_base_attack(record, stat);
        set_effective_attack(record, stat);
        set_attack(record, stat);

        stat = character_effective_defense(record) * 17 / 10;
        set_base_defense(record, stat);
        set_effective_defense(record, stat);
        set_defense(record, stat);

        stat = character_effective_hit(record) + 128;
        set_base_hit(record, stat);
        set_effective_hit(record, stat);
        set_hit(record, stat);

        stat = character_effective_agility(record) + 135 + (s32)(20.0f * rate);
        set_base_agility(record, stat);
        set_effective_agility(record, stat);
        set_agility(record, stat);

        stat = character_effective_intelligence(record) * 2;
        set_base_intelligence(record, stat);
        set_effective_intelligence(record, stat);
        set_intelligence(record, stat);
        break;
    }
    }

    if (character_hp(record) <= 0)
    {
        set_base_hp(record, 1);
        set_max_hp(record, 1);
        set_hp(record, 1);
    }

    if (character_mp(record) <= 0)
    {
        set_base_mp(record, 1);
        set_max_mp(record, 1);
        set_mp(record, 1);
    }

    if (character_attack(record) <= 0)
    {
        set_base_attack(record, 1);
        set_effective_attack(record, 1);
        set_attack(record, 1);
    }

    if (character_defense(record) <= 0)
    {
        set_base_defense(record, 1);
        set_effective_defense(record, 1);
        set_defense(record, 1);
    }
}

struct Battle1F2470Object3
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle1F2470Object
{
    u8 unk00[0xC];
    Battle1F2470Object3 unk0c[1];
};

/**
 * @brief Get the first word that belongs to an entry in the table of a file of indexed data.
 * @param data Indexed data.
 * @param index Entry.
 * @return The word, or -1 when there is no such entry.
 */
s32 get_indexed_entry_header(BattleIndexedData* data, s32 index)
{
    Battle1F2470Object* block = (Battle1F2470Object*)data->block;

    if (block == 0)
    {
        return -1;
    }

    if (index < 0 || index >= data->count)
    {
        return -1;
    }

    return block->unk0c[index].unk00;
}

/**
 * @brief Get an entry's address from a file of indexed data.
 * @param self Indexed data.
 * @param index Entry.
 * @return The entry, or zero when there is none.
 */
s32 battle_get_indexed_entry(BattleIndexedData* self, s32 index)
{
    BattleIndexedDataBlock* block = self->block;

    if (block == 0)
    {
        return 0;
    }

    if (index < 0 || index >= self->count)
    {
        return 0;
    }

    s32 offset = block->entries[index].offset;

    if (offset == 0)
    {
        return 0;
    }

    return (s32)block + offset;
}

/**
 * @brief Point indexed data at a loaded block and remember the number of entries.
 * @param data Indexed data to fill.
 * @param block Loaded block.
 */
void set_indexed_data(CachedDescriptorF2520* data, BattleIndexedDataBlock* block)
{
    data->descriptor = block;
    data->unk04 = block->unk6;
}

/** @brief Search for the largest block the heap can give, and free every block it tries. */
void probe_largest_free_block()
{
    s32 heap_start = (s32)D_50CE00 + ((s32)D_10000 + 0x1000);
    s32 size = 0x2000000 - (heap_start + 0x1000);
    s32 step = size >> 1;

    while (step > 2)
    {
        s32 block = malloc_guess(size);

        if (block != 0)
        {
            free((void*)block);
            size += step;
        }
        else
        {
            size -= step;
            step >>= 1;
        }
    }
}

/**
 * @brief Allocate a block and free it again.
 * @param size Size in bytes.
 */
void probe_block(s32 size)
{
    s32 block = (s32)memalign(0x40, size);

    if (block != 0)
    {
        free((void*)block);
    }
}
