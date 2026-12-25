#include "overlays/3454-00/magic/healing.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle388630Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

class Battle388630Object2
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    Battle388630Object* unk174;
    Battle388630Object* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3F];
    s8 unk1df;
    u8 unk1e0[0x1];
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    s8 unk1e6;
    s8 unk1e7;
};

class Battle388630Object3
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

/**
 * @brief Apply Healing to the first target and show the particles around it, scaled to its size.
 * @param self Spell script.
 */
void create_healing_effect(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A particle_size;
    FieldVec4A spread;
    FieldVec4A color;
    Battle388630Object* target_actor = (Battle388630Object*)self->targets[0];
    bool has_failed;
    Battle3773A0Object* emitter;
    Battle388630Object2* effect;
    position = target_actor->unk60;
    battle_apply_attack_hit((void*)self->caster, target_actor, &position, 0, 0x12, 0, 0x100, 0, 0);
    effect = (Battle388630Object2*)new (0) BattleModelEffect;

    if (effect != 0)
    {
        effect->unk174 = target_actor;
        effect->unk178 = target_actor;
        ((Battle388630Object3*)&effect->unkd0)->func_slot2C();
        effect->unk198 = 0;
        effect->unk19c = 20;
        effect->unk60 = position;
        has_failed = 1;
        effect->unk1e5 = 1;
        effect->unk1e6 = 0;
        effect->unk1e7 = 0;

        if (effect->func_slot50(battle_get_indexed_entry(&self->data, (s32)0), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), effect, 1, 2);

            if (slot >= 0)
            {
                effect->unk1df = 1;
                effect->unk1e1 = 1;
                has_failed = 0;
                effect->unkd8 = 1;
                effect->unkdc = 1.0f;
                effect->unkd0 = 2;
                effect->unkd4 = slot;
                emitter = (Battle3773A0Object*)get_effect_emitter((u8*)&effect->unkd0, 0);

                if (emitter != 0)
                {
                    float size_rate = 0.028571429f * target_actor->unk520;
                    clear_vector((LibVector4*)&spread);
                    particle_size.x = 10.0f * size_rate;
                    particle_size.y = 5.0f * size_rate;
                    particle_size.z = particle_size.x;
                    float scale = 60.0f * size_rate;
                    spread.x = scale;
                    spread.z = scale;
                    color.x = 128.0f;
                    color.y = 128.0f;
                    color.z = 24.0f;
                    color.w = 64.0f;
                    func_0043AEA0(emitter, &particle_size, 0.0f);
                    emitter->unk2e0 = spread;
                    emitter->unk270 = color;
                }
            }
        }

        if (has_failed)
        {
            if (effect != 0)
            {
                effect->func_slot08(1);
            }

            func_00121FE0(0);
        }
    }

    self->sequencer = (BattleSequencer*)(int)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, (s32)1));
}

/**
 * @brief Run the spell Healing. The caster is free after 60 ticks and the spell ends after 240.
 * @param self Spell script.
 */
void update_healing_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 0, 1.0f);
            create_healing_effect(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 60.0f)
            {
                if (status->phase >= 6)
                {
                    goto block_10;
                }
            }
            else
            {
            block_10:
                self->unkd6_bits.overrides_silent_hit = 1;
                self->step = 2;
            }

            break;
        case 2:
            if (!(self->timer < 240.0f))
            {
                self->unkd6_bits.slows_in_air = 1;
                self->file_index = 0;
                self->unkd6_bits.ignores_invincibility = 0;
            }

            break;
        default:
            self->step = 2;
            break;
        }

        self->timer += g_frame_ticks;
    }
}
