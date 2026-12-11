typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleStateUnwrapRotationKeysVec3 {
    s32 x;
    s32 y;
    s32 z;
} BattleStateUnwrapRotationKeysVec3;

typedef struct BattleStateUnwrapRotationKeysPayload BattleStateUnwrapRotationKeysPayload;
typedef struct BattleStateUnwrapRotationKeysState BattleStateUnwrapRotationKeysState;

typedef struct BattleStateUnwrapRotationKeysTask {
    u8 pad_00[0x24];
    BattleStateUnwrapRotationKeysPayload *payload_24;
} BattleStateUnwrapRotationKeysTask;

typedef struct BattleStateUnwrapRotationKeysTableEntry {
    u8 pad_00[4];
    s32 data_04;
    u8 pad_08[4];
    s32 active_0C;
} BattleStateUnwrapRotationKeysTableEntry;

typedef struct BattleStateUnwrapRotationKeysTableEntry3 {
    u8 pad_00[4];
    s32 data_04;
    u8 pad_08[8];
    s32 active_10;
    u8 pad_14[4];
} BattleStateUnwrapRotationKeysTableEntry3;

typedef struct BattleStateUnwrapRotationKeysResult {
    void *table;
    s32 value_04;
    u16 value_08;
    u16 mode_0A;
} BattleStateUnwrapRotationKeysResult;

struct BattleStateUnwrapRotationKeysState {
    u8 pad_00[0x74];
    s32 source_74;
    s32 source_78;
    f32 frame_7C;
    f32 frame_80;
    u8 pad_84[0x10];
    u8 records_94[0x3C];
    BattleStateUnwrapRotationKeysResult result_D0;
    u8 pad_DC[0x78];
    void *table_154;
};

struct BattleStateUnwrapRotationKeysPayload {
    u8 pad_00[0x14];
    s16 count_14;
    u8 pad_16[0x36];
    BattleStateUnwrapRotationKeysState *state_4C;
};

extern void battle_state_free_rotation_track(BattleStateUnwrapRotationKeysTask *task);
extern void battle_animation_track_copy(void *source, void *destination, s16 count);
/* ABI-identical to battle_animation_track_apply_record's definition (r3, r4, r5, f1, r6, r7, r8); retail evaluates the arguments in
 * this declaration order. */
extern u32 battle_animation_track_apply_record(void *unused, s32 anim, s32 *position, f32 frame, s32 *rotation, s32 *scale,
                       s16 index);
extern s16 bit_array_set_clear_test(s16 index, void *records, s16 mode);
extern int arena_allocate_filled(void **out, s32 size, u8 value);
extern void *memset(void *destination, s32 value, unsigned long size);


/* Unwraps the rotation keys of an animation track pair: when any axis of key i differs by 180 degrees or more
 * between source_74 and source_78 (angles in 65536 units), source_78 is rebuilt into result_D0 and each flagged
 * key gets a fresh 0x10-byte block whose angles are the second track's, shifted by +-360 degrees where the
 * pair wraps. result_D0 then becomes source_78. */
void battle_state_unwrap_rotation_keys(BattleStateUnwrapRotationKeysTask *task) {
    BattleStateUnwrapRotationKeysPayload *payload;
    BattleStateUnwrapRotationKeysState *state;
    s32 *allocated;
    BattleStateUnwrapRotationKeysVec3 position;
    s32 first[3];
    s32 second[3];
    BattleStateUnwrapRotationKeysVec3 scale;
    int mode;
    s16 limit;
    s16 i;
    s16 matches;
    s16 j;
    BattleStateUnwrapRotationKeysTableEntry *table2;
    BattleStateUnwrapRotationKeysTableEntry3 *table3;
    f32 first_value;
    f32 second_value;
    f32 delta;
    f32 difference;

    matches = 0;
    battle_state_free_rotation_track(task);
    payload = task->payload_24;
    state = payload->state_4C;
    limit = 0x1E0;
    if (payload->count_14 <= 0x1E0) {
        limit = payload->count_14;
    }

    for (i = 0; i < limit; i++) {
        memset(&first, 0, 0xC);
        memset(&second, 0, 0xC);
        if ((u16)battle_animation_track_apply_record(state->table_154, state->source_74, &position.x, state->frame_7C, first,
                             &scale.x, i) != 0 &&
            (u16)battle_animation_track_apply_record(state->table_154, state->source_78, &position.x, state->frame_80, second,
                             &scale.x, i) != 0) {
            for (j = 0; j < 3; j++) {
                first_value = (360.0f / 65536.0f) * (f32)first[j];
                second_value = (360.0f / 65536.0f) * (f32)second[j];
                difference = first_value - second_value;
                if (difference <= -180.0f || difference >= 180.0f) {
                    matches++;
                    bit_array_set_clear_test(i, state->records_94, 0);
                    break;
                }
            }
        }
    }

    if (matches == 0) {
        return;
    }

    battle_animation_track_copy((void *)state->source_78, &state->result_D0, i);
    mode = state->result_D0.mode_0A & 0xF;
    switch (mode) {
    case 2: table2 = state->result_D0.table; break;
    case 3: table3 = state->result_D0.table; break;
    default: return;
    }

    for (i = 0; i < limit; i++) {
        memset(&first, 0, 0xC);
        memset(&second, 0, 0xC);
        if (bit_array_set_clear_test(i, state->records_94, 2) != 0) {
            arena_allocate_filled((void **)&allocated, 0x10, 0);
            if ((u16)battle_animation_track_apply_record(state->table_154, state->source_74, &position.x, state->frame_7C, first,
                                 &scale.x, i) != 0 &&
                (u16)battle_animation_track_apply_record(state->table_154, state->source_78, &position.x, state->frame_80, second,
                                 &scale.x, i) != 0) {
                for (j = 0; j < 3; j++) {
                    first_value = (360.0f / 65536.0f) * (f32)first[j];
                    second_value = (360.0f / 65536.0f) * (f32)second[j];
                    delta = first_value - second_value;
                    if (delta <= -180.0f ||
                        delta >= 180.0f) {
                        if (first_value < second_value) {
                            second_value -= 360.0f;
                        } else {
                            second_value += 360.0f;
                        }
                        allocated[j + 1] = (s32)((65536.0f / 360.0f) * second_value);
                    } else {
                        allocated[j + 1] = second[j];
                    }
                }
            }
            switch (mode) {
            case 2:
                table2->data_04 = (s32)allocated;
                table2->active_0C = 1;
                break;
            case 3:
                table3->data_04 = (s32)allocated;
                table3->active_10 = 1;
                break;
            }
        }
        switch (mode) {
        case 2: table2++; break;
        case 3: table3++; break;
        }
    }
    state->source_78 = (s32)&state->result_D0;
}
