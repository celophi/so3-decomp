#include "include_asm.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_002BC510.h"
#include "overlays/1067-00/text_001E1590.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_light.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libc_guess_00137290.h"

/** Field context object at 0x14, as far as the menu owner reads it. */
struct FieldContextScene
{
    u8 unk00[0x308];
    u32 unk308;
};

/** Menu manager, as far as the menu owner sets it up. */
class FieldMenuManager : public FieldListObject
{
public:
    FieldMenuManager();

    FieldClass153E30* state;
    u8 unk18[4];
    FieldClass153E00* owner;
    FieldResourceRequestHandler* request;
    u8 unk24[8];
    u8 skip_transition;
    u8 unk2d[0x34];
    u8 unk61;
    u8 unk62[0x2A];
};

/** Menu runtime shared through D_001B643C, with vtable D_153D40 in main data. */
class FieldMenuRuntime
{
public:
    u32 system_settings;
    u32 character_record;
    u32 entry3;
    FieldClass153E00* owner;
    FieldMenuManager* manager;
    FieldResourceRequestHandler* request;
    u32 unk18;
    LibCamera* camera;
    FieldBufferSlots* buffers;

    /**
     * @brief Look up the resident entries the menus read.
     * @param manager Menu manager.
     */
    // TODO: The game clears the manager before the other members, which only this initializer-then-body split
    // reproduces; I don't know what the original wrote.
    FieldMenuRuntime(FieldMenuManager* manager)
        : manager(0)
    {
        system_settings = 0;
        character_record = 0;
        entry3 = 0;
        owner = 0;
        request = 0;
        unk18 = 0;
        camera = 0;
        buffers = 0;
        this->manager = manager;
        system_settings = resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        character_record = resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
        entry3 = resident_find_entry(resident_get_entry_table(resident_get_system()), 3);
        owner = 0;
        request = 0;
        unk18 = 0;
    }

    /** @brief Destroy the runtime. */
    virtual ~FieldMenuRuntime();
};

extern "C" FieldMenuRuntime* D_001B643C;
extern "C" u8 D_001B65A0;
extern "C" ResidentObject1B64F8* D_001B64F8;

/** @brief Set each party member's aura bits from story flags 0x1C6 through 0x1CB. */
extern "C" void func_408090();

struct FieldObject261810
{
    u8 unk00[0x24];
    void* unk24;
    void* unk28;
};

/** Aligned four-float vector the field camera keeps its target orientation in. */
class FieldVec4C
{
public:
    inline FieldVec4C();

    /**
     * @brief Set all four components to one value.
     * @param value Value for each component.
     */
    inline FieldVec4C(float value);

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldVec4C(const FieldVec4C& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    inline FieldVec4C operator=(const FieldVec4C& other);

    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

/** Field camera that eases towards target positions and orientations, with vtables D_153D50 and D_153DD8 in main data. */
class FieldClass153D50 : public LibCamera
{
public:
    /**
     * @brief Create the camera with no move, no target orientation and the view angle fade idle.
     * @param context Display context.
     */
    FieldClass153D50(void* context) : LibCamera(context)
    {
        target_orientation = FieldVec4C(0.0f);
        target_translation.clear();
        look_at_point.clear();
        unk8b0.clear();
        move = 0;
        unk8e4 = 0.0f;
        move_time = 0.0f;
        unk8d0.clear();
        unk8ec = 0.0f;
        unk8e8 = 0.0f;
        view_angle_fade = 0x80;
        view_angle = 0.0f;
    }

    /** @brief Destroy the camera. */
    virtual ~FieldClass153D50();

    /** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
    virtual void update();

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Report the camera kind.
     * @return Always 2.
     */
    virtual s32 get_camera_kind();

    /** @brief Keep a copy of the screen bounds. */
    void save_screen_bounds();

    /** @brief Step the move of kind 1. */
    void step_move_1();

    /** @brief Step the move of kind 2. */
    void step_move_2();

    /** @brief Step the move of kind 3. */
    void step_move_3();

    /**
     * @brief Turn the camera to face a point.
     * @param point Point to face.
     * @param roll Roll angle in radians.
     * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
     */
    void look_at(const FieldVec4B* point, float roll, s32 apply);

    /**
     * @brief Move a value towards its target over the move's remaining time.
     * @param value Value to move.
     * @param target Target value.
     * @param snap Distance per second under which the value jumps to the target.
     * @return One while the value is still moving, otherwise zero.
     */
    s32 approach(float* value, const float* target, float snap);

    FieldVec4C target_orientation;
    FieldVec4B target_translation;
    FieldVec4B look_at_point;
    FieldVec4B unk8b0;
    u8 move;
    u8 unk8c1[0xF];
    FieldVec4B unk8d0;
    float move_time;
    float unk8e4;
    float unk8e8;
    float unk8ec;
    FieldVec4B saved_screen_min;
    FieldVec4B saved_screen_max;
    float view_angle;
    u8 view_angle_fade;
    u8 unk915[0x2B];
};

/** Partial LibListObject subclass with vtable D_153D20 in main data. */
class FieldClass153D20 : public LibListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass153D20();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
    virtual void update();

    /**
     * @brief Create the object for a display.
     * @param display Display to make current.
     */
    FieldClass153D20(LibListObject* display) : display(display), frames(0)
    {
    }

    LibListObject* display;
    u8 frames;
};

/** @brief Destroy the object. */
FieldClass153D20::~FieldClass153D20()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass153D20::get_default_list_kind()
{
    return 2;
}

/** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
void FieldClass153D20::update()
{
    if (3 < ++frames)
    {
        g_display_manager->current_display = display;
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
}

extern "C" float D_001B6444;

/**
 * @brief Build a unit quaternion from an axis and angle.
 * @param rotation Receives the quaternion.
 * @param axis_angle Axis in x, y and z, angle in radians in w.
 */
static inline void axis_rotation(FieldVec4B* rotation, const FieldVec4B& axis_angle)
{
    const LibVector4* axis = reinterpret_cast<const LibVector4*>(&axis_angle);
    lib_quaternion_from_axis_angle(rotation, axis);
    lib_normalize_quaternion(rotation);
}

/**
 * @brief Add the first three components of a point to a transformed vector.
 * @param value Transformed vector.
 * @param point Point to add.
 * @return The sum, with value's fourth component.
 */
static inline FieldVec4B translate(const FieldVec4A& value, const FieldVec4B& point)
{
    FieldVec4B result(value);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
void FieldClass153D50::update()
{
    if (g_frame_seconds <= 0.0f)
    {
        return;
    }

    switch (view_angle_fade)
    {
    case 0:
        view_angle += 0.0043633231f;

        if (view_angle >= 0.6981317f)
        {
            view_angle = 0.6981317f;
        }

        break;
    case 1:
        view_angle -= 0.0043633231f;

        if (view_angle <= 0.0f)
        {
            view_angle = 0.0f;
        }

        break;
    }

    switch (move)
    {
    case 1:
        step_move_1();
        break;
    case 2:
        step_move_2();
        break;
    case 3:
        step_move_3();
        break;
    }

    view_angle_fade = 0x80;
    look_at(&look_at_point, 0.0f, 1);
    look_at_target = 0;
    LibCamera::update();
}

/** @brief Step the move of kind 1. */
void FieldClass153D50::step_move_1()
{
    LibVector4 position;
    copy_vector(&position, &translation);
    approach(&position.x, &target_translation.x, 0.1f);
    approach(&position.y, &target_translation.y, 0.1f);
    approach(&position.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &position);
}

/** @brief Step the move of kind 2. */
void FieldClass153D50::step_move_2()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= unk8e4)
    {
        move = 0;
        return;
    }

