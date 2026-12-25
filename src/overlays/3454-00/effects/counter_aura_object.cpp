#include "overlays/3454-00/effects/counter_aura_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;

struct Battle3ADD30Object;
struct Battle3B9B70Object10;
struct Battle3BA0D0Object;
struct Battle3BA0D0Object4;
struct Battle3BA0D0Object5;
struct Battle3BA0D0Object6;
class Battle3BAA30Object;
struct Battle3BAA30Object3;
struct Battle3C8A10Object6;
struct Battle3C8B30Object4;

class Battle3B9B70Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x2C];
    u8 unk30[16];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    Battle3B9B70Object10* unk4c;
    u8 unk50[0x8];
    float unk58;
    s32 unk5c;
};

struct Battle3B9B70Object11
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    u32 unk2c;
    u32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
};

struct Battle3B9B70Object3
{
    u8 unk00[0xE0];
    Battle3B9B70Object11 unke0;
};

struct Battle3B9B70Object10
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4C4];
    float unk520;
};

struct Battle3B9B70Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[8];
};

class Battle3B9B70Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    float unk954;
    u32 unk958;
    float unk95c;
    float unk960;
    u32 unk964;
    float unk968;
    s8 unk96c;
    u8 unk96d[0x3];
    Battle3B9B70Object5 unk970;
    Battle3B9B70Object5 unk9b0;
    u8 unk9f0[0xA0];
    s32 unka90;
    s32 unka94;
    s32 unka98;
    float unka9c;
    s32 unkaa0;
    s32 unkaa4;
    u8 unkaa8[0x10];
    s8 unkab8;
};

/**/

struct Battle3B9B70Object8
{
    u8 unk00[0x8];
};

/**
 * @brief Set a box and the two values after it.
 * @param range The box.
 * @param position Center of the box.
 * @param size Size of the box; half of it is stored.
 * @param value First value.
 * @param value2 Second value.
 */
static inline void set_range(Battle3B9B70Object5* range, const FieldVec4A& position, const FieldVec4A& size, float value, float value2)
{
    range->unk00 = position;
    vu0_scale_xyz(&range->unk10, &size, 0.5f);
    range->unk30 = value;
    range->unk34 = value2;
}

/**
 * @brief Set up a burst.
 * @param target The target.
 * @param count Number of particles.
 * @param first First value.
 * @param second Second value.
 * @param value Third value.
 */
static inline void set_burst(Battle3B9B70Object4* target, s32 count, s32 first, s32 second, float value)
{
    target->unka90 = count;
    target->unka94 = -1;
    target->unka98 = 4;
    target->unka9c = value;
    target->unkaa0 = first;
    target->unkaa4 = second;
}

