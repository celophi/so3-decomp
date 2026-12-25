#include "overlays/3454-00/magic/meteor_swarm.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct Battle249480Object2;
struct Battle249480Object3;
struct Battle3857B0Object6;
struct Battle386250Object7;
struct Battle3B41F0Object2;
struct Battle3B5AC0Object2;
struct Battle3B60D0Object2;
struct Battle3C9A30Object;
struct Battle3C9DF0Object;

extern u8 D_16C320[];
extern u8 D_16C340[];
extern u8 D_16C37C[];
extern u8 D_170260[];
extern u8 D_170280[];
extern u8 D_1702BC[];

struct Battle3857B0Object7Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle3857B0Object7
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    u8 unk28[0x28];
    s32 unk50;
    BattleActor* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
    u8 unkd6;
    Battle3857B0Object7Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

class Battle3857B0Object3
{
public:
    virtual void func_slot08(s32 value0);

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

    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3857B0Object6* unk184;
    u8 unk188[0x8];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x2];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    s32 unk2d0;
};

class Battle3857B0Object4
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

struct Battle3857B0Object6
{
    s32 unk00;
};

float func_004CE4C0(void* object0, void* object1);

struct Battle3857B0Object3Layout
{
    s32 unk00;
    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    LibVector4 unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3857B0Object6* unk184;
    u8 unk188[0x8];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x2];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    LibVector4 unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    s32 unk2d0;
};

struct Battle3857B0Object3LayoutInit : Battle3857B0Object3Layout
{
    Battle3857B0Object3LayoutInit()
    {
    construct_battle_model_object(this);
    }

    ~Battle3857B0Object3LayoutInit();
};

struct Battle3857B0Object3LayoutBase : Battle3857B0Object3LayoutInit
{
    Battle3857B0Object3LayoutBase()
    {
    func_003B60D0((Battle3B60D0Object2*)&unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    func_003C9DF0((Battle3C9DF0Object*)&unk220);
    unk00 = (s32)D_170260;
    unke8 = (s32)D_170280;
    unk2c0 = (s32)D_1702BC;
    }

    ~Battle3857B0Object3LayoutBase();
};

struct Battle3857B0Object3LayoutMade : Battle3857B0Object3LayoutBase
{
    Battle3857B0Object3LayoutMade()
    {
    unk00 = (s32)D_16C320;
    unke8 = (s32)D_16C340;
    unk2c0 = (s32)D_16C37C;
    }
};

static inline void set_running(Battle3857B0Object7* value, bool running)
{
    value->unkd6_bits.bit0 = running;
}

/**
 * @brief Run the spell Meteor Swarm: dim the field, let 12 to 20 meteors fall by the level of the spell, light the field up again and end.
 * @param self Spell script.
 */
void update_meteor_swarm_spell(Battle3857B0Object7* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0)
    {
        return;
    }