    FieldVec4B offset = unk8b0 - look_at_point;
    FieldVec4B rotation;
    FieldVec4B tilt;
    FieldVec4B spin;
    D_001B6444 += 0.4f;
    axis_rotation(&tilt, FieldVec4B(1.0f, 0.0f, 0.0f, view_angle));
    axis_rotation(&spin, FieldVec4B(0.0f, 1.0f, 0.0f, 0.017453292f * D_001B6444));
    rotation = multiply_rotations(spin, tilt);
    lib_normalize_quaternion(&rotation);
    LibMatrix44Value matrix = func_004CE980(rotation);
    func_004CECD0(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(func_004CF830(offset, matrix), look_at_point);
    transform_dirty = 1;
    copy_vector(&translation, &offset);

    if (D_001B6444 >= 360.0f)
    {
        D_001B6444 = 0.0f;
    }
}

/** @brief Step the move of kind 3. */
void FieldClass153D50::step_move_3()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= unk8e4)
    {
        move = 0;
        return;
    }

    FieldVec4B offset = unk8b0 - look_at_point;
    FieldVec4B angles = unk8d0 * (1.0f / move_time) * unk8e4;
    FieldVec4B rotation;
    unk8e4 += 1.0f;
    lib_quaternion_from_euler(&rotation, &angles.x);
    LibMatrix44Value matrix = func_004CE980(rotation);
    func_004CECD0(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(func_004CF830(offset, matrix), look_at_point);
    target_translation.set(offset);
    target_orientation.set(rotation);
    approach(&offset.x, &target_translation.x, 0.1f);
    approach(&offset.y, &target_translation.y, 0.1f);
    approach(&offset.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &offset);
}

/** @brief Keep a copy of the screen bounds. */
void FieldClass153D50::save_screen_bounds()
{
    saved_screen_min = screen_min;
    saved_screen_max = screen_max;
}

/**
 * @brief Turn the camera to face a point.
 * @param point Point to face.
 * @param roll Roll angle in radians.
 * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
 */
void FieldClass153D50::look_at(const FieldVec4B* point, float roll, s32 apply)
{
    FieldVec4B position(*reinterpret_cast<const FieldVec4B*>(&translation));
    FieldVec4B direction = *point - position;
    LibMatrix44Value matrix;
    lib_matrix_look_at(&matrix, &position, &direction, roll);
    FieldVec4B rotation;
    lib_matrix_to_quaternion(&rotation, &matrix);

    if (apply)
    {
        target_orientation.set(rotation);
        transform_dirty = 1;
        copy_vector(&orientation, reinterpret_cast<const LibVector4*>(&rotation));
    }
    else
    {
        target_orientation.set(rotation);
    }
}

/**
 * @brief Move a value towards its target over the move's remaining time.
 * @param value Value to move.
 * @param target Target value.
 * @param snap Distance per second under which the value jumps to the target.
 * @return One while the value is still moving, otherwise zero.
 */
s32 FieldClass153D50::approach(float* value, const float* target, float snap)
{
    float delta;
    float size;
    float step;

    if (move_time <= 0.0f)
    {
        return 0;
    }

    delta = *target - *value;

    if (delta == 0.0f)
    {
        return 0;
    }

    step = delta / move_time * field_frame_ticks();
    size = ee_abs(step);

    if (size < snap / move_time * field_frame_ticks())
    {
        *value = *target;
        return 0;
    }

    *value = *value + step;
    return 1;
}