/** @brief Make a shock wave around the actor at every interval until all of them are out. */
void BattleCounterAuraAroundEffect::update()
{
    Battle3B9B70Object7* self = (Battle3B9B70Object7*)this;
    Battle3B9B70Object8 resources;
    FieldVec4A size;
    FieldVec4A extent;
    FieldVec4A axis;
    BattleStatus* status = g_battle->status;

    if (status->phase >= 7)
    {
        self->func_slot20();
        return;
    }

    if (status->pause_flags == 0)
    {
        float time = self->unk58 - D_1B6688;
        self->unk58 = time;

        if (time <= 0.0f)
        {
            set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));
            Battle3B9B70Object3* aura_settings = (Battle3B9B70Object3*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x2C);
            self->unk58 = aura_settings->unke0.unk38;
            Battle3B9B70Object11* settings = &aura_settings->unke0;
            resident_sound_play_at(g_sound, 0x224, self->unk4c->unk58, 0, 0, 0x7F, 0);
            void* memory = (void*)func_00100AC0(0xAC0, 0);

            if (memory != 0)
            {
                memory = (void*)(s32)func_003977D0((Battle3977D0Object*)memory);
            }

            Battle3B9B70Object4* wave = (Battle3B9B70Object4*)memory;

            if (wave != 0)
            {
                float radius = self->unk4c->unk520;
                size = settings->unk00;
                size.x += 300.0f;
                size.y += 300.0f;
                extent = settings->unk10;
                float rise = settings->unk20;
                float fall = settings->unk24;
                wave->unk938 = 1;
                wave->unk96c = settings->unk28;
                u32 inner_color = settings->unk2c;
                u32 outer_color = settings->unk30;
                wave->unk950 = radius;
                s32 inner_alpha = (inner_color >> 0x18) & 0xFF;
                wave->unk958 = inner_color;
                wave->unk954 = (float)(u32)inner_alpha;
                wave->unk95c = radius - 150.0f;
                wave->unk964 = outer_color;
                wave->unk960 = (float)((outer_color >> 0x18) & 0xFF);
                wave->unk968 = 10.0f;
                wave->func_slot20(self->unk30);
                wave->unkab8 = 1;
                set_burst(wave, self->unk48, self->unk40 >> 1, self->unk44 >> 1, settings->unk3c);
                Battle3B9B70Object5* first_sheet = &wave->unk970;
                set_range(first_sheet, size, extent, rise, fall);
                first_sheet->unk34 *= 0.5f;
                Battle3B9B70Object5* second_sheet = &wave->unk9b0;
                set_range(second_sheet, size, extent, rise, fall);
                second_sheet->unk34 *= 0.5f;
                axis.z = 0.5f - battle_random_fraction();
                axis.y = 0.5f - battle_random_fraction();
                axis.x = 0.5f - battle_random_fraction();
                func_004CF5E0(&axis);
                wave->unk910 = axis;
                bool is_added = 0;

                if (wave->func_slot108() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 0, 2);

                    if (slot >= 0)
                    {
                        is_added = 1;
                        wave->unk820 = 2;
                        wave->unk824 = slot;
                    }
                }

                if (!is_added)
                {
                    wave->func_slot10();
                    func_00121FE0(0);
                }
            }

            self->unk5c++;

            if (self->unk5c >= settings->unk34)
            {
                self->func_slot20();
            }
        }
    }
}

struct Battle3BA0D0Object2
{
    u8 unk00[0x60];
    u8 unk60[724];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x154];
    FieldVec4A unk490;
    u8 unk4a0[0x28];
    Battle3BA0D0Object6* unk4c8;
    u8 unk4cc[0x44];
    s32 unk510;
    Battle3BA0D0Object5* unk514;
    s32 unk518;
    s32 unk51c;
    s32 unk520;
    u8 unk524[0x4];
    u8 unk528;
};

struct Battle3BA0D0Object5
{
    u8 unk00[0x510];
    Battle3BA0D0Object4* unk510;
    s32 unk514;
};

struct Battle3BA0D0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

struct Battle3BA0D0Object6
{
    u8 unk00[0x224];
    s32 unk224;
    Battle3BA0D0Object* unk228;
};

struct Battle3BA0D0Object
{
    s32 unk00;
    Battle3BA0D0Object* unk04;
    Battle3BA0D0Object* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    s32 unk44;
    s8 unk48;
};

struct Battle3BA0D0Object3
{
    FieldVec4A unk00;
};

struct Battle3BA0D0ObjectInit : Battle3BA0D0Object
{
    Battle3BA0D0ObjectInit()
    {
    }

    ~Battle3BA0D0ObjectInit();
};

struct Battle3BA0D0ObjectMade : Battle3BA0D0ObjectInit
{
    Battle3BA0D0ObjectMade()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_16D668;
    unk40 = 0;
    unk44 = 0;
    }
};

struct Battle3BA0D0ObjectInit2 : Battle3BA0D0Object
{
    Battle3BA0D0ObjectInit2()
    {
    }

    ~Battle3BA0D0ObjectInit2();
};

struct Battle3BA0D0ObjectMade2 : Battle3BA0D0ObjectInit2
{
    Battle3BA0D0ObjectMade2()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_16D668;
    unk40 = 0;
    unk44 = 0;
    }
};

