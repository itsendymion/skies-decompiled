typedef signed int s32;

typedef struct Fn8015128CInput {
    s32 index00;
} Fn8015128CInput;

extern char ship_camera_slot_error[];
extern void ship_diagnostic_format(char *message, s32 index);
extern void ship_camera_slot_setup(void *slot, Fn8015128CInput *input);

void ship_camera_slot_dispatch_checked(unsigned char *slots, Fn8015128CInput *input) {
    s32 index = input->index00;

    if (index >= 0x80) {
        ship_diagnostic_format(ship_camera_slot_error, index);
    } else if (index > 0) {
        ship_camera_slot_setup(slots + index * 0x214, input);
    }
}
