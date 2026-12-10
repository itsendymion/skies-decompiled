typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Model {
    void *model;
    u8 pad04[0x24];
    int rx;
    int ry;
    int rz;
    u8 pad34[0x10];
    u8 config[1];
} Model;

typedef struct Input {
    Model *model;
    void *first;
    void *second;
    float blend;
    float alpha;
    float x;
    float y;
    float z;
} Input;

typedef struct Quad {
    float xy[4][2];
    u32 field20;
    u32 field24;
    u8 color[4][4];
    float uv[4][2];
    /* Matching-only: retail reserves eight unused bytes after this 0x58-byte
       quad, before the conversion slots. No gameplay fields are inferred. */
    u8 reserved_stack_tail[8];
} Quad;

typedef struct Context {
    u32 words[10];
} Context;

extern float camera_projection[];
extern u8 default_texture_list;
extern void *battle_secondary_render_flags;

extern void draw_context_init_default(Context *context);
extern void battle_effect_render_context_init(Context *context, u32 flags, void *config, float alpha);
extern void draw_context_pop(int index);
extern int draw_context_push(Context *context);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(int index);
extern void render_matrix_translate(int index, float x, float y, float z);
extern void render_matrix_rotate_zyx(int index, int x, int y, int z);
extern void render_matrix_scale(int index, float x, float y, float z);
extern void render_texture_select_list(void *resource);
extern void render_command_run_00040000(void *model, void *first, void *second, float blend, void *state);
extern void render_command_run_00004000(void *model, void *first, float blend, void *state);
extern void render_command_run_00000040(void *model, void *state);
extern void render_matrix_pop(void);
extern void battle_draw_textured_packet_at_depth(Quad *quad, float depth);

void battle_command_screen_effect(Input *object)
{
    Context context;
    Quad quad;
    s16 i;

    if (object->model) {
        draw_context_init_default(&context);
        battle_effect_render_context_init(&context, 0x800000, object->model->config, object->alpha);
        if (draw_context_push(&context)) {
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_set_identity(0);
            render_matrix_translate(0, 0.0f, 0.0f, -camera_projection[6]);
            render_matrix_rotate_zyx(0, object->model->rx, object->model->ry, object->model->rz);
            if (!object->x) {
                object->x = 1.0f;
            }
            if (!object->y) {
                object->y = 1.0f;
            }
            if (!object->z) {
                object->z = 1.0f;
            }
            render_matrix_scale(0, object->x, object->y, object->z);
            render_texture_select_list(&default_texture_list);
            if (object->model->model) {
                if (object->first && object->second) {
                    render_command_run_00040000(object->model->model, object->first, object->second, object->blend,
                                battle_secondary_render_flags);
                } else if (object->first) {
                    render_command_run_00004000(object->model->model, object->first, object->blend, battle_secondary_render_flags);
                } else {
                    render_command_run_00000040(object->model->model, battle_secondary_render_flags);
                }
            }
            render_matrix_pop();
            draw_context_pop(0);
        }
    } else {
        draw_context_init_default(&context);
        if (draw_context_push(&context)) {
            quad.xy[0][0] = -(object->x - 1.0f);
            quad.xy[0][1] = -(object->y - 1.0f);
            quad.uv[0][0] = 0.0f;
            quad.uv[0][1] = 0.0f;
            quad.xy[1][0] = -(object->x - 1.0f);
            quad.xy[1][1] = 480.0f + (object->y - 1.0f);
            quad.uv[1][0] = 0.0f;
            quad.uv[1][1] = 0.9375f;
            quad.xy[2][0] = 640.0f + (object->x - 1.0f);
            quad.xy[2][1] = -(object->y - 1.0f);
            quad.uv[2][0] = 0.625f;
            quad.uv[2][1] = 0.0f;
            quad.xy[3][0] = 640.0f + (object->x - 1.0f);
            quad.xy[3][1] = 480.0f + (object->y - 1.0f);
            quad.uv[3][0] = 0.625f;
            quad.uv[3][1] = 0.9375f;
            for (i = 0; i < 4; i++) {
                quad.color[i][0] = (int)(255.0f * object->alpha) + 0xFF;
                quad.color[i][1] = 0xFF;
                quad.color[i][2] = 0xFF;
                quad.color[i][3] = 0xFF;
            }
            battle_draw_textured_packet_at_depth(&quad, -1.5f);
            draw_context_pop(0);
        }
    }
}
