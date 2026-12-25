#include "overlays/3454-00/interface/battle_kernel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/interface/battle_end.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/system/select_target.h"
#include "overlays/3454-00/system/versus_result.h"
#include "overlays/3454-00/system/versus_timer.h"

class BattleActor;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle1F6910Object;
struct Battle20EFD0Object3;
struct Battle20EFD0Object8;
struct Battle20EFD0Object9;
struct Battle21C310Object3;
class Battle21C440Object11;
struct Battle21C440Object14;
struct Battle21C440Object15;
struct Battle21C440Object2;
struct Battle21C440Object5;
class Battle21CA70Object;
struct Battle21CB70Object;
struct Battle21CC20Object10;
struct Battle21CC20Object11;
struct Battle21CF80Object;
class Battle21CF80Object2;
struct Battle21CF80Object3;
class Battle21CF80Object4;
struct Battle21D180Object;
struct Battle21D180Object10;
struct Battle21D180Object7;
struct Battle21D180Object9;
struct Battle21D680Object;
struct Battle21D680Object3;
struct Battle21D990Object;
struct Battle21D990Object3;
struct Battle21DCB0Object;
struct Battle21DCB0Object2;
struct Battle21DCB0Object3;
struct Battle21DE40Object12;
struct Battle21DE40Object13;
struct Battle21DE40Object2;
struct Battle21DE40Object3;
struct Battle21DE40Object4;
struct Battle21E410Object;
struct Battle21E570Object;
struct Battle21E710Object14;
struct Battle21E710Object15;
class Battle21E710Object2;
struct Battle21E710Object7;
struct Battle21E710Object9;
class Battle21F1B0Object10;
class Battle21F1B0Object11;
struct Battle21F1B0Object12;
struct Battle21F1B0Object13;
struct Battle21F1B0Object4;
struct Battle21F1B0Object5;
struct Battle21F1B0Object6;
class Battle21F1B0Object7;
class Battle21F1B0Object8;
class Battle21F1B0Object9;
struct Battle21F460Object10;
struct Battle21F460Object11;
struct Battle21F460Object12;
struct Battle21F460Object2;
struct Battle21FBA0Object12;
class Battle21FBA0Object5;
struct Battle21FBA0Object6;
struct Battle21FBA0Object7;
class Battle21FBA0Object8;
struct Battle2200F0Object11;
struct Battle2200F0Object5;
struct Battle242570Object5;
struct Battle244290Object2;
struct Battle2492C0Object6;
struct Battle24FE90Object;
struct Battle264E00Object;
struct Battle273110Object4;
struct Battle273110Object5;
struct Battle273450Object;
struct Battle274900Object2;
class Battle2A0720Object4;
struct BattleObjectB84;

extern u8 D_15D360[];
extern u8 D_15DA40[];
extern u8 D_1B60F8[4];
extern u8 D_1B60FC[4];
extern ItemCreationAllocationRecord* D_1B64F8;
extern u8 D_3DC9C0[];

void func_0011EE00(s32 value0, void* object1);

s32 func_004081D0(s32 value0);

float func_004CCBE0(void* object0, void* object1);

/** Pack a corner given in fixed-point units. */
#define PACK_WINDOW_POSITION(x, y) ((s64)(x) | (s64)(y) << 16 | (s64)0xFFF43D << 32)

/** Mix one channel of two packed colors, eighteen steps apart. */
#define MIX_CHANNEL(from, to, shift, step) (((*(from) >> (shift)) & 0xFF) + (step) * (s32)(((*(to) >> (shift)) & 0xFF) - ((*(from) >> (shift)) & 0xFF)) / 18)

struct Battle20EFD0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle20EFD0Pad
{
    u8 unk00[0x20];
    s32 unk20;
    s32 unk24;
    u8 unk28[0x1C];
};

struct Battle20EFD0Object
{
    Battle20EFD0Pad* unk00;
    u8 unk04[0x14];
    Battle20EFD0Object8* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle20EFD0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x37];
    s32 unk64;
    Battle20EFD0Object9* unk68;
    u8 unk6c[0x4];
    Battle20EFD0Object3* unk70;
};

/** Test whether a character can't be picked: a fallen enemy, or a fallen ally while the manager allows them. */
#define IS_SKIPPED(character)                                                                                                                                  \
    ((battle_get_side((BattleActor*)character, 0) == 1 ||                                                                                                      \
      (((Battle20EFD0Object*)g_battle)->unk2c_bits.bit7 != 0 && battle_get_side((BattleActor*)character, 0) == 0)) &&                                          \
     battle_actor_is_down((BattleActor*)character))

/**
 * @brief Read the newly pressed buttons of a controller.
 * @param manager Battle manager.
 * @param port Controller number.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const Battle20EFD0Object* manager, s32 port)
{
    return manager->unk00[port].unk20 & manager->unk00[port].unk24;
}

/**
 * @brief Return the active pressed buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const BattlePads* pads, const s32& index)
{
    return pads->pads[index].pressed & pads->pads[index].button_mask;
}

/**
 * @brief Return the active held buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 held_buttons(s32 index, const BattlePads* pads)
{
    return pads->pads[index].held & pads->pads[index].button_mask;
}

s32 func_00100AC0(u32 value0, s32 value1);

class Battle21C310Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0x30];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    u8 unk114[0x11];
    s8 unk125;
};

struct Battle21C310Object4
{
    s32 unk00;
    float unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle21C310Object3
{
    u8 unk00[0x30];
    Battle21C310Object* unk30;
};

/**
 * @brief Darken the screen behind the versus pause.
 * @param self Pause of a versus battle; it keeps the fade, or 0 when it could not be made.
 */
void create_pause_fade(Battle21C310Object3* self)
{
    Battle21C310Object4 settings;
    Battle21C310Object* allocated = (Battle21C310Object*)new (0) BattleScreenFade(10);
    Battle21C310Object* fade = allocated;

    if (fade != 0)
    {
        settings.unk04 = 32.0f;
        settings.unk00 = 2;
        settings.unk08 = 0x68000000;
        settings.unk10 = 0;
        settings.unk14 = 600.0f;
        settings.unk18 = 0;
        settings.unk1c = -1.0f;
        settings.unk20 = 0;
        settings.unk0c = 0;

        if (set_up_screen_fade((Battle24FE90Object*)fade, &settings, 0xFFF861, 2) != 0)
        {
            ((LibRenderer*)g_renderer)->insert_node_after(g_renderer, fade, -1);
        }
        else
        {
            if (fade != 0)
            {
                fade->func_slot08(1);
            }

            fade = 0;
        }
    }

    self->unk30 = fade;
}

struct Battle21C440ObjectBits2d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 2;
    u8 bit5 : 3;
};

struct Battle21C440Object
{
    BattlePads* unk00;
    Battle21C440Object14* unk04;
    u8 unk08[0x10];
    Battle21C440Object15* unk18;
    u8 unk1c[0x11];
    union
    {
    u8 unk2d;
    Battle21C440ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x2A];
    float unk58;
    u8 unk5c[0xC];
    Battle21C440Object2* unk68;
};

struct Battle21C440Object2Bits3
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle21C440Object2Bits7
{
    u8 bit0 : 3;
    u8 bit3 : 5;
};

struct Battle21C440Object2
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    union
    {
    u8 unk03;
    Battle21C440Object2Bits3 unk03_bits;
    };
    u8 unk04[0x3];
    union
    {
    u8 unk07;
    Battle21C440Object2Bits7 unk07_bits;
    };
    u8 unk08[0xFC];
    s32 unk104;
};

class Battle21C440Object13
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    u8 unk18[0xC];
    s32 unk24;
    LibTextWidget* unk28[2];
    Battle21C440Object11* unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    float unk40;
    u16 unk44;
};

struct Battle21C440Object3
{
    u8 unk00[0x1C];
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle21C440Object4
{
    u8 unk00[0x5FF];
    s8 unk5ff;
};

struct Battle21C440Object15
{
    u8 unk00[0x18];
    Battle21C440Object5* unk18;
    u8 unk1c[0xB0];
    void* unkcc;
};

struct Battle21C440Object16
{
    u8 unk00[0x8];
};

struct Battle21C440Object17
{
    s8 unk00;
    s8 unk01;
};

struct Battle21C440Object5
{
    u8 unk00[0xA0];
    float unka0[10][2];
    u8 unkf0[0x7];
    u8 unkf7[4];
    u8 unkfb[2][2];
};

struct Battle21C440Object6
{
    s32 unk00;
    s32 unk04;
};

struct Battle21C440Object9
{
    s32 unk00;
    u8 unk04[0xC];
    s32 unk10;
};

struct Battle21C440Object14
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle21C440Object10
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
};