/** @brief Delete the attached object at offset 0x4C. */
void FieldClass153E00::func_slot1c()
{
    unk4c->func_001DD7B0();
}

/**
 * @brief Set the active menu window's state to 0xFF with flags 0x40.
 * @param object Unused.
 * @return Zero when there is no menu runtime, one otherwise.
 */
s32 func_002610E0(void* object)
{
    if (!D_001B643C)
    {
        return 0;
    }

    static_cast<FieldClass15AE70*>(D_001B643C->manager->state->func_00261150())->set_state(0xFF, 0x40);
    return 1;
}

/**
 * @brief Read the stored pointer at offset 0x20.
 * @return Stored pointer.
 */
void* FieldClass153E30::func_00261150()
{
    return unk20;
}

/**
 * @brief Select the resources for a menu.
 * @param owner Menu owner; receives the menu's base resource key.
 * @param menu Menu to open.
 * @param argument Menu argument.
 * @return The menu's keyed resource, or -1 when it has none.
 */
extern "C" s32 func_00261160(FieldClass153E00* owner, s32 menu, s32 argument)
{
    s8 kind = g_field_context_ref->context->unkdc;
    owner->unk30 = -1;

    switch (menu)
    {
    case 1:
        owner->unk30 = -1;

        switch (kind)
        {
        case 0:
            if (owner->unka7)
            {
                owner->menu_resource_key = 0x8C9;
                owner->unka7 = 0;
            }
            else
            {
                owner->menu_resource_key = 0x4C;
            }

            break;
        case 1:
            if (owner->unka7)
            {
                owner->menu_resource_key = 0x8CA;
                owner->unka7 = 0;
            }
            else
            {
                owner->menu_resource_key = 0x56;
            }

            break;
        case 2:
            if (owner->unka7)
            {
                owner->menu_resource_key = 0x8CB;
                owner->unka7 = 0;
            }
            else
            {
                owner->menu_resource_key = 0x60;
            }

            break;
        case 3:
            if (owner->unka7)
            {
                owner->menu_resource_key = 0x8CC;
                owner->unka7 = 0;
            }
            else
            {
                owner->menu_resource_key = 0x6A;
            }

            break;
        case 4:
            if (owner->unka7)
            {
                owner->menu_resource_key = 0x8CD;
                owner->unka7 = 0;
            }
            else
            {
                owner->menu_resource_key = 0x74;
            }

            break;
        case 5:
            if (owner->unka7)
            {
                owner->menu_resource_key = 0x8CE;
                owner->unka7 = 0;
            }
            else
            {
                owner->menu_resource_key = 0x7E;
            }

            break;
        }

        break;
    case 2:
        owner->unk30 = 0x43;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x4D;
            break;
        case 1:
            owner->menu_resource_key = 0x57;
            break;
        case 2:
            owner->menu_resource_key = 0x61;
            break;
        case 3:
            owner->menu_resource_key = 0x6B;
            break;
        case 4:
            owner->menu_resource_key = 0x75;
            break;
        case 5:
            owner->menu_resource_key = 0x7F;
            break;
        }

        break;
    case 3:
        owner->unk30 = 0x44;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x4E;
            break;
        case 1:
            owner->menu_resource_key = 0x58;
            break;
        case 2:
            owner->menu_resource_key = 0x62;
            break;
        case 3:
            owner->menu_resource_key = 0x6C;
            break;
        case 4:
            owner->menu_resource_key = 0x76;
            break;
        case 5:
            owner->menu_resource_key = 0x80;
            break;
        }

        break;
    case 4:
        owner->unk30 = 0x45;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x4F;
            break;
        case 1:
            owner->menu_resource_key = 0x59;
            break;
        case 2:
            owner->menu_resource_key = 0x63;
            break;
        case 3:
            owner->menu_resource_key = 0x6D;
            break;
        case 4:
            owner->menu_resource_key = 0x77;
            break;
        case 5:
            owner->menu_resource_key = 0x81;
            break;
        }

        break;
    case 5:
        owner->unk30 = 0x46;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x50;
            break;
        case 1:
            owner->menu_resource_key = 0x5A;
            break;
        case 2:
            owner->menu_resource_key = 0x64;
            break;
        case 3:
            owner->menu_resource_key = 0x6E;
            break;
        case 4:
            owner->menu_resource_key = 0x78;
            break;
        case 5:
            owner->menu_resource_key = 0x82;
            break;
        }

        break;
    case 6:
        owner->unk30 = 0x47;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x51;
            break;
        case 1:
            owner->menu_resource_key = 0x5B;
            break;
        case 2:
            owner->menu_resource_key = 0x65;
            break;
        case 3:
            owner->menu_resource_key = 0x6F;
            break;
        case 4:
            owner->menu_resource_key = 0x79;
            break;
        case 5:
            owner->menu_resource_key = 0x83;
            break;
        }

        break;
    case 7:
        owner->unk30 = 0x48;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x52;
            break;
        case 1:
            owner->menu_resource_key = 0x5C;
            break;
        case 2:
            owner->menu_resource_key = 0x66;
            break;
        case 3:
            owner->menu_resource_key = 0x70;
            break;
        case 4:
            owner->menu_resource_key = 0x7A;
            break;
        case 5:
            owner->menu_resource_key = 0x84;
            break;
        }

        break;
    case 8:
        owner->unk30 = 0x49;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x53;
            break;
        case 1:
            owner->menu_resource_key = 0x5D;
            break;
        case 2:
            owner->menu_resource_key = 0x67;
            break;
        case 3:
            owner->menu_resource_key = 0x71;
            break;
        case 4:
            owner->menu_resource_key = 0x7B;
            break;
        case 5:
            owner->menu_resource_key = 0x85;
            break;
        }

        break;
    case 11:
        owner->unk30 = 0x4A;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x54;
            break;
        case 1:
            owner->menu_resource_key = 0x5E;
            break;
        case 2:
            owner->menu_resource_key = 0x68;
            break;
        case 3:
            owner->menu_resource_key = 0x72;
            break;
        case 4:
            owner->menu_resource_key = 0x7C;
            break;
        case 5:
            owner->menu_resource_key = 0x86;
            break;
        }

        break;
    case 12:
        owner->unk30 = 0x4B;

        switch (kind)
        {
        case 0:
            owner->menu_resource_key = 0x55;
            break;
        case 1:
            owner->menu_resource_key = 0x5F;
            break;
        case 2:
            owner->menu_resource_key = 0x69;
            break;
        case 3:
            owner->menu_resource_key = 0x73;
            break;
        case 4:
            owner->menu_resource_key = 0x7D;
            break;
        case 5:
            owner->menu_resource_key = 0x87;
            break;
        }

        break;
    }

    return owner->unk30;
}

