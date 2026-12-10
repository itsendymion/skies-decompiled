typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8000E0D8Work {
    u16 counter;
    u16 limit;
    s16 wait_id;
    char pad_06[2];
    u32 field_08;
    u8 payload[0x14];
    void *resource_20;
    char pad_24[8];
    void *resource_2C;
} Fn8000E0D8Work;

typedef struct Fn8000E0D8Inner {
    void *target;
    char pad_04[0x48];
    Fn8000E0D8Work *work;
} Fn8000E0D8Inner;

typedef struct Fn8000E0D8State {
    char pad_00[0x18];
    u8 flags;
    u8 mode;
    char pad_1A[0xA];
    Fn8000E0D8Inner *inner;
} Fn8000E0D8State;

extern float lbl_8034813C;

extern int battle_character_exists(int value);
extern void arena_free_list0_clone(void *resource);
extern void battle_stage_wave_vertices(void *target, void *payload, float value);
extern void chunk_edit_copy_vertex_positions(void *target, void *payload);
extern void chunk_edit_measure_vertex_distances(void *target, void *payload);

void battle_stage_vector_stream_task(Fn8000E0D8State *state) {
    Fn8000E0D8Inner *inner = state->inner;
    void *target = inner->target;
    Fn8000E0D8Work *work = inner->work;

    if (target == 0) {
        state->mode = 3;
    }

    switch (state->mode) {
    case 0:
        if (work->counter >= work->limit) {
            state->mode = 1;
            work->field_08 = *(u32 *)((char *)target + 4);
        } else {
            work->counter++;
        }
        break;
    case 1:
        chunk_edit_measure_vertex_distances(target, work->payload);
        chunk_edit_copy_vertex_positions(target, work->payload);
        state->mode = 2;
        break;
    case 2:
        if (work->wait_id >= 0 && battle_character_exists(work->wait_id) == 0) {
            state->mode = 3;
        }
        battle_stage_wave_vertices(target, work->payload, (float)work->counter);
        work->counter = (u16)(int)((float)work->counter + lbl_8034813C);
        break;
    case 3:
        if (work->resource_20 != 0) {
            arena_free_list0_clone(work->resource_20);
        }
        if (work->resource_2C != 0) {
            arena_free_list0_clone(work->resource_2C);
        }
        state->flags |= 0x40;
        break;
    }
}
