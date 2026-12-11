typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct SpawnerCmdSequenceSource {
    s16 field_0;
} SpawnerCmdSequenceSource;

typedef struct SpawnerCmdSequenceDest {
    u8 pad0[0x260];
    SpawnerCmdSequenceSource *field_260;
} SpawnerCmdSequenceDest;

typedef struct SpawnerCmdKindFallingParticleDest {
    u8 pad0[0x1ed];
    u8 field_1ed;
    u8 pad1ee[0x7a];
    SpawnerCmdSequenceSource *field_268;
} SpawnerCmdKindFallingParticleDest;

/* Spawner command handlers from table particle_spawner_commands (dispatched by
 * object_commands_dispatch from particle_spawner_task). Key 6: accepts the spawn sequence when
 * the command length matches a 4-byte header plus payload[0] 8-byte
 * entries, storing it at +0x260; otherwise clears it and fails. */
s32 spawner_cmd_sequence(s32 arg0, SpawnerCmdSequenceDest *dest, SpawnerCmdSequenceSource *source, s16 index) {
    s32 result = 0;
    s32 value = (((source->field_0 - 1) << 3) + 12) / 4;

    if (value == index) {
        dest->field_260 = source;
        result = 1;
    } else {
        dest->field_260 = 0;
    }

    return result;
}

/* Key 5: spawn kind 2 (spawned_falling_particle_task), spec payload at +0x268. */
s32 spawner_cmd_kind_falling_particle(s32 arg0, SpawnerCmdKindFallingParticleDest *dest, SpawnerCmdSequenceSource *source) {
    s32 result;

    dest->field_1ed = 2;
    result = 1;
    dest->field_268 = source;
    return result;
}

/* Key 4: spawn kind 1 (spawned_particle_grid_task), spec payload at +0x268. */
s32 spawner_cmd_kind_particle_grid(s32 arg0, SpawnerCmdKindFallingParticleDest *dest, SpawnerCmdSequenceSource *source) {
    s32 result;

    dest->field_1ed = 1;
    result = 1;
    dest->field_268 = source;
    return result;
}

/* Key 3: spawn kind 0 (spawned_particle_task), spec payload at +0x268. */
s32 spawner_cmd_kind_particle(s32 arg0, SpawnerCmdKindFallingParticleDest *dest, SpawnerCmdSequenceSource *source) {
    s32 result;

    dest->field_1ed = 0;
    result = 1;
    dest->field_268 = source;
    return result;
}