class Battle21C440Object11
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle21C440Object12
{
    s32 unk00;
    s32 unk04;
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Read the frame time of the battle clock.
 * @param battle Battle state.
 * @return Frame time in ticks.
 */
static inline float ticks_of(const Battle21C440Object* battle)
{
    return battle->unk58;
}

/**
 * @brief Return the buttons of a mask that went down on a pad.
 * @param mask Buttons to look for.
 * @param index Pad index.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 pressed_buttons(s32 mask, s32 index, const BattlePads* pads)
{
    return pads->pads[index].pressed & pads->pads[index].button_mask & mask;
}

/**
 * @brief Return the held buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 held_buttons(const BattlePads* pads, const s32& index)
{
    return pads->pads[index].held & pads->pads[index].button_mask;
}

/**
 * @brief Check whether any button of a mask is set.
 * @param mask Buttons to look for.
 * @param buttons Button bits.
 * @return Whether one of them is set.
 */
static inline bool has_button(s32 mask, s32 buttons)
{
    return (buttons & mask) != 0;
}

/**
 * @brief Return how far a fade moves this frame.
 * @param ticks Frame time in ticks.
 * @param speed Speed per tick.
 * @return Distance.
 */
static inline float fade_step(const float ticks, float speed)
{
    return speed * ticks;
}

/**
 * @brief Clear the hold times of a slot and lock it.
 * @param stage Stage state.
 * @param slot Slot index.
 */
static inline void lock_slot(Battle21C440Object15* stage, s32 slot)
{
    Battle21C440Object5* slots = stage->unk18;
    float (*all)[2] = slots->unka0;
    u8(*flags)[2] = slots->unkfb;
    float* times = all[slot];
    u8* held = flags[slot];

    for (s32 i = 0; i < 2; i++)
    {
        times[i] = 0.0f;
        held[i] = 0;
    }

    slots->unkf7[slot] = 1;
}

/**
 * @brief Run the pause of a versus battle: wait for a player to pause, show the blinking texts, then resume, or quit
 *        when the player keeps the cancel button held for 50 ticks.
 * @param self Pause of a versus battle.
 */
void update_versus_pause(Battle21C440Object13* self)
{
    if (((Battle21C440Object*)g_battle)->unk68->unk02 & 8)
    {
        return;
    }

    if (((Battle21C440Object*)g_battle)->unk68->unk01 >= 5)
    {
        func_004D65C0(self);
        self->func_slot10();
        return;
    }

    switch (self->unk14)
    {
    case 0:
    {
        self->unk24 = -1;
        s32 count = ((Battle21C440Object*)g_battle)->unk2d_bits.bit3 >= 2 ? 2 : 1;

        for (s32 i = 0; i < count; i++)
        {
            if (pressed_buttons(self->unk44 | 8, i, g_battle->pads))
            {
                self->unk24 = i;
            }
        }

        if (self->unk24 >= 0)
        {
            ((Battle21C440Object*)g_battle)->unk68->unk03 |= 1;
            g_field_runtime->unk5ff = 0;
            lock_slot(((Battle21C440Object*)g_battle)->unk18, self->unk24);
            create_pause_fade((Battle21C310Object3*)self);
            func_00112400(D_1B65F8, 0xE, 0, 0, 0x7F, 0x40, 0);
            self->unk3c = 0;
            self->unk34 = 0.0f;
            self->unk38 = 128.0f;
            self->unk40 = 0.0f;
            self->unk14++;
        }

        break;
    }

    case 1:
    {
        void* container = ((Battle21C440Object*)g_battle)->unk18->unkcc;

        if (container != 0)
        {
            for (s32 i = 0; i < 2; i++)
            {
                LibTextWidget* label = new (0) LibTextWidget;

                if (label != 0)
                {
                    label->init_resource_rectangle(-512.0f, -60.0f + i * 60, 0.0f, 0.0f, ((Battle21C440Object*)g_battle)->unk68->unk104, i + 0x13, 1);
                    label->unk88 = 1.0f;
                    label->needs_redraw = 1;
                    func_004C6190(container, label);
                    self->unk28[i] = label;
                }
            }
        }

        self->unk14++;
        break;
    }

    case 2:
    {
        switch (self->unk3c)
        {
        case 0:
            self->unk34 += ticks_of(((Battle21C440Object*)g_battle));

            if (!(self->unk34 <= 75.0f))
            {
                self->unk34 = 0.0f;
                self->unk3c++;
            }

            break;
        case 1:
            self->unk38 -= fade_step(((Battle21C440Object*)g_battle)->unk58, 16.0f);

            if (self->unk38 <= 0.0f)
            {
                self->unk38 = 0.0f;
                self->unk3c++;
            }

            break;
        case 2:
            self->unk34 += ticks_of(((Battle21C440Object*)g_battle));

            if (!(self->unk34 <= 25.0f))
            {
                self->unk34 = 0.0f;
                self->unk3c++;
            }

            break;
        default:
            self->unk38 += fade_step(((Battle21C440Object*)g_battle)->unk58, 13.0f);

            if (!(self->unk38 < 128.0f))
            {
                self->unk38 = 128.0f;
                self->unk3c = 0;
            }

            break;
        }

        LibTextWidget* shown = self->unk28[0];

        if (shown != 0)
        {
            shown->draw_alpha = self->unk38;
            shown->needs_redraw = 1;
        }

        if (has_button(((Battle21C440Object*)g_battle)->unk04->unk02, held_buttons(g_battle->pads, self->unk24)))
        {
            self->unk40 += ((Battle21C440Object*)g_battle)->unk58;
        }
        else
        {
            self->unk40 = 0.0f;
        }

        bool closing = false;
        s32 quit;

        if (!(self->unk40 < 50.0f))
        {
            quit = closing = true;
        }
        else if ((self->unk44 | 8) & pressed_buttons(g_battle->pads, self->unk24))
        {
            closing = true;
            quit = 0;
        }

        if (closing)
        {
            Battle21C440Object11* window = self->unk30;

            if (window != 0 && window != 0)
            {
                func_004D65C0(window);
                self->unk30->func_slot10();
                self->unk30 = 0;
            }

            g_field_runtime->unk5ff = 1;
            ((Battle21C440Object*)g_battle)->unk68->unk03 &= ~1;

            for (s32 i = 0; i < 2; i++)
            {
                LibTextWidget* label = self->unk28[i];

                if (label != 0)
                {
                    func_0011ED90(D_1B65F4, label);
                    self->unk28[i] = 0;
                }
            }

            if (quit != 0)
            {
                ((Battle21C440Object*)g_battle)->unk2d_bits.bit1 = 1;
                ((Battle21C440Object*)g_battle)->unk68->unk07_bits.bit0 = 3;
                ((Battle21C440Object*)g_battle)->unk68->unk01 = 6;
                func_00112400(D_1B65F8, 2, 0, 0, 0x7F, 0x40, 0);
            }

            lock_slot(((Battle21C440Object*)g_battle)->unk18, self->unk24);
            self->unk14++;
        }

        break;
    }

    default:
        self->unk14 = 0;
        break;
    }
}

struct Battle21CA70Object2
{
    s32 unk00;
    u8 unk04[0x24];
    s32 unk28[2];
    Battle21CA70Object* unk30;
};

class Battle21CA70Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Destroy the versus pause with its two texts and its fade.
 * @param self Pause of a versus battle, may be null.
 * @param free_memory Above zero to free the memory as well.
 * @return The pause.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_versus_pause(Battle21CA70Object2* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D360;

        for (s32 i = 0; i < 2; i++)
        {
            void* label = (void*)self->unk28[i];

            if (label != 0)
            {
                resident_enqueue_object(g_resident_release_queues, label);
            }
        }

        Battle21CA70Object* fade = self->unk30;

        if (fade != 0)
        {
            lib_object_detach_owner(fade);
            self->unk30->func_slot10();
            self->unk30 = 0;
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

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle21CB70Object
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
    u8 unk24[0x4];
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0x10];
    u16 unk44;
};

/**
 * @brief Construct the versus pause, waiting for a player to press start or the menu button.
 * @param self Pause of a versus battle.
 * @return The pause.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_versus_pause(Battle21CB70Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15D360;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk30 = 0;
    self->unk44 = g_battle->settings->unk04;
    return self;
}

struct Battle21CBF0Object
{
    u8 unk00[0xA0];
    s32 unka0;
    s32 unka4;
};

struct Battle21CBF0Object2
{
    u8 unk00[0xF7];
    s8 unkf7[4];
    s8 unkfb;
    s8 unkfc;
};

/**
 * @brief Forget how long a player's attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 * @param player Player, 0 or 1.
 */
void reset_attack_input(Battle21CBF0Object2* kernel, void* player)
{
    s32 time_offset = (s32)player * 8;
    Battle21CBF0Object* times = (Battle21CBF0Object*)(time_offset + (s32)kernel);
    times->unka0 = 0;
    s32 flag_offset = (s32)player * 2;
    Battle21CBF0Object2* flags = kernel;
    flags = (Battle21CBF0Object2*)(flag_offset + (s32)flags);
    flags->unkfb = 0;
    times->unka4 = 0;
    flags->unkfc = 0;
    kernel->unkf7[(s32)player] = 1;
}

struct Battle21CC20Object15
{
    u8 unk00[0x108];
    BattleData_18_108* unk108;
};

struct Battle21CC20Object16
{
    u8 unk00[0xF0];
    BattleTrophies* unkf0;
};

struct Battle21CC20Object2
{
    u8 unk00[0x18];
    Battle21CC20Object15* unk18;
    u8 unk1c[0x38];
    float unk54;
    u8 unk58[0x10];
    Battle21CC20Object16* unk68;
};

struct Battle21CC20Object10
{
    u8 unk00[0x74];
    s32 unk74[6];
    s32 unk8c[2];
    s32 unk94[2];
    u8 unk9c[0x4];
    float unka0[8][2];
    u8 unke0[0x4];
    u16 unke4;
    u16 unke6;
    u8 unke8[0xF];
    u8 unkf7[2];
    u8 unkf9[2];
    u8 unkfb[2][2];
};

struct Battle21CC20Object11
{
    u8 unk00[0xD50];
    s32 unkd50;
};

/** Values of one slot; each is an array with an entry per slot. */

s32 select_slot_ability(void* object0, u8 value1, s32 value2, s32 value3);

void press_player_buttons(void* object0, u8 value1);

struct Battle21CC20Slot
{
    u8 unk00[0x74];
    s32 skill;
    u8 unk78[0x14];
    s32 held;
    u8 unk90[0x4];
    s32 pressed;
};

/**
 * @brief Return a slot's values.
 * @param self Object.
 * @param offset Slot number times four.
 * @return Slot values.
 */
static inline const Battle21CC20Slot* slot_at(const Battle21CC20Object10* self, s32 offset)
{
    return (const Battle21CC20Slot*)((const u8*)self + offset);
}

/**
 * @brief Test a button mask.
 * @param mask Buttons of a slot.
 * @param buttons Buttons that are down.
 * @return Whether they share a button.
 */
static inline bool has_button_21CC20(s32 mask, s32 buttons)
{
    return (mask & buttons) != 0;
}

/**
 * @brief Return the flag of a slot.
 * @param flags Flags, one per slot.
 * @param slot Slot number.
 * @return Flag.
 */
static inline u8* flag_at(u8* flags, s32 slot)
{
    return &flags[slot];
}

/**
 * @brief Turn a player's light and heavy attack buttons into short and long presses and hand them to the actor. A
 *        button held for less than 11 frames counts as short when it is released.
 * @param self Battle kernel.
 * @param slot Player, 0 or 1.
 * @param actor Actor the player controls.
 */
void handle_attack_buttons(Battle21CC20Object10* self, s32 slot, Battle21CC20Object11* actor)
{
    // TODO: I guessed the byte offset; indexing the arrays gives other registers.
    s32 offset = slot * 4;

    if (*(s32*)(offset + (u8*)self->unk8c) & (self->unke4 | self->unke6))
    {
        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0 && trophies->is_disabled == 0)
        {
            trophies->unk16 = 1;
        }
    }

    if (self->unkf7[slot] != 0 && (*(s32*)(offset + (u8*)self->unk8c) & (self->unke4 | self->unke6)))
    {
        return;
    }

    self->unkf7[slot] = 0;
    self->unkf9[slot] = 0;
    u8* used = flag_at(self->unkf9, slot);

    for (s32 i = 0; i < 2; i++)
    {
        s32 buttons;
        u8 flags = 0;

        if (i == 0)
        {
            buttons = self->unke4;
        }
        else
        {
            buttons = self->unke6;
        }

        float held = self->unka0[slot][i];

        if (has_button_21CC20(slot_at(self, offset)->held, buttons))
        {
            held += g_battle->frame_step;

            if (i == 0)
            {
                flags |= 0x14;
            }
            else
            {
                flags |= 0x28;
            }

            if (select_slot_ability(actor, flags, slot_at(self, offset)->skill, 0) == 3 && (has_button_21CC20(slot_at(self, offset)->pressed, buttons)))
            {
                if (i == 0)
                {
                    self->unkfb[slot][i] = 1;
                    held = 0.0f;
                    flags |= 1;
                }
                else
                {
                    self->unkfb[slot][i] = 1;
                    held = 0.0f;
                    flags |= 2;
                }
            }

            if (held < 11.0f)
            {
                if (i == 0)
                {
                    flags &= ~4;
                }
                else
                {
                    flags &= ~8;
                }
            }
        }
        else
        {
            if (!(held < 1.0f) && held <= 11.0f && (self->unkfb[slot][i] == 0 || (has_button_21CC20(slot_at(self, offset)->pressed, buttons))))
            {
                if (i == 0)
                {
                    flags |= 1;
                }
                else
                {
                    flags |= 2;
                }
            }

            self->unkfb[slot][i] = 0;
            held = 0.0f;
        }

        BattleData_18_108* tutorial = g_battle->app->tutorial;

        if (tutorial != 0)
        {
            u32 blocked = tutorial->unk18;

            if (blocked & 2)
            {
                flags &= ~1;
            }

            if (blocked & 4)
            {
                flags &= ~2;
            }

            if (blocked & 8)
            {
                flags &= ~0xC;
            }
        }

        self->unka0[slot][i] = held;

        if (flags)
        {
            BattleData_18_108* prompt = g_battle->app->tutorial;

            if (prompt != 0 && prompt->unk16 == 9 && (flags & 3))
            {
                prompt->unk16 = 0;
            }

            actor->unkd50 = self->unk74[slot];
            press_player_buttons(actor, flags);
            *used = 1;
            return;
        }
    }
}

struct Battle21CF80Object3
{
    FieldVec4A unk00;
};

class Battle21CF80Object2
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

    virtual void func_slot88(s32 value0, void* value1);

    u8 unk04[0x8C];
    u8 unk90[1];
};

struct Battle21CF80Object
{
    u8 unk00[0x54];
    Battle21CF80Object4* unk54;
};

class Battle21CF80Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C(void* value0);
};

/**
 * @brief Start a dodge when the stick points backwards or sideways from the way the actor faces.
 * @param self Battle kernel.
 * @param actor Actor to move.
 * @param stick Direction of the stick, relative to the camera.
 * @return One when a dodge was started, else zero.
 */
