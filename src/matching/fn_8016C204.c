typedef unsigned char u8;

extern u8 *camera_angle_panel_node;
extern const float lbl_8034AC18;

extern int camera_angle_panel_step(void);
extern void camera_angle_panel_sprite_groups(void);

void camera_angle_panel_task(u8 *self) {
    switch (self[0x19]) {
    case 0:
    case 0xFE:
        camera_angle_panel_sprite_groups();
        self[0x19] = 1;
        *(float *)(self + 0x20) = lbl_8034AC18;
        break;
    case 1:
        if (camera_angle_panel_step() == 0) {
            self[0x19] = 2;
        }
        break;
    case 2:
        self[0x19] = 0xFF;
        break;
    case 0xFF:
        self[0x18] |= 0x40;
        if (camera_angle_panel_node != 0) {
            camera_angle_panel_node = 0;
        }
        break;
    }
}