/**
 * @brief Hit an actor with the item effect, leave a burst of particles at the hit and finish the flight.
 *
 * Some kinds only hit their own target. The kind that jumps between actors tells the next aura which actor to
 * skip.
 *
 * @param self Aura.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void func_003BA0D0(Battle3BA0D0Object2* self, s32 origin, Battle3BA0D0Object3* point, Battle3BA0D0Object4* hit_actor)
{
    FieldVec4A hit_position;
    FieldVec4A direction;
    FieldVec4A actor_position;
    s32 kind;
    Battle3BA0D0Object5* next_aura;
    Battle3BA0D0Object6* trail;
    Battle3BA0D0Object* burst;
    Battle3BA0D0Object* next_burst;
    Battle3BA0D0Object6* burst_trail;
    Battle3BA0D0Object* ground_burst;
    Battle3BA0D0Object* next_ground_burst;
    kind = self->unk518;

    if (kind != 0x20)
    {
        switch (kind)
        {
        case 2:
            if ((s32)hit_actor == self->unk510)
            {
                return;
            }

            next_aura = self->unk514;

            if (next_aura != 0)
            {
                next_aura->unk510 = hit_actor;
                self->unk514->unk514 = 0;
            }

            break;
        case 1:
        case 8:
            if ((s32)hit_actor != self->unk334)
            {
                return;
            }

            break;
        }
    }
    else if ((s32)hit_actor == self->unk338 && self->unk528 == 0)
    {
        return;
    }

    if (kind != 0x20)
    {
        hit_position = hit_actor->unk60;
        hit_position.y -= 0.5f * hit_actor->get_unk698();
        vu0_difference_xyz_keep_start(&direction, &hit_position, self->unk60);
        func_004CF5E0(&direction);
        vu0_load_direction_and_scale(&direction, hit_actor->unk520);
        vu0_end_move_along_xyz(&hit_position);
        apply_item_hit((Battle295C00Object2*)self->unk338, (BattleActor*)hit_actor, kind, self->unk51c, self->unk520, (FieldVec4A*)origin, &hit_position);
        trail = self->unk4c8;

        if (trail != 0 && trail->unk224 != 0)
        {
            burst = new (0) Battle3BA0D0ObjectMade;

            if (burst != 0)
            {
                burst->unk10 = hit_position;
                burst->unk20 = self->unk490;
                burst->unk30 = 30.0f;
                burst->unk34 = 1.0f;
                burst->unk38 = 10.0f;
                burst->unk3c = -10.0f;
                burst->unk48 = 1;
                next_burst = trail->unk228;

                if (next_burst != 0)
                {
                    next_burst->unk04 = burst;
                    burst->unk08 = trail->unk228;
                }

                trail->unk228 = burst;
            }
        }
    }
    else
    {
        actor_position = hit_actor->unk60;
        apply_item_hit((Battle295C00Object2*)self->unk338, (BattleActor*)hit_actor, kind, self->unk51c, self->unk520, (FieldVec4A*)origin, &actor_position);
        burst_trail = self->unk4c8;

        if (burst_trail != 0 && burst_trail->unk224 != 0)
        {
            ground_burst = new (0) Battle3BA0D0ObjectMade2;

            if (ground_burst != 0)
            {
                ground_burst->unk10 = point->unk00;
                ground_burst->unk20 = self->unk490;
                ground_burst->unk30 = 30.0f;
                ground_burst->unk34 = 1.0f;
                ground_burst->unk38 = 10.0f;
                ground_burst->unk3c = -10.0f;
                ground_burst->unk48 = 1;
                next_ground_burst = burst_trail->unk228;

                if (next_ground_burst != 0)
                {
                    next_ground_burst->unk04 = ground_burst;
                    ground_burst->unk08 = burst_trail->unk228;
                }

                burst_trail->unk228 = ground_burst;
            }
        }
    }

    finish_flight((Battle3C8A10Object6*)self);
}

/**
 * @brief Move the aura on and turn it up a little when it is below the ground.
 *
 * The aura ends when the battle is over.
 *
 */
void BattleCounterAura::update()
{
    if (g_battle->status->phase >= 7)
    {
        finish_flight((Battle3C8A10Object6*)this);
        return;
    }

    func_003C8B30((Battle3C8B30Object4*)this);
    FieldVec4A current_position = position;

    if (!(current_position.y <= get_ground_height(&current_position)))
    {
        FieldVec4A direction = this->direction;

        if (!(direction.y < 0.0f))
        {
            direction.y = -0.01f;
            func_004CF5E0(&direction);
            this->direction = direction;
        }
    }
}

