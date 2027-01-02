# Harmless Mistakes

These are mistakes in the code that you probably won't ever notice.

- The footprint code tries to skip anything that isn't a character, but the check
  never works. It doesn't matter, because only things with footprints turned on
  leave any.
- In the memory card menu, the game sets the color of the first choice twice and
  never sets the second one.
- The item menu clears the same value twice when it opens. One of them was
  probably meant for the value next to it.
- There's a function that clears one of a character's battle skill slots. It's
  supposed to ignore slots that don't exist, but it lets some of them through.
- When the color of a map fades to another one, one of the four numbers in the
  color starts from the wrong place.
- In battle, files waiting to be loaded are numbered in order. The code that
  starts the numbers over can lose track of that order.
- Characters were supposed to slide to a stop. The code for it is there, but
  nothing ever gives it a starting speed, so they just stop.
- That same code divides by zero. The PS2 turns the result into 0, but a PC
  port could get a NaN from it.
- Both standing animations have a way to go straight into talking, but it's
  listed under a number the game never asks for. Talking starts a different way,
  so it still works.
- Some characters have their own standing animation. The game only checks for it
  while their animations load, so if a scene changes their animations after that,
  they can freeze in place. I got this to happen in PCSX2 by forcing it, but
  nothing in the US version does it. The closest is Sophia when you first meet
  Peppita. Her animations change while they're still loading, so she's fine.
- When one animation blends into the next, the game sets aside memory for every
  step of the new one, but only ever uses the first. It's usually about 1 KB, and
  up to 38 KB for the biggest animations. It's freed when the blend ends.
- There's a limit on how many moving parts can blend at once, and the game never
  checks if it ran out. It'd probably crash. I don't think it can happen, though.
  If every character in the busiest map did their biggest blend at once, it'd use
  756 of 2801, and the battles I tried in PCSX2 never used more than 51 of 645.
- When a script starts one of a map's animations, it also passes a second number.
  The game saves it, but never uses it. My guess is that it was going to be the
  speed. Every script passes 1, so nothing is missing.
- Some characters have more than one set of eye pictures. When a scene holds
  their eyelids in place, the game always uses the first set. I don't think any
  scene does this to those characters.
- When a scene opens a character's eyes, the game always starts from fully shut.
  If they're already open, they'd snap shut first. Almost every scene closes them
  before opening them anyway.