s32 try_dodge(Battle21CF80Object* self, Battle21CF80Object2* actor, Battle21CF80Object3* stick)
{
    FieldVec4A facing;
    FieldVec4A direction;
    bool can_dodge;
    s32 motion;
    direction = stick->unk00;
    func_004CCBE0(actor->unk90, &facing);
    self->unk54->func_slot1C(&direction);
    float turn = atan2f(direction.z, direction.x) - atan2f(facing.z, facing.x);

    if (!(turn < 3.1415927f))
    {
        turn -= 6.2831855f;
    }
    else if (turn <= -3.1415927f)
    {
        turn += 6.2831855f;
    }

    float angle = ee_abs(turn);
    can_dodge = 0;

    if (!(angle <= 2.3561945f))
    {
        can_dodge = 1;
        motion = 0xC;
    }
    else
    {

        if (!(turn < 1.134464f) && turn <= 2.3561945f)
        {
            can_dodge = 1;
            motion = 0xD;
        }
        else if (turn <= -1.1170107f && !(turn < -2.3561945f))
        {
            can_dodge = 1;
            motion = 0xE;
        }
    }

    if (can_dodge)
    {
        func_004CF5E0(&direction);
        direction.x *= 22.0f;
        direction.y = -7.5f;
        direction.z *= 22.0f;
        actor->func_slot88(motion, &direction);
        return 1;
    }

    return 0;
}

/**
 * @brief Answer a dodge without doing anything, for actors that can't dodge.
 * @return Always zero.
 */
s32 BattleActor::start_dodge(s32, void*)
{
    return 0;
}

struct Battle21D180Object9
{
    u8 unk00[0x1F0];
    u8 unk1f0[832];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x2C];
    u8 unk55e;
    u8 unk55f[0x4E1];
    FieldVec4A unka40;
    u8 unka50[0x134];
    Battle21D180Object* unkb84;
};

struct Battle21D180Object
{
    u8 unk00[0x8];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x78];
    s32 unk88;
    u8 unk8c[0x1C];
    s32 unka8;
};

struct Battle21D180Object4
{
    u8 unk00[0x8];
    s32 unk08;
    s32 unk0c;
};

struct Battle21D180Object7
{
    u8 unk00[0x14];
    Battle21D180Object4 unk14[4];
    u8 unk54[0x38];
    s32 unk8c[2];
    s32 unk94[2];
    u8 unk9c[0x59];
    s8 unkf5[2];
};

struct Battle21D180Object10Bits25
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21D180Object10
{
    u8 unk00[0x25];
    union
    {
    u8 unk25;
    Battle21D180Object10Bits25 unk25_bits;
    };
};

/**
 * @brief Read the status flags of a character record.
 * @param record Character record.
 * @return Status flags, or 5 when the record's checksum is wrong.
 */
static inline s32 status_flags(const Battle21D180Object* record)
{
    if (record->unk88 != (record->unka8 ^ (record->unk0c ^ (record->unk08 + record->unka8))))
    {
        return 5;
    }

    return record->unk08 ^ 0x7DE3F7E3;
}

/**
 * @brief Clear a direction.
 * @param direction Direction to clear.
 */
static inline void reset_direction(FieldVec4A* direction)
{
    clear_vector((LibVector4*)direction);
    direction->w = 1.0f;
}

/**
 * @brief Move an actor by a player's stick or direction buttons, and start a dodge when the player asks for one.
 * @param self Battle kernel.
 * @param index Player, 0 or 1.
 * @param actor Actor the player controls.
 */
void handle_movement_input(Battle21D180Object7* self, s32 index, Battle21D180Object9* actor)
{
    u8 state = actor->unk55e;

    if ((state == 0 || state == 4) && (actor->unk531 != 0 || actor->unk530 != 0 || does_motion_set_height((BattlePartSet*)actor->unk1f0)))
    {
        if (!(status_flags(actor->unkb84) & 0x10))
        {
            FieldVec4A direction;
            bool analog;
            BattleState* battle = ((BattleState*)g_battle);
            float strength = 0.0f;
            reset_direction(&direction);
            BattleData_18_108* tutorial = battle->app->tutorial;

            if (tutorial == 0 || !(tutorial->unk18 & 1))
            {
                s32 stick_x = self->unk14[index].unk08;
                s32 stick_y = self->unk14[index].unk0c;

                if (func_00137250(stick_x) > 8 || func_00137250(stick_y) > 8)
                {
                    direction.x = stick_x / 80.0f;
                    direction.z = -stick_y / 80.0f;
                    float size_x = ee_abs(direction.x);
                    float size_z = ee_abs(direction.z);

                    if (!(size_x <= size_z))
                    {
                        if (!(size_x <= 0.5f))
                        {
                            float scale = 1.0f / size_x;
                            direction.x *= scale;
                            direction.z *= scale;
                            size_x = ee_abs(direction.x);
                            size_z = ee_abs(direction.z);
                        }
                    }
                    else if (!(size_z <= 0.5f))
                    {
                        float scale = 1.0f / size_z;
                        direction.x *= scale;
                        direction.z *= scale;
                        size_x = ee_abs(direction.x);
                        size_z = ee_abs(direction.z);
                    }

                    strength = ee_max(size_x, size_z);

                    if (strength < 0.5f)
                    {
                        clear_vector((LibVector4*)&direction);
                        direction.w = 1.0f;
                    }
                    else
                    {
                        self->unkf5[index] = 1;
                    }

                    analog = true;
                }
                else
                {
                    if (self->unk8c[index] & 0x80)
                    {
                        direction.x = -1.0f;
                    }

                    if (self->unk8c[index] & 0x20)
                    {
                        direction.x = 1.0f;
                    }

                    if (self->unk8c[index] & 0x10)
                    {
                        direction.z = 1.0f;
                    }

                    if (self->unk8c[index] & 0x40)
                    {
                        direction.z = -1.0f;
                    }

                    if (self->unk8c[index] & 0xF0)
                    {
                        self->unkf5[index] = 1;
                        strength = 1.0f;
                    }

                    analog = false;
                }

                if (direction.x != 0.0f || direction.z != 0.0f)
                {
                    if (tutorial != 0 && tutorial->unk16 == 1)
                    {
                        tutorial->unk16 = 0;
                    }

                    BattleTrophies* trophies = ((BattleState*)g_battle)->status->trophies;

                    if (trophies != 0 && trophies->is_disabled == 0)
                    {
                        trophies->unk16 = 1;
                    }
                }
            }

            s32 dodges_with_stick = (u8)((Battle21D180Object10*)((BattleState*)g_battle)->settings)->unk25_bits.bit1;

            if (state == 0 && ((dodges_with_stick == 0 && (self->unk8c[index] & 0x100) && (self->unk94[index] & 0xF0)) ||
                               (dodges_with_stick != 0 && !analog && (u8)self->unkf5[index] != 0)))
            {
                if ((tutorial == 0 || !(tutorial->unk18 & 0x80)) &&
                    try_dodge((Battle21CF80Object*)self, (Battle21CF80Object2*)actor, (Battle21CF80Object3*)&direction))
                {
                    if (tutorial != 0 && tutorial->unk16 == 2)
                    {
                        tutorial->unk16 = 0;
                    }

                    BattleTrophies* trophies = ((BattleState*)g_battle)->status->trophies;

                    if (trophies != 0 && trophies->is_disabled == 0)
                    {
                        trophies->unk16 = 1;
                    }
                }
            }
            else if (strength <= 0.5f)
            {
                if (state == 4)
                {
                    actor->unka40 = direction;
                    battle_actor_set_state((Battle2A0720Object4*)actor, 0);
                }
            }
            else if (state == 0)
            {
                actor->unka40 = direction;
                battle_actor_set_state((Battle2A0720Object4*)actor, 4);
            }
            else
            {
                actor->unka40 = direction;
            }
        }
    }
}

struct Battle21D680ObjectBitsf4
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle21D680Object
{
    u8 unk00[0x50];
    Battle21D680Object3* unk50;
    u8 unk54[0xA0];
    union
    {
    u8 unkf4;
    Battle21D680ObjectBitsf4 unkf4_bits;
    };
};

struct Battle21D680Object2
{
    u8 unk00[0x553];
    u8 unk553;
};

struct Battle21D680Object3
{
    u8 unk00[0x78];
    Battle21D680Object2* unk78;
};

/**
 * @brief Check whether the battle is decided, and store its outcome.
 * @param self Battle kernel.
 * @return Whether the battle is over.
 */
bool battle_check_outcome(Battle21D680Object* self)
{
    Battle21D680Object* self2 = self;
    Battle21D680Object3* target7;

    if (self->unkf4_bits.bit6 != 0)
    {
        return 1;
    }

    bool state6 = 0;
    s32 state4 = 0;
    s32 state3 = 0;
    s32 state5 = 0;
    Battle21D680Object2* target2 = 0;
    s32 state2 = 0;
    target7 = self2->unk50;

    do
    {
        Battle21D680Object2* target = target7->unk78;

        if (target != 0 && !battle_actor_is_down((BattleActor*)target))
        {
            s32 state = is_out_of_battle((const BattleObjectB84*)target) & 0xFF;

            if (battle_get_side((BattleActor*)target, 0) == 0)
            {
                target2 = target;
                state4++;

                if (state != 0)
                {
                    state5++;
                }
            }
            else
            {
                state3++;
            }
        }

        state2++;
        target7 = (Battle21D680Object3*)((u8*)target7 + 4);
    } while (state2 < 0xB);

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        if (state4 <= 0)
        {
            BattleStatus* target3 = g_battle->status;
            state6 = 1;
            target3->unk07_bits.outcome = 3;
        }
        else if (state4 <= 1)
        {
            g_battle->status->unk07_bits.outcome = 0;

            if (target2 != 0)
            {
                g_battle->status->winning_player = target2->unk553;
            }

            state6 = 1;
        }
        else
        {
            BattleStatus* target6 = g_battle->status;

            if (target6->time_left <= 0.0f)
            {
                state6 = 1;
                target6->unk07_bits.outcome = 3;
                g_battle->unk2d_bits.is_time_over = 1;
            }
        }
    }
    else
    {
        if (state3 <= 0)
        {
            BattleStatus* target4 = g_battle->status;
            state6 = 1;
            target4->unk07_bits.outcome = 0;
        }

        if (g_battle->status->unk07_bits.is_escaping != 0 && state5 == state4)
        {
            state6 = 1;
            g_battle->status->unk07_bits.outcome = 2;
        }

        if (state4 <= 0)
        {
            state6 = 1;
            g_battle->status->unk07_bits.outcome = 1;
        }

        if (g_battle->unk2c_bits.is_tutorial != 0 && g_battle->unk2c_bits.is_tutorial_finished != 0)
        {
            BattleStatus* target5 = g_battle->status;
            state6 = 1;
            target5->unk07_bits.outcome = 3;
        }
    }

    if (state6)
    {
        g_battle->status->requested_pause_flags &= ~0x10;
        self2->unkf4_bits.bit6 = 1;
    }

    return state6;
}

#pragma inline_depth(4)

void func_4C4960(void* object);

struct ByteSetterOwnertext_0021D990
{
    u8 unk00[0x3D];
    u8 unk3d;
};

struct Battle21D990Object2Bitsf4
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle21D990Object2
{
    u8 unk00[0x54];
    Battle21D990Object3* unk54;
    u8 unk58[0x4];
    Battle21D990Object* unk5c[8];
    s32 unk7c[4];
    s32 unk8c[9];
    float unkb0;
    u8 unkb4[0x4];
    s32 unkb8;
    u8 unkbc[0x10];
    s32 unkcc[4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x6];
    u16 unkea;
    u8 unkec[0x8];
    union
    {
    u8 unkf4;
    Battle21D990Object2Bitsf4 unkf4_bits;
    };
};

struct Battle21D990Object
{
    u8 unk00[0xBE];
    s8 unkbe;
    u8 unkbf[0x21];
    s8 unke0;
    u8 unke1[0x4F];
    s32 unk130[15];
    u8 unk16c[44];
    s32 unk198;
    u8 unk19c[0x14];
    s32 unk1b0;
    u8 unk1b4[0x2C];
    s8 unk1e0;
};

struct Battle21D990Object3
{
    u8 unk00[0x206];
    s8 unk206;
};

void start_target_selection(void* object0, s32 value1, s32 value2, s32 value3, u8 value4, float value5);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Run the target selector of a player and take over the target when it closes.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 * @return -1 while the selection runs, 0 when it was canceled, 3 when the menu was opened instead, otherwise the
 *         button that chose the target.
 * TODO: My guess is that the third argument of the selector's start marks the sides that are lit up.
 */
