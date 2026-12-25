#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_EMOTION_TORRENT_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_EMOTION_TORRENT_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2EF9F0Object;
struct Battle2EFD20Object4;
class Battle2F00B0Object6;
class Battle2F0510Object3;
class BattleAdrayActor;

/** Battle object with vtable D_1618F0 in main data. */
class BattleEmotionTorrentElement : public BattleGeneralAttack
{
public:
    virtual ~BattleEmotionTorrentElement();

    virtual void update();

    Battle2EF9F0Object* followed_effect;
    s32 followed_pool;
    s32 followed_slot;
    s32 followed_serial;
};

/** Battle object with vtable D_161960 in main data. */
class BattleEmotionTorrentEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleEmotionTorrentEffect();

    virtual void update();

    virtual void on_model_created();

    s32 link_node;
    s32 end_sequence;
    u8 unk608[0x8];
};

/**
 * @brief Store the element of Emotion Torrent and give five of its models the values for that element.
 * @param self Effect to work on.
 * @param element Zero to three for an element, four for none.
 * TODO: My guess is that the three values are a color.
 */
void set_emotion_torrent_element(Battle2EFD20Object4* self, s32 element);

/**
 * @brief Fade out both effects of Emotion Torrent and forget them.
 * @param self Actor to work on.
 */
void stop_adray_emotion_torrent_effects(BattleAdrayActor* self);

/**
 * @brief Stop Emotion Torrent early. Effects that have already gone past their first phase keep running.
 * @param self Actor to work on.
 */
void stop_adray_emotion_torrent(BattleAdrayActor* self);

/**
 * @brief Choose an element for Emotion Torrent, create its effect and give the element to the attack. The target's elemental responses set how likely each element is.
 * @param self Actor to work on.
 * TODO: My guess is that a higher response number is a weakness. The numbers 1 and 2 are never chosen.
 */
void create_emotion_torrent_element(Battle2F00B0Object6* self);

void update_adray_emotion_torrent(Battle2F0510Object3* self);

#endif
