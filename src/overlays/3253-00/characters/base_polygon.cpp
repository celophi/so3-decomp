#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/debug_label.h"
#include "sdk/main/libc_guess_0013C948.h"

class Battle2703A0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(void* object0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(void* object0);
};

/** @brief Draw the label while the debug option for it is on. */
void BattleDebugLabel::update()
{
    if (g_battle->app->shows_debug_texts)
    {
        ResidentDebugLabel::update();
    }
}

/** @brief Start with an empty text. */
BattleDebugLabel::BattleDebugLabel()
{
    strcpy(text, D_3E15D8);
}

/** @brief Place the model at the position, rotation and scale of the object. */
void BattleModelObject::update()
{
    if (model != 0)
    {
        Battle2703A0Object* root = (Battle2703A0Object*)sound_emitter;

        if (root != 0)
        {
            root->func_slot34(&rotation);
            ((Battle2703A0Object*)sound_emitter)->func_slot44(&model_scale);
            ((Battle2703A0Object*)sound_emitter)->func_slot20(&position);
        }
    }
}

/**
 * @brief Turn the fog on a model on or off.
 * @param self Body to change.
 * @param is_enabled Nonzero to turn it on.
 */
void set_model_fog(BattleEffectBody* self, s32 is_enabled)
{
    void* model = self->model;

    if (model != 0)
    {
        lib_scene_set_fog((LibEntryManager*)model, is_enabled != 0, 0);
    }
}

/**
 * @brief Show or hide the model of a body.
 * @param self Body.
 * @param is_visible 1 to show it, anything else to hide it.
 */
void battle_effect_body_set_visible(BattleEffectBody* self, u32 is_visible)
{
    if (self->model != 0)
    {
        self->pause_mask = is_visible;
        lib_scene_set_hidden(self->model, (is_visible & 0xFF) != 1 != 0);
    }
}

class BattleActor;

struct Battle265660Object2;
class Battle270480Object;
class Battle270480Object3;
struct Battle270480Object5;
struct Battle270480Object6;
struct Battle2705C0Object10;
class Battle2705C0Object4;
class Battle2705C0Object5;
struct Battle270810Object2;
struct Battle270810Object7;
struct Battle270810Object8;
class Battle270B40Object;
struct Battle270B40Object10;
class Battle270B40Object6;
struct Battle270B40Object7;
struct Battle270B40Object8;
struct Battle270B40Object9;
struct Battle270F90Object;
class Battle271050Object;
struct Battle271160Object;
struct Battle271330Object10;
struct Battle271330Object2;
struct Battle271330Object3;
struct Battle2716B0Object;
class Battle2716B0Object6;
class Battle272160Object3;

extern u8 D_15E450[];
extern u8 D_3E15F0[];
extern u8 D_51DE70[];
extern Battle26BD50Contact D_51DEB0;

void* func_00100E10(u32 size, s32 line, const char* file);

bool func_0046F370(void* object0, void* object1, void* object2);

s32 func_004F04E0(void* object0, void* object1);

struct Battle270480Object4
{
    u8 unk00[0x50];
    Battle270480Object* unk50;
    u8 unk54[0x2];
    u8 unk56;
};

class Battle270480Object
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

    virtual void func_added84_0();

    virtual void func_slot84(u8 value0);

    u8 unk04[0x14];
    s32 unk18;
    u8 unk1c[0x4];
    Battle270480Object5* unk20;
};

struct Battle270480Object5
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle270480Object2
{
    u8 unk00;
    u8 unk01[0x7];
    Battle270480Object3* unk08;
    Battle270480Object6* unk0c;
};

struct Battle270480Object6
{
    u8 unk00[0xF];
    u8 unk0f;
};

class Battle270480Object3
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

    virtual void func_added84_0();

    virtual void func_slot84(u8 value0);

    u8 unk04[0x6A];
    u16 unk6c;
    u8 unk6e[0x374];
    Battle270480Object* unk3e4;
};

/**
 * @brief Set how every part of a model is drawn.
 *
 * The game uses 2 while a model is see-through and 0 when it is solid.
 *
 * @param self Model object to change.
 * @param mode Draw mode.
 */
