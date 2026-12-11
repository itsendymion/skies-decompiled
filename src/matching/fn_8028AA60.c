typedef unsigned int u32;

typedef struct ChunkCpuDrawTreeLitBank2State {
    u32 flags;
} ChunkCpuDrawTreeLitBank2State;

extern int light_bank2[];
extern int draw_pass;
extern int motion_tree_scan_enabled;

void chunk_cpu_walk_tree_without_motion(ChunkCpuDrawTreeLitBank2State* arg0, void (*arg1)(void));
void chunk_cpu_draw_model_lit_bank2(void);
void chunk_gpu_draw_model_bank2(void);
void chunk_scan_note_tree_features(void *state);

void chunk_cpu_draw_tree_lit_bank2(ChunkCpuDrawTreeLitBank2State* arg0) {
    u32 flags;

    light_bank2[0] = 1;

    if (motion_tree_scan_enabled != 0 && !(arg0->flags & 0x10000)) {
        chunk_scan_note_tree_features(arg0);
    }

    flags = arg0->flags;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                goto call_802A7FA0;
            default:
                goto done;
            }
call_802A7FA0:
            chunk_cpu_walk_tree_without_motion(arg0, chunk_gpu_draw_model_bank2);
            goto done;
        } else {
            chunk_cpu_walk_tree_without_motion(arg0, chunk_gpu_draw_model_bank2);
            goto done;
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            goto call_8028AB48;
        default:
            goto done;
        }
call_8028AB48:
        chunk_cpu_walk_tree_without_motion(arg0, chunk_cpu_draw_model_lit_bank2);
        goto done;
    } else {
        chunk_cpu_walk_tree_without_motion(arg0, chunk_cpu_draw_model_lit_bank2);
    }
done:
    return;
}