s32 update_target_selection(Battle21D990Object2* self, s32 player, void* member)
{
    switch (self->unkcc[player])
    {
    case 0:
        s32 sides;
        s32 marked_sides;
        u8 has_one_target;
        float range = self->unkb0;
        s32 kind = self->unkdc;

        switch (kind)
        {
        case 3:
            sides = 7;
            has_one_target = 1;
            marked_sides = 7;
            break;
        case 0:
            sides = 6;
            has_one_target = 1;
            marked_sides = 6;
            break;
        case 1:
            sides = self->unke0;
            has_one_target = 1;
            marked_sides = sides;
            break;
        case 2:
            sides = self->unke0;
            marked_sides = 0;
            has_one_target = 0;
            break;
        }

        start_target_selection(self->unk5c[player], kind, sides, marked_sides, has_one_target, range);
        Battle21D990Object* selector = self->unk5c[player];
        selector->unke0 = 1;
        selector->unkbe = 1;
        set_camera_mode((Battle2492C0Object6*)self->unk54, 2, 1);

        if (self->unkdc == 0)
        {
            self->unkb8 = 0;
        }
        else
        {
            s32 selectable = self->unke0;

            if (selectable & 0x10)
            {
                self->unkb8 = 0;
            }
            else if ((selectable & 3) == 3)
            {
                self->unkb8 = 0;
            }
            else if (selectable & 1)
            {
                self->unkb8 = 1;
            }
            else if (selectable & 8)
            {
                self->unkb8 = 0;
            }
            else
            {
                self->unkb8 = 2;
            }
        }

        self->unk54->unk206 = self->unkb8;
        self->unkcc[player]++;
        break;
    case 1:
        if (self->unk8c[player] & self->unkea && g_battle->unk2c_bits.is_versus == 0)
        {
            self->unk54->unk206 = 0;
        }
        else if (self->unkdc != 3)
        {
            self->unk54->unk206 = self->unkb8;
        }

        if (self->unkdc == 0)
        {
            Battle21D990Object* attack_selector = self->unk5c[player];
            set_player_target((Battle21DCB0Object2*)self, player, (Battle21DCB0Object3*)member, attack_selector->unk130[attack_selector->unk1b0], 0);
        }

        if (g_battle->unk2c_bits.is_versus == 0 && self->unkf4_bits.bit3 != 0 && (try_open_menu((Battle21E410Object*)self) & 0xFF) == 1)
        {
            Battle21D990Object* closed_selector = self->unk5c[player];
            closed_selector->unk1e0 = 3;
            finish_target_selection((BattleTargetSelector*)closed_selector);
        }

        Battle21D990Object* open_selector = self->unk5c[player];

        if (is_equal((u8)open_selector->unke0, 0))
        {
            s32 result = (u8)open_selector->unk1e0;

            if (result != 3)
            {
                s32 finished_kind = self->unkdc;

                if (finished_kind != 3)
                {
                    if (finished_kind == 2 && result == 1)
                    {
                        set_item_targets((Battle274900Object2*)member, open_selector->unk198, (const s32*)open_selector->unk16c);
                    }
                    else
                    {
                        self->unk7c[player] = open_selector->unk130[open_selector->unk1b0];
                    }
                }
            }

            self->unkcc[player] = 0;
            return result;
        }

        break;
    }

    return -1;
}
#pragma pop

struct Battle21DCB0Object2
{
    u8 unk00[0x50];
    BattleCharacterManager* unk50;
    u8 unk54[0x10];
    Battle21DCB0Object* unk64[4];
    s32 unk74[26];
    s32 unkdc;
};

struct Battle21DCB0Object
{
    u8 unk00[0xE0];
    s8 unke0;
    s8 unke1;
    u8 unke2[0x2];
    Battle21DCB0Object3* unke4;
    s32 unke8;
    u8 unkec[0x6C];
    s32 unk158;
};

struct Battle21DCB0Object3
{
    u8 unk00[0x553];
    u8 unk553;
};

/**
 * @brief Change the target of a player and point the target marker at it.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 * @param new_target New target; the nearest opponent is taken when it is zero or on the member's own side.
 * @param forced Nonzero to update the marker even when the target stays the same.
 */
void set_player_target(Battle21DCB0Object2* self, s32 player, Battle21DCB0Object3* member, s32 new_target, s32 forced)
{
    void* chosen = (void*)new_target;

    if (g_battle->status->phase == 4)
    {
        if (chosen == 0 || battle_get_side((BattleActor*)chosen, member) == 0)
        {
            find_nearest_actor(self->unk50, (Battle273110Object4*)member, (Battle273110Object5*)&chosen, 2);
        }

        void* current = (void*)self->unk74[player];

        if (chosen != 0)
        {
            if (current == 0 || battle_actor_is_down((BattleActor*)current) || chosen != current || forced != 0)
            {
                self->unk74[player] = (s32)chosen;

                if (self->unkdc != 0)
                {
                    resident_sound_play(g_sound, 10, 0, 0, 0x7F, 0x40, 0);
                }

                Battle21DCB0Object* marker = self->unk64[player];
                void* actor = chosen;

                if (member != 0 && actor != 0)
                {
                    if (g_battle->unk2c_bits.is_versus != 0)
                    {
                        if (member->unk553 == 0)
                        {
                            marker->unk158 = 0;
                        }
                        else
                        {
                            marker->unk158 = 1;
                        }
                    }

                    marker->unke0 = 1;
                    marker->unke1 = 1;
                    marker->unke4 = member;
                    marker->unke8 = (s32)actor;
                }
            }
        }
    }
}

struct Battle21DE40ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle21DE40Object
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle21DE40ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle21DE40Object12* unk68;
};

struct Battle21DE40Object12Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle21DE40Object12
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle21DE40Object12Bits7 unk07_bits;
    };
};

struct Battle21DE40Object9
{
    u8 unk00[0x50];
    Battle21DE40Object13* unk50;
    Battle21DE40Object4* unk54;
    u8 unk58[0x14];
    Battle21DE40Object3* unk6c;
    u8 unk70[0x24];
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
    s32 unka0[2];
    u8 unka8[0x18];
    s32 unkc0;
    u8 unkc4[0x28];
    u16 unkec;
    u16 unkee;
    u8 unkf0[0x7];
    u8 unkf7;
    u8 unkf8[0x3];
    u8 unkfb[2];
};

struct Battle21DE40Object13
{
    u8 unk00[0x78];
    Battle21DE40Object2* unk78[47];
    s32 unk134;
};

struct Battle21DE40Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4E8];
    u8 unk558;
    u8 unk559[0x5];
    u8 unk55e;
    u8 unk55f[0x629];
    s32 unkb88;
};

struct Battle21DE40Object3
{
    u8 unk00[0xE0];
    s8 unke0;
    s8 unke1;
    u8 unke2[0x6];
    Battle21DE40Object2* unke8;
};

struct Battle21DE40Object4
{
    u8 unk00[0x148];
    Battle21DE40Object2* unk148;
    u8 unk14c[0x48];
    float unk194;
    float unk198;
    float unk19c;
};

struct Battle21DE40Range
{
    float limit;
    float unk04;
    float unk08;
};

extern Battle21DE40Range D_3DCA60[];

/**
 * @brief Read the status of a battle.
 * @param battle Battle.
 * @return Status.
 */
static inline const Battle21DE40Object12* status_of(const Battle21DE40Object* battle)
{
    return battle->unk68;
}

/**
 * @brief Read the party index of a character.
 * @param member Character.
 * @return Party index.
 */
static inline u8 index_of(const Battle21DE40Object2* member)
{
    return member->unk558;
}

/**
 * @brief Let the player take over the previous or next party member, and move the marker, the camera and the target
 *        along.
 * @param self Battle kernel.
 */
void handle_member_switch(Battle21DE40Object9* self)
{
    if (((Battle21DE40Object*)g_battle)->unk68->unk07_bits.bit6 != 0)
    {
        return;
    }

    if (((Battle21DE40Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        return;
    }

    BattleData_18_108* tutorial = ((Battle21DE40Object*)g_battle)->unk18->tutorial;

    if (tutorial != 0 && (tutorial->unk18 & 0x40))
    {
        return;
    }

    s32 next = ((Battle21DE40Object*)g_battle)->unk68->unk00;
    s32 previous = next;

    if (self->unk94 & self->unkec)
    {
        next--;

        if (next < 0)
        {
            next = self->unk50->unk134 - 1;
        }

        if (tutorial != 0 && tutorial->unk16 == 3)
        {
            tutorial->unk16 = 0;
        }
    }

    if (self->unk94 & self->unkee)
    {
        next++;

        if (next > self->unk50->unk134 - 1)
        {
            next = 0;
        }

        if (tutorial != 0 && tutorial->unk16 == 3)
        {
            tutorial->unk16 = 0;
        }
    }

    if (previous != next)
    {
        Battle21DE40Object2* old_member = self->unk50->unk78[previous];

        if (old_member->unk55e == 4)
        {
            battle_actor_set_state((Battle2A0720Object4*)old_member, 0);
        }

        ((Battle21DE40Object*)g_battle)->unk68->unk00 = next;
        self->unk9c = 0;
        Battle21DE40Object13* party = self->unk50;
        Battle21DE40Object2* member = party->unk78[next];
        Battle21DE40Object3* marker = self->unk6c;
        marker->unke0 = 1;
        marker->unke1 = 0;
        marker->unke8 = member;
        func_00112400(D_1B65F8, 0, 0, 0, 0x7F, 0x40, 0);
        Battle21DE40Object4* camera = self->unk54;
        bool followed = false;

        if (status_of(((Battle21DE40Object*)g_battle))->unk00 == index_of(member))
        {
            followed = true;
        }
        else if (((Battle21DE40Object*)g_battle)->unk68->unk07_bits.bit6 != 0 && !battle_actor_is_down((BattleActor*)member) &&
                 !is_out_of_battle((const BattleObjectB84*)member))
        {
            followed = true;
        }

        if (followed)
        {
            camera->unk148 = member;
        }

        if (self->unkc0 != 1)
        {
            set_camera_mode((Battle2492C0Object6*)self->unk54, (s32)0, (s32)1);
            Battle21DE40Object4* view = self->unk54;
            view->unk194 = 1.0f;
            view->unk198 = 0.0f;
            view->unk19c = 0.0f;
            self->unk9c = 0;
        }
        else
        {
            float first;
            float second;
            FieldVec4A offset = old_member->unk60;
            FieldVec4A position = member->unk60;
            offset.x -= position.x;
            offset.y -= position.y;
            offset.z -= position.z;
            float distance = vector_length(&offset);
            s32 i = 0;

            while (i < 4)
            {
                if (!(distance <= D_3DCA60[i].limit))
                {
                    first = D_3DCA60[i].unk04;
                    second = D_3DCA60[i].unk08;
                    break;
                }

                i++;
            }

            set_camera_mode((Battle2492C0Object6*)self->unk54, (s32)7, (s32)1);
            Battle21DE40Object4* view = self->unk54;
            view->unk194 = 1.0f;
            view->unk198 = first;
            view->unk19c = second;
        }

        s32 old_target = old_member->unkb88;

        if (old_target != 0 && battle_get_side((BattleActor*)((void*)old_target), 0) == 0)
        {
            u8 old_state = old_member->unk55e;

            if (old_state == 0 || old_state == 8 || old_state == 0x10 || old_state == 4)
            {
                s32 nearest;
                find_nearest_actor((BattleCharacterManager*)self->unk50, (Battle273110Object4*)old_member, (Battle273110Object5*)&nearest, (u8)2);
                old_member->unkb88 = nearest;
            }
        }

        s32 new_target = member->unkb88;

        if (new_target == 0)
        {
            set_player_target((Battle21DCB0Object2*)self, (s32)0, (Battle21DCB0Object3*)member, (s32)0, (s32)1);
        }
        else
        {
            set_player_target((Battle21DCB0Object2*)self, (s32)0, (Battle21DCB0Object3*)member, new_target, (s32)1);
        }

        s32 i = 0;

        while (i < 2)
        {
            self->unka0[i] = 0;
            self->unkfb[i] = 0;
            i++;
        }

        self->unkf7 = 1;
    }
}

struct Battle21E2C0ObjectBitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21E2C0Object
{
    u8 unk00[0xB0];
    float unkb0;
    u8 unkb4[0x28];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x10];
    union
    {
    u8 unkf4;
    Battle21E2C0ObjectBitsf4 unkf4_bits;
    };
};

struct Battle21E2C0Object3
{
    u8 unk00[0x10];
};

struct Battle21E2C0Object2
{
    s16 unk00;
    s16 unk02;
};

/**
 * @brief Find the record of an item.
 * @param records Item records.
 * @param number Item number, 1 to 3000.
 * @return Record, or 0 when the number is out of range.
 */
static inline Battle21E2C0Object3* find_record(Battle21E2C0Object3* records, s32 number)
{
    bool valid = false;

    if (number > 0 && number <= 3000)
    {
        valid = true;
    }

    if (!valid)
    {
        return 0;
    }

    return &records[number - 1];
}

/**
 * @brief Start choosing the target of an item. The factors of the item decide which sides can be chosen and how far
 *        it reaches.
 * @param self Battle kernel.
 * @param item_number Number of the item, 1 to 3000.
 */
void start_item_target_selection(Battle21E2C0Object* self, s16 item_number)
{
    Battle21E2C0Object3* record = find_record((Battle21E2C0Object3*)D_1B64F8, item_number);
    s32 selectable = 0;
    float range = 100.0f;

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = lib_allocation_factor((ItemCreationAllocationRecord*)record, i) & 0xFFFF;

        if (factor != 0)
        {
            selectable |= func_004081D0(factor);

            for (u32 j = 0; j < 40; j++)
            {
                if (factor == ((Battle21E2C0Object2*)D_3DC9C0)[j].unk00)
                {
                    float factor_range = ((Battle21E2C0Object2*)D_3DC9C0)[j].unk02;

                    if (range < factor_range)
                    {
                        range = factor_range;
                    }
                }
            }
        }
    }

    if (selectable == 0)
    {
        selectable = 6;
    }

    self->unkf4_bits.bit1 = 1;
    self->unkdc = 2;
    self->unke0 = selectable;
    self->unkb0 = range;
}

