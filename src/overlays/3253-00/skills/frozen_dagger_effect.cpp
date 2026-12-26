#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3253-00/skills/frozen_dagger_object.h"

class Battle2B8150Object6;
class Battle2B8480Object3;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct Battle2440D0Object3;
struct Battle2B8150Object;
class Battle2B8150Object2;
struct Battle2B8150Object3;
struct Battle2B8150Object4;
struct Battle2B8150Object5;
class BattleActor;
struct Battle39D770Object2;

float func_004E7600(void* object0, void* object1);

struct Battle2B8150Object8
{
    Battle2B8150Object* unk00;
    s16 unk04;
    s16 unk06;
};

class Battle2B8150Object7
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual void func_slot1C();

        virtual float func_slot20();

        u8 unk04[0x30];
        Battle2B8150Object8 unk34[4];
        Battle2B8150Object2* unk54;
        s16 unk58;
        s16 unk5a;
        s32 unk5c;
        s16 unk60;
        s16 unk62;
        s32 unk64;
        s16 unk68;
        s16 unk6a;
        Battle2B8150Object6* unk6c[4];
        s32 unk7c[4];
        float unk90;
        u8 unk94;
        u8 unk95;
};

struct Battle2B8150Object
{
    u8 unk00[0x391];
    u8 unk39d;
    u8 unk39e[0xCE];
    FieldVec4A unk470;
    u8 unk480[0x1E];
    u8 unk49e;
    u8 unk49f[0x1];
    u8 unk4a0;
};

class Battle2B8150Object2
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

        virtual void func_slot5C(void* value0, s32 value1);

        u8 unk04[0x210];
        Battle2B8150Object3* unk224;
};

struct Battle2B8150Object3
{
    u8 unk00[0x3E4];
    Battle2B8150Object4* unk3e4;
};

struct Battle2B8150Object4
{
    u8 unk00[0xA80];
    Battle2B8150Object5* unka80;
};

struct Battle2B8150Object5
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x18];
    s8 unk4c;
};

class Battle2B8150Object6
{
    public:
        virtual void func_slot08();

        virtual void func_slot0C();

        virtual void func_slot10();

        virtual void func_slot14();

        virtual void func_slot18();

        virtual void func_slot1C();

        virtual void func_slot20(void* value0);
};

/**
 * @brief Update the group of four daggers.
 *
 * A dagger that has burst gives off splinters and a sound. When all four are gone the group waits two seconds and removes itself.
 *
 * @param self Group to work on.
 */
void update_frozen_dagger_group(Battle2B8150Object7* self)
{
    FieldVec4A position;
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    switch (self->unk94)
    {
    case 0:
        s32 are_all_gone = 1;
        are_all_gone &= 0xFF;
        s32 silent_index = -1;

        for (s32 i = 0; i < 4; i++)
        {
            Battle2B8150Object* dagger = self->unk34[i].unk00;

            if (dagger != 0)
            {
                if (dagger->unk39d != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk34[i].unk06, self->unk34[i].unk04);
                    self->unk34[i].unk00 = 0;

                    if (dagger->unk49e != 0)
                    {
                        Battle2B8150Object2* splinters = self->unk54;

                        if (splinters != 0)
                        {
                            if (self->unk95 != 0)
                            {
                                Battle2B8150Object3* emitter = splinters->unk224;

                                if (emitter != 0)
                                {
                                    Battle2B8150Object4* shape = emitter->unk3e4;

                                    if (shape != 0)
                                    {
                                        Battle2B8150Object5* emitter_shape = shape->unka80;

                                        if (emitter_shape != 0)
                                        {
                                            emitter_shape->unk4c = 1;
                                            emitter_shape->unk30 = 0;
                                        }
                                    }
                                }
                            }

                            splinters->func_slot5C(&dagger->unk470, 4);
                        }

                        if (dagger->unk4a0 == 0)
                        {
                            Battle2B8150Object6* sound_place = (Battle2B8150Object6*)operator new(0x210, 328, D_3E24F0);

                            if (sound_place != 0)
                            {
                                sound_place = (Battle2B8150Object6*)func_004DD1F0(sound_place);
                            }

                            if (sound_place != 0)
                            {
                                sound_place->func_slot20(&dagger->unk470);
                                self->unk7c[i] = resident_sound_play_at(g_sound, 0x1A8, (ResidentSoundEmitter*)sound_place, 0, 0, 0x7F, 0);
                                self->unk6c[i] = sound_place;
                            }
                        }
                        else
                        {
                            silent_index = i;
                            position = dagger->unk470;
                        }
                    }
                }
                else
                {
                    are_all_gone = 0;
                }
            }
        }

        if (silent_index >= 0)
        {
            Battle2B8150Object6* sound_place2 = (Battle2B8150Object6*)operator new(0x210, 350, D_3E24F0);

            if (sound_place2 != 0)
            {
                sound_place2 = (Battle2B8150Object6*)func_004DD1F0(sound_place2);
            }

            if (sound_place2 != 0)
            {
                sound_place2->func_slot20(&position);
                self->unk7c[silent_index] = resident_sound_play_at(g_sound, 0x1A8, (ResidentSoundEmitter*)sound_place2, 0, 0, 0x7F, 0);
                self->unk6c[silent_index] = sound_place2;
            }
        }

        if (are_all_gone != 0)
        {
            self->unk94++;
        }

        break;
    case 1:
        if (!(self->unk90 < 120.0f))
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk62, self->unk60);
            self->unk5c = 0;
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk5a, self->unk58);
            self->unk54 = 0;
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk6a, self->unk68);
            self->unk64 = 0;
            self->func_slot20();
        }

        self->unk90 += g_frame_ticks;
        break;
    }
}

