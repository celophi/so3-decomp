# What's on the disc

This is what I've found on the two NTSC-U discs of Star Ocean: Till the End of
Time. The first part is for anyone who's curious. The
technical details are at the end.

I'm still figuring this out, so some information could be incorrect.

## Root Filesystem Layout

Put disc 1 in a computer and you'll only see three small files:

| File | What it is |
| --- | --- |
| `SYSTEM.CNF` | Standard file that PS2 reads to figure out what to boot |
| `SLUS_204.88` | The main program |
| `IOPRP271.IMG` | Small programs for the PS2's second processor, which does things like read the disc |

## Hidden Files

Almost everything else is on the disc too, but your computer can't see it.
Instead, there's a hidden list that says where each file starts and how big it
is. Disc 1 has almost 6,000 files in it.

The list is obfuscated (scrambled on purpose), so it looks like nonsense if you
open it. The main program, `SLUS_204.88`, knows where the list is and how to
unscramble it. That's how the game finds everything.

The files don't have names, only numbers. When the game needs file 1067, for
example, it looks up that number in the list and reads that part of the disc.

I don't know exactly why it was made this way. My best guess, from working on
other games, is that a tool put the disc together while they were making the
game. Files grow and shrink as people work on them, so the tool would work out
how to fit everything together again and write a new list. That saves space and
helps the game load quickly.

The discs seem to fit that idea. The files are in number order on both of them,
one right after another, with no gaps in between.

## Approximate Size of Assets

This is disc 1. Disc 2 is about the same.

| Asset | Share of the disc |
| --- | --- |
| Areas and characters | 58% |
| Compressed files | 12% |
| Movies | 10% |
| Bundles of smaller files | 6% |
| Sounds, I think | Less than 2% |
| Files I haven't identified | 12% |

The biggest group is what you see when you're walking around. About half of
those files have a map in them, usually with characters, animations, sounds,
text, and the scripts that run its events. Nearly all the others are characters
and their animations. If a character shows up in several places, the disc often
has several copies of them.

The compressed files are squeezed to take up less space, like a zip. The game's
programs and some of its menu text are in here, along with plenty of other
things.

The movies are ordinary MPEG video, but scrambled so a video player can't open
them. One movie on disc 2 isn't scrambled. I don't know why.

## Game Code Overlays

The PS2 only has 32 MB of memory, so the whole game doesn't fit at once. The
main program stays loaded, and the others get swapped in when they're needed.
We refer to these swapped parts as "overlays" commonly.

| Program | What it's for |
| --- | --- |
| `boot` | Title screen, new game settings, and the battle trophy viewer |
| `Lib` | Code the other programs share |
| Field | Walking around, talking, and story scenes |
| Battle | Battles |
| `citem` | Items menu |
| `cskill` | Skills menu |
| `cequip` | Equipment menu |
| `cstatus` | Status menu |
| `ctactics` | Tactics menu |
| `cconfig` | Settings menu |
| `cmc` | Memory card menu |
| `cshop` | Shops |
| `citemcreation` | Item creation |

Most of these are the game's own names. Field and Battle are what I call those
two, because the disc just calls them `y` and `i`.

## Disc 1 And Disc 2

The two discs are mostly the same. The main program is identical, and so are
all the others in the table above. About four fifths of each disc is an exact
copy of the other one.

More than half of what's different is movies. The rest is areas, characters,
and files I haven't identified. I think that's because the story moves on to
other places, but I haven't matched the files to the story yet.

## Interesting Discoveries

### Leftover JP Overlays

Both discs have a second copy of Field and Battle, called `Field.bin` and
`BattleMain.ovl`. I couldn't find anything that loads them. I think they got
left on the disc by accident, or there was enough space that nobody bothered to
remove them.

The Japanese Director's Cut has the exact same two files, and it doesn't seem
to use them either. I think they go back even further, to the original 2003
Japanese release. The names and the date inside Field both match, and so does
more of the code:

| Version | File names | Date inside Field |
| --- | --- | --- |
| Original Japanese release | `Field.bin`, `BattleMain.ovl` | `2003-0120` |
| The leftover copies | `Field.bin`, `BattleMain.ovl` | `2003-0120` |
| Japanese Director's Cut | `y`, `i` | `2003-0819` |
| US version | `y`, `i` | `2003-0819` |

They also look like versions the developers used for testing. They still have
the names of hundreds of source files in them, like `DebugMenu.cpp`, and the
versions the game uses don't.

### Multiple Copies of the Same File

The files for the character you control are on the disc seven times. They're a
set of five files, about 2 MB in total, and all seven sets are identical. The
copies are spread out, from about a fifth of the way into the disc to about
four fifths.

I think it's so there's always a copy close by, since moving to a far part of
the disc is slow. I've seen this in other games too. The game keeps swapping
things in and out of memory, and loading them again takes time. You need your
character almost everywhere, so it makes sense to always have them nearby.

### Hard Drive Installation Code

The `boot` program has code to install the game to a PS2 hard drive, but it's
turned off in the US version. The title menu won't let you pick it, and the two
hard drive drivers the game needs (`DEV9.IRX` and `ATAD.IRX`) aren't on the US
discs. The Japanese discs have them, and the Director's Cut loads them when it
starts.

I have a PS2 with a hard drive, so maybe I'll try to find out if the US version
can be made to do it.

## Unknowns

- Various unidentified files mentioned way above.
- What the third part of the hidden list is for.
- Which place in the game goes with each area file.

## Technical details

| | Disc 1 | Disc 2 |
| --- | --- | --- |
| Serial | `SLUS-20488` | `SLUS-20891` |
| Size in bytes | 4,658,429,952 | 4,658,692,096 |
| Files in the list | 5,883 | 5,716 |
| Only on this disc | 352 | 185 |

The list is 2 MiB into the disc, at `0x200000`. It has 6,144 slots, and not all
of them are used. Slot 0 is the list itself. It's stored as three tables, one
after another: where each file starts, how big it is, and a third value I
haven't worked out. Starts and sizes are counted in sectors of 2,048 bytes.

These are the formats I can read:

| Starts with | What it is |
| --- | --- |
| `SLZ` | Compressed data |
| `SLE` | Compressed and scrambled data |
| `PACK` | A bundle of smaller files |
| `ZLS` | A chain of compressed files |
| `MWo3` | One of the game's programs |
| `77 52 22 67` | A scrambled movie |
| `SEQW` | Sounds, I think |

The area and character files don't start with anything recognizable. They have a
list of what's inside, and each entry has a short tag stored backwards. These
are the ones I'm sure about:

| Tag | What it is |
| --- | --- |
| `MAP` | Map |
| `CHAR` | Character or object model |
| `ANIM` | Animation |
| `MSE` | Sound |
| `SCE` | Script |
| `SMCD` | Text, one for each language |

