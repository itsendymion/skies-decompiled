typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MenuInputFiresController {
    u32 pressed;
    u8 pad_04[4];
    u32 held;
} MenuInputFiresController;

extern MenuInputFiresController *pad_record_table[];
extern u32 menu_input_buttons[18];
extern u16 menu_repeat_timers[18];

int menu_input_fires(int controller, int input) {
    switch (input) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        if ((pad_record_table[controller]->pressed & menu_input_buttons[input]) != 0) {
            if ((pad_record_table[controller]->held & menu_input_buttons[input]) != 0) {
                menu_repeat_timers[input] = 10;
                return 1;
            } else {
                if (menu_repeat_timers[input] != 0) {
                    menu_repeat_timers[input]--;
                    return 0;
                }

                menu_repeat_timers[input] = 2;
                return 1;
            }
        } else {
            menu_repeat_timers[input] = 0;
        }
        break;
    default:
        break;
    }

    return 0;
}