struct Battle21E410ObjectBitsf4
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle21E410Object
{
    u8 unk00[0x54];
    Battle2492C0Object6* unk54;
    u8 unk58[0x3C];
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    u8 unka8[0x18];
    s32 unkc0;
    u8 unkc4[0x24];
    u16 unke8;
    u8 unkea[0xA];
    union
    {
    u8 unkf4;
    Battle21E410ObjectBitsf4 unkf4_bits;
    };
    u8 unkf5[0x2];
    s8 unkf7;
    u8 unkf8[0x1];
    u8 unkf9;
    u8 unkfa[0x1];
    s8 unkfb;
    s8 unkfc;
};

/**
 * @brief Open the battle menu when its buttons are pressed and nothing forbids it.
 * @param self Battle kernel.
 * @return Whether the menu was opened.
 */
u8 try_open_menu(Battle21E410Object* self)
{
    if (self->unkf9 != 0)
    {
        return 0;
    }

    s32 menu_buttons = self->unke8;

    if (menu_buttons != (menu_buttons & self->unk94))
    {
        return 0;
    }

    BattleStatus* status = g_battle->status;
    BattleMenuControl* menu = g_battle->app->menu;

    if (status->unk07_bits.is_escaping != 0 || menu->step != 0 || g_battle->unk2c_bits.is_menu_blocked != 0)
    {
        return 0;
    }

    BattleTrophies* trophies = status->trophies;

    if (trophies != 0 && trophies->is_disabled == 0)
    {
        trophies->unk16 = 1;
    }

    BattleData_18_108* tutorial = g_battle->get_unk18()->tutorial;

    if (tutorial != 0 && tutorial->unk18 & 0x10)
    {
        return 0;
    }

    BattleStatus* target2 = g_battle->status;
    target2->requested_pause_flags |= 2;
    BattleStatus* target3 = g_battle->status;
    target3->pause_flags |= 2;
    menu->step = 1;
    set_camera_mode(self->unk54, 7, 1);
    self->unk9c = 0;
    self->unkc0 = 1;
    self->unka0 = 0;
    self->unkfb = 0;
    self->unka4 = 0;
    self->unkfc = 0;
    self->unkf7 = 1;
    self->unkf4_bits.bit3 = 0;
    return 1;
}

struct Battle21E570Object2Bitsf4
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle21E570Object2
{
    u8 unk00[0x54];
    Battle21E570Object* unk54;
    u8 unk58[0x1C];
    s32 unk74[10];
    s32 unk9c;
    u8 unka0[0x54];
    union
    {
    u8 unkf4;
    Battle21E570Object2Bitsf4 unkf4_bits;
    };
    u8 unkf5[0xA];
    s8 unkff[1];
};

struct Battle21E570Object
{
    u8 unk00[0x194];
    float unk194;
    float unk198;
    float unk19c;
};

void press_player_buttons(void* object0, u8 value1);

/**
 * @brief Run the target selection of a player who chooses targets by hand, and attack the target once it is chosen.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 */
void update_attack_target_selection(Battle21E570Object2* self, s32 player, BattlePlayerActor* member)
{
    s32 result = update_target_selection((Battle21D990Object2*)self, player, member);

    if (result >= 0)
    {
        BattleData_18_108* tutorial = g_battle->app->tutorial;

        if (result == 0 || (tutorial != 0 && tutorial->unk16 == 5))
        {
            if (tutorial != 0 && tutorial->unk16 == 5)
            {
                tutorial->unk16 = 0;
            }

            set_camera_mode((Battle2492C0Object6*)self->unk54, 7, 1);
            goto block_19;
        }

        if (result == 3)
        {
            self->unkff[player] = 0;
            return;
        }

        if (!func_00290C00(member))
        {
            set_camera_mode((Battle2492C0Object6*)self->unk54, 3, 1);
            Battle21E570Object* camera = self->unk54;
            camera->unk194 = 1.0f;
            camera->unk198 = 110.0f;
            camera->unk19c = 35.0f;
        }

        if (tutorial != 0 && tutorial->unk16 == 9)
        {
            tutorial->unk16 = 0;
        }

        if (result == 1)
        {
            member->selected_target = (void*)self->unk74[player];
            press_player_buttons(member, 1);
        }
        else
        {
            member->selected_target = (void*)self->unk74[player];
            press_player_buttons(member, 2);
        }

    block_19:
        self->unk9c = 0;
        self->unkf4_bits.bit3 = 1;
        self->unkff[player] = 0;
    }
}

struct Battle21E710Object9Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle21E710Object9
{
    u8 unk00;
    u8 unk01[0x1];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
    u8 unk07;
    Battle21E710Object9Bits7 unk07_bits;
    };
    u8 unk08[0x6C];
    s32 unk74;
    u8 unk78[0x38];
    float unkb0;
    float unkb4;
    float unkb8;
    u8 unkbc[0x34];
    BattleTrophies* unkf0;
};

struct Battle21E710Object6Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle21E710Object6
{
    u8 unk00[0x50];
    Battle21E710Object14* unk50;
    Battle21E710Object7* unk54;
    u8 unk58[0x18];
    Battle21E710Object15* unk70;
    s32 unk74[4];
    Battle21E710Object2* unk84;
    u8 unk88[0xC];
    s32 unk94[2];
    float unk9c;
    s32 unka0[2][2];
    s32 unkb0;
    float unkb4;
    u8 unkb8[0x8];
    s32 unkc0;
    u8 unkc4[0x10];
    s32 unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    u8 unke0[0xA];
    u16 unkea;
    u8 unkec[0x8];
    union
    {
    u8 unkf4;
    Battle21E710Object6Bitsf4 unkf4_bits;
    };
    u8 unkf5;
    s8 unkf6;
    s8 unkf7[2];
    u8 unkf9[0x2];
    s8 unkfb[2][2];
    u8 unkff[2];
};

class Battle21E710Object2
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

    virtual s32 func_slotA0();

    u8 unk04[0x54F];
    u8 unk553;
    u8 unk554[0x4];
    u8 unk558;
    u8 unk559[0x5];
    u8 unk55e;
    u8 unk55f[0x1];
    u8 unk560;
    u8 unk561[0x6B];
    s32 unk5cc;
    u8 unk5d0[0x5B4];
    LibCharacterRecord* unkb84;
};

struct Battle21E710Object14
{
    u8 unk00[0x78];
    Battle21E710Object2* unk78[1];
};

struct Battle21E710Object7
{
    u8 unk00[0x148];
    Battle21E710Object2* unk148;
    u8 unk14c[0x30];
    float unk17c;
    u8 unk180[0x14];
    float unk194;
    s32 unk198;
    s32 unk19c;
};

struct Battle21E710Object15
{
    u8 unk00[0x118];
    s8 unk118;
};

struct Battle21E710Object5
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39;
};

/**
 * @brief Gets the ticks since the last frame.
 *
 * @param battle Battle data.
 * @return The ticks.
 */
static inline float ticks_of(const BattleState* battle)
{
    return battle->frame_ticks;
}

/**
 * @brief Advances a timer and starts it over at its limit.
 *
 * @param timer Timer to advance.
 * @param limit Limit in ticks.
 * @param ticks Ticks to add.
 */
static inline void advance_timer(float& timer, float limit, float ticks)
{
    float value = timer;

    if (!(value < limit))
    {
        value = 0.0f;
    }

    value += ticks;
    timer = value;
}

/**
 * @brief Gets the battle status of the battle.
 *
 * @param battle Battle data.
 * @return The battle status.
 */
static inline const Battle21E710Object9* status_of(const BattleState* battle)
{
    return (const Battle21E710Object9*)battle->status;
}

/**
 * @brief Gets the party index of a member.
 *
 * @param member Party member.
 * @return The party index.
 */
static inline u8 index_of(const Battle21E710Object2* member)
{
    return member->unk558;
}

/**
 * @brief Run one frame of the fight for the players: loss timers, member switch, movement, attacks, target selection,
 *        camera and menu.
 * @param self Battle kernel.
 */