struct Battle3BA4A0Object2
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x10];
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    float unk60;
    u8 unk64[0xC];
    u8 unk70[192];
    u8 unk130[112];
    u8 unk1a0[112];
    u8 unk210[1];
};
struct Battle3BA4A0Object3
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    u8 unk60[16];
    FieldVec4A unk70;
    u8 unk80[0x10];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1AC];
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x10];
    FieldVec4A unk2b0;
    u8 unk2c0[0x1A0];
    FieldVec4A unk460;
    u8 unk470[0x20];
    FieldVec4A unk490;
    u8 unk4a0[0x10];
    FieldVec4A unk4b0;
    s32 unk4c0;
    u8 unk4c4[0x14];
    float unk4d8;
    u8 unk4dc[0x8];
    float unk4e4;
    u8 unk4e8[0x8];
    s8 unk4f0;
    u8 unk4f1[0x2];
    s8 unk4f3;
    u8 unk4f4[0x3];
    s8 unk4f7;
    u8 unk4f8[0x20];
    s32 unk518;
    u8 unk51c[0x8];
    s32 unk524;
    s8 unk528;
};
struct Battle3BA4A0Object5
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};
struct Battle3BA4A0Object4
{
    u8 unk00[8];
};

/**
 * @brief Set a kind and its time.
 * @param self The object.
 * @param kind The kind.
 * @param time The time.
 */
static inline void set_life(Battle3BA4A0Object3* self, s32 kind, float time)
{
    self->unk298 = kind;
    self->unk29c = time;
}

/**
 * @brief Start a color fade.
 * @param self The object.
 * @param kind Kind of fade.
 * @param color New color, or null to keep it.
 * @param time Time the fade takes.
 */
static inline void start_fade(Battle3BA4A0Object3* self, s32 kind, const FieldVec4A* color, float time)
{
    self->unk4c0 = kind;

    if (color != 0)
    {
        self->unk4b0 = *color;
    }

    self->unk4d8 = time;

    if (time > 0.0f)
    {
        self->unk4f3 = 1;
    }
}

/**
 * @brief Get one component of a direction.
 * @param scattered Whether to pick it at random.
 * @return A value from -1 to 1, or -1 when not random.
 */
static inline float direction_component(bool scattered)
{
    if (scattered)
    {
        u32 bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
        return 1.0f - 2.0f * (*(float*)&bits - 1.0f);
    }

    return -1.0f;
}

