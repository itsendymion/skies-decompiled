typedef float f32;
typedef signed int s32;

extern f32 lbl_8030E814[3];
extern f32 deferred_model_script_vector[4];
extern const f32 lbl_8034C004;
extern s32 actor_draw_state_applied;
extern s32 actor_draw_state;
extern s32 route_fog_draw_unlit;
extern s32 actor_draw_state_latched;
extern s32 vertex_stream_buffer;

void actor_draw_empty_callback(void);
void flags_hook_return_one(void (*callback)(void), s32 arg1);
void vertex_stream_set_work_area(s32 arg0, s32 arg1);

void actor_draw_init_float_records(void) {
    f32 zero;
    s32 value;

    zero = lbl_8034C004;
    lbl_8030E814[2] = zero;
    lbl_8030E814[1] = zero;
    lbl_8030E814[0] = zero;
    vertex_stream_set_work_area(vertex_stream_buffer, 0x70000);

    value = 0x80;
    actor_draw_state = value;
    actor_draw_state_applied = value;
    actor_draw_state_latched = value;
    flags_hook_return_one(actor_draw_empty_callback, 0);

    zero = lbl_8034C004;
    deferred_model_script_vector[3] = zero;
    deferred_model_script_vector[2] = zero;
    deferred_model_script_vector[1] = zero;
    deferred_model_script_vector[0] = zero;
    route_fog_draw_unlit = 0;
}
