typedef unsigned int u32;

typedef struct ShipCommandAdjustValueByPadController {
    char pad_00[8];
    u32 flags_08;
} ShipCommandAdjustValueByPadController;

extern ShipCommandAdjustValueByPadController *pad_record_table[];

extern int ship_command_bound_selection(int first, int second, int value, int adjustment, int mode);
extern void sound_effect_play(int first, int second, int third);

int ship_command_adjust_value_by_pad(int first, int second, int value, int mode) {
    int adjustment = 0;
    int result;

    if ((pad_record_table[0]->flags_08 & 1) != 0) {
        adjustment = -1;
    }
    if ((pad_record_table[0]->flags_08 & 2) != 0) {
        adjustment++;
    }

    result = ship_command_bound_selection(first, second, value, adjustment, mode);
    if (result != value) {
        sound_effect_play(15, 1, 0);
    }

    return result;
}
