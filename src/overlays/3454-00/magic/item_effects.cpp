#include "overlays/3454-00/magic/item_effects.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

struct BattleIndexedDataBlock;

struct CachedDescriptorF2520;
struct Battle3779E0Object
{
    s32 unk00;
};

/**
 * @brief Make the index of the file with the item effects.
 * @param self Item effect player.
 * @param file File to index.
 */
void set_item_effect_data(Battle3779E0Object* self, void* file)
{
    void* index = operator new(8, 0);

    if (index != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)index, (BattleIndexedDataBlock*)file);
    }

    self->unk00 = (s32)index;
}