void update_battle_control(Battle21E710Object6* self)
{
    if (g_battle->status->pause_flags & 0x21)
    {
        return;
    }

    self->unkf5 = 0;
    self->unkf6 = 0;

    if (status_of(g_battle)->unk02 == 0)
    {
        float ticks = ticks_of(g_battle);

        if (status_of(g_battle)->unk74 & 0x100)
        {
            advance_timer(g_battle->status->hp_loss_timer, 30.0f, ticks);
        }
        else
        {
            g_battle->status->hp_loss_timer = 0;
        }

        advance_timer(g_battle->status->mp_loss_timer, 30.0f, ticks);
        advance_timer(g_battle->status->mp_recovery_timer, 300.0f, ticks);
    }

    switch (self->unkc0)
    {
    case 0:
    {
        s32 count;
        u8 multiplayer = g_battle->unk2c_bits.is_versus;

        if (multiplayer != 0 && g_battle->unk2d_bits.player_count >= 2)
        {
            count = 2;
        }
        else
        {
            count = 1;
        }

        if (multiplayer == 0 && self->unkff[0] == 0 && self->unkff[1] == 0)
        {
            handle_member_switch((Battle21DE40Object9*)self);
        }

        u8 busy[2];
        busy[0] = self->unkff[0];
        busy[1] = self->unkff[1];

        for (s32 i = 0; i < count; i++)
        {
            Battle21E710Object2* member;

            if (multiplayer != 0)
            {
                for (s32 j = 0; j < 0xB; j++)
                {
                    Battle21E710Object2* candidate = self->unk50->unk78[j];

                    if (candidate != 0 && battle_get_side((BattleActor*)candidate, 0) == 0 && D_1B60FC[i] == candidate->unk553)
                    {
                        member = candidate;
                        break;
                    }
                }
            }
            else
            {
                member = self->unk50->unk78[g_battle->status->controlled_member];
            }

            if (busy[i] != 0)
            {
                update_attack_target_selection((Battle21E570Object2*)self, i, (BattlePlayerActor*)member);
                continue;
            }

            handle_movement_input((Battle21D180Object7*)self, (s32)((void*)i), (Battle21D180Object9*)member);
            handle_attack_buttons((Battle21CC20Object10*)self, i, (Battle21CC20Object11*)member);
            u8 state = member->unk55e;

            if (state == 0 || state == 4 || state == 8 || state == 0x10)
            {
                if (multiplayer == 0)
                {
                    if (self->unkf5 != 0 && state != 8 && state != 0x10)
                    {
                        set_camera_mode((Battle2492C0Object6*)self->unk54, 0, 1);
                        Battle21E710Object7* camera = self->unk54;
                        camera->unk194 = 1.0f;
                        camera->unk198 = 0;
                        camera->unk19c = 0;
                        self->unk9c = 0;
                    }
                    else
                    {
                        self->unk9c += g_battle->frame_step;
                        s32 limit = member->unk560 == 4 ? 70 : 95;

                        if (!(self->unk9c <= limit) && self->unk54->unk17c <= 0.0f)
                        {
                            if (g_battle->app->tutorial == 0 || g_battle->app->tutorial->unk1d == 0)
                            {
                                set_camera_mode((Battle2492C0Object6*)self->unk54, 1, 0);
                                self->unk9c = 95.0f;
                            }
                        }
                    }
                }

                if (state == 0 || state == 4)
                {
                    if (!(g_battle->settings->unk24_bits.bit6 & 0xFF) || self->unk74[i] == 0 || battle_actor_is_down((BattleActor*)self->unk74[i]))
                    {
                        set_player_target((Battle21DCB0Object2*)self, i, (Battle21DCB0Object3*)member, 0, 0);
                    }

                    if (member->unk55e == 0 || member->unk55e == 4)
                    {
                        if (!battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member) && !(member->unk5cc & 0x1F) &&
                            !(character_flags(member->unkb84) & 0x36))
                        {
                            if ((g_battle->app->tutorial == 0 || !(g_battle->app->tutorial->unk18 & 0x200)) && (g_battle->settings->unk24_bits.bit6 & 0xFF) &&
                                (self->unk94[i] & self->unkea))
                            {
                                battle_actor_set_state((Battle2A0720Object4*)member, 0);
                                self->unkdc = 0;
                                self->unkb0 = 0;
                                self->unkff[i] = 1;
                                func_00112400(D_1B65F8, 1, 0, 0, 0x7F, 0x40, 0);

                                for (s32 j = 0; j < 2; j++)
                                {
                                    self->unka0[i][j] = 0;
                                    self->unkfb[i][j] = 0;
                                }

                                self->unkf7[i] = 1;
                            }
                        }
                    }
                }
            }
            else
            {
                self->unk9c = 0;
            }
        }

        if (busy[0] == 0 && busy[1] == 0)
        {
            if (g_battle->status->unk07_bits.is_escaping != 0)
            {
                if (self->unkd4 == 0)
                {
                    set_camera_mode((Battle2492C0Object6*)self->unk54, 0xB, 1);
                    self->unkb4 = 35.0f;
                    self->unk84 = self->unk50->unk78[g_battle->status->controlled_member];
                    self->unkd4++;
                }
                else
                {
                    self->unkb4 -= g_battle->frame_step;

                    if (self->unkb4 <= 0.0f && is_out_of_battle((const BattleObjectB84*)self->unk84))
                    {
                        for (s32 i = 0; i < 0xB; i++)
                        {
                            Battle21E710Object2* member = self->unk50->unk78[i];

                            if (member != 0 && !battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member) &&
                                !(character_flags(member->unkb84) & 4))
                            {
                                if (battle_get_side((BattleActor*)member, 0) == 0 && self->unk84 != member)
                                {
                                    self->unk84 = member;
                                    self->unkb4 = 15.0f;
                                }
                            }
                        }

                        Battle21E710Object7* camera = self->unk54;
                        Battle21E710Object2* member = self->unk84;
                        bool followed = false;

                        if (status_of(g_battle)->unk00 == index_of(member))
                        {
                            followed = true;
                        }
                        else if (g_battle->status->unk07_bits.is_escaping != 0 && !battle_actor_is_down((BattleActor*)member) &&
                                 !is_out_of_battle((const BattleObjectB84*)member))
                        {
                            followed = true;
                        }

                        if (followed)
                        {
                            camera->unk148 = member;
                        }
                    }
                }
            }

            if (g_battle->unk2c_bits.is_versus == 0)
            {
                try_open_menu((Battle21E410Object*)self);
            }
        }

        break;
    }

    case 1:
    {
        BattleMenuControl* menu = g_battle->app->menu;

        if ((self->unkf4 & 1) && menu->step == 2 && menu->windows->is_closed == 0)
        {
            handle_member_switch((Battle21DE40Object9*)self);
        }

        if (self->unkf4_bits.bit1 != 0)
        {
            s32 result = update_target_selection((Battle21D990Object2*)self, 0, self->unk50->unk78[g_battle->status->controlled_member]);
            self->unk70->unk118 = 1;

            if (result >= 0)
            {
                if (result == 0)
                {
                    self->unkf4_bits.bit2 = 0;
                    set_camera_mode((Battle2492C0Object6*)self->unk54, 7, 1);
                }
                else
                {
                    self->unkf4_bits.bit2 = 1;
                }

                self->unkf4_bits.bit1 = 0;
                self->unk70->unk118 = 0;
            }
        }

        if (g_battle->app->menu->step == 0)
        {
            set_camera_mode((Battle2492C0Object6*)self->unk54, 0, 1);
            Battle21E710Object7* camera = self->unk54;
            camera->unk194 = 1.0f;
            camera->unk198 = 0;
            camera->unk19c = 0;
            self->unkf4_bits.bit3 = 1;
            self->unkc0 = 0;
        }

        break;
    }
    }

    if (status_of(g_battle)->unk07_bits.bit6 == 0 && self->unkf4_bits.bit4 == 0 && (self->unk94[0] & 0x200) && g_battle->unk2c_bits.is_versus == 0)
    {
        BattleData_18_108* tutorial = g_battle->app->tutorial;

        if (tutorial == 0 || !(tutorial->unk18 & 0x20))
        {
            Battle21E710Object5* equipment = (Battle21E710Object5*)self->unk50->unk78[g_battle->status->controlled_member]->func_slotA0();
            s32 strategy = equipment->unk38;
            s32 previous_strategy = equipment->unk39;
            func_00112400(D_1B65F8, 1, 0, 0, 0x7F, 0x40, 0);

            if (strategy == 5)
            {
                if (previous_strategy == 5)
                {
                    equipment->unk38 = 0;
                }
                else
                {
                    equipment->unk38 = previous_strategy;
                }
            }
            else
            {
                equipment->unk39 = strategy;
                equipment->unk38 = 5;
            }
        }

        if (tutorial != 0 && tutorial->unk16 == 4)
        {
            tutorial->unk16 = 0;
        }

        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0 && trophies->is_disabled == 0)
        {
            trophies->unk16 = 1;
        }
    }
}

struct Battle21F1B0Object
{
    u8 unk00[0x5C];
    Battle21F1B0Object10* unk5c[2];
    Battle21F1B0Object11* unk64[2];
    Battle21F1B0Object8* unk6c;
    Battle21F1B0Object9* unk70;
};

struct Battle21F1B0Object12
{
    u8 unk00[0x80];
    BattleClass15C5A0* unk80;
    Battle21F1B0Object6* unk84[2];
    Battle21F1B0Object7* unk8c;
    u8 unk90[0x4];
    Battle21F1B0Object4* unk94;
    Battle21F1B0Object5* unk98;
    BattleCooldownIcons* unk9c;
};

struct Battle21F1B0Object13Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle21F1B0Object13
{
    u8 unk00[0x7];
    u8 unk07;
    union
    {
    u8 unk08;
    Battle21F1B0Object13Bits8 unk08_bits;
    };
};

struct Battle21F1B0Object4Bits2598
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle21F1B0Object4
{
    u8 unk00[0x2594];
    float unk2594;
    union
    {
    u8 unk2598;
    Battle21F1B0Object4Bits2598 unk2598_bits;
    };
};

struct Battle21F1B0Object5
{
    u8 unk00[0xE0];
    u8 unke0;
    u8 unke1[0x6F];
    s8 unk150;
};

struct Battle21F1B0Object6
{
    u8 unk00[0x12A];
    s8 unk12a;
};

class Battle21F1B0Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object9
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object11
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(Battle21F1B0Object* self)
{
    Battle21F1B0Object* kernel = self;
    ((Battle21F1B0Object12*)g_battle->app)->unk80->is_closing = 1;
    BattleCooldownIcons* cooldown_icons = ((Battle21F1B0Object12*)g_battle->app)->unk9c;
    cooldown_icons->is_closing = 1;

    if (cooldown_icons->unke0 < 2)
    {
        cooldown_icons->unke0 = 2;
    }

    bool is_bonus_lost = 0;

    if ((((Battle21F1B0Object13*)g_battle->status)->unk07 & 7) == 2)
    {
        void* bonus_values = (void*)(s32)g_battle->bonus_values;

        if (func_003F5D40(bonus_values) >= 0x1900 && ((Battle21F1B0Object13*)g_battle->status)->unk08_bits.bit5 != 0)
        {
            func_003F5D70(bonus_values, 0);
            func_003F5CF0(bonus_values, 0);
            func_003F5C80(bonus_values, 0);
            is_bonus_lost = 1;
        }
    }

    Battle21F1B0Object4* bonus_gauge = ((Battle21F1B0Object12*)g_battle->app)->unk94;

    if (bonus_gauge != 0)
    {
        if (is_bonus_lost)
        {
            bonus_gauge->unk2598_bits.bit0 = 1;
            bonus_gauge->unk2594 = 70.0f;
        }
        else
        {
            bonus_gauge->unk2598_bits.bit0 = 1;
        }
    }

    Battle21F1B0Object5* hit_counter = ((Battle21F1B0Object12*)g_battle->app)->unk98;
    hit_counter->unk150 = 1;

    if (hit_counter->unke0 < 2)
    {
        hit_counter->unke0 = 2;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle21F1B0Object6* panel = ((Battle21F1B0Object12*)g_battle->app)->unk84[i];

        if (panel != 0)
        {
            panel->unk12a = 1;
        }
    }

    Battle21F1B0Object7* menu = ((Battle21F1B0Object12*)g_battle->app)->unk8c;

    if (menu != 0)
    {
        func_004D65C0(menu);
        menu->func_slot10();
    }

    Battle21F1B0Object8* member_marker = kernel->unk6c;

    if (member_marker != 0)
    {
        func_004D65C0(member_marker);
        kernel->unk6c->func_slot10();
        kernel->unk6c = 0;
    }

    Battle21F1B0Object9* direction_markers = kernel->unk70;

    if (direction_markers != 0)
    {
        func_004D65C0(direction_markers);
        kernel->unk70->func_slot10();
        kernel->unk70 = 0;
    }

    for (s32 j = 0; j < 2; j++)
    {
        Battle21F1B0Object10* selector = kernel->unk5c[j];

        if (selector != 0)
        {
            func_004D65C0(selector);
            kernel->unk5c[j]->func_slot10();
            kernel->unk5c[j] = 0;
        }

        Battle21F1B0Object11* target_marker = kernel->unk64[j];

        if (target_marker != 0)
        {
            func_004D65C0(target_marker);
            kernel->unk64[j]->func_slot10();
            kernel->unk64[j] = 0;
        }
    }

    func_00121FE0(0);
}

struct Battle21F460ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle21F460ObjectBits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 3;
};

struct Battle21F460Object
{
    u8 unk00[0x18];
    Battle21F460Object10* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle21F460ObjectBits2c unk2c_bits;
    };
    union
    {
    u8 unk2d;
    Battle21F460ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    Battle21F460Object11* unk68;
};

struct Battle21F460Object9
{
    u8 unk00[0x50];
    Battle21F460Object12* unk50;
    u8 unk54[0x8];
    void* unk5c[2];
    Battle21F460Object2* unk64[2];
    void* unk6c;
    void* unk70;
    s32 unk74[2];
};

struct Battle21F460Object2
{
    u8 unk00[0xE0];
    s8 unke0;
    s8 unke1;
    u8 unke2[0x2];
    BattleData_18_118* unke4;
    s32 unke8;
    u8 unkec[0x6C];
    s32 unk158;
};

struct Battle21F460Object10
{
    u8 unk00[0x90];
    BattleClass15C500* unk90;
    void* unk94;
    void* unk98;
    u8 unk9c[0x4];
    void* unka0;
    void* unka4;
    u8 unka8[0x4];
    BattleClass15E690* unkac;
    u8 unkb0[0x68];
    BattleData_18_118* unk118;
};