/**
 * @brief Store two pointers on an object.
 * @param object Object to update.
 * @param first Pointer to store at offset 0x24.
 * @param second Pointer to store at offset 0x28.
 */
void func_00261810(FieldObject261810* object, void* first, void* second)
{
    object->unk24 = first;
    object->unk28 = second;
}

/**
 * @brief Create the display owner unless one exists.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_display_owner()
{
    if (unk3c)
    {
        return false;
    }

    unk3c = new (0) FieldClass159AA0;

    if (!unk3c)
    {
        return false;
    }

    unk3c->unk0c = unk58;
    unk3c->unk04 = static_cast<FieldContextScene*>(g_field_context_ref->context->unk14)->unk308;
    return true;
}

/** Partial field context object at 0x38, as far as the menu owner reads it. */
struct FieldContextObject38
{
    u8 unk00[0x5A4];
    void* timer;
};

/** Partial field context object at 0x20, as far as the menu owner sets its flag. */
struct FieldContextObject20
{
    u8 unk00[0x34];
    u8 unk34_0_3 : 4;
    u8 unk34_4 : 1;
    u8 unk34_5_7 : 3;
};

extern "C" u8 func_00261D30(void* owner);
extern "C" s32 func_00261E60(void* owner);
extern "C" void func_00262950(FieldClass153E00* owner, u16 mode);
extern "C" u8 func_00262A80(FieldClass153E00* owner);
extern "C" s32 func_0022A160(void* object);

/**
 * @brief Step the menu owner: wait until the heap has room and create the menu systems, then run the menu's open,
 * wait, close and release states.
 * @param owner Menu owner.
 */
extern "C" void func_002618B0(FieldClass153E00* owner)
{
    if (g_frame_ticks == 0.0f)
    {
        return;
    }

    if (!owner->unka6)
    {
        if (owner->unka4 == 0 && func_00261E60(owner))
        {
            owner->unka4 = 3;
        }

        switch (owner->unka4)
        {
        case 0:
            if (func_00261D30(owner))
            {
                owner->unka4++;
            }

            owner->unka0++;
            break;
        case 1:
            if (func_00261E60(owner))
            {
                owner->unka4 = 3;
                break;
            }

            func_001DD570(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
            owner->unka4++;
            owner->unka0 = 0;
            break;
        case 2:
            if (func_00261E60(owner))
            {
                owner->unka4 = 3;
                break;
            }

            func_00261D30(owner);

            if (++owner->unka0 >= 10)
            {
                owner->unka4 = 3;
            }

            break;
        case 3:
            owner->create_systems();
            owner->unka6 = 1;
            break;
        }

        return;
    }

    if (!owner->unk6c)
    {
        owner->unk6c = 1;
    }

    switch (owner->unk38)
    {
    case 0:
    {
        void* timer = reinterpret_cast<FieldContextObject38*>(g_field_context_ref->context->unk38)->timer;

        if (!timer)
        {
            owner->unk38 = 1;
            break;
        }

        if (!(u8)func_0022A160(timer))
        {
            owner->unk38 = 1;
        }

        break;
    }
    case 1:
        func_00262950(owner, 0);
        owner->unk38 = 2;
    case 2:
        if (owner->unka8 > 0.0f)
        {
            owner->unka8 -= 1.0f;
            break;
        }

        if (owner->unk3c->unk08 != 1)
        {
            break;
        }

        owner->unk44 = 0;
        owner->unk3c->unk08 = 0;
        owner->unk38 = 3;
    case 3:
        func_002BC610(owner->unk3c, 1);
        owner->unk38 = 4;
    case 4:
        if (owner->menu_manager->state && owner->menu_manager->state->windows_ready() != 0 && func_00262A80(owner) == 1)
        {
            owner->unk38 = 5;
        }

        break;
    case 5:
        if (owner->menu_manager->unk61)
        {
            owner->unk48 = 2.0f;
            owner->unk38 = 6;
            static_cast<FieldContextObject20*>(g_field_context_ref->context->unk20)->unk34_4 = 1;
        }

        break;
    case 6:
        owner->unk48 -= 1.0f;

        if (owner->unk48 <= 0.0f)
        {
            owner->release_systems();
            owner->unk38 = 7;
        }

        break;
    case 7:
        func_00262950(owner, 1);
        func_002BC610(owner->unk3c, 0);
        owner->unk38 = 8;
        break;
    case 8:
        if (owner->unk3c->unk08 == 1)
        {
            owner->unk38 = 9;
        }

        break;
    case 9:
        func_002BC610(owner->unk3c, 1);
        owner->unk38 = 10;
        break;
    case 10:
        if (owner->unk3c)
        {
            delete owner->unk3c;
            owner->unk3c = 0;
        }

        owner->unk38 = 11;
        break;
    case 11:
        if (owner->unk58)
        {
            resident_exchange_allocation_heap(reinterpret_cast<void*>(owner->unk58));
        }

        if (owner->unk24)
        {
            u32 flags = 0;

            if (owner->unk9b)
            {
                flags |= 2;
            }

            if (owner->unk9c)
            {
                flags |= 1;
            }

            if (owner->unk9d)
            {
                flags |= 4;
            }

            if (owner->unk9e)
            {
                flags |= 8;
            }

            reinterpret_cast<FieldClass1DD400*>(owner->unk24)->func_001DDB30(reinterpret_cast<void*>(flags));
        }

        owner->func_slot1c();
        owner->func_001DD7B0();
        break;
    }
}

/**
 * @brief Report nothing to do.
 * @param object Unused.
 * @return Always 0.
 */
s32 func_00261D20(void* object)
{
    return 0;
}

extern "C" s32 func_00279440(FieldResourcePreloader* loader);

/**
 * @brief Report whether every preloader and scene loader has finished, freeing preload buffers for the owner while it
 * still needs room.
 * @param owner Owner passed to func_00261E60.
 * @return 1 when the loaders are done or the owner was satisfied, 0 while one is still busy.
 */
extern "C" u8 func_00261D30(void* owner)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager));
    u8 done = 1;

    while (true)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager)) == node)
        {
            break;
        }

        FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

        if (task->get_load_kind() == 1 || task->get_load_kind() == 2)
        {
            if (task->get_load_kind() == 2)
            {
                while (true)
                {
                    if (!func_00279440(static_cast<FieldResourcePreloader*>(task)))
                    {
                        break;
                    }

                    if (func_00261E60(owner))
                    {
                        return 1;
                    }
                }
            }

            if (task->poll_request_release() == 1)
            {
                done = 1;
            }
            else
            {
                done = 0;
            }
        }
    }

    return done;
}