/**
 * @brief Pick the settings of the aura's kind, set the start direction and load the model.
 * @param effect Aura.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 func_003BA4A0(void* effect, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    Battle3BA4A0Object4 resources;
    FieldVec4A origin;
    FieldVec4A direction;
    Battle3BA4A0Object5 sine_cosine;
    FieldVec4A start_direction;
    FieldVec4A angles;
    FieldVec4A burst_origin;
    FieldVec4A burst_goal;
    FieldVec4A scatter_origin;
    FieldVec4A scatter_goal;
    Battle3BA4A0Object2* settings;
    float fade_frames;
    float spread;
    bool fades_color;
    float scale;
    float fade_rate;
    s32 kind;
    Battle3BA4A0Object3* self = (Battle3BA4A0Object3*)effect;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);
    Battle3BA4A0Object2* aura_settings = (Battle3BA4A0Object2*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x2C);
    kind = self->unk518;

    switch (kind)
    {
    case 1:
        settings = aura_settings;
        fade_frames = 10.0f;
        fades_color = 0;
        break;
    case 2:
        settings = (Battle3BA4A0Object2*)aura_settings->unk70;
        clear_vector((LibVector4*)&origin);
        fade_frames = 10.0f;
        fades_color = 0;
        direction = self->unk2b0;
        float angle = battle_get_angle_between(&origin, &direction, 0);

        if (self->unk524 == 0)
        {
            angle += 0.61086524f;
        }
        else
        {
            angle -= 0.61086524f;
        }

        func_004CC2D0(angle, &sine_cosine);
        direction.x = sine_cosine.unk08;
        direction.z = sine_cosine.unk0c;
        func_004CF5E0(&direction);
        self->unk2b0 = direction;
        break;
    case 8:
        settings = (Battle3BA4A0Object2*)aura_settings->unk130;
        fade_frames = 30.0f;
        fades_color = 1;
        break;
    case 0x10:
        clear_vector((LibVector4*)&burst_origin);
        fade_frames = 30.0f;
        burst_goal.x = direction_component(true);
        burst_goal.y = direction_component(false);
        burst_goal.z = direction_component(true);
        settings = (Battle3BA4A0Object2*)aura_settings->unk1a0;
        spread = 0.87266463f;
        turn_direction_toward(&burst_origin, &burst_goal, (Battle3ADD30Object*)&self->unk2b0, spread, 0);
        fades_color = 1;
        break;
    default:
        clear_vector((LibVector4*)&scatter_origin);
        fade_frames = 30.0f;
        scatter_goal.x = direction_component(true);
        scatter_goal.y = direction_component(false);
        scatter_goal.z = direction_component(true);
        settings = (Battle3BA4A0Object2*)aura_settings->unk210;
        spread = 0.87266463f;
        turn_direction_toward(&scatter_origin, &scatter_goal, (Battle3ADD30Object*)&self->unk2b0, spread, 0);
        self->unk528 = 0;
        fades_color = 1;
        break;
    }

    self->unk70 = settings->unk30;
    self->unk460 = settings->unk40;
    start_direction = self->unk2b0;
    vu0_move_along_xyz(self->unk60, self->unk60, &start_direction, 30.0f);
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &start_direction, 0.0f);
    func_004CE4C0(self->unk90, &angles);

    if (fades_color)
    {
        start_fade(self, 2, &settings->unk50, settings->unk50.w);
    }
    else
    {
        start_fade(self, 0, 0, 0.0f);
    }

    if (fade_frames != 0.0f)
    {
        fade_rate = 1.0f / fade_frames;
    }
    else
    {
        fade_rate = 1.0f;
    }

    self->unk4e4 = fade_rate;
    set_life(self, 1, settings->unk60);
    self->unk4f0 = 3;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)settings);
    self->unk490 = settings->unk10;
    self->unk4f7 = 1;

    if (kind == 0x10 || kind == 0x20)
    {
        self->unkeb = 0;
        lib_scene_set_hidden(self->unk50, true);
    }

    return 1;
}

class Battle3BAA30Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual float func_slot1C(s32 value0);

    virtual s32 func_slot20();

    virtual void func_slot24();

    u8 unk04[0x18];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c;
    u8 unk2d[0x1];
    u8 unk2e;
    u8 unk2f[0x1];
    Battle3BAA30Object* unk30;
    u8 unk34[0xC];
    Battle3BAA30Object3* unk40;
};

class Battle3BAA30Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);
};

struct Battle3BAA30Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Keep the stars over the head of the confused actor and emit new ones.
 *
 * The emitter stops with the battle or when its time is up, and is released once the last star is gone.
 *
 */
void BattleConfusionEffect::update()
{
    Battle3BAA30Object2* self = (Battle3BAA30Object2*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2c))
    {
        Battle3BAA30Object* emitter = self->unk30;

        if (emitter != 0)
        {
            FieldVec4A head_position = self->unk40->unk60;
            head_position.y -= self->unk40->unk698;
            emitter->func_slot20(&head_position);
        }

        u8 ignored_pauses = self->unk2c;
        BattleStatus* status = g_battle->status;

        if (!has_missing_bits(status->pause_flags, ignored_pauses))
        {
            if (self->unk2e == 0)
            {
                if (status->phase <= 4)
                {
                    float time = self->unk28 - g_frame_ticks;
                    self->unk28 = time;

                    if (time <= 0.0f)
                    {
                        self->unk28 = time + self->unk24;
                        self->func_slot1C((s32)status);
                    }

                    if (!(self->unk1c < 0.0f))
                    {
                        float age = self->unk20 + g_frame_ticks;
                        self->unk20 = age;

                        if (!(age < self->unk1c))
                        {
                            self->unk2e = 1;
                        }
                    }
                }
                else
                {
                    self->unk2e = 1;
                }
            }
            else if (self->func_slot20() != 0)
            {
                self->func_slot24();
            }
        }
    }
}