struct Battle21F460Object11Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle21F460Object11
{
    u8 unk00;
    u8 unk01[0x7];
    union
    {
    u8 unk08;
    Battle21F460Object11Bits8 unk08_bits;
    };
};

class Battle21F460Object5
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle21F460Object12
{
    u8 unk00[0x78];
    BattleData_18_118* unk78[1];
};

s32 func_00100AC0(u32 value0, s32 value1);

s32 memset_guess(void* value0, s32 value1, s32 value2);

/** @brief Construct the popups with an empty list. */
inline BattleClass15E690::BattleClass15E690()
{
    type_id = 0x4011;
    create_screen_packets(this, 0x288);
    opacity = 1.0f;
    random_color = 0;
    memset_guess(popups, 0, sizeof(popups));
    init_sprite_tag(&sprite_tag);
}

/**
 * @brief Point the cursor at a character, unless either of them is missing.
 * @param cursor Cursor.
 * @param member Character to point at.
 * @param target Object the cursor follows.
 */
static inline void point_at(Battle21F460Object2* cursor, BattleData_18_118* member, s32 target)
{
    if (member != 0 && target != 0)
    {
        if (((Battle21F460Object*)g_battle)->unk2c_bits.bit7 != 0)
        {
            if (member->unk553 == 0)
            {
                cursor->unk158 = 0;
            }
            else
            {
                cursor->unk158 = 1;
            }
        }

        cursor->unke0 = 1;
        cursor->unke1 = 1;
        cursor->unke4 = member;
        cursor->unke8 = target;
    }
}

/**
 * @brief Create the battle's gauges, markers and target selectors, and give each player a first target.
 * @param kernel Battle kernel.
 */
void create_battle_interface(void* kernel)
{
    BattleClass15C230* hit_counter;
    BattleDamageNumbers* damage_numbers;
    Battle21F460Object9* self = (Battle21F460Object9*)kernel;
    s32 count;

    if (((Battle21F460Object*)g_battle)->unk2c_bits.bit7 == 0)
    {
        BattleTargetSelector* selector = new (0) BattleTargetSelector(-1);

        self->unk5c[0] = selector;
        count = 1;
    }
    else
    {
        count = ((Battle21F460Object*)g_battle)->unk2d_bits.bit3;

        for (s32 i = 0; i < count; i++)
        {
            BattleTargetSelector* selector = new (0) BattleTargetSelector(i);

            self->unk5c[i] = selector;
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        Battle21F460Object2* target_marker = (Battle21F460Object2*)new (0) BattleTargetCursor;

        self->unk64[i] = target_marker;
    }

    BattleActorMarker* member_marker = new (0) BattleActorMarker;

    self->unk6c = member_marker;
    BattleDirectionArrows* direction_markers = new (0) BattleDirectionArrows;

    self->unk70 = direction_markers;
    BattleClass15C500* member_panels = new (0) BattleClass15C500;

    ((Battle21F460Object*)g_battle)->unk18->unk90 = (BattleClass15C500*)member_panels;
    ((BattleClass15C500*)member_panels)->object_kind |= 4;
    damage_numbers = new (0) BattleDamageNumbers;

    ((Battle21F460Object*)g_battle)->unk18->unka0 = damage_numbers;
    void* bonus_gauge;
    BattleTechniqueName* technique_name = new (0) BattleTechniqueName;

    bonus_gauge = 0;
    ((Battle21F460Object*)g_battle)->unk18->unka4 = technique_name;

    if (((Battle21F460Object*)g_battle)->unk68->unk08_bits.bit5 != 0)
    {
        BattleBonusGauge* created = new (0) BattleBonusGauge;

        bonus_gauge = created;
        ((Battle21F460Object*)g_battle)->unk18->unk94 = created;
    }

    BattleClass15E690* word_popups = (BattleClass15E690*)new (0) BattleClass15E690;
    ((Battle21F460Object*)g_battle)->unk18->unkac = word_popups;
    hit_counter = new (0) BattleClass15C230;
    ((Battle21F460Object*)g_battle)->unk18->unk98 = hit_counter;
    BattleVersusTimer* versus_timer = 0;

    if (((Battle21F460Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        versus_timer = new (0) BattleVersusTimer;

        if (versus_timer != 0 && !set_up_versus_timer((BattleVersusTimer*)versus_timer))
        {
            delete versus_timer;

            versus_timer = 0;
        }
    }

    ((LibUpdateList*)g_renderer)->append_node(damage_numbers, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->unk6c, -1);

    for (s32 i = 0; i < count; i++)
    {
        ((LibUpdateList*)g_renderer)->append_node(self->unk5c[i], -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(hit_counter, -1);

    for (s32 i = 0; i < count; i++)
    {
        ((LibUpdateList*)g_renderer)->append_node(self->unk64[i], -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(self->unk70, -1);
    ((LibUpdateList*)g_renderer)->append_node(word_popups, -1);
    ((LibUpdateList*)g_renderer)->append_node(technique_name, -1);

    if (bonus_gauge != 0)
    {
        ((LibUpdateList*)g_renderer)->append_node(bonus_gauge, -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(member_panels, -1);

    if (versus_timer != 0)
    {
        ((LibUpdateList*)g_renderer)->append_node(versus_timer, -1);
    }

    if (((Battle21F460Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        void* pause = (void*)func_00100AC0(0x48, 0);

        if (pause != 0)
        {
            pause = construct_versus_pause((Battle21CB70Object*)pause);
        }

        g_update_list->append_node(pause, -1);
    }

    s32 is_versus = (u8)((Battle21F460Object*)g_battle)->unk2c_bits.bit7;
    s32 players;

    if (is_versus != 0 && ((Battle21F460Object*)g_battle)->unk2d_bits.bit3 >= 2)
    {
        players = 2;
    }
    else
    {
        players = 1;
    }

    BattleData_18_118* member;

    for (s32 i = 0; i < players; i++)
    {
        if (is_versus != 0)
        {
            for (s32 j = 0; j < 11; j++)
            {
                BattleData_18_118* candidate = self->unk50->unk78[j];

                if (candidate != 0 && D_1B60F8[i] == candidate->unk553)
                {
                    member = candidate;
                    break;
                }
            }
        }
        else
        {
            member = self->unk50->unk78[((Battle21F460Object*)g_battle)->unk68->unk00];
        }

        find_nearest_actor((BattleCharacterManager*)self->unk50, (Battle273110Object4*)member, (Battle273110Object5*)&self->unk74[i], (u8)2);
        point_at(self->unk64[i], member, self->unk74[i]);
        member->unkd50 = self->unk74[i];
    }

    for (s32 i = 0; i < 11; i++)
    {
        BattleData_18_118* member = self->unk50->unk78[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) != 1 && !battle_actor_is_down((BattleActor*)member))
        {
            ((Battle21F460Object*)g_battle)->unk18->unk118 = member;
        }
    }
}

struct Battle21FBA0Object10Bitsf4
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle21FBA0Object10
{
    u8 unk00[0x50];
    Battle273450Object* unk50;
    Battle21FBA0Object6* unk54;
    s32 unk58;
    u8 unk5c[0x2C];
    Battle21FBA0Object5* unk88;
    u8 unk8c[0x30];
    s32 unkbc;
    u32 unkc0;
    u8 unkc4[0x30];
    union
    {
    u8 unkf4;
    Battle21FBA0Object10Bitsf4 unkf4_bits;
    };
};

struct Battle21FBA0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle21FBA0ObjectBits2d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21FBA0Object
{
    u8 unk00[0x18];
    Battle21FBA0Object12* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle21FBA0ObjectBits2c unk2c_bits;
    };
    union
    {
    u8 unk2d;
    Battle21FBA0ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x2];
    s8 unk30;
    u8 unk31[0x27];
    float unk58;
    u8 unk5c[0xC];
    Battle21FBA0Object7* unk68;
};

struct Battle21FBA0Object12
{
    u8 unk00[0x14];
    void* unk14;
    u8 unk18[0x50];
    Battle21FBA0Object8* unk68;
    u8 unk6c[0x48];
    BattleEffectManager* unkb4;
    u8 unkb8[0x3C];
    BattleVersusResult* unkf4;
};

struct Battle21FBA0Object7
{
    u8 unk00[0x1];
    s8 unk01;
    u8 unk02[0x1];
    u8 unk03;
    u8 unk04[0xA4];
    float unka8;
    u8 unkac[0x14];
    s32 unkc0[1];
};

struct Battle21FBA0Object5Bits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle21FBA0Object5
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0x30];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    u8 unk114[0x11];
    s8 unk125;
    union
    {
    u8 unk126;
    Battle21FBA0Object5Bits126 unk126_bits;
    };
};

struct Battle21FBA0Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle21FBA0Object6
{
    u8 unk00[0x50];
    float unk50;
};

class Battle21FBA0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief End the battle step by step: close the interface, show the result, fade the screen out and release the
 *        enemies, the magic and the effects.
 * @param kernel Battle kernel.
 */
void update_battle_ending(void* kernel)
{
    Battle21FBA0Object11 fade_settings;
    Battle21FBA0Object10* self = (Battle21FBA0Object10*)kernel;
    u32 step = self->unkc0;

    switch (step)
    {
    case 2:
    case 1:
    case 0:
        self->unkc0 = step + 1;
        break;
    case 3:
        s32 is_versus = ((Battle21FBA0Object*)g_battle)->unk2c_bits.bit7 & 0xFF;

        if (self->unkf4_bits.bit5 == 0)
        {
            close_battle_interface((Battle21F1B0Object*)self);
            self->unkf4_bits.bit5 = 1;
        }

        if (is_versus != 0 && ((Battle21FBA0Object*)g_battle)->unk2d_bits.bit1 == 0 && ((Battle21FBA0Object*)g_battle)->unk18->unkf4 == 0)
        {
            BattleVersusResult* versus_result = new (0) BattleVersusResult;

            if (versus_result != 0 && set_up_versus_result(versus_result) != 0)
            {
                if (((Battle21FBA0Object*)g_battle)->unk2d & 1)
                {
                    start_versus_result((Battle1F6910Object*)versus_result, 1);
                }
                else
                {
                    start_versus_result((Battle1F6910Object*)versus_result, 0);
                }

                ((Battle21FBA0Object*)g_battle)->unk18->unkf4 = versus_result;
                ((LibUpdateList*)g_renderer)->append_node(versus_result, -1);
            }
            else
            {
                delete versus_result;
            }
        }

        if (is_versus != 0 && ((Battle21FBA0Object*)g_battle)->unk18->unkf4 == 0 && ((Battle21FBA0Object*)g_battle)->unk2d_bits.bit1 == 0)
        {
            return;
        }
        else
        {
            self->unk58 = (s32) new (0) BattleEnd;

            if (self->unk58 != 0)
            {
                if (((Battle21FBA0Object*)g_battle)->unk30 <= 0)
                {
                    ((Battle21FBA0Object*)g_battle)->unk68->unk01 = 6;
                }

                g_update_list->append_node((void*)self->unk58, -1);
                self->unkc0++;
                return;
            }
        }

        break;
    case 4:
        if ((u8)((Battle21FBA0Object*)g_battle)->unk68->unk01 >= 8)
        {
            Battle21FBA0Object5* fade = reinterpret_cast<Battle21FBA0Object5*>(new (0) BattleScreenFade(10));

            if (fade != 0)
            {
                fade_settings.unk00 = 2;
                fade_settings.unk04 = 0;
                fade_settings.unk08 = 0x80000000;
                fade_settings.unk10 = 0;
                fade_settings.unk14 = ((Battle21FBA0Object*)g_battle)->unk68->unka8;
                fade_settings.unk18 = 0;
                fade_settings.unk1c = 0;
                fade_settings.unk20 = 0;
                fade_settings.unk0c = 0;

                if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFFC30, 1) != 0)
                {
                    ((LibUpdateList*)g_renderer)->append_node(fade, -1);
                }
                else
                {
                    if (fade != 0)
                    {
                        fade->func_slot08(1);
                    }

                    fade = 0;
                }

                self->unk88 = fade;
                self->unkc0++;
                return;
            }
        }

        break;
    case 5:
        Battle21FBA0Object6* camera = self->unk54;
        float display_scale = camera->unk50;
        display_scale += 0.04f * static_cast<float>(((Battle21FBA0Object*)g_battle)->unk58);

        if (!(display_scale <= 1.0f))
        {
            display_scale = 1.0f;
        }

        camera->unk50 = display_scale;

        if (self->unk88->unk126_bits.bit2 != 0)
        {
            camera->unk50 = 1.0f;
            ((Battle21FBA0Object*)g_battle)->unk68->unk01 = 9;
            Battle21FBA0Object7* status = ((Battle21FBA0Object*)g_battle)->unk68;
            status->unk03 |= 1;
            func_004DCEA0(((Battle21FBA0Object*)g_battle)->unk18->unk14, 0, 0);
            battle_remove_pool_effects((Battle244290Object2*)(((Battle21FBA0Object*)g_battle)->unk18->unkb4), 4);
            Battle21FBA0Object5* finished_fade = self->unk88;

            if (finished_fade != 0)
            {
                func_004D65C0(finished_fade);
                self->unk88->func_slot10();
                self->unk88 = 0;
            }

            self->unkc0++;
            return;
        }

        break;
    case 6:
        if (are_magic_scripts_idle((Battle264E00Object*)(((Battle21FBA0Object*)g_battle)->unk18->unk68)) != 0)
        {
            self->unkc0++;
            return;
        }

        break;
    default:
        for (s32 i = 0; i < 2; i++)
        {
            if (destroy_next_actor(self->unk50) == 0)
            {
                for (s32 j = 0; j < 4; j++)
                {
                    void* enemy_file = (void*)((Battle21FBA0Object*)g_battle)->unk68->unkc0[j];

                    if (enemy_file != 0)
                    {
                        func_0011EE00(D_1B65F4, enemy_file);
                    }
                }

                Battle21FBA0Object8* magic = ((Battle21FBA0Object*)g_battle)->unk18->unk68;

                if (magic != 0)
                {
                    func_004D65C0(magic);
                    magic->func_slot10();
                }

                BattleEffectManager* effects = ((Battle21FBA0Object*)g_battle)->unk18->unkb4;
                effects->is_accepting = 0;
                battle_remove_all_effects(effects);
                self->unkc0 = 0;
                self->unkbc++;
                return;
            }
        }

        break;
    }
}

struct Battle2200F0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle2200F0Object
{
    s32 unk00;
    u8 unk04[0xC];
    void* unk10;
    u8 unk14[0x4];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle2200F0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
    u8 unk5c[0xC];
    Battle2200F0Object5* unk68;
};

struct Battle2200F0Object4
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    u8 unk40[0x14];
    u8 unk54;
};

struct Battle2200F0Object10
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

class Battle2200F0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    Battle2200F0Object10 unk14[4];
    Battle2200F0Object11* unk54;
    u8 unk58[0x34];
    s32 unk8c[2];
    s32 unk94[2];
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    u8 unka8[0x14];
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0x14];
    s32 unkd8;
    u8 unkdc[0x1B];
    s8 unkf7;
    u8 unkf8[0x3];
    s8 unkfb;
    s8 unkfc;
};

struct Battle2200F0Object5Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle2200F0Object5
{
    u8 unk00;
    s8 unk01;
    u8 unk02;
    u8 unk03;
    u8 unk04[0x4];
    union
    {
    u8 unk08;
    Battle2200F0Object5Bits8 unk08_bits;
    };
    u8 unk09[0xA3];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x34];
    s32 unkf4;
};

struct Battle2200F0Object11
{
    u8 unk00[0x206];
    s8 unk206;
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Read the status of a battle.
 * @param battle Battle.
 * @return Status.
 */
static inline const Battle2200F0Object5* status_of(const Battle2200F0Object* battle)
{
    return battle->unk68;
}

/**
 * @brief Read the stage of a battle.
 * @param battle Battle.
 * @return Stage.
 */
static inline const BattleData_18* stage_of(const Battle2200F0Object* battle)
{
    return battle->unk18;
}

/** @brief Read the controllers and run the phase the battle is in: set up, fight, end and release. */
void FieldGlowBurst::update()
{
    Battle2200F0Object8* self = (Battle2200F0Object8*)this;

    for (s32 i = 0; i < 2; i++)
    {
        const BattlePad* pad = &g_battle->pads->pads[i];
        self->unk8c[i] = pad->held & pad->button_mask;
        const BattlePad* pad2 = &g_battle->pads->pads[i];
        self->unk94[i] = pad2->pressed & pad2->button_mask;
        Battle2200F0Object4* sticks = (Battle2200F0Object4*)(((Battle2200F0Object*)g_battle)->unk00 + i * 0x44);

        if (sticks->unk54 != 0)
        {
            self->unk14[i].unk00 = 0;
            self->unk14[i].unk04 = 0;
            self->unk14[i].unk08 = 0;
            self->unk14[i].unk0c = 0;
        }
        else
        {
            self->unk14[i].unk00 = sticks->unk30;
            self->unk14[i].unk04 = sticks->unk34;
            self->unk14[i].unk08 = sticks->unk38;
            self->unk14[i].unk0c = sticks->unk3c;
        }
    }

    const Battle2200F0Object5* status = status_of(((Battle2200F0Object*)g_battle));
    s32 flags = status->unk02;

    if (flags & 8)
    {
        return;
    }

    switch (self->unkbc)
    {
    case 0:
        create_battle_interface(self);
        ((Battle2200F0Object*)g_battle)->unk68->unk01 = 4;

        if (((Battle2200F0Object*)g_battle)->unk2c_bits.bit7 != 0)
        {
            self->unk54->unk206 = 0;
            set_camera_mode((Battle2492C0Object6*)self->unk54, 2, 0);
        }

        self->unkbc++;
        break;
    case 1:
    {
        if (!(flags & 0xB))
        {
            ((Battle2200F0Object*)g_battle)->unk68->unkf4 = status->unkf4 + 1;

            if (((Battle2200F0Object*)g_battle)->unk2c_bits.bit7 != 0)
            {
                float time = ((Battle2200F0Object*)g_battle)->unk68->unkbc;

                if (time <= 59994.0f)
                {
                    time -= ((Battle2200F0Object*)g_battle)->unk58;
                    float left = time;

                    if (left <= 0.0f)
                    {
                        left = 0.0f;
                    }

                    ((Battle2200F0Object*)g_battle)->unk68->unkbc = left;
                }
            }
        }

        bool opened = false;

        if (!(((Battle2200F0Object*)g_battle)->unk68->unk02 & 0x21))
        {
            s32 gauge_value = func_003F5D40(((Battle2200F0Object*)g_battle)->unk10);

            if (gauge_value >= 0x1900 && self->unkd8 != gauge_value && ((Battle2200F0Object*)g_battle)->unk68->unk08_bits.bit5 != 0)
            {
                BattleBonusAnnouncement* announcement = new (0) BattleBonusAnnouncement;

                if (announcement != 0)
                {
                    init_bonus_announcement((Battle242570Object5*)announcement, 1);
                    ((LibUpdateList*)g_renderer)->append_node(announcement, -1);
                    self->unka0 = 0;
                    self->unkfb = 0;
                    opened = true;
                    self->unka4 = 0;
                    self->unkfc = 0;
                    self->unkf7 = 1;
                }
            }

            self->unkd8 = gauge_value;
        }

        if (*(u8*)&((Battle2200F0Object*)g_battle)->unk68->unk01 >= 5 || battle_check_outcome((Battle21D680Object*)self))
        {
            ((Battle2200F0Object*)g_battle)->unk68->unk01 = 5;

            if (((Battle2200F0Object*)g_battle)->unk2c_bits.bit7 != 0)
            {
                set_camera_mode((Battle2492C0Object6*)self->unk54, 0x12, 1);
            }

            if (!opened && !(status_of(((Battle2200F0Object*)g_battle))->unk02 & 0x20))
            {
                ((Battle2200F0Object*)g_battle)->unk68->unk03 &= 0xCD;
                self->unkc0 = 0;
                self->unkbc++;
            }
        }
        else
        {
            update_battle_control((Battle21E710Object6*)self);
            float delay = ((Battle2200F0Object*)g_battle)->unk68->unkac;

            if (!(delay <= 0.0f))
            {
                delay -= ((Battle2200F0Object*)g_battle)->unk58;

                if (delay <= 0.0f)
                {
                    ((Battle2200F0Object*)g_battle)->unk68->unk03 &= ~0x10;
                }

                ((Battle2200F0Object*)g_battle)->unk68->unkac = delay;
            }
        }

        break;
    }
    case 2:
        update_battle_ending(self);
        break;
    case 3:
        self->unkc0++;

        if (self->unkc0 >= 5 && stage_of(((Battle2200F0Object*)g_battle))->pending_release_count <= 0)
        {
            destroy_current_stage((BattleStageHolder*)(((Battle2200F0Object*)g_battle)->unk18->stage_holder));
            self->unkc0 = 0;
            self->unkbc++;
        }

        break;
    default:
        if (((Battle2200F0Object*)g_battle)->unk18->field_file_reader->unke8 & 1)
        {
            func_004D65C0(self);
            self->func_slot10();
            ((Battle2200F0Object*)g_battle)->unk68->unk01 = 10;
            return;
        }

        break;
    }
}

struct Battle220570ObjectBitsf4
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

struct Battle220570Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[44];
    FieldVec4A unk40;
    s32 unk50;
    s32 unk54;
    u8 unk58[0x4];
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    u8 unk70[0x4];
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    u8 unk84[0x18];
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    u8 unkb8[0x4];
    s32 unkbc;
    s32 unkc0;
    s32 unkc4;
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x4];
    u16 unke4;
    u16 unke6;
    u16 unke8;
    u16 unkea;
    u16 unkec;
    u16 unkee;
    u16 unkf0;
    u16 unkf2;
    union
    {
    u8 unkf4;
    Battle220570ObjectBitsf4 unkf4_bits;
    };
    u8 unkf5[0x2];
    s8 unkf7;
    s8 unkf8;
    s8 unkf9;
    s8 unkfa;
    s8 unkfb;
    s8 unkfc;
    s8 unkfd;
    s8 unkfe;
    s8 unkff;
    s8 unk100;
};

