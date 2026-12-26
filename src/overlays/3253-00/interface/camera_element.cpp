#include "overlays/3253-00/interface/camera_element.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"


class Battle244780Object;
struct Battle244780Object2;
struct Battle244780Object3;
struct Battle244930Object;
class Battle244930Object2;
struct Battle244A00Object;
struct Battle244A00Object3;
struct Battle244BB0Object2;
struct Battle244BB0Object4;
struct Battle2458F0Object2;
struct Battle2458F0Object3;
struct Battle2458F0Object6;
struct Battle2458F0Object7;
struct Battle2458F0Object8;
struct Battle2462E0Object2;
class Battle2462E0Object3;
struct Battle2462E0Object4;
struct Battle2462E0Object6;
struct Battle2462E0Object7;
struct Battle247A00Object2;
struct Battle247A00Object3;
struct Battle247B30Object2;
struct Battle247B30Object4;
struct Battle2488C0Object3;
struct Battle248AA0Object2;
struct Battle248AA0Object5;
struct Battle24A850Object7;
struct Battle24AD50Object4;
struct Battle24B3A0Object4;
struct Battle24B930Object4;
struct Battle24CBA0Object2;
struct Battle24CE20Object4;
struct Battle24D4E0Object;
struct Battle24D7A0Object2;
struct Battle24DBF0Object;
struct Battle24E280Object3;
struct Battle24E280Object5;
struct Battle24EB80Actor;
struct Battle265660Object2;

extern u8 D_1B6070[8];
extern u8 D_1B6078[4];
extern u8 D_1B607C[4];
extern u8 D_1B6080[8];
extern u8 D_1B6088[8];
extern u8 D_1B6090[4];
extern u8 D_1B6094[4];
extern u8 D_1B6098[4];
extern u8 D_1B609C[4];
extern s8 D_1B6454;
extern s8 D_1B6458;
extern float D_1B645C;
extern float D_1B6460;
extern void* D_1B667C;
extern u8 D_3DCDD0[];
extern float D_3DCFC8[];
extern float D_3DCFD8[];
extern FieldVec4B D_3EC560;
extern FieldVec4B D_3EC570;

s32 func_0010D570(s32 value0);

s32 func_0010DA50();

float func_004E7600(void* object0, void* object1);

void func_004E93A0(void* object0, const void* object1);

void func_004EA0E0(void* object0, const void* object1, const void* object2);

void func_004EA9A0(void* object0);

s32 func_004F28E0(void* object0, void* object1);

float sinf_guess(float value0);

struct Battle244780Object3
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[16];
    Battle244780Object* unk40;
    Battle244780Object2* unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    s32 unk58;
    u8 unk5c;
};

class Battle244780Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(void* value0);

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual float func_slot30(void* value0);

    u8 unk04[0x24C];
    float unk250;
};

struct Battle244780Object2
{
    u8 unk00[0x96];
    s8 unk96;
    s8 unk97;
    u8 unk98[0x1];
    s8 unk99;
};

/**
 * @brief Pass the position, target, roll and scales of the battle camera on to the renderer's camera and the display.
 * Also steps the filter that is switched on while actors are hidden.
 * @param self Battle camera.
 */
void apply_camera_state(Battle244780Object3* self)
{
    Battle244780Object* camera = self->unk40;

    if (camera != 0)
    {
        camera->unk250 = self->unk4c;
        camera->func_slot24(&self->unk20);
        FieldVec4A orientation = self->unk20;
        func_004E9850(&orientation, self->unk30, self->unk48);
        camera->func_slot30(&orientation);
    }

    float display_scale = self->unk50;

    if (!(display_scale < 1.0f))
    {
        if (self->unk5c != 0)
        {
            BattleData_18_14* display = g_battle->app->display;
            display->unk3e6c = 0;
            display->unk3e70 = 1.0f;
            ((LibDisplay*)g_battle->app->display)->refresh_scaled_packets();
            self->unk5c = 0;
        }
    }
    else
    {
        BattleData_18_14* scaled_display = g_battle->app->display;
        scaled_display->unk3e6c = 1;
        scaled_display->unk3e70 = display_scale;
        ((LibDisplay*)g_battle->app->display)->refresh_scaled_packets();
        self->unk5c = 1;
    }

    Battle244780Object2* filter = self->unk44;

    if (filter != 0)
    {
        switch (self->unk58)
        {
        case 0:
            break;
        case 1:
            filter->unk96 = 1;
            filter->unk99 = 1;
            filter->unk97 = 0;
            g_renderer_extra_enabled = 1;
            self->unk54 = 100.0f;
            self->unk58++;
            break;
        case 2:
            break;
        case 3:
            float time_left = g_battle->frame_ticks;
            time_left = self->unk54 - time_left;
            self->unk54 = time_left;

            if (time_left <= 0.0f)
            {
                Battle244780Object2* finished_filter = self->unk44;
                finished_filter->unk96 = 0;
                finished_filter->unk99 = 0;
                g_renderer_extra_enabled = 0;
                self->unk58 = 0;
            }

            break;
        }
    }
}

