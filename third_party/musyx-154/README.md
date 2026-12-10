# MusyX source

The MusyX sound-system sources (sequencer, MIDI controllers, synth, synth macros,
voices, streams, DSP control, volume conversion, 3D sound and data) that this
decompilation compiles, with only the headers they need, from an MIT-licensed
GameCube decompilation. The licence and its copyright notice are in `LICENSE`. The
sequence, MIDI-controller and synth units build as MusyX 1.5.4 and the stream unit as
2.0.1. `include/dolphin/os.h` and `include/dolphin/os/OSCache.h` are small
compatibility headers written for this project, not SDK headers.