/**
 * @brief Construct the battle kernel and copy the button layout from the system settings.
 * @param self Battle kernel.
 * @return The kernel.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_battle_kernel(Battle220570Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15DA40;
    self->unkbc = 0;
    self->unkc0 = 0;
    self->unkc4 = 0;
    self->unkc8 = 0;
    self->unkcc = 0;
    self->unkd0 = 0;
    memset(self->unk14, 0, 0x20);
    clear_vector((LibVector4*)&self->unk40);
    self->unk50 = *(s32*)&g_battle->app->characters;
    self->unk54 = *(s32*)&g_battle->app->camera;
    self->unk64 = 0;
    self->unk74 = 0;
    self->unk5c = 0;
    self->unk7c = 0;
    self->unkff = 0;
    self->unkf9 = 0;
    self->unk68 = 0;
    self->unk78 = 0;
    self->unk60 = 0;
    self->unk80 = 0;
    self->unk100 = 0;
    self->unkfa = 0;
    self->unk6c = 0;
    self->unkdc = 0xFF;
    self->unkb0 = 0;
    self->unk9c = 0;
    self->unkb4 = 0;
    self->unka0 = 0;
    self->unkfb = 0;
    self->unka4 = 0;
    self->unkfc = 0;
    self->unkf7 = 1;
    self->unka8 = 0;
    self->unkfd = 0;
    self->unkac = 0;
    self->unkfe = 0;
    self->unkf8 = 1;
    self->unkf4_bits.bit0 = 1;
    self->unkf4_bits.bit1 = 0;
    self->unkf4_bits.bit3 = 1;
    self->unkf4_bits.bit4 = 0;
    self->unkf4_bits.bit5 = 0;
    self->unkf4_bits.bit6 = 0;
    BattleData_4* settings = g_battle->settings;
    self->unke4 = settings->unk00;
    self->unke6 = settings->unk02;
    self->unke8 = settings->unk04;
    self->unkea = settings->unk06;
    self->unkec = settings->unk08;
    self->unkee = settings->unk0a;
    self->unkf0 = settings->unk0c;
    self->unkf2 = settings->unk0e;
    self->unkd4 = 0;
    self->unkd8 = ((LibProtectedValues*)(g_battle->bonus_values))->get_large_value();
    return self;
}
