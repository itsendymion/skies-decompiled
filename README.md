# Skies Decompiled

A matching decompilation of *Skies of Arcadia Legends* for the GameCube (USA, GEAE8P):
C source that compiles, with the original compilers and flags, to the same machine code as
the retail game. It is the source that [Skies Eternal](https://github.com/itsendymion/skies-eternal),
a native PC, Mac, Steam Deck and Android port, is built from.

**This repository contains nothing from the game.** No disc image, executable, assets or
data extracted from them is included; you need your own copy of the game.

> An unofficial fan project, not affiliated with or endorsed by SEGA or Nintendo.
> *Skies of Arcadia* is a trademark of SEGA.

## What's here

| Path | What it is |
| --- | --- |
| `src/matching/` | The decompiled game, engine and SDK source, one translation unit per file. Functions the port understands have names; the rest are still `fn_<address>`. |
| `include/` | Shared declarations used across units. |
| `third_party/` | MIT-licensed Dolphin SDK and MusyX sources from another GameCube decompilation, each with its licence. |
| `config/GEAE8P/` | The [decomp-toolkit](https://github.com/encounter/decomp-toolkit) configuration: symbols, splits, and the compiler and flags for each unit. |

A few sources include data headers that are generated from your own copy of the game at
build time; they are never committed. Where the original was hand-written assembly
(paired-single maths, mostly), the source keeps it as a whole-function `asm` block.

## License

MIT, in `LICENSE`. The vendored code in `third_party/` keeps its own MIT licence.
