#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/inline_methods.h"
#include "overlays/3454-00/magic/fairy_light.h"

struct Battle38DFF0Object
{
    u8 unk00[0x60];
    u8 unk60[724];
    void* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x4];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0x10C];
    s32 unk4a4;
};

/**
 * @brief End the light. If it has not reached its target yet, the spell is applied now.
 * @param self Effect to work on.
 */
void fade_out_fairy_light(Battle38DFF0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        if (self->unk36c < 2)
        {
            battle_apply_attack_hit(self->unk338, self->unk334, self->unk60, self->unk358, self->unk35c, 0, self->unk394 * self->unk390, 0, 0);
        }

        self->unk36c = 3;
        s32 particles = self->unk4a4;

        if (particles != 0)
        {
            stop_effect_emitters((void*)(particles + 0xD0));
        }
    }

    self->unk364 += g_frame_ticks;
}

class Battle38E0A0Object2;
class Battle38E0A0Object4;

struct Battle270480Object4;
class Battle38E0A0Object12;
class Battle38E0A0Object13;
class Battle38E0A0Object3;
struct Battle38E0A0Object5;
struct Battle38E0A0Object6;
class Battle38EBB0Object;
class Battle38EBB0Object3;
struct BattleResetFields69020;

void func_004AF060(void* object0);

float func_004CCBE0(void* object0, void* object1);

struct Battle38E0A0Object7
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    Battle38E0A0Object6* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0x22];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    s8 unk39d;
    u8 unk39e[0xC2];
    FieldVec4A unk460;
    FieldVec4A unk470;
    FieldVec4A unk480;
    Battle38E0A0Object5* unk490;
    Battle38E0A0Object12* unk494;
    Battle38E0A0Object3* unk498;
    Battle38E0A0Object4* unk49c;
    u8 unk4a0[0x4];
    Battle38E0A0Object2* unk4a4;
    s32 unk4a8;
    float unk4ac;
    u8 unk4b0;
};

class Battle38E0A0Object2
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x54];
    Battle38E0A0Object13* unk58;
    u8 unk5c[0x14];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    Battle38E0A0Object6* unk174;
};

class Battle38E0A0Object13
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);
};

struct Battle38E0A0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    /** @brief Get unk698. */
    float get_unk698() const
    {
    return unk698;
    }

    /** @brief Get unk520. */
    float get_unk520() const
    {
    return unk520;
    }
};

class Battle38E0A0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);
};

class Battle38E0A0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);

    u8 unk04[0x228];
    float unk22c;
};

class Battle38E0A0Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position, float time, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent);
};

struct Battle38E0A0Object5
{
    u8 unk00[0x1FA];
    s8 unk1fa;
    s8 unk1fb;
};

struct Battle38E0A0Object2Layout
{
    s32 unk00;
    u8 unk04[0x54];
    Battle38E0A0Object13* unk58;
    u8 unk5c[0x14];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    Battle38E0A0Object6* unk174;
    u8 unk178[0xA8];
};

struct Battle38E0A0Object2LayoutInit : Battle38E0A0Object2Layout
{
    Battle38E0A0Object2LayoutInit()
    {
    construct_battle_model_object(this);
    }

    ~Battle38E0A0Object2LayoutInit();
};