void set_model_render_mode(Battle270480Object4* self, u8 mode)
{
    if (self->unk56 != (mode & 0xFF) && self->unk50 != 0)
    {
        self->unk56 = mode;
        Battle270480Object* model = self->unk50;
        s32 entry_count = model->unk20->unk04;

        for (s32 i = 0; i < entry_count; i++)
        {
            Battle270480Object2* entry = (Battle270480Object2*)(model->unk18 + i * 0x10);

            if (entry->unk00 == 0)
            {
                u8 kind = entry->unk0c->unk0f;

                if (kind == 1 || kind == 8)
                {
                    Battle270480Object3* part = entry->unk08;

                    if (part != 0)
                    {
                        s32 draw_bucket = part->unk6c;

                        if (draw_bucket != 0x110 && draw_bucket != 0x111)
                        {
                            part->func_slot84(mode);
                        }
                    }
                }
                else if (kind == 10)
                {
                    Battle270480Object3* emitter = entry->unk08;

                    if (emitter != 0)
                    {
                        Battle270480Object* emitter_model = emitter->unk3e4;

                        if (emitter_model != 0)
                        {
                            emitter_model->func_slot84(mode);
                        }
                    }
                }
            }
        }
    }
}

struct Battle2705C0Object6
{
    u8 unk00[0x20];
    FieldVec4A unk20[2];
    FieldVec4A unk40;
    BattleScene* unk50;
    u8 unk54[0x2];
    u8 unk56;
};

struct Battle2705C0Object3
{
    u8 unk00;
    u8 unk01[0x7];
    Battle2705C0Object4* unk08;
    Battle2705C0Object10* unk0c;
};

struct Battle2705C0Object10
{
    u8 unk00[0xF];
    u8 unk0f;
};

class Battle2705C0Object4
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

    virtual void func_slot88(u8 state);

    virtual void func_slot8C();

    u8 unk04[0x6A];
    u16 unk6e;
    u8 unk70[0x374];
    Battle2705C0Object5* unk3e4;
    u8 unk3e8[0x178];
    FieldVec4A unk560;
    FieldVec4A unk570;
    FieldVec4A unk580;
};

class Battle2705C0Object5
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

    virtual void func_slot88(u8 state);

    virtual void func_slot8C();

    u8 unk04[0x55C];
    FieldVec4A unk560;
    FieldVec4A unk570;
    FieldVec4A unk580;
};

/**
 * @brief Give the part of a model that an entry holds.
 * @param model Model.
 * @param index Number of the entry.
 * @return The part, or null.
 */
static inline Battle2705C0Object4* get_entry_part(const BattleScene* model, s32 index)
{
    return ((Battle2705C0Object3*)((index << 4) + (s32)model->entries))->unk08;
}

/**
 * @brief Set one of the two color factors of a model and apply the resulting color.
 * @param self Model object to change.
 * @param color New factor.
 * @param index Factor to set, 0 or 1.
 */
void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index)
{
    if ((self->unk20[index].x != color->x || self->unk20[index].y != color->y || self->unk20[index].z != color->z || self->unk20[index].w != color->w) &&
        self->unk50 != 0)
    {
        self->unk20[index] = *color;
        FieldVec4A product = self->unk40;
        product.x *= self->unk20[0].x * self->unk20[1].x;
        product.y *= self->unk20[0].y * self->unk20[1].y;
        product.z *= self->unk20[0].z * self->unk20[1].z;
        product.w *= self->unk20[0].w * self->unk20[1].w;
        u8 mode;

        if (color->w >= 1.0f)
        {
            mode = self->unk56;
        }
        else
        {
            mode = 2;
        }

        BattleScene* model = self->unk50;
        s32 count = model->header->count;

        for (s32 i = 0; i < count; i++)
        {
            Battle2705C0Object3* entry = &((Battle2705C0Object3*)model->entries)[i];

            if (entry->unk00 == 0)
            {
                u8 kind = entry->unk0c->unk0f;

                if (kind == 1 || kind == 8)
                {
                    Battle2705C0Object4* part = get_entry_part(model, i);

                    if (part != 0)
                    {
                        if (part->unk6e != 0x110 && part->unk6e != 0x111)
                        {
                            part->func_slot88(mode);
                        }

                        part->unk570 = product;
                        vu0_multiply_xyzw(&part->unk580, &part->unk560, &part->unk570);
                    }
                }
                else if (kind == 10)
                {
                    Battle2705C0Object4* emitter = entry->unk08;

                    if (emitter != 0)
                    {
                        Battle2705C0Object5* emitter_model = emitter->unk3e4;

                        if (emitter_model != 0)
                        {
                            emitter_model->func_slot88(mode);
                            emitter_model->unk570 = product;
                            vu0_multiply_xyzw(&emitter_model->unk580, &emitter_model->unk560, &emitter_model->unk570);
                        }
                    }
                }
            }
        }
    }
}