    switch (self->unk14)
    {
    case 0:
    {
        FieldVec4A direction;
        clear_vector((LibVector4*)&direction);
        direction.y = -1.0f;
        direction.w = 1.0f;
        create_magic_start_rings((BattleMagicScript*)self, (Battle386250Object7*)((s32)&direction), 3.0f);
        self->unk14 = 1;
        self->unk17 = self->unk54->get_chain_bonus();
        set_field_dimmed(g_battle->app->stage_holder->stage, 1);
        self->unk20 = 45.0f;
        s32 level = self->unk54->get_ability_mastery(0x11);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->unk16 = 0;
            self->unk24 = 484.0f;
            break;
        case 1:
        case 2:
        case 3:
            self->unk16 = 12;
            self->unk24 = 52.0f;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            self->unk16 = 16;
            self->unk24 = 36.0f;
            break;
        default:
            self->unk16 = 20;
            self->unk24 = 28.0f;
            break;
        }

        break;
    }
    case 1:
    {
        float timer = self->unk20 - D_1B6688;

        if (timer <= 0.0f)
        {
            if (status->phase <= 4)
            {
                Battle3857B0Object3* meteor = (Battle3857B0Object3*)new (0) Battle3857B0Object3LayoutMade;

                if (meteor != 0)
                {
                    meteor->unk174 = self->unk58;
                    meteor->unk178 = self->unk54;
                    ((Battle3857B0Object4*)&meteor->unkd0)->func_slot2C();
                    meteor->unk198 = 0;
                    meteor->unk19c = 0x11;
                    set_flight_homing((Battle3C9A30Object*)&meteor->unk220, 0, 0, 0.0f);
                    meteor->unk2b5 = 1;
                    FieldVec4A size;
                    size.x = 130.0f;
                    size.y = 0.5f;
                    size.z = 160.0f;
                    size.w = 0.0f;
                    meteor->unk220 = size;
                    FieldVec4A direction;
                    clear_vector((LibVector4*)&direction);
                    direction.y = 0.70710677f;
                    direction.z = -0.70710677f;
                    FieldVec4A rotation;
                    clear_vector((LibVector4*)&rotation);
                    func_004CEE30(&rotation, &direction, 0.0f);
                    func_004CE4C0(meteor->unk90, &rotation);
                    meteor->unkf0 = direction;
                    meteor->unk1e2 = 0;
                    vu0_load_vf2(&direction);
                    BattleStage* stage = g_battle->app->stage_holder->stage;
                    float left = stage->unk1b4;
                    float right = stage->unk1b8;
                    float top = stage->unk1bc;
                    float bottom = stage->unk1c0;
                    float width = 0.5f * (right - left);
                    float depth = 0.5f * (bottom - top);
                    FieldVec4A landing_position;
                    clear_vector((LibVector4*)&landing_position);
                    landing_position.w = 1.0f;

                    switch (self->unk15 & 0xFF & 0xFF)
                    {
                    case 0:
                    case 5:
                    case 9:
                    case 12:
                    case 16:
                        landing_position.x = left + width * func_0010C8E0();
                        landing_position.z = top + depth * func_0010C8E0();
                        break;
                    case 1:
                    case 4:
                    case 10:
                    case 15:
                    case 17:
                        landing_position.x = left + width + width * func_0010C8E0();
                        landing_position.z = top + depth + depth * func_0010C8E0();
                        break;
                    case 2:
                    case 6:
                    case 8:
                    case 14:
                    case 18:
                        landing_position.x = left + width * func_0010C8E0();
                        landing_position.z = top + depth + depth * func_0010C8E0();
                        break;
                    case 3:
                    case 7:
                    case 11:
                    case 13:
                    case 19:
                        landing_position.x = left + width + width * func_0010C8E0();
                        landing_position.z = top + depth * func_0010C8E0();
                        break;
                    }

                    vu0_move_back_along_vf2(&landing_position, 3000.0f, meteor->unk60);
                    void* file_index = self->unkd8;
                    meteor->unk2d0 = (s32)file_index;
                    s32 shape_entry = battle_get_indexed_entry((BattleIndexedData*)file_index, 1);
                    s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry((BattleIndexedData*)file_index, 2) - shape_entry);
                    bool has_failed = true;

                    if (shape_data != 0 && meteor->func_slot50(battle_get_indexed_entry((BattleIndexedData*)file_index, 0), shape_data, 1) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, meteor, 1, 2);

                        if (slot >= 0)
                        {
                            if (self->unkd6_bits.bit6 != 0)
                            {
                                meteor->unk1d4 = from_sixteenths(self->unk17);
                            }

                            meteor->unk190 = 20.0f;
                            meteor->unk1da = 2;
                            has_failed = false;
                            meteor->unkd0 = 2;
                            meteor->unkd4 = slot;

                            if (allocate_sound_slots((Battle3B5AC0Object2*)&meteor->unkd0, 1) != 0)
                            {
                                s32 sound_emitter = meteor->unk58;
                                s32 sound = resident_sound_play_at(g_sound, 0x1DB, (ResidentSoundEmitter*)sound_emitter, 0, 0, 0x7F, 0);

                                if (meteor->unk184 != 0)
                                {
                                    meteor->unk184->unk00 = sound;
                                }
                            }
                        }
                    }

                    if (has_failed)
                    {
                        if (meteor != 0)
                        {
                            meteor->func_slot08(1);
                        }

                        func_00121FE0(0);
                    }
                }
            }
            else
            {
                self->unk14 = 2;
            }

