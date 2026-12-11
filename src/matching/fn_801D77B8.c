typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ControllerChooseActivePadController {
    u16 buttons;
    u16 previousButtons;
    u16 pressedButtons;
    u16 releasedButtons;
    u16 analogState;
    s8 error;
    u8 port;
} ControllerChooseActivePadController;

extern s32 active_pad_index;
extern ControllerChooseActivePadController *pad_status_current;
extern s32 active_pad_choice_locked;

s32 controller_choose_active_pad(void) {
    ControllerChooseActivePadController *controller;
    s32 index;

    if (active_pad_choice_locked != 0) {
        return 1;
    }

    active_pad_index = 0;
    controller = pad_status_current;
    for (index = 0; index < 4; controller++, index++) {
        if (controller->error == 0) {
            active_pad_index = index;
            return 1;
        }
    }
    return 0;
}