struct Battle38E0A0Object2LayoutMade : Battle38E0A0Object2LayoutInit
{
    Battle38E0A0Object2LayoutMade()
    {
    func_003B60D0((Battle3B60D0Object2*)unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    }
};

/**
 * @brief Wrap an angle that passed a full turn.
 * @param angle Angle in radians.
 * @return Wrapped angle.
 */
static inline float wrap_turn(float angle)
{
    if (!(angle < 6.2831855f))
    {
        angle -= 6.2831855f;
    }

    return angle;
}

/**
 * @brief Set the next middle point from the curve.
 * @param self Object.
 * @param t Place along the curve from 0 to 1.
 * @return New middle point.
 */
static inline FieldVec4A update_middle(Battle38E0A0Object7* self, float t)
{
    FieldVec4A point = ((LibVectorCurveTrack*)self->unk494)->sample_once(t);
    return self->unk460 = point;
}

/**
 * @brief Move an effect to one of its points.
 * @param effect Effect.
 * @param index Point index.
 */
static inline void place_at_part(Battle38E0A0Object2* effect, s32 index)
{
    FieldVec4A position;
    get_target_scale((Battle3B5900Object2*)effect->unkd0, &position, index);
    effect->unk70 = position;
}

/**
 * @brief Fly the light along a curve to the target, let it circle the target while it rises, then send it away and fade it out. It hits the target when the
 * curve ends.
 */
void BattleFairyLightEffect::update()
{
    Battle38E0A0Object7* self = (Battle38E0A0Object7*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    if (self->unk4a4 != 0)
    {
        self->unk4a4->unk58->func_slot20(&self->unk334->unk60);
    }

    if (self->unk498 != 0)
    {
        self->unk498->func_slot20(&self->unk60);
    }

    if (self->unk49c != 0)
    {
        self->unk49c->func_slot20(&self->unk60);
    }

    if (self->unk4b0 != 0)
    {
        FieldVec4A tint = self->unk40;
        float opacity = tint.x;
        opacity += 0.05f;
        opacity = ee_min_tied(opacity, 1.0f);
        tint.x = opacity;
        tint.y = opacity;
        tint.z = opacity;
        tint.w = opacity;
        battle_effect_body_set_color((Battle270810Object6*)self, &tint);

        if (self->unk498 != 0)
        {
            u8 alpha = (u8)(64.0f * opacity);
            set_faint_light_color((u8*)self->unk498, alpha << 24, 0x81);
        }

        if (self->unk49c != 0)
        {
            self->unk49c->unk22c = opacity;
        }

        if (opacity == 1.0f)
        {
            set_model_render_mode((Battle270480Object4*)self, (u8)0);
            self->unk4b0 = 0;
        }
    }

    float time = self->unk368;

    switch (self->unk36c)
    {
    case 0:
    {
        float angle = battle_get_angle_between(&self->unk334->unk60, &self->unk60, 0);
        angle += 1.5707964f;
        FieldVec4A turn;
        func_004CC2D0((wrap_turn(angle)), &turn);
        float reach = 50.0f + self->unk334->get_unk520();
        FieldVec4A offset;
        offset.x = reach * turn.z;
        offset.y = -0.5f * self->unk334->get_unk698();
        offset.z = reach * turn.w;
        offset.w = 1.0f;
        self->unk470 = offset;
        self->unk36c = 1;
    }
    case 1:
    {
        vu0_load_sum_vf1(&self->unk334->unk60, &self->unk470);
        FieldVec4A middle;

        if (time != 0.0f)
        {
            middle = self->unk460;
        }
        else
        {
            vu0_load_vf2_and_scale(&self->unk60, 0.5f);
            vu0_store_scaled_sum_vf2(&middle);
        }

        FieldVec4A end;
        vu0_store_grid_frame_vector(&end);
        reset_trail_state((BattleResetFields69020*)self->unk494);
        FieldVec4A tangent;
        clear_vector((LibVector4*)&tangent);
        self->unk494->func_slot20(&self->unk60, 0.0f, &tangent, &tangent);
        self->unk494->func_slot20(&middle, 0.5f, &tangent, &tangent);
        self->unk494->func_slot20(&end, 1.0f, &tangent, &tangent);
        func_004AF060(self->unk494);
        float step = 1.0f / (60.0f - time);
        FieldVec4A place = ((LibVectorCurveTrack*)self->unk494)->sample_once(step);
        self->unk60 = place;
        update_middle(self, 0.5f + 0.5f * step);
        FieldVec4A ahead = ((LibVectorCurveTrack*)self->unk494)->sample_once(0.01f + step);
        func_004CEE30(&place, &ahead, 0.0f);
        func_004CE4C0(self->unk90, &place);

        if (!(time < 40.0f))
        {
            void* matrix = self->unk90;
            FieldVec4A rotation;
            func_004CDA40(&rotation, matrix);
            rotation.z = 0.5235988f;
            func_004CE4C0(matrix, &rotation);

            if (!(time + D_1B6688 < 60.0f))
            {
                self->unk36c = 2;
                time = 0.0f;
                self->unk480 = end;
                FieldVec4A center = self->unk334->unk60;
                FieldVec4A position = self->unk60;
                self->unk4ac = battle_get_angle_between(&center, &position, 0);
                Battle38E0A0Object2* effect = (Battle38E0A0Object2*)new (0) Battle38E0A0Object2LayoutMade;

                if (effect != 0)
                {
                    effect->unk174 = self->unk334;

                    if (effect->func_slot50(self->unk4a8, 0, 0) != 0)
                    {
                        effect->unk58->func_slot20(&self->unk334->unk60);
                        place_at_part(effect, 2);
                        self->unk4a4 = effect;
                    }
                    else if (effect != 0)
                    {
                        effect->func_slot10();
                    }
                }

                if (self->unk490 != 0)
                {
                    self->unk490->unk1fb = 1;
                }

                battle_apply_attack_hit(self->unk338, self->unk334, &self->unk60, self->unk358, self->unk35c, 0, (s32)(self->unk394 * self->unk390), 0, 0);
            }
        }

        break;
    }
    case 2:
    {
        if (!(time < 120.0f))
        {
            time = 120.0f;
        }

        FieldVec4A place = self->unk480;
        self->unk60 = place;
        float angle = self->unk4ac;
        angle += 0.10471976f * D_1B6688;
        angle = wrap_turn(angle);
        FieldVec4A turn;
        func_004CC2D0(angle, &turn);
        self->unk4ac = angle;
        float reach = 50.0f + self->unk334->get_unk520();
        FieldVec4A point = self->unk334->unk60;
        point.x += reach * turn.z;
        point.y -= (0.5f + 0.0055555557f * time) * self->unk334->get_unk698();
        point.z += reach * turn.w;
        self->unk480 = point;
        func_004CEE30(&place, &point, 0.0f);

        if (!(time < 120.0f))
        {
            self->unk36c = 3;

            if (self->unk4a4 != 0)
            {
                stop_effect_emitters(self->unk4a4->unkd0);
            }
        }
        else
        {
            place.z = 0.5235988f;
        }

        func_004CE4C0(self->unk90, &place);
        break;
    }
    case 3:
    {
        self->unk36c = 4;
        time = 0.0f;
        vu0_subtract_xyz(&self->unk480, &self->unk60, &self->unk334->unk60);
        FieldVec4A direction;
        func_004CCBE0(self->unk90, &direction);
        vu0_load_direction_scale_height(&direction, 2000.0f, 400.0f + 600.0f * battle_random_fraction());
        vu0_store_moved_back_xz_lowered_vf5(&self->unk470);

        if (self->unk490 != 0)
        {
            self->unk490->unk1fa = 1;
        }
    }
    case 4:
    {
        FieldVec4A position = self->unk60;
        FieldVec4A goal = self->unk470;
        FieldVec4A direction;
        func_004CCBE0(self->unk90, &direction);
        float turn = 0.08726646f * D_1B6688;
        turn_direction_by_yaw_pitch(&position, &goal, (Battle3AE190Object*)&direction, turn, turn);
        FieldVec4A rotation;
        clear_vector((LibVector4*)&rotation);
        func_004CEE30(&rotation, &direction, 0.0f);
        func_004CE4C0(self->unk90, &rotation);
        vu0_move_along_xyz(&position, &position, &direction, D_1B6688 * (0.10471976f * (2.0f * time + (50.0f + self->unk334->get_unk520()))));
        self->unk60 = position;
        s32 fade_step = self->unk36d;

        if (fade_step > 0)
        {
            float opacity = 1.0f - 0.05f * (time - 60.0f);
            opacity = ee_max_tied(opacity, 0.0f);
            FieldVec4A tint;
            tint.x = opacity;
            tint.y = opacity;
            tint.z = opacity;
            tint.w = opacity;
            battle_effect_body_set_color((Battle270810Object6*)self, &tint);

            if (self->unk498 != 0)
            {
                u8 alpha = (u8)(64.0f * opacity);
                set_faint_light_color((u8*)self->unk498, alpha << 24, 0x81);
            }

            if (self->unk49c != 0)
            {
                self->unk49c->unk22c = opacity;
            }

            if (opacity <= 0.0f)
            {
                time = 0.0f;
                self->unk36c++;
            }
        }
        else if (fade_step == 0 && !(time <= 60.0f))
        {
            set_model_render_mode((Battle270480Object4*)self, (u8)2);
            self->unk36d = 1;
            stop_effect_emitters(self->unk290);
        }

        break;
    }
    default:
        if (!(time < 60.0f))
        {
            self->unk39d = 1;

            if (self->unk490 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->unk490, 0);
                self->unk490 = 0;
            }
        }

        break;
    }

    self->unk368 = time + D_1B6688;
}

struct Battle38EBB0Object5
{
    u8 unk00[0x60];
    u8 unk60[1080];
    Battle38EBB0Object* unk498;
    Battle38EBB0Object3* unk49c;
    u8 unk4a0[0x10];
    s8 unk4b0;
};

class Battle38EBB0Object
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
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
};

