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
