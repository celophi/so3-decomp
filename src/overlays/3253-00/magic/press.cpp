#include "overlays/3253-00/magic/press.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/magic/press_object.h"

class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct Battle385070Object4;

class Battle385070Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x58];
    LibTransform* unk58;
    u8 unk5c[0x230];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x1B];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xB9];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
};

struct Battle385070Object4Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle385070Object4
{
    u8 unk00[0x48];
    BattleSequencer* unk48;
    u8 unk4c[0x8];
    BattleActor* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle385070Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle385070Object* unke0;
    s16 unke4;
    s16 unke6;
};

/**
 * @brief Drop the weight of Press on the first target.
 * @param self Spell script.
 */
void create_press_effect(BattleMagicScript* self)
{
    BattlePressEffect* effect = new (211, D_3E8778) BattlePressEffect;

    if (effect != 0)
    {
        effect->target = self->targets[0];
        effect->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 29;
        bool has_failed = true;
        effect->unk458[0] = 0;

        if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1),
                                battle_get_indexed_entry(&self->data, 2), 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                s32 smoke_data = battle_get_indexed_entry(&self->data, 4);
                effect->smoke_model_data = battle_get_indexed_entry(&self->data, 3);
                effect->smoke_animation_data = smoke_data;
                effect->hit_mode = 2;
                has_failed = false;
                self->effects[0].slot = slot;
                self->effects[0].pool = 2;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    self->effects[0].effect = effect;

    if (effect == 0)
    {
        battle_show_debug_text(new (240, D_3E8778) BattleDebugText, D_3E8788);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 7));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (244, D_3E8778) BattleDebugText, D_3E87A0);
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = (LibTransform*)effect->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

struct Battle3852B0Object9
{
    u8 unk00[0x8];
};

struct Battle3852B0Object6Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3852B0Object6
{
    Battle3852B0Object9 unk00[2];
    u8 unk10[0x4];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    s32 unk54;
    u8 unk58[0x7E];
    union
    {
        u8 unkd6;
        Battle3852B0Object6Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleMagicScriptEffect unke0[3];
};

class Battle3852B0Object4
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1BC];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    u8 unk338[0x59];
    u8 unk39d;
    u8 unk39e[0x4];
    s8 unk3a2;
    u8 unk3a3[0xD5];
    s8 unk478;
    s8 unk479;
    s8 unk47a;
    u8 unk46f_old[0x11];
};

/**
 * @brief Run the spell Press: drop the weight, send three bunnies away from where it landed and end when they are gone.
 * @param self Spell script.
 */
void update_press_spell(Battle3852B0Object6* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->unk14)
        {
        case 0:
            create_magic_start_rings((BattleMagicScript*)self, 1.5f);
            create_press_effect((BattleMagicScript*)self);
            self->unk14 = 1;
            break;
        case 1:
        {
            BattleMagicScriptEffect* slot = &self->unke0[0];
            Battle3852B0Object4* first = (Battle3852B0Object4*)slot->effect;

            if (first != 0)
            {
                if (first->unk39d != 0)
                {
                    release_slot(slot);

                    if (g_battle->status->phase <= 5)
                    {
                        self->unk14 = 2;
                        FieldVec4A position = first->unk60;
                        position.y -= 50.0f;
                        float heading = battle_random_below(3.1415927f);

                        for (s32 bunny_index = 0; bunny_index < 3; bunny_index++)
                        {
                            BattlePressBunny* bunny = new (98, D_3E8778) BattlePressBunny;

                            if (bunny != 0)
                            {
                                FieldVec4A heading_vector;
                                FieldVec4A direction;
                                bunny->target = (void*)self->unk54;
                                bunny->position = position;
                                func_004E6CF0(heading, &heading_vector);
                                heading += 2.0943952f + battle_random_below(0.37699112f);
                                clear_vector((LibVector4*)&direction);
                                direction.w = 1.0f;
                                direction.x = heading_vector.w;
                                direction.z = heading_vector.z;
                                func_004E7670(&bunny->rotation, &direction, 0.0f);
                                bunny->direction = direction;
                                bunny->takes_rotation_direction = 0;
                                bool has_failed = true;

                                if (bunny->load((void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 5),
                                                       battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 6), 0, 0) &
                                    0xFF)
                                {
                                    s32 slot_index = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), bunny, 1, 2);

                                    if (slot_index >= 0)
                                    {
                                        bunny->advances_motion = 0;
                                        self->unke0[bunny_index].slot = slot_index;
                                        has_failed = false;
                                        self->unke0[bunny_index].pool = 2;
                                    }
                                }

                                if (has_failed)
                                {
                                    bunny->destroy();
                                    bunny = 0;
                                    FlushCache(0);
                                }
                            }

                            self->unke0[bunny_index].effect = bunny;

                            if (bunny == 0)
                            {
                                battle_show_debug_text(new (144, D_3E8778) BattleDebugText, D_3E87B8);
                            }
                        }
                    }
                    else
                    {
                        self->unk14 = 3;
                    }
                }
            }
            else
            {
                self->unk14 = 3;
            }

            break;
        }
        case 2:
        {
            bool all_finished = true;

            for (s32 index = 0; index < 3; index++)
            {
                BattleMagicScriptEffect* slot = &self->unke0[index];

                if (self->unke0[index].effect != 0)
                {
                    if (((Battle3852B0Object4*)self->unke0[index].effect)->unk39d != 0)
                    {
                        release_slot(slot);
                    }
                    else
                    {
                        all_finished = false;
                    }
                }
            }

            if (all_finished)
            {
                self->unk14 = 3;
            }

            break;
        }
        case 3:
            if (self->unkd6_bits.bit1 != 0)
            {
                self->unkd6_bits.bit4 = 1;
                self->unk50 = 0;
                self->unkd6_bits.bit0 = 0;
            }

            break;
        default:
            self->unk14 = 3;
            break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float time = self->unk18;
            time += D_1B66B4;
            float new_time = time;

            if (!(new_time < 90.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = new_time;
        }
    }
}
