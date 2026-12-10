typedef signed char s8;
typedef signed int s32;

extern s8 script_byte_variables[];
extern void resource_slot_load_model(s8 mode);

void sailing_panels_load_model_for_ship(void) {
    s32 mode;

    switch (script_byte_variables[6]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 12:
        mode = 0;
        break;
    case 6:
    case 8:
    case 9:
        mode = 2;
        break;
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
        mode = 3;
        break;
    }

    resource_slot_load_model(mode);
}
