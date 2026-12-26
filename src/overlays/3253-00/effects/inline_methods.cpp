#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/counter_aura_object.h"
#include "overlays/3253-00/effects/dash_effect.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/item_effect.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"

class Battle3CB530Object2;
class LibImageModel;
class LibTransform;
struct Battle3CA360Object3;
struct Battle3CA360Object4;
struct Battle3CA3C0Object2;
struct Battle3CA420Object4;
struct Battle3CAC90Object2;
struct Battle3CB230Object2;
class Battle3CB530Object2;
struct ConstantByteSetterOwnertext_003C1A40;

extern u8 D_168B40[];
extern u8 D_169640[];

void func_004D91E0(void* text, u32 color, s32 width, s32 height);

void func_004D9980(void* text, u32 x, u32 y);

void func_004D9590(void* text, const char* value);

extern u8 D_16A4D0[];

struct Battle3CA170Object2
{
    u8 unk00[0x344];
    s32* unk344;
    s32 unk348;
};

/**
 * @brief Load the effect and make room for one sound.
 * @param self Effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 func_003C57D0(Battle3CA170Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    self->unk344 = new (299, D_3EA490) s32[1];
    s32* sounds = self->unk344;

    if (sounds != 0)
    {
        sounds[0] = -1;
        self->unk348 = 1;
    }

    return 1;
}

struct Battle3CA1E0Object4
{
    u8 unk00[0x10];
    u8 unk10[16];
    float unk20;
    float unk24;
    s32 unk28;
    float unk2c;
    float unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    float unk40;
    LibParticleEmitter* unk44;
    LibParticleEmitter* unk48;
    s8 unk4c;
};

/**
 * @brief Emit the particles of a burst from its two emitters at their intervals, and note when both are done.
 * @param self Burst.
 */
