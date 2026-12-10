typedef unsigned int u32;

extern u32 OSGetTick(void);
extern u32 render_frame_end_tick;

void render_note_frame_end(void) {
    render_frame_end_tick = OSGetTick();
}
