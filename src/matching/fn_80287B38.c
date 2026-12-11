typedef unsigned int u32;

typedef struct ChunkCpuDrawTreeEffectState {
    u32 flags;
} ChunkCpuDrawTreeEffectState;

extern int draw_pass;
extern int motion_tree_scan_enabled;

void chunk_cpu_walk_tree_without_motion(ChunkCpuDrawTreeEffectState* arg0, void (*arg1)(void));
void chunk_cpu_draw_model_effect(void);
void chunk_gpu_draw_model_simple_light2(void);
void chunk_scan_note_tree_features(void *state);

void chunk_cpu_draw_tree_effect(ChunkCpuDrawTreeEffectState* arg0) {
    u32 flags;

    if (motion_tree_scan_enabled != 0 && !(arg0->flags & 0x10000)) {
        chunk_scan_note_tree_features(arg0);
    }

    flags = arg0->flags;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                goto call_802A6184;
            default:
                goto done;
            }
call_802A6184:
            chunk_cpu_walk_tree_without_motion(arg0, chunk_gpu_draw_model_simple_light2);
            goto done;
        } else {
            chunk_cpu_walk_tree_without_motion(arg0, chunk_gpu_draw_model_simple_light2);
            goto done;
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            goto call_80287C14;
        default:
            goto done;
        }
call_80287C14:
        chunk_cpu_walk_tree_without_motion(arg0, chunk_cpu_draw_model_effect);
        goto done;
    } else {
        chunk_cpu_walk_tree_without_motion(arg0, chunk_cpu_draw_model_effect);
    }
done:
    return;
}
