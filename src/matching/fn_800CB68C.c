typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct SpawnerCommandTimingSource {
    u8 pad0[0x14];
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1a;
    s16 field_1c;
    u16 field_1e;
} SpawnerCommandTimingSource;

typedef struct SpawnerCommandTimingDest {
    u8 pad0[0x1ec];
    u8 field_1ec;
    u8 pad1ed[0x1];
    u8 field_1ee;
    u8 field_1ef;
    u8 pad1f0[0xe];
    s16 field_1fe;
    s16 field_200;
    u8 pad202[0x2];
    s16 field_204;
    u8 pad206[0x26];
    u16 field_22c;
    u8 pad22e[0x36];
    SpawnerCommandTimingSource *field_264;
} SpawnerCommandTimingDest;

/* Spawner command key 2: copies the spawn timing and capacity fields used
 * by spawner_emit_particles from the payload and clears the active byte +0x1EC. */
s32 spawner_command_timing(s32 arg0, SpawnerCommandTimingDest *dest, SpawnerCommandTimingSource *source) {
    s32 zero;
    s32 result;

    dest->field_264 = source;
    zero = 0;
    result = 1;
    dest->field_1ec = zero;
    /* flags: bit 0 = allocate handles, bit 1 = particle_spawner_task branch */
    dest->field_22c = source->field_1e;
    /* timer base / range */
    dest->field_1fe = source->field_14;
    dest->field_200 = source->field_16;
    /* burst count base / range (bytes) */
    dest->field_1ee = source->field_18;
    dest->field_1ef = source->field_1a;
    /* capacity */
    dest->field_204 = source->field_1c;
    return result;
}
