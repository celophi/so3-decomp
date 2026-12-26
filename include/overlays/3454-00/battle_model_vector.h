#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODEL_VECTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODEL_VECTOR_H

#include "types.h"
#include "overlays/3454-00/battle_vectors.h"

/** Vector of a particle model. Its functions are defined in battle_model_inlines.h. */
class BattleModelVector : public FieldVec4A
{
public:
    BattleModelVector() throw();

    void clear() throw();

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return This vector.
     */
    BattleModelVector& operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }
};

#endif
