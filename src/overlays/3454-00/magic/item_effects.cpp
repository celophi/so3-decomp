#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"

struct BattleIndexedDataBlock;

struct BattleIndexedData;

/**
 * @brief Make the index of the file with the item effects.
 * @param file File to index.
 */
void BattleItemEffectPlayer::set_item_effect_data(void* file)
{
    void* index = operator new(8, 0);

    if (index != 0)
    {
        set_indexed_data((BattleIndexedData*)index, (BattleIndexedDataBlock*)file);
    }

    data = (BattleIndexedData*)index;
}