/**
 * @brief Report whether the heap has room: one 4000 KiB block, two 2000 KiB blocks, or one 2000 KiB block and two
 * thirds of 2000 KiB twice. Every probe block is freed again.
 * @param owner Unused.
 * @return 1 when one of the layouts fits.
 */
extern "C" s32 func_00261E60(void* owner)
{
    void* third;
    void* second;
    void* first;
    void* whole = malloc_guess(0x3E8000);

    if (whole)
    {
        free_guess(whole);
        return 1;
    }

    first = malloc_guess(0x1F4000);
    second = malloc_guess(0x1F4000);

    if (first && second)
    {
        free_guess(first);
        free_guess(second);
        return 1;
    }

    if (first)
    {
        free_guess(first);
    }

    if (second)
    {
        free_guess(second);
    }

    first = malloc_guess(0x1F4000);
    second = malloc_guess(0x14D555);
    third = malloc_guess(0x14D555);

    if (first && second && third)
    {
        free_guess(first);
        free_guess(second);
        free_guess(third);
        return 1;
    }

    if (first)
    {
        free_guess(first);
    }

    if (second)
    {
        free_guess(second);
    }

    if (third)
    {
        free_guess(third);
    }

    return 0;
}

/** Partial owner of a temporary display. */
struct FieldObject261FC0
{
    u8 unk00[0x4C];
    LibTransform* look_at;
    FieldClass153D50* display;
    FieldClass153D20* display_switch;
};

/**
 * @brief Make the scene's display current again and destroy the owner's display.
 * @param owner Owner of the temporary display.
 */
void func_00261FC0(FieldObject261FC0* owner)
{
    g_display_manager->current_display =
        reinterpret_cast<LibListObject*>(static_cast<FieldContextScene*>(g_field_context_ref->context->unk14)->unk308);

    if (owner->display)
    {
        owner->display->destroy();
        owner->display = 0;
    }
}

/**
 * @brief Set the display camera's pixel aspect from the display size, widened for a 16:9 screen.
 * @param owner Owner of the display; unused.
 * @param display Camera to update.
 */
extern "C" void func_00262020(FieldObject261FC0* owner, LibListObject* display)
{
    if (display == 0)
    {
        return;
    }

    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
    LibCamera* camera = static_cast<LibCamera*>(display);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }
}

// TODO: The game calls the camera's member vector constructors out of line here but inlines the whole list object
// constructor chain, which only bottom-up inlining with a cap on the inlined size gives.
#pragma push
#pragma inline_bottom_up on
#pragma inline_max_total_size(500)
/**
 * @brief Create the owner's camera, aimed through a new transform, fit it to the screen and make it current.
 * @param owner Owner of the camera.
 */
