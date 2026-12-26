#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/thunder_object.h"
#include "overlays/3454-00/magic/lightning_bind.h"
#include "overlays/3454-00/battle_thunder_grid.h"

class BattleActor;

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

/**
 * @brief Hit every living actor that the lightning goes through, every six ticks, and end when the lightning is over.
 */
void BattleLightningBlast::update_lightning_blast()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0 || status->phase >= 9)
    {
        return;
    }

    if (unk5c != 0)
    {
        if (unk5c->func_slot18() != 0)
        {
            if (g_battle->status->phase < 6)
            {
                unk60 += g_frame_ticks;

                if (!(unk60 < 6.0f))
                {
                    unk60 = 0.0f;
                    FieldVec4A start = unk30;
                    FieldVec4A end;
                    float length = unk5c->unk04->unk5c;
                    length = ee_max(length, 10.0f);
                    vu0_move_along_xyzw(&end, &start, &unk40, length);
                    g_ground_test_radius = 50.0f;
                    g_shape_test_mask = 1;
                    g_second_shape_test_mask = 1;
                    BattleCharacterManager* actors = g_battle->app->characters;
                    u8 side = battle_get_side(unk54, unk50);

                    for (s32 actor_index = 0; actor_index < 11; actor_index++)
                    {
                        BattleActor* actor = (actors->actors)[actor_index];

                        if (actor != 0 && side == battle_get_side(actor, unk50) && !actor->is_down() &&
                            !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            FieldVec4A hits[2];

                            if (collision_hits_segment((u8*)actor + 0x294, &start, &end))
                            {
                                s32 index = find_nearest_point(&start, hits, shape_hit_contact_points((LibVector4*)hits), 0);
                                battle_apply_attack_hit(unk50, actor, &hits[index], unk64, unk68, &start, (s32)(256.0f * unk6c), 0, 0);
                            }
                        }
                    }

                    g_ground_test_radius = 0.0f;
                }
            }
        }
        else
        {
            unk70 = 1;
            delete unk5c;
            unk5c = 0;
            FlushCache(0);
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

/**
 * @brief Make the visible lightning along the line. If that fails, the blast counts as over.
 * @return Always one.
 */
s32 BattleLightningBlast::start_lightning_blast()
{
    BattleThunderEmitter* thunder = new (0) BattleThunderEmitter;

    if (thunder != 0)
    {
        BattleThunderSettings settings;
        thunder->set_default_settings(&settings);
        settings.position = unk30;
        settings.direction = unk40;
        settings.color.x = 128.0f;
        settings.color.y = 255.0f;
        settings.color.z = 92.0f;
        settings.color.w = 128.0f;
        settings.emission_flags = 1;
        settings.emission_rate = 5.0f;
        settings.start_radius = -15.0f;
        settings.image_file = unk58;
        settings.image_index = 1;
        settings.length = 1000.0f;
        settings.growth_speed = 5000.0f;
        settings.alpha_speed = -100.0f;
        settings.alpha_acceleration = -180.0f;
        settings.tip_alpha = 70.0f;
        settings.width = 15.0f;
        settings.width_spread = 5.0f;
        settings.smallest_offset = 10.0f;
        settings.largest_offset = 25.0f;
        settings.jitter_interval = 5.0f;
        settings.jitter_interval_spread = 4.0f;
        settings.segment_count = 15;
        settings.cell_count = 75;

        if (thunder->create_model(&settings) != 0)
        {
            unk5c = (Battle386D60Line*)thunder;
            ((Battle386FF0Object3*)thunder->model)->func_slotFC();
        }
        else
        {
            unk70 = 1;

            delete thunder;

            FlushCache(0);
        }
    }
    else
    {
        unk70 = 1;
    }

    return 1;
}

/** @brief Destroy the lightning and stop its sounds. */
BattleLightningBlast::~BattleLightningBlast()
{
}
