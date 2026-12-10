typedef float f32;

typedef struct {
    void *unk0;
    void *unk4;
    char pad8[0xc];
    f32 unk14;
} CallbackRecord;

extern const f32 lbl_8034C770;
extern void *transformed_vertices;
extern int chunk_draw_vertex_kind;
extern void *draw_command_current[];

struct Unk80288C68;
extern int cull_test_bounding_sphere(struct Unk80288C68 *object);
extern int draw_command_stream_walk(void *, void *);
extern void view_load_projection_lit(void);
extern int display_list_current_pass(void);
extern void draw_command_stream_run(void *, int, void *, int);

int chunk_draw_model_callback(CallbackRecord *arg) {
    void *base;
    void *payload;
    int mode;

    if (arg->unk14 > lbl_8034C770 && cull_test_bounding_sphere((struct Unk80288C68 *)arg) != 0) {
        return -1;
    }

    base = transformed_vertices;
    if (arg->unk0 != 0) {
        chunk_draw_vertex_kind = draw_command_stream_walk(arg->unk0, base);
    }

    payload = arg->unk4;
    if (payload != 0) {
        view_load_projection_lit();
        mode = display_list_current_pass();
        switch (mode) {
        case 2:
            draw_command_stream_run(payload, chunk_draw_vertex_kind, draw_command_current[1], 0);
            break;
        case 3:
        case 4:
            draw_command_stream_run(payload, chunk_draw_vertex_kind, draw_command_current[1], 1);
            break;
        }
    }

    return 0;
}
