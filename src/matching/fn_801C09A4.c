typedef unsigned short u16;

extern u16 menu_repeat_timers[18];

void menu_input_repeat_reset(void)
{
    menu_repeat_timers[0] = 0;
    menu_repeat_timers[1] = 0;
    menu_repeat_timers[2] = 0;
    menu_repeat_timers[3] = 0;
    menu_repeat_timers[4] = 0;
    menu_repeat_timers[5] = 0;
    menu_repeat_timers[6] = 0;
    menu_repeat_timers[7] = 0;
    menu_repeat_timers[8] = 0;
    menu_repeat_timers[9] = 0;
    menu_repeat_timers[10] = 0;
    menu_repeat_timers[11] = 0;
    menu_repeat_timers[12] = 0;
    menu_repeat_timers[13] = 0;
    menu_repeat_timers[14] = 0;
    menu_repeat_timers[15] = 0;
    menu_repeat_timers[16] = 0;
    menu_repeat_timers[17] = 0;
}
