#include "overlays/3454-00/skills/touga_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/effect_owner.h"

class Battle2B8150Object6;
struct ResidentSoundEmitter;

struct Battle270480Object4;
struct Battle2D1AA0Object;
struct Battle2D1AA0Object2;
class Battle2D1AA0Object3;
struct Battle2D1AA0Object4;
struct Battle2D1AA0Object5;

struct Battle2D1AA0Object8
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x60];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0x3F];
    Battle2D1AA0Object* unk124;
    u8 unk128[0xB1];
    u8 unk1d9;
    u8 unk1da[0x3];
    u8 unk1dd;
    u8 unk1de[0xC2];
    float unk2a0;
    s32 unk2a4;
    u8 unk2a8[0xC];
    u8 unk2b4;
    u8 unk2b5[0x1B];
    Battle2D1AA0Object3* unk2d0;
    Battle2B8150Object6* unk2d4;
    s32 unk2d8;
    u8 unk2dc;
};

struct Battle2D1AA0Object
{
    Battle2D1AA0Object2* unk00[1];
};

struct Battle2D1AA0Object2
{
    u8 unk00[0x27C];
    float unk27c;
};

class Battle2D1AA0Object3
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

    virtual void func_slot5C(void* value0, s32 value1);

    u8 unk04[0x1D9];
    s8 unk1dd;
    u8 unk1de[0x46];
    Battle2D1AA0Object4* unk224;
    u8 unk228[0x4];
    s32 unk22c;
};

struct Battle2D1AA0Object4
{
    u8 unk00[0x3E4];
    Battle2D1AA0Object5* unk3e4;
};

struct Battle2D1AA0Object5
{
    u8 unk00[0xA80];
    Battle2B8150Object5* unka80;
};

/**
 * @brief Update an ice dagger: it fades after 1000 units of flight. At its end it leaves ice particles and a sound, and turns invisible.
 */
void BattleTougaKunai::update()
{
    Battle2D1AA0Object8* self = (Battle2D1AA0Object8*)this;
    FieldVec4A last_position;
    FieldVec4A new_color;
    float opacity;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        last_position = self->unk60;
        bool stops_particles = 0;

        if (g_battle->status->phase >= 6)
        {
            stops_particles = 1;
            self->unk2b4 = 1;
            self->unk1dd = 1;
        }

        func_003C9480((Battle3C9480Object4*)self);

        if (self->unk2b4 == 0)
        {
            if (!(self->unk2a0 < 1000.0f))
            {
                self->unk2b4 = 1;
                set_model_render_mode((Battle270480Object4*)self, 2);
                self->unk2a4 = 0x3D4CCCCD;
            }
        }
        else if (self->unk1dd == 0)
        {
            s32 emitter_count;
            Battle2D1AA0Object* emitters = self->unk124;
            emitter_count = self->unk1d9;

            if (emitters != 0)
            {
                for (s32 index = 0; index < emitter_count; index++)
                {
                    Battle2D1AA0Object2* emitter = emitters->unk00[index];

                    if (emitter != 0 && (opacity = emitter->unk27c * self->unk40.w, emitter->unk27c = opacity, opacity <= 24.0f))
                    {
                        stop_effect_emitters(self->unkd0);
                        stops_particles = 1;
                        self->unk1dd = 1;
                        break;
                    }
                }
            }
        }

        if (self->unk1dd != 0 && self->unk2dc == 0)
        {
            Battle2D1AA0Object3* particles = self->unk2d0;

            if (particles != 0)
            {
                Battle2D1AA0Object4* particle_emitter = particles->unk224;

                if (stops_particles && particle_emitter != 0)
                {
                    Battle2D1AA0Object5* emitter_data = particle_emitter->unk3e4;

                    if (emitter_data != 0)
                    {
                        Battle2B8150Object5* grid = emitter_data->unka80;
                        grid->unk4c = 1;
                        grid->unk30 = 0;
                    }
                }

                particles->func_slot5C(&last_position, 4);
                particles->unk22c--;

                if (particles->unk22c <= 0)
                {
                    particles->unk1dd = 1;
                }

                self->unk2d0 = 0;
                Battle2B8150Object6* sound_emitter = (Battle2B8150Object6*)operator new(0x210, 0);

                if (sound_emitter != 0)
                {
                    sound_emitter = (Battle2B8150Object6*)func_004DAD90(sound_emitter);
                }

                if (sound_emitter != 0)
                {
                    sound_emitter->func_slot20(&last_position);
                    self->unk2d8 = resident_sound_play_at(g_sound, 0x1E2, (ResidentSoundEmitter*)sound_emitter, 0, 0, 0x7F, 0);
                    self->unk2d4 = sound_emitter;
                }

                new_color = self->unk40;
                new_color.w = 0.0f;
                battle_effect_body_set_color((Battle270810Object6*)self, &new_color);
            }

            self->unk2dc = 1;
        }
    }
}