            self->unk15++;

            if (self->unk15 < self->unk16 - 4)
            {
                timer = self->unk24;
            }
            else
            {
                timer = 0.33333334f * self->unk24;
            }
        }

        self->unk20 = timer;

        if (self->unkd6_bits.bit1 != 0 && self->unk15 >= self->unk16)
        {
            self->unk14 = 2;
        }

        break;
    }
    case 2:
        self->unk1c += D_1B6688;

        if (self->unk1c >= 60.0f)
        {
            self->unk1c = 0.0f;
            set_field_dimmed(g_battle->app->stage_holder->stage, 0);
            self->unk14 = 3;
        }

        break;
    case 3:
        self->unk1c += D_1B6688;

        if (self->unk1c >= 180.0f)
        {
            self->unkd6_bits.bit4 = 1;
            self->unk50 = 0;
            set_running(self, false);
        }

        break;
    default:
        self->unk14 = 3;
        break;
    }

    if (self->unkd6_bits.bit1 == 0)
    {
        self->unk18 += D_1B6688;

        if (self->unk18 >= 180.0f || g_battle->status->phase >= 6)
        {
            self->unkd6_bits.bit1 = 1;
        }
    }
}

/** @brief Destroy the object. */
BattleMeteorSwarmMeteor::~BattleMeteorSwarmMeteor()
{
}

/**
 * @brief Hit an actor and let the meteor fly on.
 * @param meteor Meteor to work on.
 * @param origin Place where the hit comes from.
 * @param emitter Emitter that hit.
 * @param target Actor that was hit.
 * TODO: The last parameters follow my guess about the arguments of func_003B41F0.
 */
void hit_actor_with_meteor(void* meteor, s32 origin, void* emitter, void* target)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)meteor + 0xD0), origin, (s32)emitter, (s32)target);
    ((u8*)meteor)[0x1DD] = 0;
    ((u8*)meteor)[0x2BC] = 1;
}

struct Battle3860A0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle3860A0Object2
{
    s32 unk00;
};

/** @brief Move the meteor. On the ground it shakes the camera and explodes. */
void BattleMeteorSwarmMeteor::update()
{
    FieldVec4A position;
    FieldVec4A shake;
    Battle3860A0Object4 settings;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C9480((Battle3C9480Object4*)this);

        if (is_finished == 0)
        {
            position = this->position;
            float ground = get_ground_height(&position);

            if (!(position.y < ground))
            {
                position.y = ground;
                is_finished = 1;
                shake.x = 15.0f;
                shake.w = 1.0f;
                shake.y = 15.0f;
                shake.z = 15.0f;
                start_battle_camera_shake(g_battle->app->camera, (Battle249480Object2*)&shake, (Battle249480Object3*)&position, 90.0f, 0.0f);
                settings.unk20 = 0;
                settings.unk1c = 0;
                settings.unk14 = 0;
                settings.unk18 = 0;
                settings.unk00 = file_index;
                settings.unk04 = 2;
                settings.unk08 = 4;
                settings.unk0c = 3;
                settings.unk10 = (s32)&position;
                settings.unk24 = (s32)unk338;
                settings.unk28 = (s32)this->target;
                settings.unk2c = attack_kind;
                settings.unk30 = attack_index;
                settings.unk34 = 20.0f;
                BattleGeneralAttack* explosion = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

                if (explosion != 0)
                {
                    explosion->power_rate = power_rate;
                    add_attack_window((Battle3C8390Object2*)explosion, 4, 0.0f, 50.0f);

                    if (allocate_sound_slots((Battle3B5AC0Object2*)&explosion->unk290, 1) != 0)
                    {
                        s32 sound = resident_sound_play_at(g_sound, 0x1BE, explosion->sound_emitter, 0, 0, 0x7F, 0);
                        Battle3860A0Object2* sounds = (Battle3860A0Object2*)explosion->sounds;

                        if (sounds != 0)
                        {
                            sounds->unk00 = sound;
                        }
                    }
                }
            }
        }
    }
}
