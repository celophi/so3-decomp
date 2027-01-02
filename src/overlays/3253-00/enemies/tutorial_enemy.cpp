#include "overlays/3253-00/enemies/tutorial_enemy.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"

/** @brief Do what the tutorial waits for: walk to the first character and use attack 0 or attack 6. */
void BattleTutorialEnemyActor::choose_behavior()
{
    BattleApp* app = g_battle->app;
    BattleTutorial* tutorial = (BattleTutorial*)*(s32*)&app->tutorial;
    BattleCharacterManager* characters = (BattleCharacterManager*)*(s32*)&app->characters;

    if (characters != 0)
    {
        s32 player = *(s32*)characters->actors;

        if (player != 0)
        {
            if (tutorial->awaited_action == 6)
            {
                clear_vector((LibVector4*)&destination);
                this->target = (BattleActor*)player;
                path_time_limit = 10.0f;
                set_action(0);
                start_path_to_destination();
                battle_actor_set_state((Battle2A0720Object4*)this, 1);
                next_state = 5;
                tutorial->awaited_action = 0;
            }

            if (tutorial->awaited_action == 8)
            {
                clear_vector((LibVector4*)&destination);
                this->target = (BattleActor*)player;
                path_time_limit = 10.0f;
                set_action(6);
                start_path_to_destination();
                battle_actor_set_state((Battle2A0720Object4*)this, 1);
                next_state = 5;
                tutorial->awaited_action = 0;
            }
        }
    }
}

/** @brief Update the enemy. */
void BattleTutorialEnemyActor::update()
{
    update_enemy_actor((Battle27F800Object4*)this);
}
