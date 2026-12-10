typedef unsigned char u8;
typedef unsigned int u32;

extern unsigned short motion_cursor_kind;
extern u8 motion_sampler_state[];

extern void render_matrix_multiply(int channel, void* callback_data);

void motion_sampler_next_node(void)
{
    void* callback_data;

    switch (motion_cursor_kind) {
    case 1:
        *(u32*)motion_sampler_state += 8;
        break;
    case 2:
        *(u32*)motion_sampler_state += 0x10;
        break;
    case 3:
        *(u32*)motion_sampler_state += 0x18;
        break;
    case 4:
        *(u32*)motion_sampler_state += 0x20;
        break;
    }

    callback_data = *(void**)(motion_sampler_state + 0x18);
    if (callback_data != 0) {
        render_matrix_multiply(0, callback_data);
    }
}
