typedef unsigned int u32;

extern u32 OSGetTick(void);
extern u32 render_frame_start_tick;
extern u32 frame_cpu_vertex_count;
extern u32 frame_loaded_vertex_count;
extern u32 frame_vertex_count;

void render_note_frame_start(void) {
    render_frame_start_tick = OSGetTick();
    frame_cpu_vertex_count = 0;
    frame_loaded_vertex_count = 0;
    frame_vertex_count = 0;
}