extern "C" void func_00262120(FieldObject261FC0* owner)
{
    LibCameraContext* context = g_display;

    if (!context)
    {
        return;
    }

    owner->display = new (0) FieldClass153D50(context);
    owner->look_at = new (0) LibTransform;
    owner->display->look_at_target = owner->look_at;
    FieldVec4B position(400.0f, -400.0f, 500.0f, 1.0f);
    owner->display->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
    owner->display->roll_angle = 0.0f;
    position = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    owner->look_at->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
    s32 half_height = context->display_area.height / 2;
    s32 half_width = context->display_area.width / 2;
    FieldClass153D50* camera = owner->display;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 10.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 10000.0f;
    camera->screen_max.w = 1.0f;
    // TODO: Passing the far depth through a float local keeps its int conversion at run time, as the game does; a
    // literal gets folded.
    float far_depth = 16777000.0f;
    owner->display->set_depth_range(10, far_depth);
    owner->display->horizontal_fov = 0.76794493f;
    owner->display->unk3d2 = 1;
    owner->display->set_centre(2048.0f, 2048.0f);
    owner->display->width_scale = 1.0f;
    owner->display->unk270 = 0.5f;
    func_00262020(owner, owner->display);
    owner->display->save_screen_bounds();
    g_display_manager->append_node(owner->display, -1);

    if (D_001B643C)
    {
        D_001B643C->camera = owner->display;
    }

    owner->display_switch = new (0) FieldClass153D20(owner->display);
    g_update_list->append_node(owner->display_switch, -1);
}
#pragma pop

/**
 * @brief Move the camera and its target position.
 * @param value New position.
 */
