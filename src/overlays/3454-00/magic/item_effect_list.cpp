#include "overlays/3454-00/magic/item_effect_list.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_equipment.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/guard_mark_effect_custom.h"
#include "overlays/3454-00/magic/item_effects_sub.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

class Battle293600Object2;
struct Battle293880Object3;
class Battle293B60Object4;
class Battle294670Object2;
class Battle2AAB30Object4;
struct Battle37BD80Object2;
struct Battle37D400Object5;

class Battle377A40Burst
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60(u32 color, u32 color2);

    virtual void func_slot64();

    virtual s32 func_slot68(s32 record, void* target, u32 color);

    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

class Battle377A40Effect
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual s32 func_slot5C(s32 record, void* target);

    virtual void func_slot60(u32 color, u32 color2);

    virtual void func_slot64(u32 color, u32 color2);

    u8 unk04[0xCC];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

class Battle377A40PairedEffect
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual s32 func_slot60(s32 record, s32 record2, void* target);

    virtual void func_slot64(u32 color, u32 color2);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
};

class Battle377A40Light
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
};

/**
 * @brief Play a sound at the target's position.
 * @param self Effect dispatcher.
 * @param sound Sound index.
 */
static inline void play_sound(BattleMagicScript* self, s32 sound)
{
    resident_sound_play_at(g_sound, sound, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
}

/**
 * @brief Start a two-coloured burst on the target.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_colored_burst(BattleMagicScript* self, s32 index, u32 color, u32 color2)
{
    s32 record = battle_get_indexed_entry(self->unk00, index);
    Battle377A40Burst* effect = (Battle377A40Burst*)new (0) BattleItemFadingEffect;

    if (effect != 0)
    {
        if (effect->func_slot68(record, self->unk04, color) != 0)
        {
            effect->func_slot60(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect on the target.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param scale Scale.
 */
static inline void play_scaled_effect(BattleMagicScript* self, s32 index, float scale)
{
    s32 record = battle_get_indexed_entry(self->unk00, index);
    Battle377A40Effect* effect = (Battle377A40Effect*)new (0) BattleItemTimedEffect;

    if (effect != 0)
    {
        if (effect->func_slot5C(record, self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = scale;
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect on the target and set its colours.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param scale Scale.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_tinted_effect(BattleMagicScript* self, s32 index, float scale, u32 color, u32 color2)
{
    s32 record = battle_get_indexed_entry(self->unk00, index);
    Battle377A40Effect* effect = (Battle377A40Effect*)new (0) BattleItemTimedEffect;

    if (effect != 0)
    {
        if (effect->func_slot5C(record, self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = scale;
            effect->func_slot60(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect on the target and blend its colours.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param scale Scale.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_colored_effect(BattleMagicScript* self, s32 index, float scale, u32 color, u32 color2)
{
    s32 record = battle_get_indexed_entry(self->unk00, index);
    Battle377A40Effect* effect = (Battle377A40Effect*)new (0) BattleItemTimedEffect;

    if (effect != 0)
    {
        if (effect->func_slot5C(record, self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = scale;
            effect->func_slot64(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect made of two records on the target.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param index2 Record index of the second model.
 */
static inline void play_paired_effect(BattleMagicScript* self, s32 index, s32 index2)
{
    s32 record = battle_get_indexed_entry(self->unk00, index);
    s32 record2 = battle_get_indexed_entry(self->unk00, index2);
    Battle377A40PairedEffect* effect = (Battle377A40PairedEffect*)new (0) BattleItemEffect;

    if (effect != 0 && effect->func_slot60(record, record2, self->unk04) == 0 && effect != 0)
    {
        effect->func_slot08(1);
    }
}

/**
 * @brief Start an effect made of two records on the target and set its colours.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param index2 Record index of the second model.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_colored_paired_effect(BattleMagicScript* self, s32 index, s32 index2, u32 color, u32 color2)
{
    s32 record = battle_get_indexed_entry(self->unk00, index);
    s32 record2 = battle_get_indexed_entry(self->unk00, index2);
    Battle377A40PairedEffect* effect = (Battle377A40PairedEffect*)new (0) BattleItemEffect;

    if (effect != 0)
    {
        if (effect->func_slot60(record, record2, self->unk04) != 0)
        {
            effect->func_slot64(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start a coloured light on the target.
 * @param self Effect dispatcher.
 * @param color Colour.
 */
static inline void start_light(BattleMagicScript* self, u32 color)
{
    Battle377A40Light* light = (Battle377A40Light*)func_00100AC0(0x150, 0);

    if (light != 0)
    {
        light = (Battle377A40Light*)func_0037D400((Battle37D400Object5*)light, self->unk04, color);
    }

    if (light != 0)
    {
        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, light, 1, 2);

        if (slot >= 0)
        {
            light->unk14 = 2;
            light->unk18 = slot;
        }
        else if (light != 0)
        {
            light->func_slot10();
        }
    }
}

/**
 * @brief Play the effect that belongs to a message about an item.
 * @param self Object that plays item effects.
 * @param message Message to show.
 * @param target Actor that is changed.
 * @param source Actor that used the item.
 * @param plays_effect Nonzero to play the effect.
 * @param notifies Nonzero to show the message too.
 */
void show_item_result(BattleMagicScript* self, s32 message, BattleActor* target, BattleActor* source, s32 plays_effect, s32 notifies)
{
    self->unk04 = target;
    self->unk08 = source;

    if (plays_effect != 0)
    {
        switch (message)
        {
        case 0x1B0:
        case 0x296:
        case 0x1B1:
        case 0x297:
        case 0x20F:
        case 0x210:
        case 0x211:
        case 1:
        case 0x212:
        case 0x213:
        case 0x2B1:
            play_colored_burst(self, 6, 0x80FF0F0B, 0x80FF413D);
            break;
        case 0x1B2:
        case 2:
        case 0x214:
        case 0x215:
        case 0x2B2:
            play_colored_burst(self, 7, 0x80FF0F0B, 0x80FF413D);
            break;
        case 0x1B3:
        case 3:
        case 0x216:
        case 0x217:
            play_colored_burst(self, 8, 0x80FF0F0B, 0x80FF413D);
            break;
        case 4:
        case 0x218:
        case 0x219:
        case 0x2B3:
            play_colored_burst(self, 9, 0x80FF0F0B, 0x80FF413D);
            break;
        case 5:
            play_colored_burst(self, 10, 0x80FF0F0B, 0x80FF413D);
            break;
        case 0x21A:
        case 0x21B:
        case 0x21C:
        case 6:
        case 0x21D:
        case 0x21E:
            play_colored_burst(self, 6, 0x800B0BFF, 0x803D3DFF);
            break;
        case 7:
        case 0x21F:
        case 0x220:
            play_colored_burst(self, 7, 0x800B0BFF, 0x803D3DFF);
            break;
        case 8:
        case 0x221:
        case 0x222:
            play_colored_burst(self, 8, 0x800B0BFF, 0x803D3DFF);
            break;
        case 9:
        case 0x223:
        case 0x224:
            play_colored_burst(self, 9, 0x800B0BFF, 0x803D3DFF);
            break;
        case 0xA:
            play_colored_burst(self, 10, 0x800B0BFF, 0x803D3DFF);
            break;
        case 0xB:
        case 0x225:
        case 0x226:
            play_colored_burst(self, 6, 0x80FF0FFF, 0x80FF41FF);
            break;
        case 0xC:
        case 0x227:
        case 0x228:
            play_colored_burst(self, 7, 0x80FF0FFF, 0x80FF41FF);
            break;
        case 0xD:
        case 0x229:
        case 0x22A:
            play_colored_burst(self, 8, 0x80FF0FFF, 0x80FF41FF);
            break;
        case 0xE:
        case 0x22B:
        case 0x22C:
            play_colored_burst(self, 9, 0x80FF0FFF, 0x80FF41FF);
            break;
        case 0xF:
            play_colored_burst(self, 10, 0x80FF0FFF, 0x80FF41FF);
            break;
        case 0x130:
        case 0x131:
        case 0x132:
            play_tinted_effect(self, 8, 0.8f, 0x800BFF0B, 0x803DFF3D);
            break;
        case 0x10:
        case 0x11:
            play_sound(self, 0x1C6);
            play_tinted_effect(self, 1, 0.7f, 0x801FBC1F, 0);
            break;
        case 0x12:
        case 0x13:
            play_sound(self, 0x1C6);
            play_tinted_effect(self, 1, 0.7f, 0x80C1B71F, 0);
            break;
        case 0x14:
        case 0x15:
            play_sound(self, 0x1C6);
            play_scaled_effect(self, 1, 0.7f);
            break;
        case 0x16:
        case 0x17:
            play_sound(self, 0x1C6);
            play_tinted_effect(self, 1, 0.7f, 0x802828FF, 0);
            break;
        case 0x18:
        case 0x19:
            play_sound(self, 0x1C6);
            play_tinted_effect(self, 1, 0.7f, 0x80FF1FFC, 0);
            break;
        case 0xF0:
            play_sound(self, 0x1C6);
            play_tinted_effect(self, 1, 0.4f, 0x80FF531F, 0);
            break;
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
            play_scaled_effect(self, 0xB, 0.8f);
            break;
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x164:
            play_sound(self, 0x1C1);
            play_paired_effect(self, 0x13, 20);
            break;
        case 0xF1:
            play_sound(self, 0x1C2);
            start_light(self, 0x803C803C);
            break;
        case 0xF2:
            play_sound(self, 0x1C2);
            start_light(self, 0x803C8080);
            break;
        case 0xF3:
            play_sound(self, 0x1C2);
            start_light(self, 0x805A5A5A);
            break;
        case 0xF4:
            play_sound(self, 0x1C2);
            start_light(self, 0x80802828);
            break;
        case 0xF5:
            play_sound(self, 0x1C2);
            start_light(self, 0x80802864);
            break;
        case 0xFC:
        case 0x280:
        case 0x281:
        case 0xFD:
        case 0xFE:
            play_sound(self, 0x1C5);
            play_tinted_effect(self, 0xC, 0.8f, 0x806060C8, 0);
            break;
        case 0xFF:
        case 0x282:
        case 0x283:
        case 0x100:
        case 0x101:
            play_sound(self, 0x1C5);
            play_tinted_effect(self, 0xC, 0.8f, 0x80C860C8, 0);
            break;
        case 0x102:
        case 0x284:
        case 0x285:
        case 0x103:
            play_sound(self, 0x1C5);
            play_tinted_effect(self, 0xC, 0.8f, 0x8060C860, 0);
            break;
        case 0x104:
        case 0x105:
        case 0x106:
            play_sound(self, 0x1C5);
            play_tinted_effect(self, 0xC, 0.8f, 0x80C86060, 0);
            break;
        case 0x107:
        case 0x108:
        case 0x109:
            play_sound(self, 0x1C5);
            play_tinted_effect(self, 0xC, 0.8f, 0x80C8C8AF, 0);
            break;
        case 0x113:
        case 0x114:
        case 0x115:
            play_sound(self, 0x1CC);
            play_tinted_effect(self, 3, 0.5f, 0x80C83838, 0);
            break;
        case 0x122:
            play_sound(self, 0x206);
            play_paired_effect(self, 0x11, 0x12);
            break;
        case 0x144:
        case 0x2A5:
            start_item_blast_on_all(self, 0, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x145:
        case 0x2A6:
            start_item_blast_on_all(self, 1, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x146:
        case 0x2A7:
            start_item_blast_on_all(self, 2, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x147:
        case 0x2A8:
            start_item_blast_on_all(self, 3, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x148:
        case 0x2A9:
            start_item_blast_on_all(self, 4, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x149:
        case 0x2AA:
            start_item_blast_on_all(self, 5, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x2AB:
            start_item_blast_on_all(self, 6, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x2AC:
            start_item_blast_on_all(self, 7, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x2AD:
            start_item_blast_on_all(self, 8, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x123:
        case 0x286:
        case 0x287:
            start_item_blast_on_enemies(self, 0, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x124:
        case 0x288:
        case 0x289:
            start_item_blast_on_enemies(self, 1, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x125:
            start_item_blast_on_enemies(self, 2, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x126:
        case 0x28A:
        case 0x28B:
            start_item_blast_on_enemies(self, 3, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x127:
        case 0x28C:
        case 0x28D:
            start_item_blast_on_enemies(self, 4, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x128:
            start_item_blast_on_enemies(self, 5, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x2AE:
            start_item_blast_on_enemies(self, 6, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x2AF:
            start_item_blast_on_enemies(self, 7, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0x2B0:
            start_item_blast_on_enemies(self, 8, self->unk08->get_used_item_flags(), self->unk08->get_used_item_flags2());
            break;
        case 0xF6:
            start_item_status_blast(self, 0);
            break;
        case 0xF7:
            start_item_status_blast(self, 1);
            break;
        case 0xF8:
            start_item_status_blast(self, 2);
            break;
        case 0xF9:
        case 0x27E:
        case 0x27F:
            start_item_status_blast(self, 3);
            break;
        case 0xFA:
            start_item_status_blast(self, 4);
            break;
        case 0xFB:
            start_item_status_blast(self, 5);
            break;
        case 0x160:
            play_colored_effect(self, 5, 0.8f, 0x801F641F, 0);
            break;
        case 0x161:
            play_colored_effect(self, 5, 0.8f, 0x8071671F, 0);
            break;
        case 0x162:
            play_scaled_effect(self, 5, 0.8f);
            break;
        case 0x163:
            play_colored_effect(self, 5, 0.8f, 0x805A5AFF, 0);
            break;
        case 0x2B4:
        case 0x2B5:
            play_colored_effect(self, 5, 0.8f, 0x80FF1F1F, 0);
            break;
        case 0x166:
        case 0x167:
            play_colored_paired_effect(self, 0xD, 0xE, 0x80FF0F0B, 0x80FF413D);
            break;
        case 0x168:
        case 0x169:
        case 0x143:
            play_colored_paired_effect(self, 0xD, 0xE, 0x800B0BFF, 0x803D3DFF);
            break;
        case 0x17C:
        case 0x17D:
            play_sound(self, 0x1EA);
            play_scaled_effect(self, 0x10, 0.3f);
            break;
        case 0x173:
        {
            s32 hp = read_character_hp(self->unk04->record);
            try_instant_defeat(self->unk04, 1, 0.0f);
            start_item_blast_on_all(self, 2, hp / 2, 0);
            break;
        }
        case 0x174:
        {
            s32 hp = read_character_hp(self->unk04->record);
            try_instant_defeat(self->unk04, 1, 0.0f);
            start_item_blast_on_all(self, 5, 0, hp / 20);
            break;
        }
        case 0x2B6:
            throw_item_ball(self, source, 0);
            break;
        }
    }

    if (notifies != 0)
    {
        apply_item_effect(self, message, target, source);
    }
}

struct Battle37B590Object2
{
    BattleIndexedData* unk00;
    BattleActor* unk04;
};

class Battle37B590Object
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual s32 func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

/**
 * @brief Show with a sound and an effect that an actor gets an item.
 * @param self Item effect player.
 * @param actor Actor that gets the item.
 * TODO: My guess is that this is for a new item; I only looked at its two callers.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void show_item_found(Battle37B590Object2* self, BattleActor* actor)
{
    self->unk04 = actor;
    resident_sound_play_at(g_sound, 0x1E2, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
    s32 model_data = battle_get_indexed_entry(self->unk00, 0xF);
    Battle37B590Object* effect = (Battle37B590Object*)new (0) BattleItemTimedEffect;

    if (effect != 0)
    {
        if (effect->func_slot5C(model_data, (s32)self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = 0.375f;
            return;
        }

        if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline LibCharacterRecord* get_record(BattleMagicScript* self)
{
    return self->unk04->record;
}

/**
 * @brief Change the HP and MP of the target by a share of their maximum.
 * @param self Item effect player.
 * @param hp_percent Percent of the maximum HP, negative to take them away.
 * @param mp_percent Percent of the maximum MP, negative to take them away.
 */
void change_hp_mp_by_percent(BattleMagicScript* self, s32 hp_percent, s32 mp_percent)
{
    LibCharacterRecord* record = get_record(self);
    s32 max_hp = character_max_hp(record);
    s32 max_mp = character_max_mp(record);
    s32 hp = max_hp / 100 * hp_percent;
    hp += max_hp % 100 * hp_percent / 100;
    s32 mp = max_mp / 100 * mp_percent;
    mp += max_mp % 100 * mp_percent / 100;
    change_hp_mp(self, hp, mp);
}
#pragma pop

/**
 * @brief Fill the fury of the target. With the given chance the target also loses half of its HP.
 * @param self Item effect player.
 * @param hp_loss_chance Chance in percent to lose half of the HP.
 */
void refill_fury(BattleMagicScript* self, u32 hp_loss_chance)
{
    if (!battle_actor_is_down(self->unk04))
    {
        if (resident_random_below(100) < hp_loss_chance)
        {
            if (character_hp(self->unk04->record) > 1)
            {
                change_hp_mp(self, -character_hp(self->unk04->record) / 2, 0);
            }
            else
            {
                goto block_16;
            }
        }
        else
        {
        block_16:
            resident_sound_play(g_sound, 0x1B4, 0, 0, 0x7F, 0x40, 0);
            play_line_to_actor(self->unk04, self->unk08);
        }

        LibCharacterRecord* record = self->unk04->record;
        float fury = 0.0625f * record->scaled_max_fury;
        fury *= 16.0f;
        fury = ee_max(fury, 0.0f);
        fury = ee_min(fury, 1600.0f);
        fury *= 0.0625f;
        float max_fury = 0.0625f * record->scaled_max_fury;

        if (!(fury <= max_fury))
        {
            fury = max_fury;
        }

        record->scaled_fury = 16.0f * fury;
    }
}

/**
 * @brief Change the HP and MP of the target, play the matching sound and count a loss for the trophies.
 * @param self Item effect player.
 * @param hp_change HP to add, negative for damage.
 * @param mp_change MP to add, negative for damage.
 */
void change_hp_mp(BattleMagicScript* self, s32 hp_change, s32 mp_change)
{
    if (!battle_actor_is_down(self->unk04))
    {
        hp_change += 0x1E4;
        mp_change += 0x129;

        if (hp_change > 0x18883)
        {
            hp_change = 0x18883;
        }

        if (mp_change > 0x187C8)
        {
            mp_change = 0x187C8;
        }

        if (hp_change <= -0x184BC)
        {
            hp_change = -0x184BB;
        }

        if (mp_change <= -0x18577)
        {
            mp_change = -0x18576;
        }

        s32 hp_gain = hp_change - 0x1E4;

        if (hp_gain != 0)
        {
            lose_hp(self->unk04, -hp_gain, 1, 0, 0);
        }

        s32 mp_gain = mp_change - 0x129;

        if (mp_gain != 0)
        {
            lose_mp(self->unk04, -mp_gain, 1, 0, 0);
        }

        if (hp_change - 0x1E4 > 0 || mp_change - 0x129 > 0)
        {
            resident_sound_play(g_sound, 0x1B4, 0, 0, 0x7F, 0x40, 0);
            play_line_to_actor(self->unk04, self->unk08);
        }
        else
        {
            resident_sound_play(g_sound, 0x1B6, 0, 0, 0x7F, 0x40, 0);
            react_to_item_damage((BattleMagicScript*)(Battle37BD80Object2*)self, -(hp_change - 0x1E4 + (mp_change - 0x129)));
            BattleTrophies* trophies = g_battle->status->trophies;

            if (battle_get_side(self->unk04, 0) == 0)
            {
                if (trophies != 0)
                {
                    count_damage_taken(trophies, self->unk04, -(hp_change - 0x1E4), -(mp_change - 0x129), 0);
                }
            }
            else
            {
                if (trophies != 0)
                {
                    BattleActor* actor = self->unk04;
                    check_damage_trophies(trophies, -(hp_change - 0x1E4), -(mp_change - 0x129), 4, 0, self->unk08, actor, &actor->position,
                                          actor->unk543_bits.is_countered != 0);
                }

                self->unk04->unk543_bits.is_countered = 0;
            }
        }
    }
}

/**
 * @brief Shake the pad of the player who controls the target and play the voice of a hurt character.
 * @param self Item effect player.
 * @param damage HP and MP lost. Below zero only the voice may play.
 */
void react_to_item_damage(BattleMagicScript* self, s32 damage)
{
    if (damage >= 0)
    {
        s32 motor_player = 0;

        if (g_battle->unk2c_bits.is_versus == 0)
        {
            if (g_battle->status->controlled_member == self->unk04->battle_slot)
            {
                motor_player = 1;
            }
        }
        else
        {
            u8 controller = self->unk04->controller;

            if (controller == 0)
            {
                motor_player = 1;
            }
            else if (controller == 1)
            {
                motor_player = 2;
            }
        }

        if (motor_player != 0)
        {
            start_pad_motor_fade(g_battle->pads, motor_player - 1, 1, 0xFF, 0, 10);
        }

        BattleActor* actor = self->unk04;

        if (actor->record->stat_limit_type == 0)
        {
            play_damage_voice(actor, damage);
        }
    }
}

/**
 * @brief Apply the effect of an item to an actor: HP and MP, cures, revival, protection, status changes or an instant defeat.
 * @param self Item effect player.
 * @param effect_id Number of the item effect.
 * @param target Actor that is changed.
 * @param source Actor that used the item.
 */
void apply_item_effect(BattleMagicScript* self, s32 effect_id, BattleActor* target, void* source)
{
    self->unk04 = target;
    self->unk08 = (BattleActor*)source;

    switch (effect_id)
    {
    case 0x20F:
    case 0x210:
    case 0x211:
        change_hp_mp_by_percent(self, 10, 0);
        return;
    case 1:
    case 530:
    case 0x213:
    case 0x2B1:
        change_hp_mp_by_percent(self, 30, 0);
        return;
    case 2:
    case 0x214:
    case 0x215:
        change_hp_mp_by_percent(self, 50, 0);
        return;
    case 690:
        change_hp_mp_by_percent(self, 60, 0);
        return;
    case 3:
    case 0x216:
    case 0x217:
        change_hp_mp_by_percent(self, 70, 0);
        return;
    case 4:
    case 0x218:
    case 0x219:
    case 0x2B3:
        change_hp_mp_by_percent(self, 90, 0);
        return;
    case 5:
        change_hp_mp_by_percent(self, 100, 0);
        return;
    case 0x21A:
    case 0x21B:
    case 540:
        change_hp_mp_by_percent(self, 0, 10);
        return;
    case 6:
    case 0x21D:
    case 0x21E:
        change_hp_mp_by_percent(self, 0, 30);
        return;
    case 7:
    case 0x21F:
    case 0x220:
        change_hp_mp_by_percent(self, 0, 50);
        return;
    case 8:
    case 0x221:
    case 0x222:
        change_hp_mp_by_percent(self, 0, 70);
        return;
    case 9:
    case 0x223:
    case 0x224:
        change_hp_mp_by_percent(self, 0, 90);
        return;
    case 10:
        change_hp_mp_by_percent(self, 0, 100);
        return;
    case 0xB:
    case 0x225:
    case 550:
        change_hp_mp_by_percent(self, 30, 30);
        return;
    case 0xC:
    case 0x227:
    case 0x228:
        change_hp_mp_by_percent(self, 50, 50);
        return;
    case 0xD:
    case 0x229:
    case 0x22A:
        change_hp_mp_by_percent(self, 70, 70);
        return;
    case 0xE:
    case 0x22B:
    case 0x22C:
        change_hp_mp_by_percent(self, 90, 90);
        return;
    case 0xF:
        change_hp_mp_by_percent(self, 100, 100);
        return;
    case 0x1B0:
    case 0x296:
        change_hp_mp(self, 20, 0);
        return;
    case 0x1B1:
    case 0x297:
        change_hp_mp(self, 50, 0);
        return;
    case 0x1B2:
        change_hp_mp(self, 100, 0);
        return;
    case 0x1B3:
        change_hp_mp(self, 500, 0);
        return;
    case 0x130:
        refill_fury(self, 10);
        return;
    case 0x131:
        refill_fury(self, 20);
        return;
    case 0x132:
        refill_fury(self, 50);
        return;
    case 0x166:
        change_hp_mp(self, -100, 0);
        return;
    case 0x167:
        change_hp_mp(self, -500, 0);
        return;
    case 360:
        change_hp_mp(self, 0, -10);
        return;
    case 0x169:
        change_hp_mp(self, 0, -50);
        return;
    case 0x143:
        change_hp_mp_by_percent(self, 0, -90);
        return;
    case 0x10:
    case 0x11:
        cure_poison(target, 0);
        play_line_to_actor(target, (BattleActor*)source);
        return;
    case 0x12:
    case 0x13:
        cure_paralysis(target, 0);
        play_line_to_actor(target, (BattleActor*)source);
        return;
    case 20:
    case 0x15:
        cure_petrification(target);
        play_line_to_actor(target, (BattleActor*)source);
        return;
    case 0x16:
    case 0x17:
        end_freeze((Battle293880Object3*)target, 0, 0);
        play_line_to_actor(target, (BattleActor*)source);
        return;
    case 0x18:
    case 0x19:
        cure_silence(target);
        play_line_to_actor(target, (BattleActor*)source);
        return;
    case 240:
        end_stun(target, 0);
        play_line_to_actor(target, (BattleActor*)source);
        return;
    case 0x1A:
    case 30:
        if (battle_actor_is_down(target))
        {
            revive_actor((Battle2AAB30Object4*)target, 0.3f, 0.3f);
            play_line_to_actor(target, (BattleActor*)source);
        }

        return;
    case 0x1B:
        if (battle_actor_is_down(target))
        {
            revive_actor((Battle2AAB30Object4*)target, 0.6f, 0.6f);
            play_line_to_actor(target, (BattleActor*)source);
        }

        return;
    case 0x1C:
        if (battle_actor_is_down(target))
        {
            revive_actor((Battle2AAB30Object4*)target, 0.9f, 0.9f);
            play_line_to_actor(target, (BattleActor*)source);
        }

        return;
    case 0x1D:
        if (battle_actor_is_down(target))
        {
            revive_actor((Battle2AAB30Object4*)target, 1.0f, 1.0f);
            play_line_to_actor(target, (BattleActor*)source);
        }

        return;
    case 0x1F:
        if (battle_actor_is_down(target))
        {
            revive_actor((Battle2AAB30Object4*)target, 0.5f, 0.5f);
            play_line_to_actor(target, (BattleActor*)source);
        }

        return;
    case 0x20:
        if (battle_actor_is_down(target))
        {
            revive_actor((Battle2AAB30Object4*)target, 0.7f, 0.7f);
            play_line_to_actor(target, (BattleActor*)source);
        }

        return;
    case 290:
        stun_actor((Battle294AA0Object3*)target, 0, 0);
        return;
    case 0x160:
        poison_actor((Battle292EA0Object2*)target, 0);
        react_to_item_damage((BattleMagicScript*)(Battle37BD80Object2*)self, 0);
        return;
    case 0x161:
        paralyze_actor((Battle294670Object2*)target, 0);
        return;
    case 0x162:
        petrify_actor((Battle293600Object2*)target, 0);
        return;
    case 0x163:
        freeze_actor((Battle293B60Object4*)target, 0);
        return;
    case 0x98:
        if (is_status_immune((const BattleObjectB84*)self->unk04) || g_battle->unk2c_bits.bit6 != 0 || is_actor_invincible(self->unk04) != 0 ||
            self->unk04->factor_flags & 0x100000 || resident_random_below(100) > 50)
        {
            self->unk04->unk543_bits.is_countered = 0;
        }
        else
        {
            try_instant_defeat(self->unk04, 1, 0.0f);
        }

        return;
    case 0x99:
        if (is_status_immune((const BattleObjectB84*)self->unk04) || g_battle->unk2c_bits.bit6 != 0 || is_actor_invincible(self->unk04) != 0 ||
            self->unk04->factor_flags & 0x100000 || resident_random_below(100) > 50)
        {
            self->unk04->unk543_bits.is_countered = 0;
        }
        else
        {
            try_instant_defeat(self->unk04, 1, 0.1f);
        }

        return;
    case 0x9A:
        if (is_status_immune((const BattleObjectB84*)self->unk04) || g_battle->unk2c_bits.bit6 != 0 || is_actor_invincible(self->unk04) != 0 ||
            self->unk04->factor_flags & 0x100000 || resident_random_below(100) > 50)
        {
            self->unk04->unk543_bits.is_countered = 0;
        }
        else
        {
            try_instant_defeat(self->unk04, 1, 0.2f);
        }

        return;
    case 0x164:
        try_instant_defeat(target, 0, 0.5f);
        return;
    case 0xF1:
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
        start_item_effect(target, effect_id);
        return;
    case 0x102:
    case 0x284:
    case 0x285:
        start_item_effect(target, 0x102);
        return;
    case 0x103:
        start_item_effect(target, effect_id);
        return;
    case 0xFC:
    case 640:
    case 0x281:
        start_item_effect(target, 0xFC);
        return;
    case 0xFF:
    case 0x282:
    case 0x283:
        start_item_effect(target, 0xFF);
        return;
    case 0xFD:
    case 0xFE:
    case 0x100:
    case 0x101:
        start_item_effect(target, effect_id);
        return;
    case 260:
    case 0x105:
    case 0x106:
    case 0x107:
    case 0x108:
    case 0x109:
        start_item_effect(target, effect_id);
        return;
    case 0x113:
    case 0x114:
    case 0x115:
        start_item_effect(target, effect_id);
        return;
    case 0x2B4:
    case 0x2B5:
        start_item_effect(target, effect_id);
        return;
    }
}
