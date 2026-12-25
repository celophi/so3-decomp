#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/thunder_object.h"

class BattleActor;
class BattleGeneralAttack;

struct ConstantByteSetterOwnertext_003806E0;
struct FieldArgumentStore12;

struct Battle3871B0Object2;
struct Battle3B2F80Object;

s32 func_0045BD20(void* object0, void* object1, void* object2);

struct Battle386D60Length
{
    u8 unk00[0x5C];
    float unk5c;
};

class Battle386D60Line
{
public:
    s32 unk00;
    Battle386D60Length* unk04;
    s32 unk08;

    virtual ~Battle386D60Line();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

struct Battle386D60Object
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleActor* unk50;
    BattleActor* unk54;
    s32 unk58;
    Battle386D60Line* unk5c;
    float unk60;
    s32 unk64;
    s32 unk68;
    float unk6c;
    u8 unk70;
};

/**
 * @brief Hit every living actor that the lightning goes through, every six ticks, and end when the lightning is over.
 * @param self Lightning to work on.
 */
void update_lightning_blast(Battle386D60Object* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    if (self->unk5c != 0)
    {
        if (self->unk5c->func_slot18() != 0)
        {
            if (g_battle->status->phase < 6)
            {
                self->unk60 += D_1B6688;

                if (!(self->unk60 < 6.0f))
                {
                    self->unk60 = 0.0f;
                    FieldVec4A start = self->unk30;
                    FieldVec4A end;
                    float length = self->unk5c->unk04->unk5c;
                    length = ee_max(length, 10.0f);
                    vu0_move_along_xyzw(&end, &start, &self->unk40, length);
                    g_ground_test_radius = 50.0f;
                    D_1B6288 = 1;
                    D_1B628C = 1;
                    BattleCharacterManager* actors = g_battle->app->characters;
                    u8 side = battle_get_side(self->unk54, self->unk50);

                    for (s32 actor_index = 0; actor_index < 11; actor_index++)
                    {
                        BattleActor* actor = (actors->actors)[actor_index];

                        if (actor != 0 && side == battle_get_side(actor, self->unk50) && !battle_actor_is_down(actor) &&
                            !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            FieldVec4A hits[2];

                            if (func_0045BD20((u8*)actor + 0x294, &start, &end) != 0)
                            {
                                s32 index = find_nearest_point(&start, hits, func_0045DCC0(hits), 0);
                                battle_apply_attack_hit(self->unk50, actor, &hits[index], self->unk64, self->unk68, &start, (s32)(256.0f * self->unk6c), 0, 0);
                            }
                        }
                    }

                    g_ground_test_radius = 0.0f;
                }
            }
        }
        else
        {
            self->unk70 = 1;
            delete self->unk5c;
            self->unk5c = 0;
            func_00121FE0(0);
        }
    }
}

class Battle386FF0Object3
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

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();
};

struct Battle386FF0Object4
{
    FieldVec4A unk00;
    u8 unk10[0x10];
    FieldVec4A unk20;
    u8 unk30[0x10];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    u8 unk60[0x4];
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    float unk74;
    float unk78;
    u8 unk7c[0x4];
    float unk80;
    u8 unk84[0x8];
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    float unka0;
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
};

class Battle386FF0Object
{
public:
    Battle386FF0Object3* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(Battle386FF0Object4* params);

    virtual void func_slot10(Battle386FF0Object4* params);
};

struct Battle386FF0Object2
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    FieldVec4A unk40;
    u8 unk50[0x8];
    s32 unk58;
    Battle386FF0Object* unk5c;
    u8 unk60[0x10];
    s8 unk70;
};

/**
 * @brief Make the visible lightning along the line. If that fails, the blast counts as over.
 * @param self Lightning to work on.
 * @return Always one.
 */
s32 start_lightning_blast(Battle386FF0Object2* self)
{
    Battle386FF0Object* thunder = (Battle386FF0Object*)operator new(0x10, 0);

    if (thunder != 0)
    {
        thunder = (Battle386FF0Object*)(s32)func_00398230((FieldArgumentStore12*)thunder);
    }

    if (thunder != 0)
    {
        Battle386FF0Object4 settings;
        thunder->func_slot10(&settings);
        settings.unk00 = self->unk30;
        settings.unk20 = self->unk40;
        settings.unk40 = 128.0f;
        settings.unk44 = 255.0f;
        settings.unk48 = 92.0f;
        settings.unk4c = 128.0f;
        settings.unk58 = 1;
        settings.unk5c = 5.0f;
        settings.unk64 = -15.0f;
        settings.unk50 = self->unk58;
        settings.unk54 = 1;
        settings.unk68 = 1000.0f;
        settings.unk6c = 5000.0f;
        settings.unk74 = -100.0f;
        settings.unk78 = -180.0f;
        settings.unk80 = 70.0f;
        settings.unk8c = 15.0f;
        settings.unk90 = 5.0f;
        settings.unk94 = 10.0f;
        settings.unk98 = 25.0f;
        settings.unk9c = 5.0f;
        settings.unka0 = 4.0f;
        settings.unka4 = 15;
        settings.unka8 = 75;

        if (thunder->func_slot0C(&settings) != 0)
        {
            self->unk5c = thunder;
            thunder->unk00->func_slotFC();
        }
        else
        {
            self->unk70 = 1;

            if (thunder != 0)
            {
                thunder->func_slot08(1);
            }

            FlushCache(0);
        }
    }
    else
    {
        self->unk70 = 1;
    }

    return 1;
}

struct Battle3871B0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3871B0Object2* unk1c;
    s32 unk20;
};

struct Battle3871B0Object2
{
    s32 unk00[1];
};

/**
 * @brief Destroy the lightning and stop its sounds.
 * @param self Lightning to destroy.
 * @param flags Above zero to free the memory too.
 * @return The lightning.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003871B0(Battle3871B0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C3B0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 index = 0; index < self->unk20; index++)
                {
                    s32 sound = self->unk1c->unk00[index];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[index] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE60;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE50;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE40;
                    }
                }
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}
