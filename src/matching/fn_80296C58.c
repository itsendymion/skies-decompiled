typedef unsigned short u16;
typedef unsigned int u32;

extern u16 render_state_current[];

void fn_80251A58(u32 first, u32 second, u32 third, u32 fourth);

void render_set_blend_mode(u16 first, u16 second, u16 third, u16 fourth) {
    render_state_current[0x11] = first;
    render_state_current[0x12] = second;
    render_state_current[0x13] = third;
    render_state_current[0x14] = fourth;
    fn_80251A58(first, second, third, fourth);
}
