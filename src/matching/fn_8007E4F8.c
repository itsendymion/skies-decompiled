typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleStageNodePathWaveTaskWork {
    u16 counter;
    u16 limit;
    s16 wait_id;
    char pad_06[2];
    u32 field_08;
    u8 payload[0x14];
    void *resource_20;
    char pad_24[8];
    void *resource_2C;
} BattleStageNodePathWaveTaskWork;

typedef struct BattleStageNodePathWaveTaskInner {
    void *target;
    char pad_04[0x48];
    BattleStageNodePathWaveTaskWork *work;
} BattleStageNodePathWaveTaskInner;

typedef struct BattleStageNodePathWaveTaskState {
    char pad_00[0x18];
    u8 flags;
    u8 mode;
    char pad_1A[0xA];
    BattleStageNodePathWaveTaskInner *inner;
} BattleStageNodePathWaveTaskState;

extern float lbl_80348AB4;

extern int battle_character_exists(int value);
extern void arena_free_list0_clone(void *resource);
extern void chunk_edit_wave_vertices(void *target, void *payload, float value);
extern void chunk_edit_copy_vertex_positions(void *target, void *payload);
extern void chunk_edit_measure_vertex_distances(void *target, void *payload);

/* Object-kind task callback (entry 4 of battle_kind_task_callbacks and effect_character_kind_callbacks)
   that animates a path wave. Mode 0 waits `limit` frames, mode 1 builds the
   path tables and mode 2 applies chunk_edit_wave_vertices each frame. Mode 3 frees the
   tables and ends the task. */
void battle_stage_node_path_wave_task(BattleStageNodePathWaveTaskState *state) {
    BattleStageNodePathWaveTaskInner *inner = state->inner;
    void *target = inner->target;
    BattleStageNodePathWaveTaskWork *work = inner->work;

    if (target == 0) {
        state->mode = 3;
    }

    switch (state->mode) {
    case 0:
        if (work->counter >= work->limit) {
            state->mode = 1;
            /* Captures word +0x04 of the target when the delay expires. */
            work->field_08 = *(u32 *)((char *)target + 4);
        } else {
            work->counter++;
        }
        break;
    case 1:
        /* Distance table (payload +0x14 = resource_20), then point list
           (payload +0x20 = resource_2C). */
        chunk_edit_measure_vertex_distances(target, work->payload);
        chunk_edit_copy_vertex_positions(target, work->payload);
        state->mode = 2;
        break;
    case 2:
        /* Ends once the watched id (if any) reports zero through battle_character_exists. */
        if (work->wait_id >= 0 && battle_character_exists(work->wait_id) == 0) {
            state->mode = 3;
        }
        chunk_edit_wave_vertices(target, work->payload, (float)work->counter);
        /* counter += 1.0f: the elapsed time passed to chunk_edit_wave_vertices. */
        work->counter = (u16)(int)((float)work->counter + lbl_80348AB4);
        break;
    case 3:
        if (work->resource_20 != 0) {
            arena_free_list0_clone(work->resource_20);
        }
        if (work->resource_2C != 0) {
            arena_free_list0_clone(work->resource_2C);
        }
        /* Task flag 0x40: the task is finished. */
        state->flags |= 0x40;
        break;
    }
}
