typedef unsigned int u32;
typedef float f32;

typedef struct ChunkCpuWalkTreeWithoutMotionUnk {
    u32 flags;
    void *payload;
    char pad8[0xC];
    f32 transform[3];
    f32 scale[3];
    struct ChunkCpuWalkTreeWithoutMotionUnk *child;
    struct ChunkCpuWalkTreeWithoutMotionUnk *next;
    f32 angle;
} ChunkCpuWalkTreeWithoutMotionUnk;

extern char object_tree_saved_matrix[];

extern void render_matrix_copy_current_out(void *arg0);
extern int render_matrix_push(void);
extern int render_matrix_pop(void);
extern void render_matrix_current_translate(void *arg0);
extern void render_matrix_current_rotate_axis_angle(f32 *arg0, f32 arg1);
extern void render_matrix_current_rotate_euler(void *arg0, u32 arg1);
extern void render_matrix_current_scale(void *arg0);
extern void render_replace_current_matrix(void *arg0);

void chunk_cpu_walk_tree_without_motion(ChunkCpuWalkTreeWithoutMotionUnk *arg0, int (*arg1)(void *)) {
    u32 flags;
    int callback_result;

    do {
        flags = arg0->flags;
        callback_result = 0;

        if (flags & 0x800) {
            render_matrix_copy_current_out(object_tree_saved_matrix);
        }

        if ((flags & 7) == 7) {
            if (!(flags & 8)) {
                callback_result = arg1(arg0->payload);
            }

            if (!(flags & 0x10)) {
                if (!(flags & 0x100) || callback_result == 0) {
                    chunk_cpu_walk_tree_without_motion(arg0->child, arg1);
                }
            }
        } else {
            render_matrix_push();

            if (!(flags & 1)) {
                render_matrix_current_translate(&arg0->pad8);
            }

            if (!(flags & 2)) {
                if (flags & 0x1000) {
                    render_replace_current_matrix(object_tree_saved_matrix);
                } else if (flags & 0x400) {
                    render_matrix_current_rotate_axis_angle(arg0->transform, arg0->angle);
                } else {
                    render_matrix_current_rotate_euler(arg0->transform, flags & 0x20);
                }
            }

            if (!(flags & 4)) {
                render_matrix_current_scale(arg0->scale);
            }

            if (!(flags & 8)) {
                callback_result = arg1(arg0->payload);
            }

            if (!(flags & 0x10)) {
                if (!(flags & 0x100) || callback_result == 0) {
                    chunk_cpu_walk_tree_without_motion(arg0->child, arg1);
                }
            }

            render_matrix_pop();
        }

        arg0 = arg0->next;
    } while (arg0 != 0);
}
