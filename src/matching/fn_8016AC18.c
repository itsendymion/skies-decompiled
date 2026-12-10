extern signed char script_byte_variables[];

extern void altitude_panel_create_task(signed char value);
extern void camera_angle_panel_create_task(signed char value);
extern void sailing_panel_create_task(signed char value);

void sailing_panels_create_for_ship(void) {
    int value;

    switch (script_byte_variables[6]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 12:
        value = 0;
        break;
    case 6:
    case 8:
    case 9:
        value = 2;
        break;
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
        value = 3;
        break;
    }

    altitude_panel_create_task(value);
    camera_angle_panel_create_task(value);
    if (value == 1) {
        sailing_panel_create_task(value);
    }
}