struct Battle270810Object6
{
    u8 unk00[0x20];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    FieldVec4A unk40;
    Battle270810Object2* unk50;
};

struct Battle270810Object2
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x4];
    Battle270810Object7* unk20;
};

struct Battle270810Object7
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle270810Object3
{
    u8 unk00;
    u8 unk01[0x7];
    Battle2705C0Object4* unk08;
    Battle270810Object8* unk0c;
};

struct Battle270810Object8
{
    u8 unk00[0xF];
    u8 unk0f;
};

/**
 * @brief Set the base color of a model. The two color factors still apply to it.
 * @param self Body.
 * @param color New color; w is the opacity.
 */
void battle_effect_body_set_color(Battle270810Object6* self, const FieldVec4A* color)
{
    FieldVec4A product;

    if ((self->unk40.x != color->x || self->unk40.y != color->y || self->unk40.z != color->z || self->unk40.w != color->w) && self->unk50 != 0)
    {
        self->unk40 = *color;
        product = *color;
        product.x *= self->unk20 * self->unk30;
        product.y *= self->unk24 * self->unk34;
        product.z *= self->unk28 * self->unk38;
        product.w *= self->unk2c * self->unk3c;
        Battle270810Object2* model = self->unk50;
        s32 entry_count = model->unk20->unk04;

        for (s32 i = 0; i < entry_count; i++)
        {
            Battle270810Object3* entry = (Battle270810Object3*)(model->unk18 + i * 0x10);

            if (entry->unk00 == 0)
            {
                u8 kind = entry->unk0c->unk0f;

                if (kind == 1 || kind == 8)
                {
                    Battle2705C0Object4* part = get_entry_part((BattleScene*)model, i);

                    if (part != 0)
                    {
                        part->unk570 = product;
                        vu0_multiply_xyzw(&part->unk580, &part->unk560, &part->unk570);
                    }
                }
                else if (kind == 10)
                {
                    Battle2705C0Object4* emitter = entry->unk08;

                    if (emitter != 0)
                    {
                        Battle2705C0Object5* emitter_model = emitter->unk3e4;

                        if (emitter_model != 0)
                        {
                            emitter_model->unk570 = product;
                            vu0_multiply_xyzw(&emitter_model->unk580, &emitter_model->unk560, &emitter_model->unk570);
                        }
                    }
                }
            }
        }
    }
}

struct Battle2709E0ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle2709E0Object
{
    u8 unk00[0x6E];
    u16 unk6e;
    u8 unk70[0x52D];
    union
    {
        u8 unk59d;
        Battle2709E0ObjectBits59d unk59d_bits;
    };
};

s32 func_004A1120(void* object0, const char* name);

/**
 * @brief Set one drawing flag on every part of a model, and count the models that have it.
 * @param self Body to change.
 * @param is_enabled Whether to set the flag.
 * @param force Nonzero to apply it without a change and without counting.
 *
 * TODO: My guess is that the flag highlights an actor that uses a strong attack.
 */
void func_00278300(BattleEffectBody* self, bool is_enabled, s32 force)
{
    if ((self->has_part_flag == is_enabled && force == 0) || self->model == 0)
    {
        return;
    }

    Battle2709E0Object* part = (Battle2709E0Object*)func_004A1120(self->model, 0);

    while (part != 0)
    {
        s32 draw_bucket = part->unk6e;

        if (draw_bucket != 0x110 && draw_bucket != 0x111)
        {
            part->unk59d_bits.bit1 = is_enabled ? 0 : 1;
            part->unk59d_bits.bit0 = 1;
        }
        else
        {
            part->unk59d_bits.bit1 = 0;
            part->unk59d_bits.bit0 = 1;
        }

        part = (Battle2709E0Object*)lib_find_next_renderable_entry((LibEntryManager*)self->model, part);
    }

    if (force == 0)
    {
        if (is_enabled)
        {
            g_hidden_actor_count++;
        }
        else
        {
            g_hidden_actor_count--;
        }
    }

    self->has_part_flag = is_enabled;
}

class Battle270B40Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    u8 unk04[0x4C];
    Battle270B40Object10* unk50;
    u8 unk54[0x4];
    BattleDebugLabel* unk58;
    Battle270B40Object* unk5c;
    u8 unk60[16];
    u8 unk70[32];
    u8 unk90[48];
    u8 unkc0;
};

struct Battle270B40Object10
{
    u8 unk00[0x24];
    Battle270B40Object6* unk24;
    u8 unk28[0x89];
    s8 unkb1;
};

