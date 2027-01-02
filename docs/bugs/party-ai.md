# Party AI Bugs

These are bugs in how your allies fight when you aren't controlling them.

## Allies That Back Off With Plenty of MP

Sometimes the party members you aren't controlling stop fighting and keep their
distance from the enemy, even though they still have a lot of MP. It looks like
the AI is just being dumb, but I think there's a typo in it! This is just my 
opinion that it's a bug, but some other person might think it is intentional.

### Details

When an ally is low on HP or MP, they back off to recover. To decide what "low"
means, the game takes the biggest hit they've taken so far and adds a small
safety margin on top. The margin is supposed to only be 5% of their maximum.

There's a margin for HP and MP. The bug is that both of them use the
maximum HP. My guess is that someone copied the HP line and forgot to change it (?)

Most characters have a lot more HP than MP, so the MP margin ends up being way
too big. For example, take someone with 5412 max HP and 702 max MP. The margin
should be 35 MP, but the game uses 270. They start backing off with almost half
of their MP left.

If someone has a ton of HP and not much MP, the game can even want more MP than
they can have. Then they back off at full MP.

It doesn't happen to everyone. An ally only backs off if their Defense skill is
at level 2 or higher. Sophia and Adray do it with any strategy, but everyone else
keeps fighting if they're set to "Attack with all your might". After a minute of
backing off, they give up and go back to fighting anyway.

### Testing

I tried it on the original disc in PCSX2, with the numbers from above and 300 MP
left. The ally was backing off 99% of the time.

Then I changed the margin to use the maximum MP. They didn't back off at all, and
attacked a lot more.

### Discovery

I wasn't the first one to notice this. Players have been asking why their allies
run away for years, and some of them figured out that having a lot more HP than
MP makes it worse. There's even
[a guide on GameFAQs](https://gamefaqs.gamespot.com/ps2/536705-star-ocean-till-the-end-of-time/faqs/77830)
with the same formula that I found in the code, which is really impressive!!!

I didn't see anyone say that it's a bug though, or that the HP in that formula
was probably supposed to be MP.

If it bothers you, keep their Defense skill at level 1, or use "Attack with all
your might" for everyone but Sophia and Adray.

## Reactions That Use the Wrong Skill

Allies have a chance to react when an enemy attacks them, by guarding, dodging,
or hitting back. Once their Defense skill is at level 3 or higher, that chance
is supposed to go up with their skill.

The game uses the level of their Attack skill instead of Defense. So an ally
with level 10 Defense and level 1 Attack never reacts at all! At level 10
Attack, they always try to.

If you want your allies to defend themselves, it looks like you have to level up
both. I haven't tested this one yet.

## Dodging Incorrectly

When an ally dodges to the side, the game picks between two sides at random. One
of the two is calculated wrong, because a minus sign is missing.

Where they end up depends on where they're standing. Sometimes it's the same
side as the other choice. It can also be straight back, or even straight at the
enemy.

## Getting Stuck While Backing Off

When an ally wants to back off and there's no room, the game cuts the distance in
half and tries again. The new distance gets saved in the wrong place, so it
really just tries the same spots again. The ally stays where they are.

## Dodges That Don't Improve

Allies keep track of how well their dodges work against each attack, and that's
supposed to change how often they dodge it. It works for heavy attacks. For
light attacks, the game calculates the new chance and then uses the old one.

Enemies have the same bug.

## Enemies High in the Air

Allies pick attacks that can reach the height of their target. There's a gap in
the numbers, so an enemy within a certain range high in the air counts as being
low. They might pick an attack that goes right under it.

I don't know if any enemy actually flies at that height.

## Smaller Ones

- Before attacking an enemy that's reeling from a hit, an ally checks if they
  are reeling themselves. My guess is that it was supposed to check the enemy.
- Allies learn the timing of attacks that hit them, but one kind of attack is
  left out. The game checks for another kind twice instead.
