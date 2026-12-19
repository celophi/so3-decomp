#ifndef SO3_OVERLAYS_1067_00_RIGID_BODY_H
#define SO3_OVERLAYS_1067_00_RIGID_BODY_H

#include "types.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/actor_base.h"

class FieldActionPrompt;
class FieldMapShapeChannel;
class FieldRigidBody;
struct FieldShapeData10;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;

/** Partial FieldObject holding its hidden flag, as FieldRigidBody's set_visible sees it. */
typedef struct FieldRigidBodyHiddenView
{
    /**
     * @brief The rigid body's set_visible: only store the hidden flag, leaving the scene alone.
     * @param enable Nonzero to show.
     * @param update Nonzero to store !enable in the hidden flag.
     */
    void store_hidden_flag(u32 enable, u32 update);

    u8 unk00[0x8C];
    u8 low : 5;
    u8 is_hidden : 1;
    u8 high : 2;
} FieldRigidBodyHiddenView;

/** Partial receiver with rows of six signed bytes at offset 0x66. */
typedef struct FieldRows66
{
    /**
     * @brief Report whether a row holds at least two values of a reference triple before its first 0xFF.
     * @param set Reference triple index.
     * @param row Row index.
     * @return One when at least two matches are found, otherwise zero.
     */
    s32 row_has_triple(s32 set, s32 row);

    /**
     * @brief Report whether two rows together hold at least four values of a reference pair before their first 0xFF.
     * @param rows Index of the pair of rows to search.
     * @param pair Index of the reference pair.
     * @return True when at least four matches are found.
     */
    bool rows_have_pair(s32 rows, s32 pair);

    u8 unk00[0x66];
    s8 rows[4][6];
} FieldRows66;

/** Partial receiver with eight box corner flags at offset 0x8A, followed by the six face flags. */
typedef struct FieldBoxFlags8A
{
    /**
     * @brief Set each corner flag whose three adjoining face flags are all set; clear flags are left as they are.
     */
    void set_corner_flags();

    u8 unk00[0x8A];
    u8 corners[8];
    u8 faces[6];
} FieldBoxFlags8A;

/** Partial FieldObject holding its position, as FieldRigidBody's set_position sees it. */
typedef struct FieldRigidBodyPositionView
{
    /**
     * @brief The rigid body's set_position: copy the new position when one is given, without snapping to the ground.
     * @param value New position, or null.
     */
    void set_position_unsnapped(const unsigned __int128* value);

    u8 unk00[0x20];
    unsigned __int128 position;
} FieldRigidBodyPositionView;

struct LibVector4;

/** Partial rigid body: linear velocity at 0x300, angular velocity at 0x320 and centre of rotation at 0x460. */
typedef struct FieldRigidBodyVelocity
{
    /**
     * @brief Compute the velocity of a point on the body, with w set to one.
     * @param point Aligned point.
     * @param velocity Aligned vector receiving the velocity.
     */
    void point_velocity(const LibVector4* point, LibVector4* velocity) const;

    u8 unk00[0x300];
    LibVector4 linear_velocity;
    u8 unk310[0x10];
    LibVector4 angular_velocity;
    u8 unk330[0x130];
    LibVector4 centre;
} FieldRigidBodyVelocity;

/** The current FieldActionPrompt, or null. */
extern FieldActionPrompt* D_001B6428;

/**
 * @brief Find a specialized node passing the shape test and its vertical offset.
 * @param object Shape list and resource owner.
 * @param other Other descriptor to test.
 * @param data Resource supplying the other descriptor's records.
 * @param height Receives the transformed record's vertical offset.
 * @return Matching specialized node, or null.
 */
struct FieldShapeNode* find_node_with_offset(struct FieldMapShapeChannel* object,
    struct FieldShapeOwner18* other, struct FieldShapeData10* data, float* height);

