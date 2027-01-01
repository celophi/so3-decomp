# Drawing 2D Images

This is what I've found about how 2D images are drawn on the screen during a
battle. It covers things like damage numbers, the HP panels, and the words
"Ready" and "Go!" in versus mode.

## Sprite Sheet

Most of the words and numbers in a battle come from a single sprite sheet, which
is one big image with a bunch of smaller images packed into it. This one has 91
of them. I think it's done this way because loading one image is faster than
loading 91.

There is a table that indicates where each image is on the sheet and how big it
is. Every image has a number, so to draw "Go!" the code looks up image 59.

Words are stored as a whole image, but numbers are not. The game draws those one
digit at a time. There are three different sets of digits. One is for damage,
one is for the hit counter, and a smaller one is for the HP panels.

## Colors

The sheet doesn't have actual colors in it. Each pixel is a number from 0 to 15,
and a palette (a list of colors) determines what that number looks like. There
are 16 palettes loaded at the same time and the code picks which one to use.

Most of the words are just white. The code gives them a color when they're
drawn, so the same word can be reused in any color.

Fading in and out is just changing the opacity a little bit every frame.

## Shadows

The shadows behind "Ready" and "Go!" aren't part of the image. The game actually
draws the same word twice. The first one uses a dark palette that's partly
transparent, and that's the shadow. The second one is the real word, moved six
pixels up and to the left so you can see the shadow behind it.

## Drawing

To draw an image, the code builds a packet (a list of commands) and sends it to
the PS2's graphics chip. The packet has the palette, the color, which part of
the sheet to use, and where the corners go on the screen. The image gets
stretched to fit between the corners, so that's how words can grow or shrink.

There are always two packets. The game fills one while the other is being drawn,
and then they swap. This way it never changes something that's still being used.

Most of this is drawn after the 3D scene and after the blur effect. That's
probably so the blur doesn't make the text hard to read.

## Interesting Discoveries

### Hidden Sprite Sheet

The PS2 only has 4 MB of video memory, so they had to get creative. Most of the
sprite sheet is actually stored inside of the image that's on your screen!

Each pixel on the screen uses 32 bits, but the color only needs 24 of them. That
leaves 8 bits that aren't used for anything, so the sheet is stored in 4 of
those. The character faces in the HP panels are stored in a similar way. I
wouldn't have expected this at all.

### Replacing Images

At the end of a versus battle, the game needs some more words like "Wins" and
"Draw". Instead of using more memory, it loads them on top of where "Ready",
"Go!", "Time!", and "Game!" were on the sheet. The battle is already over, so
those aren't needed anymore.

## Unknowns

- If the menus and the field draw images the same way.
- How they picked the depth for each image. They're all slightly different.

## Technical Details

These are some of the numbers I used above:

| Item | Value |
| --- | --- |
| Sprite sheet | 512 x 256, 4 bits per pixel |
| Palettes | 16, with 16 colors each |
| Positions in the table | 0 to 4096 across the whole sheet |
| Full opacity | 128 |
| Screen size used for positions | 640 x 448 |
| Size that the battle is drawn at | 512 x 416 |

The sheet uses the `PSMT4HH` format, which only uses the top 4 bits of each
32-bit pixel. The screen uses `PSMCT24`, which ignores the top 8 bits. The start
of the sheet overlaps the depth buffer instead, but that ignores the same 8
bits.
