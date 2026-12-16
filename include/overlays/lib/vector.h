#ifndef SO3_OVERLAYS_LIB_VECTOR_H
#define SO3_OVERLAYS_LIB_VECTOR_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"

#ifdef __cplusplus
struct LibVector4;
#else
typedef struct LibVector4 LibVector4;
#endif

#ifdef __cplusplus
/**
 * 16-byte aligned four-float vector. Assignment copies all 16 bytes with one
 * 128-bit load and store.
 */
class FieldVec4A
{
public:
    FieldVec4A()
    {
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldVec4A(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Set the four components.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     * @param pw Fourth component.
     */
    FieldVec4A(float px, float py, float pz, float pw)
    {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }

    /**
     * @brief Set all four components to one value.
     * @param value Value for each component.
     */
    FieldVec4A(float value)
    {
        x = value;
        y = value;
        z = value;
        w = value;
    }

    /**
     * @brief Set the first three components, leaving the fourth unset.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     */
    FieldVec4A(float px, float py, float pz)
    {
        x = px;
        y = py;
        z = pz;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return This vector.
     */
    FieldVec4A& operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

/**
 * Second 16-byte aligned four-float vector type. It has a copy constructor, and
 * its assignments (from FieldVec4A or FieldVec4B) copy all 16 bytes and return
 * a copy, which leaves a 16-byte stack temporary in the caller.
 */
class FieldVec4B
{
public:
    inline FieldVec4B();

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldVec4B(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Set the four components.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     * @param pw Fourth component.
     */
    FieldVec4B(float px, float py, float pz, float pw)
    {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }

    /**
     * @brief Copy all four components from a FieldVec4A.
     * @param other Vector to copy.
     */
    FieldVec4B(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components from a FieldVec4A without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /** @brief Clear all four components. */
    inline void clear();

    /**
     * @brief Copy all four components from a FieldVec4A.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    FieldVec4B operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    FieldVec4B operator=(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Scale all four components.
     * @param scale Factor to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4B operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B add(const FieldVec4A& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B operator+=(const FieldVec4A& other)
    {
        add(other);
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B add(const FieldVec4B& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B operator+=(const FieldVec4B& other)
    {
        add(other);
        return *this;
    }

    /**
     * @brief Subtract the first three components of another vector.
     * @param other Vector to subtract.
     * @return A copy of this vector.
     */
    FieldVec4B subtract(const FieldVec4B& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    /**
     * @brief Subtract the first three components of another vector.
     * @param other Vector to subtract.
     * @return A copy of this vector.
     */
    FieldVec4B operator-=(const FieldVec4B& other)
    {
        subtract(other);
        return *this;
    }

    /**
     * @brief Multiply the first three components by another vector's.
     * @param other Vector to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4B multiply(const FieldVec4B& other)
    {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }

    /**
     * @brief Multiply the first three components by another vector's.
     * @param other Vector to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4B operator*=(const FieldVec4B& other)
    {
        multiply(other);
        return *this;
    }

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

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

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B operator-(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

/**
 * @brief Scale all four components of a vector.
 * @param left Vector to scale.
 * @param right Scale.
 * @return The scaled vector.
 */
static inline FieldVec4B operator*(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    result.x *= right;
    result.y *= right;
    result.z *= right;
    result.w *= right;
    return result;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Second vector.
 * @return The sum, with left's fourth component.
 */
static inline FieldVec4B operator+(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
}

/** Four aligned floating-point vector components. */
struct LibVector4
{
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

/**
 * @brief Copy a vector as one 128-bit value.
 *
 * Plain assignment copies four words; the game uses this for most copies.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVector4* destination, const LibVector4* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Zero all four components with one 128-bit store.
 * @param vector Vector to clear.
 */
static inline void clear_vector(LibVector4* vector)
{
    *(unsigned __int128*)vector = 0;
}

/**
 * @brief Set all four components of a vector.
 * @param vector Vector to set.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
static inline void set_vector(LibVector4* vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

/**
 * 16-byte vector that Lib keeps its constructors and identity setter out of line for: LibClass173490's grid arrays
 * and a light's colour, position and direction.
 */
struct LibClass173490Entry
{
    inline LibClass173490Entry();

    /**
     * @brief Set all four components to one value.
     * @param value Value for every component.
     */
    inline LibClass173490Entry(float value);

    /**
     * @brief Set the four components.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     * @param pw Fourth component.
     */
    LibClass173490Entry(float px, float py, float pz, float pw)
    {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }

    /**
     * @brief Copy all 16 bytes.
     * @param other Element to copy.
     * @return This element.
     */
    LibClass173490Entry& operator=(const LibClass173490Entry& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /** @brief Set the vector to (0, 0, 0, 1). */
    inline void set_identity();

    float x;
    float y;
    float z;
    float w;
};

/**
 * @brief Copy a light vector as one 128-bit value, like copy_vector does for LibVector4.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibClass173490Entry* destination, const LibClass173490Entry* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Copy a vector into a light vector as one 128-bit value.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibClass173490Entry* destination, const LibVector4* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Copy a light vector into a vector as one 128-bit value.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVector4* destination, const LibClass173490Entry* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}
#endif

#endif
