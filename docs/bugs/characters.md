# Character Bugs

These are bugs in how characters look and move.

## Hair That Covers the Screen

I was recording a video of a battle in PCSX2 (a PS2 emulator) when huge blue
shapes started flashing over the whole screen. They only lasted for a frame or
two. I thought something was wrong with the camera, but it turned out to be
Fayt's hair lol!

I also thought it was my fault, because I was testing a mod at the time. It
isn't. The same thing happens with the original disc.

### Details

Hair in this game moves with physics. Each strand is a chain of points, and
things like gravity and wind push those points around. Some attacks create their
own wind, so that hair moves when they go off.

Every wind has a position, and the hair gets pushed away from it. The bug is
that a new wind can start pushing before the game has set its position. Until
then, the position is whatever was left in that part of memory by something else
(this is called uninitialized memory).

Most of the time, the leftover value is harmless. The wind ends up being so far
away that it doesn't do anything. Once in a while, the value is one that breaks
the math, and the hair gets thrown as far as a number can go.

### PS2 Differences

This is the part I find interesting. Most computers set aside some values to mean
"not a number", or NaN. Any math that uses a NaN is ruined, because the result is
usually NaN too.

The PS2 doesn't have NaN. Those same values are just really big numbers. So the
wind is really far away, the push is basically zero, and the hair looks normal.
The bug is still there, but you can't see it.

PCSX2 runs on a PC, which does have NaN. It tries to work around the difference,
but with the default settings this one gets through.

That means the developers probably had no way of seeing this.

### Discovery

I looked around online and couldn't find anyone talking about this...

It's rare and over in a blink. My guess is that other people have seen it and
thought it was just the emulator. In a way, they'd be half right.

If it bothers you, try changing the VU0 clamping mode to "Extra" in PCSX2. That
should stop it.

## Eyes That Don't Quite Center

Scenes can move a character's eyes over a few frames. When they move back to the
center, the game skips the very last step, so they stop a tiny bit short of it.

This happens all the time, but it's only off by about a pixel of the eye
texture. I don't think anyone would notice.

## Swapped Eyes

When a scene moves the eyes right away instead of over time, some models get the
left eye's position on the right eye, and the other way around. The next frame
usually fixes it.

I don't think you can see this one either. The scenes only use tiny movements,
and those models round most of them down to nothing.

## Looking at Where a Head Was

When a character looks at someone, the game first checks if it needs to update
the position of the other person's head. That check is backwards. They might be
looking at where the head was a moment ago.

## Shaking Heads

When a character is looking at something and it ends up almost exactly to their
side, their head shakes back and forth and never stops. The game turns the head
too far each time, then has to turn it back.

I got this to happen in PCSX2 by turning the player myself. It's usually only
about 6 degrees. Some scenes turn heads much faster, and at the fastest speed it
jumped 54 degrees every frame. I haven't seen it happen in a real scene, though.

## Uneven Blinking

Characters blink at random. The blink code exists twice, once for 3D eyelids and
once for eyes that are just pictures. One of them has a flipped sign, so the
waits are a little different. It's only about half a second for most characters.