class Battle2B8480Object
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

        virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);
};

struct Battle2B8480Object9
{
    BattleFrozenDagger* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle2B8480Object7
{
    u8 unk00[0x28];
    BattleActor* unk28;
    s32 unk2c;
    BattleIndexedData* unk30;
    Battle2B8480Object9 unk34[1];
    u8 unk3c[0x18];
    Battle2B8480Object3* unk54;
    s16 unk58;
    s16 unk5a;
    Battle2B8480Object* unk5c;
    s16 unk60;
    s16 unk62;
    Battle2B8480Object* unk64;
    s16 unk68;
    s16 unk6a;
    u8 unk6c[0x20];
    float unk8c;
};

class Battle2B8480Object3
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

        virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

        u8 unk4[0xCC];
        s32 unkd0;
        s32 unkd4;
        u8 unkd8[0xF9];
        s8 unk1dd;
        u8 unk1de[0x4A];
        s32 unk22c;
        u8 unk230[0x10];
        FieldVec4A unk250;
        u8 unk260[0x4];
        s32 unk264;
        s32 unk268;
        float unk26c;
};

/**
 * @brief Create the particle effects and the four daggers around a point in front of the attacker. They start one after the other.
 * @param self Group to set up.
 * @return Always 1.
 */
s32 create_frozen_daggers(Battle2B8480Object7* self)
{
    FieldVec4A color;
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A dagger_position;
    FieldVec4A* rotation;
    s32 shape_data;
    s32 shape_size;
    Battle2B8480Object* mist = (Battle2B8480Object*)operator new(0x220, 108, D_3E24F0);

    if (mist != 0)
    {
        mist = (Battle2B8480Object*)(s32)func_003977C0((Battle39DE90Object*)mist);
    }

    if (mist != 0)
    {
        bool has_failed = 1;

        if (mist->func_slot50(battle_get_indexed_entry(self->unk30, 7), 0, 0) & 0xFF)
        {
            s32 mist_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, mist, 1, 2);

            if (mist_slot >= 0)
            {
                self->unk60 = mist_slot;
                has_failed = 0;
                self->unk62 = 2;
            }
        }

        if (has_failed)
        {
            mist->func_slot10();
            mist = 0;
            FlushCache(0);
        }
    }

    self->unk5c = mist;

    if (mist == 0)
    {
        battle_show_debug_text(new (127, D_3E24F0) BattleDebugText, D_3E2510);
    }

    Battle2B8480Object* trail = (Battle2B8480Object*)operator new(0x220, 132, D_3E24F0);

    if (trail != 0)
    {
        trail = (Battle2B8480Object*)(s32)func_003977C0((Battle39DE90Object*)trail);
    }

    if (trail != 0)
    {
        bool has_failed2 = 1;

        if (trail->func_slot50(battle_get_indexed_entry(self->unk30, 6), 0, 0) & 0xFF)
        {
            s32 trail_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, trail, 1, 2);

            if (trail_slot >= 0)
            {
                self->unk68 = trail_slot;
                has_failed2 = 0;
                self->unk6a = 2;
            }
        }

        if (has_failed2)
        {
            trail->func_slot10();
            trail = 0;
            FlushCache(0);
        }
    }

    self->unk64 = trail;

    if (trail == 0)
    {
        battle_show_debug_text(new (151, D_3E24F0) BattleDebugText, D_3E2530);
    }

    Battle2B8480Object3* splinters = (Battle2B8480Object3*)operator new(608, 156, D_3E24F0);

    if (splinters != 0)
    {
        splinters = (Battle2B8480Object3*)(s32)func_00397050((Battle39D770Object2*)splinters, 4);
    }

    if (splinters != 0)
    {
        bool has_failed3 = 1;

        if (splinters->func_slot50(battle_get_indexed_entry(self->unk30, 8), 0, 0) & 0xFF)
        {
            s32 splinter_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, splinters, 1, 0);

            if (splinter_slot >= 0)
            {
                self->unk58 = splinter_slot;
                self->unk5a = 0;
                color.x = 0.6f;
                color.y = 0.9f;
                color.z = 1.0f;
                color.w = 1.0f;
                has_failed3 = 0;
                splinters->unk250 = color;
                splinters->unk264 = 0x3F4CCCCD;
                splinters->unk268 = 0x3D23D70A;
                splinters->unk26c = 200.0f;
            }
        }

        if (has_failed3)
        {
            splinters->func_slot10();
            splinters = 0;
            FlushCache(0);
        }
    }

    self->unk54 = splinters;

    if (splinters == 0)
    {
        battle_show_debug_text(new (178, D_3E24F0) BattleDebugText, D_3E2550);
    }

    position = self->unk28->position;
    position.y -= 150.0f;
    rotation = &self->unk28->rotation;
    func_004E7600(rotation, &forward);
    float side = forward.z;
    float front = -forward.x;
    shape_data = battle_get_indexed_entry(self->unk30, 2);
    shape_size = battle_get_indexed_entry(self->unk30, 3) - shape_data;
    float offset_x = 100.0f * side;
    float offset_z = 100.0f * front;

    for (s32 i = 0; i < 4; i++)
    {
        BattleFrozenDagger* dagger = new (195, D_3E24F0) BattleFrozenDagger;

        if (dagger != 0)
        {
            dagger->target = (void*)self->unk2c;
            dagger->unk338 = self->unk28;
            static_cast<BattleEffectOwner&>(*dagger).link_owner();
            dagger->attack_kind = 2;
            dagger->attack_index = 0x60;
            dagger_position = position;

            switch (i)
            {
            case 0:
                dagger_position.y -= 100.0f;
                break;
            case 1:
                dagger_position.x -= offset_x;
                dagger_position.z -= offset_z;
                break;
            case 2:
                dagger_position.x += offset_x;
                dagger_position.z += offset_z;
                break;
            case 3:
                dagger_position.y += 100.0f;
                break;
            }

            dagger_position.x += 150.0f * forward.x;
            dagger_position.z += 150.0f * forward.z;
            dagger->position = dagger_position;
            dagger->rotation = *rotation;

            switch (i)
            {
            case 0:
                dagger->launch_time = 60.0f;
                break;
            case 1:
                dagger->launch_time = 99.0f;
                break;
            case 2:
                dagger->launch_time = 128.0f;
                break;
            case 3:
                dagger->launch_time = 169.0f;
                break;
            }

            s32 copy = battle_copy_aligned(shape_data, shape_size);
            bool has_failed4 = 1;

            if (copy != 0)
            {
                if (dagger->load((void*)battle_get_indexed_entry(self->unk30, 0), battle_get_indexed_entry(self->unk30, 1), copy, 1) & 0xFF)
                {
                    s32 dagger_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, dagger, 1, 2);

                    if (dagger_slot >= 0)
                    {
                        dagger->mist_particles = mist;
                        dagger->trail_particles = trail;
                        has_failed4 = 0;
                        self->unk34[i].unk04 = dagger_slot;
                        self->unk34[i].unk06 = 2;
                    }
                }
            }

            if (has_failed4)
            {
                dagger->destroy();
                dagger = 0;
                FlushCache(0);
            }
        }

        self->unk34[i].unk00 = dagger;

        if (dagger == 0)
        {
            battle_show_debug_text(new (269, D_3E24F0) BattleDebugText, D_3E2570);
        }
    }

    return 1;
}