struct Battle244930Object3
{
    s32 unk00;
    u8 unk04[0x3C];
    Battle244930Object2* unk40;
    Battle244930Object* unk44;
};

struct Battle244930Object
{
    u8 unk00[0x96];
    s8 unk96;
    u8 unk97[0x91];
    s32 unk128;
};

class Battle244930Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Switch the filter off, release the renderer's camera and take the object off its list.
 * @param self Camera element.
 * @param delete_flag Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_camera_element(Battle244930Object3* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_159E50;
        Battle244930Object* filter = self->unk44;

        if (filter != 0)
        {
            filter->unk96 = 0;
            filter->unk128 = 0;
            g_renderer_extra_enabled = 0;
        }

        Battle244930Object2* camera = self->unk40;

        if (camera != 0)
        {
            camera->func_slot10();
            self->unk40 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_157610;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_157600;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle244A00Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0xC];
    FieldVec4A unk20;
    FieldVec4A unk30;
    Battle244A00Object* unk40;

    Battle244A00Object* get_unk40() const
    {
        return unk40;
    }

    s32 unk44;
    s32 unk48;
    float unk4c;
    float unk50;
    u8 unk54[0x4];
    s32 unk58;
    s8 unk5c;
};

struct Battle244A00Object
{
    u8 unk00[0x258];
    s32 unk25c;
    u8 unk260[0x10];
    s32 unk270;
    u8 unk274[0x4];
    float unk278;
    u8 unk27c[0x4];
    float unk280;
    float unk284;
    u8 unk288[0xC];
    float unk290;
    float unk294;
    float unk298;
    float unk29c;
    float unk2a0;
    float unk2a4;
    float unk2a8;
    float unk2ac;
    u8 unk2b0[0x118];
    s32 unk3c8;
    s32 unk3cc;
    u8 unk3d0[0x2];
    s8 unk3d2;
};

struct Battle244A00Object2
{
    u8 unk00[0x1C];
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x14];
    float unk40;

    float get_unk40() const
    {
        return unk40;
    }

    u8 unk44[0x24];
    BattleStatus* unk68;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Set the screen area and depth range a camera draws to.
 * @param target Camera.
 * @param x Left edge.
 * @param y Top edge.
 * @param near_plane Near plane distance.
 * @param near_scale Near plane scale.
 * @param width Screen width.
 * @param height Screen height.
 * @param far_plane Far plane distance.
 * @param far_scale Far plane scale.
 */
static inline void set_viewport(Battle244A00Object* target, float x, float y, float near_plane, float near_scale, float width, float height, float far_plane,
                                float far_scale)
{
    target->unk290 = x;
    target->unk294 = y;
    target->unk298 = near_plane;
    target->unk29c = near_scale;
    target->unk2a0 = width;
    target->unk2a4 = height;
    target->unk2a8 = far_plane;
    target->unk2ac = far_scale;
}

/**
 * @brief Create the renderer's camera for a display and give it the battle's viewport, clip planes and field of view.
 * @param self Camera element.
 * @param display Display the camera draws to.
 * @return The object.
 */
s32 construct_camera_element(Battle244A00Object3* self, void* display)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_159E50;
    Battle244A00Object* camera = (Battle244A00Object*)func_00100E70(0x880, 39, D_3E0F00);

    if (camera != 0)
    {
        camera = (Battle244A00Object*)func_004F28E0(camera, display);
    }

    clear_vector((LibVector4*)&self->unk20);
    clear_vector((LibVector4*)&self->unk30);
    self->unk48 = 0;
    self->unk4c = 1.0f;
    self->unk50 = 1.0f;
    self->unk58 = 0;
    self->unk44 = 0;
    self->unk5c = 0;
    set_viewport(camera, ((Battle244A00Object2*)g_battle)->unk1c, ((Battle244A00Object2*)g_battle)->unk20, 70.0f, 1.0f, ((Battle244A00Object2*)g_battle)->unk24,
                 ((Battle244A00Object2*)g_battle)->unk28, 50000.0f, 1.0f);
    camera->unk3c8 = 100;
    camera->unk3cc = 0xFFEE6B;
    camera->unk3d2 = 1;
    camera->unk280 = 2048.0f;
    camera->unk284 = 2048.0f;

    if (((Battle244A00Object2*)g_battle)->unk68->unk08 & 1)
    {
        camera->unk278 = 1.7777778f * ((Battle244A00Object2*)g_battle)->get_unk40() / 1.3333334f;
        camera->unk25c = 0x3F8E6583;
    }
    else
    {
        camera->unk278 = ((Battle244A00Object2*)g_battle)->unk40;
        camera->unk25c = 0x3F5F66F3;
    }

    camera->unk270 = 0x3ECCCCCD;
    self->unk40 = camera;
    return (s32)self;
}
