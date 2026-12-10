extern unsigned char *altitude_panel_node;
extern const float lbl_8034ABD4;

extern int sailing_panel_slide_step(unsigned char *state);
extern void altitude_panel_sprite_groups(void);

void altitude_panel_task_step(unsigned char *state) {
    switch (state[0x19]) {
    case 0:
    case 0xFE:
        altitude_panel_sprite_groups();
        state[0x19] = 1;
        *(float *)(state + 0x20) = lbl_8034ABD4;
        break;
    case 1:
        if (sailing_panel_slide_step(state) == 0) {
            state[0x19] = 2;
        }
        break;
    case 2:
        state[0x19] = 0xFF;
        break;
    case 0xFF:
        state[0x18] |= 0x40;
        if (altitude_panel_node != 0) {
            altitude_panel_node = 0;
        }
        break;
    default:
        break;
    }
}