void update_particle_burst(Battle3CA1E0Object4* self)
{
    bool is_finished = 1;
    float new_age = self->unk40;
    new_age += g_frame_ticks;
    float age = new_age;
    self->unk40 = age;

    if (g_battle->status->phase <= 6 && age < self->unk38)
    {
        float first_time = self->unk24;
        first_time -= g_frame_ticks;

        if (first_time <= 0.0f)
        {
            LibParticleEmitter* first_emitter = self->unk44;
            first_time = self->unk20;

            if (first_emitter != 0)
            {
                first_emitter->emit_entries(self->unk28, (const LibVector4*)self->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }

        is_finished = 0;
        self->unk24 = first_time;
    }

    if (g_battle->status->phase <= 4 && age < self->unk3c)
    {
        float second_time = self->unk30;
        second_time -= g_frame_ticks;
        float new_second_time = second_time;

        if (new_second_time <= 0.0f)
        {
            LibParticleEmitter* second_emitter = self->unk48;
            new_second_time = self->unk2c;

            if (second_emitter != 0)
            {
                second_emitter->emit_entries(self->unk34, (const LibVector4*)((s32)self->unk10), 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }

        is_finished = 0;
        self->unk30 = new_second_time;
    }

    self->unk4c = is_finished;
}

struct Battle3CA360Object3
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

struct Battle3CA360Object4
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

/**
 * @brief Set the particle size of the first two emitters.
 * @param first_size Size for the first emitter.
 * @param second_size Size for the second emitter.
 */
void BattleBurstEffect::set_burst_particle_sizes(float first_size, float second_size)
{
    Battle3CA360Object3* first_emitter;
    Battle3CA360Object4* second_emitter;
    Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)this->emitters;

    if (emitters != 0)
    {
        first_emitter = (Battle3CA360Object3*)emitters->unk00;
    }
    else
    {
        first_emitter = 0;
    }

    if (first_emitter != 0)
    {
        first_emitter->unk380 = first_size;
        first_emitter->unk384 = first_size;
    }

    Battle3BFB60Object10* emitters2 = (Battle3BFB60Object10*)this->emitters;

    if (emitters2 != 0)
    {
        second_emitter = (Battle3CA360Object4*)emitters2->unk04;
    }
    else
    {
        second_emitter = 0;
    }

    if (second_emitter != 0)
    {
        second_emitter->unk380 = second_size;
        second_emitter->unk384 = second_size;
    }
}

struct Battle3CA3C0Object2
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Add a burst to the list and give it the emitters.
 * @param burst Burst to add.
 */
void BattleBurstEffect::add_burst(BattleParticleBurst* burst)
{
    s32 second_emitter;
    s32 first_emitter;
    BattleParticleBurst* first = (BattleParticleBurst*)bursts;

    if (first != 0)
    {
        first->previous = (LibListSentinel*)burst;
        burst->next = (LibListSentinel*)(BattleParticleBurst*)bursts;
    }

    bursts = (void*)burst;
    Battle3CA3C0Object2* emitters = (Battle3CA3C0Object2*)this->emitters;

    if (emitters != 0)
    {
        second_emitter = emitters->unk04;
    }
    else
    {
        second_emitter = 0;
    }

    if (emitters != 0)
    {
        first_emitter = emitters->unk00;
    }
    else
    {
        first_emitter = 0;
    }

    burst->unk44 = first_emitter;
    burst->unk48 = second_emitter;
}

class Battle3CA420Object3
{
public:
    virtual void func_slot08(s32 value0);

    Battle3CA420Object4* unk04;
    Battle3CA420Object3* unk08;
    u8 unk0c[0x40];
    u8 unk4c;
};

struct Battle3CA420Object4
{
    u8 unk00[0x8];
    Battle3CA420Object3* unk08;
};

struct Battle3CA420ObjectBase
{
    u8 unk00[0x18];
};

class Battle3CA420Object : public Battle3CA420ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update all bursts, delete the finished ones and end the effect after the last particle. */
void BattleBurstEffect::update()
{
    Battle3CA420Object3* burst;
    Battle3CA420Object3* next_burst;
    Battle3CA420Object4* previous_burst;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleModelEffect::update();
        burst = (Battle3CA420Object3*)bursts;

        if (burst != 0)
        {
            do
            {
                next_burst = burst->unk08;
                update_particle_burst((Battle3CA1E0Object4*)burst);

                if (burst->unk4c != 0)
                {
                    previous_burst = burst->unk04;

                    if (previous_burst != 0)
                    {
                        previous_burst->unk08 = next_burst;
                    }
                    else
                    {
                        bursts = next_burst;
                    }

                    if (next_burst != 0)
                    {
                        next_burst->unk04 = previous_burst;
                    }

                    if (burst != 0)
                    {
                        burst->func_slot08(1);
                    }

                    FlushCache(0);
                }

                burst = next_burst;
            } while (next_burst != 0);
        }

        if (is_finished != 0 && !((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            ((Battle3CA420Object*)&pool)->func_slot0C();
        }
    }
}

/** @brief Delete the bursts that are left. */
BattleBurstEffect::~BattleBurstEffect()
{
    LibListSentinel* next_burst;

    LibListSentinel* burst = (LibListSentinel*)bursts;

    if (burst != 0)
    {
        do
        {
            next_burst = burst->next;

            delete burst;

            burst = next_burst;
        } while (next_burst != 0);
    }
}

/**
 * @brief Get the horizontal scale of the battle's screen area.
 * @param battle Battle.
 * @return The scale.
 */
static inline float get_area_scale_x(const BattleState* battle)
{
    return battle->area_scale_x;
}

/**
 * @brief Get the vertical scale of the battle's screen area.
 * @param battle Battle.
 * @return The scale.
 */
static inline float get_area_scale_y(const BattleState* battle)
{
    return battle->area_scale_y;
}

/**
 * @brief Draw the text and count its time. It fades out after a while and is then finished.
 * @param line Line above the lower edge of the screen, zero for the lowest one.
 */
void BattleDebugText::draw(s32 line)
{
    if (!(time < 90.0f))
    {
        float alpha = 128.0f * (1.0f - (1.0f / 30.0f) * (time - 90.0f));

        if (alpha <= 0.0f)
        {
            alpha = 0.0f;
            is_finished = 1;
        }

        color = (color & 0xFFFFFF) | (((u32)alpha & 0xFF) << 24);
    }

    s32 y = 420 - line * 18;

    if (g_battle->app->shows_debug_texts != 0)
    {
        func_004D91E0(g_screen_text, color, 18, 18);
        const BattleState* battle = g_battle;
        func_004D9980(g_screen_text, (u32)(300.0f * get_area_scale_x(battle)), (u32)(y * (0.5f * get_area_scale_y(battle))));
        func_004D9590(g_screen_text, text);
    }

    float ticks = g_frame_ticks;

    if (g_battle->status->pause_flags != 0)
    {
        ticks *= 0.5f;
    }

    time += ticks;
}

/** @brief Draw the texts, the newest one lowest, and delete the finished ones. */
void BattleDebugTextLayer::update()
{
    s32 line = 0;

    for (LibListSentinel* node = first; node != 0;)
    {
        BattleDebugText* text = (BattleDebugText*)node;
        LibListSentinel* next = text->next;
        text->draw(line);

        if (text->is_finished != 0)
        {
            LibListSentinel* previous = text->previous;

            if (previous != 0)
            {
                previous->next = next;
            }
            else
            {
                first = next;
            }

            if (next != 0)
            {
                next->previous = previous;
            }

            delete text;
            FlushCache(0);
        }

        node = next;
        line++;
    }
}

/** @brief Delete the texts that are left. */
BattleDebugTextLayer::~BattleDebugTextLayer()
{
    for (LibListSentinel* text = first; text != 0;)
    {
        LibListSentinel* next = text->next;
        delete text;
        text = next;
    }

    FlushCache(0);
}

/**
 * @brief Do nothing. The grids share it as an empty hook.
 * @param grid Grid.
 */
void func_003C6140(void* grid)
{
}

/**
 * @brief Do nothing. Grids without extra output share it.
 * @param grid Grid.
 */
void func_003C6150(void* grid)
{
}

/** Image model whose update can be suspended, with vtable D_15D4D0 in main data. */
class BattleSuspendableImageModel : public LibImageModel
{
public:
    BattleSuspendableImageModel()
    {
        sets_alpha_bit = 1;
        header_dirty = 1;
    }

    virtual ~BattleSuspendableImageModel();

    virtual void update();
};

/**
 * @brief Create a node of the scene, with the battle's own classes for four of the kinds.
 * @param kind Kind of the node.
 * @return The node.
 */
void* BattleGutsGuardScene::create_object(u8 kind)
{
    switch (kind)
    {
    case 0:
        return new (38, D_3EA900) BattleMatrixTransform;
    case 0x11:
        return new (40, D_3EA8E0) BattlePausableEmitter;
    case 0x12:
        return new (42, D_3EA8C0) BattleSuspendableImageModel;
    case 2:
        return new (44, D_3EA8A0) BattleReplacedTextureModel;
    }

    return LibScene::create_object(kind);
}

/**
 * @brief Advance the tile animation of one spark.
 *
 * The animation starts over, runs back and forth, or stops at its last frame.
 *
 * @param index Index of the spark.
 * @return Number of the current frame, or zero without an animation.
 */
s32 BattleAnimatedSparkGrid::advance_frame(s32 index)
{
    if (frame_header == 0)
    {
        return 0;
    }

    s32 cursor = this->cursor;
    u64* words = live_cells->bits;
    u64 mask = 1UL << (cursor & 63);
    s32 word_index = cursor >> 6;
    u64 active_word = words[word_index];
    s32 frame_count = frame_header->frame_count;
    s32 loop_mode = frame_header->loop_mode;
    float frame_seconds = 1.0f / 60.0f;
    vu0_set_grid_frame_delta(g_frame_seconds);

    u64 is_active = active_word & mask;

    mask <<= 1;

    if (mask == 0)
    {
        mask = 1;
        active_word = words[word_index++];
    }

    if (is_active == 0)
    {
        return 0;
    }

    FieldGridFrameMotion* motion = &cells[index];
    FieldGridFrameState* frame = &motion->frame;

    frame->remaining_time -= g_frame_seconds;
    s32 frame_index = frame->frame_index;
    vu0_load_bounds_vf1_vf2(&motion->value, &motion->rate);

    while (frame->remaining_time <= 0.0f)
    {
        frame_index += frame->reverse != 0 ? -1 : 1;

        if (frame_index >= frame_count)
        {
            switch (loop_mode)
            {
            case 0:
                frame_index = 0;
                break;
            case 1:
                frame->reverse = 1;
                frame_index--;
                break;
            case 2:
                frame_index--;
                break;
            }

            frame->boundary_count++;
        }
        else if (frame_index < 0)
        {
            frame->reverse = 0;
            frame_index = 0;
            frame->boundary_count++;
        }

        frame->frame_index = frame_index;
        frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
    }

    ee_prefetch(&cells[cursor]);
    vu0_advance_grid_frame_vector();
    vu0_store_grid_frame_vector(&motion->value);

    return frame_index;
}

/** @brief Copy the image model's state and the settings of the second base. */
void BattleParticleModel::copy_image_state(LibImageModel* source)
{
    const BattleParticleModel* object = (BattleParticleModel*)source;
    LibImageModel::copy_image_state(source);
    emission_rate = object->emission_rate;
    emission_count = object->emission_count;
    primitive = object->primitive;
    blend_mode = object->blend_mode;
    start_radius = object->start_radius;
    image_file = object->image_file;
    image_index = object->image_index;
}

/** @brief Destroy the entry. */
BattleSphereModelEntry::~BattleSphereModelEntry()
{
}

/**
 * @brief Do nothing. The sphere model needs no step here.
 * @param entry Model entry.
 */
void func_003C6660(void* entry)
{
}

/**
 * @brief Return one, as the sphere model always does here.
 * @return Always one.
 */
s32 BattleSphereModelEntry::func_slot1C(LibTransform*)
{
    return 1;
}

/**
 * @brief Do nothing. The laser model has nothing to set up here.
 * @param model Laser model.
 */
void func_003C66A0(void* model)
{
}

struct Battle3CAC90Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3CAC90Object2* unk1c;
    s32 unk20;
};

struct Battle3CAC90Object2
{
    s32 unk00[1];
};

/**
 * @brief Stop the sounds of the emitter that makes counter auras and destroy it.
 * @param self Counter aura maker.
 * @param delete_flag Positive to free the memory too.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C66B0(Battle3CAC90Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168B40;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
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
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Return one, as the emitter that makes counter auras always does here.
 * @param maker Counter aura maker.
 * @return Always one.
 */
s32 func_003C6800(void* maker)
{
    return 1;
}

struct Battle3CADF0Object
{
    s32 unk00;
};

/**
 * @brief Destroy a faint light model entry.
 * @param self Entry.
 * @param delete_flag Positive to free the memory too.
 * @return The entry.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6810(Battle3CADF0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EE20;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BC50;

            if (self != 0)
            {
                self->unk00 = (s32)D_1589A0;
                func_00478A00((s32)self, 0);
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Do nothing. The faint light model needs no step here.
 * @param entry Model entry.
 */
void func_003C6890(void* entry)
{
}

/**
 * @brief Return one, as the faint light model always does here.
 * @return Always one.
 */
s32 BattleFaintLightModelEntry::func_slot1C(LibTransform*)
{
    return 1;
}

/** @brief Destroy the object. */
BattlePolygonObject::~BattlePolygonObject()
{
}

#pragma push
#pragma optimization_level 4
/** @brief Destroy the model. */
BattleReplacedTextureModel::~BattleReplacedTextureModel()
{
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Destroy the object. */
FieldPlayerTrailEffect::~FieldPlayerTrailEffect()
{
}
#pragma pop

/**
 * @brief Weigh the points of a mesh for a disc and work out how much it changes per step.
 * @param disc Disc that bends the mesh.
 * @param mesh Mesh to weigh.
 */
void func_003C6A20(void* disc, void* mesh)
{
    FloatScaleStateView* settings = (FloatScaleStateView*)disc;
    ((BattleFieldModifier*)disc)->BattleFieldModifier::func_slot0C((Battle3B06B0Mesh*)mesh);
    settings->unk70 = 1.0f / settings->unk60 * settings->unk28;
}

/** @brief Destroy a disc that bends a mesh. */
BattleRisingGround::~BattleRisingGround()
{
}

/**
 * @brief Weigh the points of a mesh for a disc and work out how much it changes per step.
 * @param mesh Mesh to weigh.
 */
void BattleRisingGround::func_slot0C(void* mesh)
{
    FloatScaleStateView* settings = (FloatScaleStateView*)this;
    ((BattleFieldModifier*)((BattleFieldModifier*)this))->BattleFieldModifier::func_slot0C((Battle3B06B0Mesh*)mesh);
    settings->unk60 = 1.0f / settings->unk2C * settings->unk28;
}

/** @brief Destroy a disc that bends a mesh. */
BattleSinkingGround::~BattleSinkingGround()
{
}

/**
 * @brief Weigh the points of a mesh for a disc and work out how much it changes per step.
 * @param mesh Mesh to weigh.
 */
void BattleSinkingGround::func_slot0C(void* mesh)
{
    FloatScaleStateView* settings = (FloatScaleStateView*)this;
    ((BattleFieldModifier*)((BattleFieldModifier*)this))->BattleFieldModifier::func_slot0C((Battle3B06B0Mesh*)mesh);
    settings->unk60 = 1.0f / settings->unk2C * settings->unk28;
}

/**
 * @brief Do nothing.
 * @param effect Unused.
 */
void func_003C6BA0(void* effect)
{
}

/**
 * @brief Return one.
 * @param effect Unused.
 * @return Always one.
 */
s32 func_003C6BB0(void* effect)
{
    return 1;
}

/**
 * @brief Return one.
 * @param effect Unused.
 * @return Always one.
 */
s32 func_003C6BC0(void* effect)
{
    return 1;
}

struct Battle3CB230Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3CB230Object2* unk1c;
    s32 unk20;
};

struct Battle3CB230Object2
{
    s32 unk00[1];
};

/**
 * @brief Stop the sounds of the emitter that puts waves around an actor and destroy it.
 * @param self Wave emitter.
 * @param delete_flag Positive to free the memory too.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6C50(Battle3CB230Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_169640;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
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
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Return one, as the emitter that puts waves around an actor always does here.
 * @param emitter Wave emitter.
 * @return Always one.
 */
s32 func_003C6DA0(void* emitter)
{
    return 1;
}

/**
 * @brief Remember that the aura has met nothing once, so that it may hit its own actor from then on.
 * @param self Aura.
 */
void func_003C6DB0(ConstantByteSetterOwnertext_003C1A40* self)
{
    self->unk528 = 0x1;
}

/** @brief Destroy the aura. */
BattleCounterAura::~BattleCounterAura()
{
}

class Battle3CB530Object2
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

    virtual void func_slotFC();
};

/** @brief Make the model emit its next stars. */
void BattleConfusionEffect::emit()
{
    ((Battle3CB530Object2*)model)->func_slotFC();
}

struct Battle3CB560ObjectBase
{
    u8 unk00[0xC];
};

class Battle3CB560Object : public Battle3CB560ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

/**
 * @brief Return whether the last star of the model is gone.
 * @param effect Confusion effect.
 * @return Whether it is.
 */
bool has_confusion_finished(s32 effect)
{
    return !((Battle3CB560Object*)(effect + 0x30))->func_slot18();
}

/** @brief Destroy the object. */
BattlePoisonEffect::~BattlePoisonEffect()
{
}

/** @brief Destroy the object. */
BattleParalysisEffect::~BattleParalysisEffect()
{
}

/** @brief Destroy the object. */
BattleDashEffect::~BattleDashEffect()
{
}

/** @brief Destroy the effect. */
BattleAddedDivingShot::~BattleAddedDivingShot()
{
}

/** @brief Destroy the effect. */
BattleAddedRollingShot::~BattleAddedRollingShot()
{
}

/** @brief Destroy the object. */
BattleFlightExplosion::~BattleFlightExplosion()
{
}

struct Battle3CC0B0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Return the height of an actor.
 * @param actor The actor.
 * @return Its height.
 */
static inline float get_height(const Battle3CC0B0Actor* actor)
{
    return actor->unk698;
}

struct Battle3CDED0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

/**
 * @brief Return the height of an actor.
 * @param actor The actor.
 * @return Its height.
 */
static inline float get_height(const Battle3CDED0Actor* actor)
{
    return actor->unk698;
}

struct ConstantByteSetterOwnertext_003D1A40
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Battle particle pool with 0x90-byte cells, with vtable D_170720 in main data. */
class BattleParticlePool : public FieldGrid
{
public:
    virtual ~BattleParticlePool();

    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* get_live_cells();

    virtual s32 get_cell_count();

    virtual s32 get_columns();

    virtual u32 feature_mask();

    virtual float get_particle_size();

    virtual void resize(s32 cell_count, s32 columns);

    BattleElasticLineCell* cells;
    BattleElasticLineCell* cell_storage;
    FieldGridBitset* live_cells;
    BattleTrailPoint* rows;
    BattleTrailPoint* row_storage;
};

#pragma push
#pragma exceptions off
#pragma pop
