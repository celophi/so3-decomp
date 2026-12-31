# Field Characters

This is what I've found about how characters work.
It covers the people in towns, your own character, and the enemies you can see before a battle. 

## Talking

The voice files have lip sync data stored in them. While a line plays, the game
looks up which mouth shape goes with that moment and shows it.

When there's only text, there's nothing to follow. The game picks a random mouth
shape, holds it for a fraction of a second, and picks another one until the text
is done printing.

There are four open mouth shapes. I've been calling them "ah", "ee", "oo", and
"oh". This is just based on mouth shapes I've seen in other software.

Not every character has the same kind of face. Some have a mouth that's part of
the 3D model, so it can move smoothly from one shape to the next. Others have a
small picture of a mouth that gets swapped out, like a flip book. The simplest
ones only have open and closed.

When you talk to someone, they usually turn to face you. The game remembers
which way they were facing and turns them back when you're done.

## Eyes and Head

Characters blink at random. The wait is normally somewhere between one and
fourteen seconds, so a group of people won't all blink together. Scenes can also
hold the eyes open or shut, or move where they're looking.

A character can turn their head to look at another character, an object, or the
camera. They can also look away from something on purpose. If it goes too far
behind them, they give up and look straight ahead again. Sometimes the upper
body turns a little too, so it's not only the neck moving.

The code can also make a character nod or shake their head without an animation.
It moves the point they're looking at up and down, or side to side, and the head
follows it.

## Walking

The game keeps track of when each foot touches the ground, and that's when it
plays the step sound. There are 11 kinds of ground, with different sounds for
walking and running. The volume and pitch change a little every time, so it
doesn't sound like the same step over and over.

Going downhill, a foot could end up inside the ground. The game checks for that
and bends the leg to pull the foot back up. The main character also has separate
animations for walking and running uphill.

## Moving Around Town

Townspeople pick a random spot near close to where they belong, walk to it, wait up
to six seconds, and pick another one.

You can push some characters out of the way. There is a flag that controls that,
but anyone who's following someone can be pushed too. It's just so you can't get 
trapped in a doorway or something.

Followers don't walk right behind their leader. Each one has its own spot to
stand in, and stops once it's close enough. If there's a wall in the way, they
try turning a little to one side, then the other, then a little more, until
they find a way through.

## Enemies

Each enemy can be set with a flag to chase you, run away from you, or do neither.

The ones that chase you have a reset position. They use a form of proximity to determine whether they come up to you, and after straying away from the reset position far enough they give up and return to the starting position and whatever they were doing previously.

They also don't watch you all the time. They check where you are every so often,
and run to that spot until the next check. The type of enemy determines the frequency.

The ones that run away have a list of places to run to. They pick one of the
closest two that isn't in your direction. If there isn't one, they run straight
away from you.

After you escape from a battle, enemies ignore you for about three seconds.
There are also three items that do the same thing for 30 seconds, one minute, or
two minutes. I haven't matched them to their names yet.

## Appearing and Disappearing

The PS2 doesn't have much memory, so some characters are only loaded while the
camera is near them. That's why you can see people fade in as you walk through a
town. When you get far enough away, they fade out and the game frees the memory.

## Interesting Discoveries

### Wagons

Animals that pull a wagon are actually pulling it, but this isn't like full on physics.
The wagon isn't part of the animation. The code drags it along behind the animal, 
keeps it the same distance away, and drops it until the wheels are on the ground. 
One character can pull up to four. This is surprising for me, I wouldn't have expected it to work this way.
There is also some simple gravity.

### Swapped Eyes

Note that there's a small mistake in the code that moves the eyes. 
For some characters, when both eyes are told to jump somewhere right away, 
the left eye gets the right eye's position and the other way around. 
It gets corrected one frame later, so I doubt anyone has ever noticed!
There's a fun fact for the day.

## Unknowns

- Which characters use which kind of face.
- Which enemies chase you and which ones run away. That's in the scripts for
  each area, and I haven't gone through them.
- What the 11 kinds of ground are.

## Technical Details

The characters are C++ classes, and each one adds something to the one before
it:

| Class | What it adds |
| --- | --- |
| `FieldActor` | A position, falling, collision, and a list of commands to run |
| `FieldAnimatedActor` | Animations |
| `FieldCharacterActor` | Feet, a face, looking at things, wandering, and wagons |
| `FieldPlayerActor` | The controller, and pushing people |
| `FieldEnemyActor` | Chasing, running away, and starting battles |

The player and enemies are both built on `FieldCharacterActor`.

Time is counted in ticks, and there are 60 in a second. These are some of the
numbers I used above:

| Intervals | Value |
| --- | --- |
| Wait between blinks | 45 to about 860 ticks |
| Mouth shape without a voice | 3 to 9 ticks |
| Wait while wandering | 0 to 359 ticks |
| Enemies ignore you after an escape | 200 ticks |
| Enemies ignore you after an item | 1,800, 3,600, or 7,200 ticks |
| Fading in or out | 15 ticks |
| Turn to get around a wall | 10 degrees at a time |

The lip sync data is in the sound files. A `LIPT` chunk says which `VSC` chunk
goes with each voice, and the `VSC` chunk has the mouth shapes and the frames
they start on.

These are the files to look at:

| File | Contents |
| --- | --- |
| [actor_base.cpp](../src/overlays/1067-00/actor_base.cpp) | Position, falling, and collision |
| [animated_actor.cpp](../src/overlays/1067-00/animated_actor.cpp) | Animations |
| [character_actor.cpp](../src/overlays/1067-00/character_actor.cpp) | Wandering, following, step sounds, loading, and wagons |
| [actor_look_at.cpp](../src/overlays/1067-00/actor_look_at.cpp) | Head and eyes |
| [actor_face.cpp](../src/overlays/1067-00/actor_face.cpp) | Mouths |
| [foot_placement.cpp](../src/overlays/1067-00/foot_placement.cpp) | Feet |
| [player_actor.cpp](../src/overlays/1067-00/player_actor.cpp) | Your character |
| [enemy_actor.cpp](../src/overlays/1067-00/enemy_actor.cpp) | Enemies |
| [script_windows.cpp](../src/overlays/1067-00/script_windows.cpp) | Text windows, and moving the mouth |
| [sound_stream.cpp](../src/main/sound_stream.cpp) | Finding the lip sync data |