void FieldClass153D50::set_translation_vector(const LibVector4* value)
{
    target_translation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/** @brief Clear all four components. */
inline void FieldVec4B::clear()
{
    *(unsigned __int128*)this = 0;
}

/**
 * @brief Copy all four components.
 * @param other Vector to copy.
 * @return A copy of this vector.
 */
inline FieldVec4C FieldVec4C::operator=(const FieldVec4C& other)
{
    *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    return *this;
}

/**
 * @brief Set all four components to one value.
 * @param value Value for each component.
 */
inline FieldVec4C::FieldVec4C(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

/** @brief Leave the components unset. */
inline FieldVec4C::FieldVec4C()
{
}

/**
 * @brief Fit the owner's display to the screen, then set its pixel aspect.
 * @param owner Owner of the temporary display.
 */
extern "C" void func_00262500(FieldObject261FC0* owner)
{
    if (!g_display)
    {
        return;
    }

    s32 half_height = g_display->display_area.height / 2;
    s32 half_width = g_display->display_area.width / 2;
    LibCamera* camera = owner->display;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 10.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 16777210.0f;
    camera->screen_max.w = 1.0f;
    func_00262020(owner, owner->display);
}

/** Partial owner of a scene light, holding the light list it replaced while the light is up. */
struct FieldObject2625C0
{
    u8 unk00[0x5C];
    LibLight* light;
    u8 unk60[4];
    LibLightList* previous_lights;
    LibLightList* lights;
};

/**
 * @brief Give the renderer back the light list the owner replaced, and release the owner's scene light.
 * @param owner Light owner.
 */
void func_002625C0(FieldObject2625C0* owner)
{
    g_light_list = owner->previous_lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    resident_enqueue_object(g_resident_release_queues, owner->light);
    owner->light = 0;
}

// TODO: The game reads the light once for each of these three setters; I don't know what it called them.
/**
 * @brief Set a light's range and recompute its attenuation.
 * @param light Light to update.
 * @param range New range.
 */
static inline void set_range(LibLight* light, float range)
{
    light->unk268 = range;
    field_light_update_attenuation(light);
}

/**
 * @brief Set a light's falloff kind and recompute its attenuation.
 * @param light Light to update.
 * @param falloff Falloff kind: 0 or 1 linear, 2 squared.
 */
static inline void set_falloff(LibLight* light, u8 falloff)
{
    light->unk28b = falloff;
    field_light_update_attenuation(light);
}

/**
 * @brief Set the light list's three scales at 0x310 to one value.
 * @param list Light list.
 * @param value Scale.
 */
static inline void set_scales(LibLightList* list, float value)
{
    list->unk310.x = value;
    list->unk310.y = value;
    list->unk310.z = value;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    set_type_id(type);
}

/** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
inline LibLight::LibLight() : color(1.0f)
{
    cone_angle = 40.0f;
    packed_intensity = 0.0f;
    unk268 = 480.0f;
    unk274 = 0.0f;
    unk278 = 44.0f;
    unk27c = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    unk28b = 0;
    unk28c = 0;
    unk28d = 0;
    unk28e = 0;
    enabled = 0;
    unk290 = 0;
    unk291 = 0;
    kind = 0;
    mask = 7;
    set_light_type(3);
    direction.set_identity();
}

/**
 * @brief Give the owner its own light list with one white light, and make it the renderer's light list.
 * @param owner Light owner.
 */
extern "C" void func_00262610(FieldObject2625C0* owner)
{
    owner->previous_lights = g_light_list;
    owner->lights = new (0) LibLightList;
    g_light_list = owner->lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    owner->light = new (0) LibLight;
    LibLight* light = owner->light;
    light->color.x = 1.0f;
    light->color.y = 1.0f;
    light->color.z = 1.0f;
    LibVector4 vector;
    vector.x = 1.0f;
    vector.y = 1.0f;
    // TODO: The game stores 1.0 in z before 2048.0; I don't know why.
    vector.z = 1.0f;
    vector.z = 2048.0f;
    copy_vector(reinterpret_cast<LibVector4*>(&owner->light->tinted_color), &vector);
    vector.x = 0.0f;
    vector.y = 300.0f;
    vector.z = 600.0f;
    owner->light->set_translation_vector(&vector);
    set_range(owner->light, 40.0f);
    owner->light->unk288 = 1;
    owner->light->unk289 = 1;
    set_falloff(owner->light, 2);
    owner->light->unk28c = 0;
    owner->light->enabled = 1;
    owner->light->color.w = 10.0f;
    owner->light->kind = 0;
    owner->light->mask = 1;
    set_scales(g_light_list, 0.25f);
    g_light_list->append_node(owner->light, -1);
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibClass173490Entry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/** @brief Initialize the transform without a look-at target or roll. */
LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

extern "C" void func_00262610(FieldObject2625C0* owner);

extern "C" void func_00262120(FieldObject261FC0* owner);

/**
 * @brief Start the display owner once: attach it to the menu display, set its mode and add it to the update list, then
 * run the mode's light and display setup.
 * @param owner Menu owner.
 * @param mode Display mode; zero sets up the owner's own light and display.
 */
extern "C" void func_00262950(FieldClass153E00* owner, u16 mode)
{
    if (owner->unk44)
    {
        return;
    }

    owner->unk44 = new (0) FieldClass159A80;

    if (owner->unk44)
    {
        FieldClass159A80* display = owner->unk44;

        if (!display->unk14)
        {
            display->unk14 = owner->unk3c;
        }

        owner->unk44->unk18 = mode;
        g_update_list->append_node(owner->unk44, -1);

        if (mode == 0)
        {
            func_00262610(reinterpret_cast<FieldObject2625C0*>(owner));
        }
        else
        {
            func_002625C0(reinterpret_cast<FieldObject2625C0*>(owner));
        }

        if (mode == 0)
        {
            func_00262120(reinterpret_cast<FieldObject261FC0*>(owner));
        }
        else
        {
            func_00261FC0(reinterpret_cast<FieldObject261FC0*>(owner));
        }
    }
}

/**
 * @brief Report whether the menu window has closed; on closing, start the field fade-in unless the window asked
 * to skip it.
 * @param owner Menu owner.
 * @return Zero while the window is open, otherwise one.
 */
extern "C" u8 func_00262A80(FieldClass153E00* owner)
{
    u8 state = static_cast<FieldClass15AE70*>(owner->menu_manager->state->func_00261150())->func_slot30();

    if (state != 0xFF)
    {
        return 0;
    }

    // TODO: This second test can never fail, but the game tests the state twice and dropping it changes the
    // branches.
    if (state == 0xFF)
    {
        u8 flags = static_cast<FieldClass15AE70*>(owner->menu_manager->state->func_00261150())->func_slot38();

        if (!(flags & 0x40))
        {
            func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 0, 0, 0x80000000, 0, 0, 0, 8.0f, 0.0f, 0.0f);
            FieldScreenTransition* transition;
            (transition = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->effects.transition)->depth = D_001B6694;
            transition->unkf0 = 10;
            owner->unk48 = 8.0f;
        }
    }

    return 1;
}

/**
 * @brief Read the halfword state flags.
 * @return Stored value.
 */
u16 FieldClass15AE70::func_slot38()
{
    return unk0a;
}

/**
 * @brief Read the byte state code.
 * @return Stored value.
 */
u8 FieldClass15AE70::func_slot30()
{
    return unk08;
}

/**
 * @brief Clear the new item flags when asked, free the owner's buffer, display and light list, queue the owner for
 * release and restore the context's flag bit.
 * @param owner Menu owner.
 */
extern "C" void func_00262BB0(FieldClass153E00* owner)
{
    func_408090();

    if (owner->unk9a)
    {
        ResidentObject1B64F8* state = D_001B64F8;
        ItemCreationAllocationRecord* allocation = reinterpret_cast<ItemCreationAllocationRecord*>(state);

        for (s32 i = 0; i < 3000; i++)
        {
            allocation->new_item = 0;
            allocation++;
        }

        ItemCreationCategoryRecord* item_type = state->item_types;

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
        {
            item_type->flags &= ~1;
            item_type++;
        }
    }

    if (owner->unk94)
    {
        delete[] reinterpret_cast<u8*>(owner->unk94);
        owner->unk94 = 0;
    }

    if (owner->unk50)
    {
        delete reinterpret_cast<LibListObject*>(owner->unk50);
        owner->unk50 = 0;
    }

    if (owner->unk68)
    {
        reinterpret_cast<LibLightList*>(owner->unk68)->detach_owner();

        if (owner->unk68)
        {
            delete reinterpret_cast<LibLightList*>(owner->unk68);
            owner->unk68 = 0;
        }
    }

    resident_enqueue_object(g_resident_release_queues, owner);
    ResidentContext* context = g_field_context_ref->context;
    context->unkdf_0 = owner->unk60;
    D_001B65A0 = context->unkdf_0 != 0;
}

/** @brief Destroy the camera. */
FieldClass153D50::~FieldClass153D50()
{
}

/** @brief Release the request handler, the menu manager, the buffer slots and the menu runtime. */
void FieldClass153E00::release_systems()
{
    if (request_handler)
    {
        lib_object_detach_owner(request_handler);
        request_handler->func_001DD7B0();
        request_handler = 0;
    }

    if (menu_manager)
    {
        lib_object_detach_owner(menu_manager);
        menu_manager->func_001DD7B0();
        menu_manager = 0;
    }

    if (buffers)
    {
        buffers->func_001DD7B0();
        buffers = 0;
    }

    if (D_001B643C)
    {
        if (D_001B643C)
        {
            delete D_001B643C;
            D_001B643C = 0;
        }
    }
}

/** @brief Destroy the runtime. */
FieldMenuRuntime::~FieldMenuRuntime()
{
}

/**
 * @brief Create the request handler, the menu manager, the buffer slots and the menu runtime.
 * @return True when all four were created.
 */
u8 FieldClass153E00::create_systems()
{
    if (create_request_handler() == false)
    {
        return false;
    }

    if (create_menu_manager() == false)
    {
        return false;
    }

    if (create_buffer_slots() == false)
    {
        return false;
    }

    if (create_runtime() == false)
    {
        return false;
    }

    request_handler->unk24 = (u32)menu_manager;
    request_handler->buffer_slots = buffers;
    return true;
}

/**
 * @brief Create the buffer slots and add them to the update list.
 * @return True when they were created.
 */
u8 FieldClass153E00::create_buffer_slots()
{
    buffers = new (0) FieldBufferSlots;

    if (!buffers)
    {
        return false;
    }

    g_update_list->append_node(buffers, -1);
    return true;
}

/**
 * @brief Create the menu runtime shared through D_001B643C.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_runtime()
{
    if (!request_handler)
    {
        return false;
    }

    D_001B643C = new (0) FieldMenuRuntime(menu_manager);

    if (!D_001B643C)
    {
        return false;
    }

    D_001B643C->owner = this;
    D_001B643C->request = request_handler;
    D_001B643C->buffers = buffers;
    return true;
}

/**
 * @brief Create the menu manager for the requested menu and add it to the update list.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_menu_manager()
{
    if (!request_handler)
    {
        return false;
    }

    menu_manager = new (0) FieldMenuManager;

    if (!menu_manager)
    {
        return false;
    }

    func_002D1440(menu_manager, static_cast<u8>(menu), static_cast<u16>(menu_argument));
    menu_manager->skip_transition = 1;
    menu_manager->owner = this;
    menu_manager->request = request_handler;
    g_update_list->append_node(menu_manager, -1);
    return true;
}

/**
 * @brief Create the resource request handler and add it to the update list.
 * @return True when it was created.
 */
u8 FieldClass153E00::create_request_handler()
{
    request_handler = new (0) FieldResourceRequestHandler;

    if (!request_handler)
    {
        return false;
    }

    g_update_list->append_node(request_handler, -1);
    return true;
}

/** @brief Destroy the menu owner. */
FieldClass153E00::~FieldClass153E00()
{
}

/**
 * @brief Prepare a menu owner.
 * @param owner Owner to prepare.
 * @param mode Owner mode.
 * @param flags Owner flags.
 */
extern "C" void func_002633C0(FieldClass153E00* owner, s32 mode, u32 flags)
{
    owner->unka7 = 1;
    func_408090();
    owner->unk58 = 0;
    owner->unk58 = reinterpret_cast<u32>(resident_exchange_allocation_heap(0));
    owner->request_handler = 0;
    owner->menu_manager = 0;
    owner->menu = mode;
    owner->menu_argument = flags;
    owner->unk24 = 0;
    owner->unk28 = 0;
    owner->unk2c = 1;
    owner->unk2e = 0;
    owner->unk30 = -1;
    owner->menu_resource_key = -1;
    owner->unk38 = 0;
    owner->unk3c = 0;
    owner->unk40 = 0;
    owner->unk44 = 0;
    owner->unk48 = 0;
    owner->unk4c = 0;
    owner->unk50 = 0;
    owner->unk54 = 0;
    owner->unk64 = 0;
    owner->unk68 = 0;
    owner->unk5c = 0;
    owner->unk60 = g_field_context_ref->context->unkdf_0 != 0;
    ResidentContext* context = g_field_context_ref->context;
    context->unkdf_0 = 1;
    D_001B65A0 = context->unkdf_0 != 0;
    owner->unk6d = 0;
    owner->unk6c = 0;
    owner->unk6e = 0;
    owner->unk7c = 0;
    owner->unk80 = 0;
    owner->unk84 = 0;
    owner->unk74 = 0;
    owner->unk78 = -1;
    owner->unka6 = 0;
    owner->unka4 = 0;
    owner->unka0 = 0;
    owner->unk9a = 0;
    owner->unk9b = 0;
    owner->unk9c = 0;
    owner->unk9d = 0;
    owner->unk9e = 0;
    owner->unk88 = 0;
    owner->unk8c = 0;
    owner->unk90 = 0;
    owner->unk92 = 0;
    owner->unk94 = 0;
    owner->unka8 = 0.0f;

    if (resident_get_system()->progressive)
    {
        owner->unka8 = 2.0f;
    }

    owner->create_display_owner();
}

/**
 * @brief Look up the resident entry table, note whether this is mode 1, then prepare the owner.
 * @param mode Owner mode.
 * @param flags Owner flags.
 */
FieldClass153E00::FieldClass153E00(s32 mode, u32 flags)
{
    resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (mode == 1)
    {
        unk2d = 1;
    }
    else
    {
        unk2d = 0;
    }

    func_002633C0(this, mode, flags);
}

/**
 * @brief Report the camera kind.
 * @return Always 2.
 */
s32 FieldClass153D50::get_camera_kind()
{
    return 2;
}

/**
 * @brief Turn the camera and its target orientation.
 * @param value New orientation.
 */
void FieldClass153D50::copy_orientation(const LibVector4* value)
{
    target_orientation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Turn the camera and its target orientation.
 * @param value New orientation.
 */
void FieldClass153D50::set_orientation(const LibVector4* value)
{
    target_orientation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Move the camera and its target position.
 * @param value New position.
 */
void FieldClass153D50::copy_translation(const LibVector4* value)
{
    target_translation.set(*reinterpret_cast<const FieldVec4B*>(value));
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Report the fixed type value for this receiver.
 * @param object Receiver to inspect.
 * @return Always 3.
 */
s32 func_00263680(FieldObject153E00* object)
{
    return 3;
}