class Battle270B40Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(s32 value0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(s32 value0);
};

class Battle270B40Object6
{
public:
    u8 unk00[0x4];
    Battle270B40Object9* unk04;
    u8 unk08[0x8];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C(s32 value0, s32 value1, s32 value2);
};

struct Battle270B40Object9
{
    u8 unk00[0x8];
    Battle270B40Object7* unk08;
};

struct Battle270B40Object7
{
    u8 unk00[0x8];
    Battle270B40Object7* unk08;
    u8 unk0c[0x62];
    u16 unk6e;
};

class Battle270B40Object3
{
public:
    u8 unk00[0x4];
    Battle270B40Object8* unk04;
    u8 unk08[0x8];

    virtual void func_slot08(s32 value0);
};

struct Battle270B40Object8
{
    u8 unk00[0x4];
    Battle270B40Object8* unk04;
};

void* func_00100E70(s32 size, s32 line, const char* file);

/**
 * @brief Create the model of an object from its loaded data and add it to the scene.
 * @param self Model object with loaded data.
 * @param textures Texture resources of the model.
 * @param resources Other resources of the model.
 * @param lights Lights of the scene.
 * @param shadow Shadow resources.
 * @param render_list List the parts are added to.
 * @param keeps_ambient Nonzero to keep the ambient light as it is.
 * @param list_mode How the parts are sorted into the lists, 0 to 3.
 * @param flag Passed to the model loader.
 * @return 1 if the model was created, otherwise 0.
 *
 * TODO: My guess is that textures, resources and shadow hold what their names say.
 */
u8 create_battle_model(Battle270B40Object4* self, void* textures, void* resources, LibLightList* lights, void* shadow, Battle270B40Object6* render_list,
                       u8 keeps_ambient, s32 list_mode, u8 flag)
{
    if (self->unk50 == 0)
    {
        return 0;
    }

    float red;
    float green;
    float blue;
    u8 loaded;

    if (keeps_ambient)
    {
        red = lights->ambient.x;
        green = lights->ambient.y;
        blue = lights->ambient.z;
    }

    if (self->unkc0 != 0)
    {
        self->unk50->unkb1 = 1;
    }

    if (list_mode == 0)
    {
        loaded = func_004A17F0(self->unk50, textures, resources, lights, shadow, render_list, flag != 0);
        func_0049FF00(self->unk50, 1);
        func_0049FD50(self->unk50, 1);
    }
    else if (list_mode == 2 || list_mode == 3)
    {
        Battle270B40Object9* list_head = render_list->unk04;
        loaded = func_004A17F0(self->unk50, textures, resources, lights, shadow, render_list, flag != 0);

        func_0049FF00(self->unk50, 1);
        func_0049FD50(self->unk50, 1);
        bool done;
        Battle270B40Object7* node = list_head->unk08;
        done = false;
        void* last = render_list->unk04;

        do
        {
            if (node == last)
            {
                done = true;
            }

            Battle270B40Object7* next = node->unk08;

            if (list_mode == 3 || node->unk6e == 0x110)
            {
                func_004D7EB0(node);
                render_list->func_slot2C(g_battle->app->unk100, (s32)node, -1);
            }

            node = next;
        } while (!done);
    }
    else if (list_mode == 1)
    {
        Battle270B40Object3* list = (Battle270B40Object3*)func_00100E70(0xF980, 245, D_3E15E0);

        if (list != 0)
        {
            list = (Battle270B40Object3*)func_004F04E0(list, g_battle->app->display);
        }

        if (list == 0)
        {
            return 0;
        }

        loaded = func_004A17F0(self->unk50, textures, resources, lights, shadow, list, flag != 0);

        func_0049FF00(self->unk50, 1);
        func_0049FD50(self->unk50, 1);
        Battle270B40Object8* node;
        Battle270B40Object8* next = list->unk04;

        while (true)
        {
            node = next;

            if ((void*)list == (void*)next)
            {
                break;
            }

            next = next->unk04;
            func_004D7EB0(node);
            render_list->func_slot2C((s32)render_list, (s32)node, -1);
        }

        self->unk50->unk24 = render_list;

        if (list != 0)
        {
            list->func_slot08(1);
        }
    }

    if (loaded == 0)
    {
        return 0;
    }

    if (keeps_ambient)
    {
        if (red < 0.0f)
        {
            red = 0.0f;
        }

        if (green < 0.0f)
        {
            green = 0.0f;
        }

        if (blue < 0.0f)
        {
            blue = 0.0f;
        }

        lights->ambient.x = red;
        lights->ambient.y = green;
        lights->ambient.z = blue;
    }

    self->unk5c = (Battle270B40Object*)func_004A0D10(self->unk50, D_3E15F0);
    self->func_slot1C();
    self->unk5c->func_slot34((s32)self->unk90);
    self->unk5c->func_slot44((s32)self->unk70);
    self->unk5c->func_slot20((s32)self->unk60);
    self->unk58 = new (303, D_3E15E0) BattleDebugLabel;
    self->unk58->followed = (void*)func_004A1120(self->unk50, 0);
    g_update_list->append_node(self->unk58, LibUpdateList::DEFAULT_NODE_KIND);
    func_00278300((BattleEffectBody*)self, 0, 1);
    return 1;
}

