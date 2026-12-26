#include "overlays/3253-00/skills/adray.h"

/** @brief Update the actor. It has no attacks or battle skills yet. */
void BattleAdrayActor::update()
{
    if (is_ready != 0)
    {
        BattlePlayerActor::update();
    }
}