extern struct FieldShapeRecord20* D_001B6570;

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void on_impact(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void on_splash(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void on_water_entry(void* object);

/** The three faces that meet at each box corner. */
extern const s8 g_box_corner_faces[][3];

/** The two faces that meet at each box edge. */
extern const s8 g_box_edge_faces[][2];

/**
 * @brief Intersect a line with a plane.
 * @param plane 16-byte aligned plane: normal in x, y and z, distance in w.
 * @param origin 16-byte aligned point on the line.
 * @param direction 16-byte aligned line direction.
 * @param output 16-byte aligned destination; receives the intersection with w = 1.
 */
void intersect_line_plane(const void* plane, const void* origin, const void* direction, void* output);

/**
 * @brief Project a triangle onto an axis.
 * @param object Unused.
 * @param axis Axis to project onto.
 * @param vertices The triangle's three vertices.
 * @param min Receives the smallest projection.
 * @param max Receives the largest projection.
 */
void project_triangle(void* object, const FieldVec4A* axis, const FieldVec4A* const* vertices, float* min, float* max);

/**
 * @brief Compute the plane through a triangle; FieldBoundingBox uses it for each face of its box.
 * @param triangle Three 16-byte aligned points.
 * @param plane 16-byte aligned destination: unit normal in x, y and z, distance in w.
 */
void triangle_plane(const FieldVec4A* triangle, FieldVec4A* plane);

/** Nonzero while hits on the current object are ignored. */
extern u8 D_001B6440;

/** One 0x20-byte record of a FieldNameGroup24BE00. */
struct FieldShapeTreeRecord
{
    u8 unk00[8];
    u8 shape_mask_0;
    u8 shape_mask_1;
    u8 unk0a[2];
    s16 name_index;
    u8 unk0E[0x12];
};

/** 16-byte aligned 4x4 float matrix stored as four rows; column 3 of the first three rows holds the translation. */
struct FieldMatrix44
{
    float m[4][4];
} __attribute__((aligned(16)));

/** Partial source record for FieldBoundingShape: three floats followed by a vector at offset 0x10. */
struct FieldShapeExtentRecord
{
    float extent_x;
    float extent_y;
    float extent_z;
    u8 unk0c[4];
    FieldVec4A center;
};

enum
{
    FIELD_CONTACT_COUNT = 8,
    FIELD_MOTION_SAMPLE_COUNT = 16
};

/** Contact kinds, also collected with the water and nudge bits in a body's contact flags. */
enum
{
    FIELD_CONTACT_FIELD = 0x1,
    FIELD_CONTACT_GROUND = 0x2,
    FIELD_CONTACT_BODY = 0x4,
    FIELD_CONTACT_WATER = 0x10,
    FIELD_CONTACT_NUDGE = 0x20
};

/** 0x30-byte contact record in a body's contact table. */
struct FieldContact
{
    /** @brief Start inactive, with the second vector at (0, 0, 0, 1) and the fields after it clear. */
    FieldContact()
    {
        active = 0;
        correction = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        other_body = 0;
        kind = 0;
    }

    FieldVec4A position;
    FieldVec4B correction;
    u32 other_body;
    u8 kind;
    u8 active : 1;
    u8 unk25_1_7 : 7;
    u8 unk26[0xA];
};

/** Contact table of a body: the averaged contact correction and state, the motion samples, and the contact records. */
struct FieldContactTable
{
    FieldVec4A average_correction;
    u8 motion_samples[0xC0];
    FieldContact records[FIELD_CONTACT_COUNT];
};

class FieldBoundingSphere;
class FieldBoundingShape;
class FieldBoundingBox;
class LibClass174C20;

/**
 * FieldActor moved as a rigid body: momentum, an inertia tensor, box and sphere collision shapes and a contact table.
 * Vtable D_153330 in main data.
 */
class FieldRigidBody : public FieldActor
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor, mark it as a rigid body and stop its motion. */
    FieldRigidBody();

    /** @brief Destroy the object. */
    virtual ~FieldRigidBody();

    /** @brief Update the node list, then apply gravity and update the children while the body is active. */
    virtual void update();

    /**
     * @brief Run the base handler, free the contact table, drop the transform and shapes, and mark the body unloaded.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Create the contact table if needed, clear it, and reset the base state.
     * @return Zero when the table cannot be created, otherwise one.
     */
    virtual s32 reload();

    /**
     * @brief Advance the body by one frame: damp the momenta, move the centre, then turn the rotation by a Runge-Kutta
     *        step of the angular velocity.
     */
    virtual void step_motion();

    /**
     * @brief Collide an awake body with the map shapes, then average its active contacts' corrections into the
     *        contact table and float it on any water.
     */
    virtual void resolve_collisions();

    /**
     * @brief While the body has a time step and is active, select the default shape layers; unless the body is
     * frozen, step the body and mark it stepped.
     */
    virtual void step_physics();

    /** @brief Clear the momenta, velocities and impulses, put the body to sleep and clear its contacts. */
    virtual void stop_motion();

    /**
     * @brief Set up the body from its transform owner and shapes: create the shapes, find the centre of mass, and
     *        build the inertia tensor, its inverse and the inverse in the current rotation.
     * @param transform_owner Transform owner.
     * @param root Root shape owner.
     * @param shape_data Shape data.
     * @param body_friction Friction other bodies meet against this one.
     */
    virtual void bind_source(void* transform_owner, void* root, void* shape_data, float body_friction);

    /**
     * @brief Hook run after a contact is resolved; the default does nothing.
     * @param position Point on the other surface.
     * @param vector Impulse applied to the body.
     */
    virtual void on_impact(const FieldVec4A* position, const FieldVec4A* vector);

    /**
     * @brief Hook run for a part of the body rising through the water surface; the default does nothing.
     * @param position Point on the water surface.
     * @param vector The part's movement over this frame.
     * @param id Sound key: the object ID with bit 31 set, and the box corner in bits 16-23.
     */
    virtual void on_splash(const FieldVec4A* position, const FieldVec4A* vector, u32 id);

    /**
     * @brief Hook run for each submerged corner or sphere edge while the body has only just entered the water; the
     *        default does nothing.
     * @param position Submerged point.
     * @param level Height of the water surface.
     */
    virtual void on_water_entry(const FieldVec4A* position, float level);

    /** @brief Wake every sleeping body whose shapes touch this body's enlarged bounding sphere. */
    virtual void wake_nearby_bodies();

    /**
     * @brief Restore the initial position and rotation, stop the body, rebuild the world inverse inertia and mark every
     *        shape for transforming again.
     * @param flag Unused here; field_reset_object_states passes 1.
     */
    virtual void reset_to_initial_pose(s32 flag);

    /**
     * @brief Set or clear the asleep flag; callers pass zero to wake the body.
     * @param value New flag value.
     */
    virtual void set_asleep(u8 value);

    /**
     * @brief Transform each of the body's shapes by its matrix and work out the box around all of them: the corners of
     *        each box shape, or the box around each sphere shape.
     * @param min Receives the minimum corner.
     * @param max Receives the maximum corner.
     */
    void compute_bounds(FieldVec4A* min, FieldVec4A* max);

    /**
     * @brief Find a free contact record, unless an active one is within 2.5 of the point.
     * @param point Point to test, or null to skip the distance check.
     * @return First inactive record, or null when a contact is too close or none is free.
     */
    FieldContact* find_free_contact(const FieldVec4A* point);

    /**
     * @brief Record a contact between two spheres of a body.
     * @param contact Free contact record.
     * @param point Point on the first sphere's surface facing the second.
     * @param normal Unit direction from the second sphere's centre to the first's.
     * @param offset From the first point to the far side of the second sphere.
     * @return Nonzero when the contact was recorded.
     */
    s32 record_sphere_contact(FieldContact* contact, const FieldVec4A* point, const FieldVec4A* normal, const FieldVec4A* offset);

    /**
     * @brief Apply a force to the body at an offset from its centre, against a surface normal.
     * @param force Force to apply.
     * @param offset Offset from the body's centre.
     * @param normal Surface normal.
     * @param friction_factor Friction against the surface, scaling the momentum change kept along it.
     */
    void apply_force(const FieldVec4B* force, const FieldVec4B* offset, const FieldVec4B* normal, float friction_factor);

    /**
     * @brief Move the body's contact vectors by a delta unless it is held, and pass the move on to the bodies it touches.
     * @param delta Movement to add.
     * @param exclude Body that started the move; it is not visited again.
     */
    void move_contacts(const FieldVec4B* delta, void* exclude);

    /**
     * @brief Resolve a contact between a body and a target: push both apart along the normal, then record the contact
     * on whichever of them is free to move.
     * @param contact Free contact slot.
     * @param other Body the contact is against, or null for the field.
     * @param point Contact point.
     * @param normal Contact normal.
     * @param offset Offset to the other surface.
     * @return Always one.
     */
    s32 resolve_contact(FieldContact* contact, FieldRigidBody* other, const FieldVec4A* point, const FieldVec4A* normal, const FieldVec4A* offset);

    /**
     * @brief Push each dome point of a sphere shape that sank below the ground back out along the ground's normal.
     * @param shape Shape to handle.
     */
    void push_sphere_out_of_ground(FieldBoundingShape* shape);

    /**
     * @brief Push each corner of a kind-0 shape that sank below the ground back out along the ground's normal.
     * @param shape Shape to handle.
     */
    void push_box_out_of_ground(FieldBoundingShape* shape);

    /**
     * @brief Transform every attached shape by the body's matrix, then run its kind's handler.
     */
    void transform_shapes();

    /**
     * @brief Record a contact between two spheres of a body along the line through their centres.
     * @param first First sphere.
     * @param second Second sphere.
     * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
     */
    s32 record_sphere_pair_contact(FieldBoundingSphere* first, FieldBoundingSphere* second, void* unused3, void* unused4);

    /**
     * @brief Record a contact between a box and a sphere of a body.
     * @param shape Box shape.
     * @param sphere Sphere shape.
     * @param owner Shape record whose transform places the box.
     * @param unused4 Not used.
     * @return One when a contact was recorded, otherwise zero.
     */
    s32 record_box_sphere_contact(FieldBoundingShape* shape, FieldBoundingSphere* sphere, FieldShapeOwner18* owner, void* unused4);

    /**
     * @brief Record a contact against a target between two spheres of a body along the line through their centres.
     * @param first First sphere.
     * @param second Second sphere.
     * @param unused3 Not used.
     * @param unused4 Not used.
     * @param target Target passed on with the contact.
     * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
     */
    u8 record_target_sphere_contact(FieldBoundingSphere* first, FieldBoundingSphere* second, void* unused3, void* unused4, FieldRigidBody* target);

    /**
     * @brief Record contacts against a target between a sphere and a box of a body, at points on the sphere.
     * @param sphere Sphere shape.
     * @param box Box shape.
     * @param unused3 Not used.
     * @param owner Shape record whose transform places the box.
     * @param target Target passed on with the contacts; its velocity is taken off the body's.
     * @return Nonzero when a contact was recorded.
     */
    u8 record_target_sphere_box_contacts(FieldBoundingSphere* sphere, FieldBoundingBox* box, void* unused3, FieldShapeOwner18* owner, FieldRigidBody* target);

    /**
     * @brief Record contacts against a target between a box and a sphere of a body.
     * @param box Box shape.
     * @param sphere Sphere shape.
     * @param owner Shape record whose transform places the box.
     * @param unused4 Not used.
     * @param target Target passed on with the contacts; its velocity is taken off the body's.
     * @return Nonzero when a contact was recorded.
     */
    u8 record_target_box_sphere_contacts(FieldBoundingBox* box, FieldBoundingSphere* sphere, FieldShapeOwner18* owner, void* unused4, FieldRigidBody* target);

    /**
     * @brief Collide two boxes of a body: faces, then corners of each box in the other, then edges.
     * @param first First box.
     * @param second Second box.
     * @param first_owner Shape record that owns the first box.
     * @param second_owner Shape record that owns the second box.
     * @param target Body the second box belongs to, or null for the field.
     * @return Nonzero when a contact was recorded.
     */
    u8 collide_boxes(FieldBoundingBox* first, FieldBoundingBox* second, FieldShapeOwner18* first_owner, FieldShapeOwner18* second_owner,
                     FieldRigidBody* target);

    /**
     * @brief Collide a body's shapes with a shape tree, building a sphere for each touching record of the tree.
     *
     * The bounding spheres are checked first, with the tree shape's transform in vf1-vf4 and the body shape's in vf5-vf8.
     * The caller's vf1-vf9 always come back.
     * @param first Shape tree to test against.
     * @param second The body's own shape record.
     * @return One when a contact was recorded, otherwise zero.
     */
    s32 collide_with_shape_tree(FieldShapeOwner18* first, FieldShapeOwner18* second);

    /**
     * @brief Collide the body with the current object's shape resource; on a hit, knock the object back and start a
     * FieldReturnTransition effect at the hit.
     */
    void collide_with_player();

    /**
     * @brief Collide the body with the shapes of the other active bodies in the field's object list.
     *
     * An ungrouped body meets every other body; a grouped body meets the awake grouped ones first, then the ungrouped ones.
     */
    void collide_with_bodies();

    /**
     * @brief Sum the body's shape volumes lying above a level, each scaled by the fraction of its height above it.
     * @param level Height to measure from.
     * @return The summed volume.
     */
    float submerged_volume(float level);

    /**
     * @brief Push the body with a surface grid: the cell value at its position, scaled by half the sampled height over
     * the time step, applied at the position's offset from the body.
     * @param position Position to sample.
     * @param grid Surface grid.
     */
    void push_with_surface_grid(const FieldVec4A* position, LibClass174C20* grid);

    /**
     * @brief Float the body on the water under it: push each submerged shape up by the displaced volume, splash and
     * drag at the corners and sphere edges, and count the time spent in the water.
     */
    void float_on_water();

    /**
     * @brief Collide the body against the current object's map shapes: the shape resource first, then every listed shape
     * node, with the body's shape flags forced on for the pass.
     */
    void collide_with_map_shapes();

    /**
     * @brief Average the active contacts into the body's position, clear them, record this step's motion and put the
     *        body to sleep once the recorded motion has stayed small and nonzero for every kept step.
     */
    void apply_contacts();

    /**
     * @brief Create the box and sphere shapes of an owner's records, then of its children, adding each shape's mass to
     *        the running total and moving the body's centre of mass towards it.
     * @param owner Shape owner whose records and children are added.
     * @param total_mass Running mass total, updated in place.
     */
    void create_shapes(FieldShapeOwner18* owner, float* total_mass);

    FieldVec4A linear_momentum;
    FieldVec4A linear_velocity;
    FieldVec4A angular_momentum;
    FieldVec4A angular_velocity;
    FieldVec4A impulse;
    FieldVec4A angular_impulse;
    u8 inverse_inertia[0x40];
    u8 world_inverse_inertia[0x40];
    FieldUpdateList shapes;
    void* shape_root;
    u8 unk44c[0x18];
    float centre_height;
    u8 unk468[0x18];
    FieldVec4A initial_position;
    FieldVec4A initial_rotation;
    u8 transform_matrix[4];
    float time_step;
    float friction;
    float mass;
    float water_time;
    u8 contact_flags;
    u8 asleep : 1;
    u8 neighbours_woken : 1;
    u8 wakes_neighbours : 1;
    u8 collided : 1;
    u8 in_water : 1;
    u8 grouped : 1;
    u8 held : 1;
    u8 moving_contacts : 1;
    u8 ignore_player : 1;
    u8 shapes_frozen : 1;
    u8 ignore_map_shapes : 1;
    u8 ignore_bodies : 1;
    u8 unk4b6_4_7 : 4;
    u8 unk4b7;
    FieldContactTable* contacts;
};

/**
 * @brief Copy a vector into place through a pointer to it.
 * @param destination Vector receiving the copy.
 * @param value Vector to copy.
 */
static inline void field_copy_vector(FieldVec4B* destination, const FieldVec4B& value)
{
    const FieldVec4B* source = &value;
    destination->set(*source);
}

/**
 * @brief Build the rotation matrix of a quaternion.
 * @param matrix Receives the matrix.
 * @param quaternion 16-byte aligned quaternion.
 */
static inline void quaternion_matrix(LibMatrix44Value* matrix, const void* quaternion)
{
    vu0_start_microprogram_720_vf5(quaternion);
    matrix_row_vector(*matrix, 3).x = 0.0f;
    matrix_row_vector(*matrix, 3).y = 0.0f;
    matrix_row_vector(*matrix, 3).z = 0.0f;
    matrix_row_vector(*matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(matrix);
}

/**
 * @brief Dot product of two vectors' first three components.
 * @param left First vector.
 * @param right Second vector.
 * @return The dot product.
 */
static inline float dot3(const void* left, const void* right)
{
    FieldVec4A result;
    vu0_dot_xyz(&result, left, right);
    return result.x;
}

/**
 * @brief Test whether a field list walk is back at its head.
 * @param list List head.
 * @param node Current node.
 * @return True at the head.
 */
static inline bool object_list_end(const FieldListLinks* list, const FieldListLinks* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

#endif
