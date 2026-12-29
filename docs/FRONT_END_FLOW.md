# Front-End Flow

The first menu flow is implemented in `src/main.c`.

1. **Title screen** — New Game, Continue (shown but unavailable until saves exist), Options, Exit.
2. **Character creation** — a starter survivor with four attributes: Strength, Dexterity, Intelligence and Perception. Attributes start at 8; the player can distribute 8 points, within a range of 6–12.
3. **World creation** — displays a world seed. Square rerolls the seed; Cross generates the world and starts the game.
4. **Game** — displays the generated terrain and the character's attributes. D-pad movement remains available.
5. **Options** — currently a controls/help page; actual settings will be added later.

## Known temporary limitations

- Character name is currently the placeholder `Survivor`; PSP text entry is not implemented yet.
- Continue is intentionally unavailable because save/load does not exist yet.
- Character attributes are displayed but do not yet affect gameplay.
- World creation currently generates the small prototype map, not a large chunked overmap.
- The menu uses the PSP debug text renderer as a temporary interface. A proper graphical UI will replace it as the hybrid renderer develops.