class Battle38EBB0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

/**
 * @brief Load the effect, make it black so that it can fade in, and give it a glow and a light.
 * @param self Object to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 * TODO: My guess is that the two values divided for each light are its range and the distance at which it starts to fall off.
 */
s32 load_fairy_light(Battle38EBB0Object5* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    bool was_added;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    set_model_render_mode((Battle270480Object4*)self, 2);
    FieldVec4A black;
    clear_vector((LibVector4*)&black);
    battle_effect_body_set_color((Battle270810Object6*)self, &black);
    self->unk4b0 = 1;
    Battle38EBB0Object* faint_light = (Battle38EBB0Object*)func_00100AC0(0x960, 0);

    if (faint_light != 0)
    {
        faint_light = (Battle38EBB0Object*)func_003AAC80((Battle3AAC80Object2*)faint_light);
    }

    if (faint_light != 0 && faint_light != 0)
    {
        faint_light->func_slot20(self->unk60);
        faint_light->unk950 = 150.0f;
        faint_light->unk954 = 0x60A0;
        faint_light->unk958 = 0;
        faint_light->unk938 = 1;
        was_added = 0;

        if (faint_light->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), faint_light, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                faint_light->unk820 = 2;
                faint_light->unk824 = slot;
                self->unk498 = faint_light;
            }
        }

        if (!was_added)
        {
            faint_light->func_slot10();
            func_00121FE0(0);
        }
    }

    Battle38EBB0Object3* light = (Battle38EBB0Object3*)new (0) LibLight;

    if (light != 0)
    {
        self->unk49c = light;
        light->func_slot20(self->unk60);
        light->unk294 = 5;
        light->unk28b = 2;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float falloff_start = light->unk27c;
            float range = light->unk268;
            light->unk280 = range * range / (falloff_start * falloff_start);
            break;
        }

        light->unk220 = 0x3F59999A;
        light->unk224 = 0x3F19999A;
        light->unk228 = 0;
        light->unk22c = 0;
        light->unk268 = 200.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float falloff_start2 = light->unk27c;
            float range2 = light->unk268;
            light->unk280 = range2 * range2 / (falloff_start2 * falloff_start2);
            break;
        }

        light->unk298 = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->unk28d = 1;
        light->unk27c = 500.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float falloff_start3 = light->unk27c;
            float range3 = light->unk268;
            light->unk280 = range3 * range3 / (falloff_start3 * falloff_start3);
            break;
        }

        g_light_list->append_node(light, -1);
    }

    return 1;
}