struct Battle3BABC0Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x4];
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c[0x4];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    float unkac;
    u8 unkb0[0x4];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    float unkc8;
    u8 unkcc[0x4];
    s32 unkd0;
    float unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x8];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    float unk110;
    float unk114;
    s32 unk118;
    u8 unk11c;
    u8 unk11d;
    u8 unk11e;
    u8 unk11f;
    u8 unk120;
    u8 unk121;
    u8 unk122;
    u8 unk123;
    u8 unk124;
    u8 unk125;
    u8 unk126;
    u8 unk127;
    u8 unk128[0x8];
};

class Battle3BABC0Emitter
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(Battle3BABC0Params* params);

    virtual void func_slot10(Battle3BABC0Params* params);
};

struct Battle3BABC0Object3
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x8];
    float unk24;
    u8 unk28[0x4];
    s8 unk2c;
    u8 unk2d[0x3];
    u8 unk30[0x10];
    BattleActor* unk40;
};

/**
 * @brief Start the stars that circle over the head of a confused actor.
 *
 * The number and the size of the stars depend on the size of the actor.
 *
 * @param effect Confusion effect.
 * @param actor Confused actor.
 * @return One if the effect was started.
 */
s32 start_confusion_effect(void* effect, BattleActor* actor)
{
    Battle3BABC0Object3* self = (Battle3BABC0Object3*)effect;
    BattleActor* target = actor;
    Battle3BABC0Params params;
    self->unk40 = target;
    ((Battle3BABC0Emitter*)self->unk30)->func_slot10(&params);
    float height = target->height;
    float radius = target->radius;
    radius = ee_min(radius, height);
    radius = ee_max(radius, 35.0f);
    float scale;
    s32 count;

    if (radius <= 50.0f)
    {
        self->unk24 = 28.0f;
        count = 4;
        scale = 1.25f;
    }
    else if (radius <= 100.0f)
    {
        self->unk24 = 24.0f;
        count = 5;
        scale = 1.45f;
    }
    else
    {
        self->unk24 = 20.0f;
        count = 6;
        scale = 1.75f;
    }

    params.unk00 = target->position;
    params.unk00.y -= height;
    params.unk20.x = 96.0f;
    params.unk20.y = 48.0f;
    params.unk20.z = 16.0f;
    params.unk88 = 1;
    params.unk94 = 3;
    params.unk9c = 0.35f * radius;
    BattleState* battle = g_battle;
    params.unk80 = (int)battle->app->clut_changer->unk00->unk220;
    params.unka0 = 0x1C;
    float size = 2.2857144f * radius;
    params.unk30 = size;
    params.unk34 = size;
    params.unk38 = size;
    params.unk50 = 0.7853982f;
    params.unk54 = 0.7853982f;
    params.unk58 = 0.7853982f;
    params.unk70 = 2.3561945f;
    params.unk74 = 2.3561945f;
    params.unk78 = 2.3561945f;
    params.unk7c = 1.0f;
    params.unkb4 = -50.0f;
    params.unkb8 = -150.0f;
    params.unkbc = scale;
    params.unkc0 = scale;
    params.unkc8 = 0.15707964f;
    params.unkd0 = 3;
    params.unkd4 = 1.0f;
    params.unkd8 = radius;
    params.unkdc = count;
    params.unke0 = 1;
    params.unk125 = 1;
    params.unk127 = 2;
    self->unk2c = 2;

    bool started = ((BattleSparkEmitter*)((Battle39B500Object4*)self->unk30))->BattleSparkEmitter::create_model((const Battle39B500Settings*)&params) != 0;

    if (started)
    {
        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

        if (slot >= 0)
        {
            self->unk14 = 2;
            self->unk18 = slot;
            return 1;
        }
    }

    return 0;
}
