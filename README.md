# Skies Decompiled

A matching decompilation of *Skies of Arcadia Legends* for the GameCube (USA, GEAE8P):
C source that compiles, with the original compilers and flags, to the same machine code as
the retail game. It is the source that [Skies Eternal](https://github.com/itsendymion/skies-eternal),
a native PC, Mac, Steam Deck and Android port, is built from.

**It is not a 100% match yet.** All of the game's own code is matched, but a few dozen
low-level library routines still have no source. See [How complete it is](#how-complete-it-is).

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

## How complete it is

Every function in `src/matching/` compiles to exactly the bytes of the original. What is
still missing:

| Part of the executable | Functions | With matching source |
| --- | --- | --- |
| The game (`0x80005600`-`0x802319E0`) | 5,360 | **all 5,360** |
| The engine: effects, animation, GX and vector helpers | 450 | **all 450** |
| Dolphin SDK (OS, DVD, VI, PAD, GX) | 630 | 592 |
| MetroTRK, the debugger stub | 129 | 117 |
| The C runtime (MSL) | 107 | 94 |
| EXI and SI drivers | 73 | all 73 |
| MusyX, the sound system | 354 | 351 |
| **Total** | **7,103** | **7,037 (99.1%)** |

The 66 functions without source come to about 17 KB of the executable's 2.7 MB of code,
and none of them is game logic. They are the lowest-level pieces of the libraries Nintendo
and Metrowerks shipped: the SDK's exception, interrupt and FPU-context handlers, the
debugger stub's entry and context code, the compiler's register save and restore and
64-bit division helpers, and three MusyX routines. Much of that was hand-written
assembly in the original libraries.

Two more caveats:

- About a hundred sources are whole-function `asm` blocks rather than C. They match, but
  the original was hand-written assembly too (paired-single maths, mostly), and C can't
  produce those instructions.
- Relinking the matched objects reproduces the retail executable byte for byte across
  everything it builds, except one 32-byte section: `.ctors`, the static-constructor
  table, isn't produced yet.

## License

MIT, in `LICENSE`. The vendored code in `third_party/` keeps its own MIT licence.