u8 create_battle_model(Battle270B40Object4* self, void* textures, void* resources, LibLightList* lights, void* shadow, Battle270B40Object6* render_list,
                       u8 keeps_ambient, s32 list_mode, u8 flag);

/** @brief Nothing to do here. */
void BattleModelObject::on_model_created()
{
}

struct Battle270F90Object2
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x34];
    Battle270F90Object* unk50;
};

struct Battle270F90Object
{
    s32 unk00;
    u8 unk04[0xAC];
    s8 unkb0;
    s8 unkb1;
    s8 unkb2;
};

struct Battle270F90ObjectInit : Battle270F90Object
{
    Battle270F90ObjectInit()
    {
        func_004A72F0(this);
    }

    ~Battle270F90ObjectInit();
};

struct Battle270F90ObjectMade : Battle270F90ObjectInit
{
    Battle270F90ObjectMade()
    {
        unk00 = (s32)D_15E450;
        unkb0 = 0;
        unkb1 = 0;
        unkb2 = 0;
    }
};

/**
 * @brief Give a model object its model data.
 * @param self Model object to change.
 * @param data Model data.
 * @param uses_in_place Nonzero to use the data where it is instead of loading it.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void load_model_data(Battle270F90Object2* self, void* data, s32 uses_in_place)
{
    if (self->unk50 == 0)
    {
        Battle270F90Object* model = (Battle270F90Object*)new (134, D_3E15E0) BattleScene;

        self->unk50 = model;
    }

    if (uses_in_place == 0)
    {
        lib_scene_load_data((LibEntryManager*)self->unk50, (struct ResidentResourceHeader*)data);
        self->unk18 = 0;
        return;
    }

    lib_scene_use_data((LibEntryManager*)self->unk50, (u8*)data);
    self->unk18 = (s32)data;
}

class Battle271050Object
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Delete the model of an object.
 * @param self Object that owns the model.
 */
void release_battle_model(BattleModelObject* self)
{
    if (self->debug_label != 0)
    {
        self->debug_label->followed = 0;

        if (self->debug_label != 0)
        {
            lib_object_detach_owner(self->debug_label);
            self->debug_label->destroy();
            self->debug_label = 0;
        }
    }

    if (self->model_registered != 0)
    {
        self->model_registered = 0;
        ((LibScene*)self->model)->lib_update_renderable_entries();
    }

    Battle271050Object* model = (Battle271050Object*)self->model;

    if (model != 0)
    {
        model->func_slot08(1);
    }

    self->model = 0;
}

struct Battle271160Object
{
    s32 unk00;
    u8 unk04[0xAC];
    s8 unkb0;
    s8 unkb1;
    s8 unkb2;
};

/** @brief Construct a model object without a model. */
BattleModelObject::BattleModelObject()
{
    FieldVec4A ones(1.0f, 1.0f, 1.0f, 1.0f);
    clear_vector((LibVector4*)&position);
    position.w = 1.0f;
    model_scale = ones;
    clear_vector((LibVector4*)&unk80);
    unk80.w = 1.0f;
    clear_vector((LibVector4*)&rotation);
    rotation.w = 1.0f;
    clear_vector((LibVector4*)&velocity);
    velocity.w = 1.0f;
    clear_vector((LibVector4*)&unkb0);
    unkb0.w = 1.0f;
    model = 0;
    sound_emitter = 0;
    scene_data = 0;
    render_mode = 0;
    scale = ones;
    unk20 = ones;
    color_factor = ones;
    model_registered = 0;
    pause_mask = 1;
    unkc0 = 0;
    has_part_flag = 0;
    model = new (80, D_3E15E0) BattleScene;
    debug_label = 0;
}
