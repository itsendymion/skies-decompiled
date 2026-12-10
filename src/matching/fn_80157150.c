/* Combine per-channel signed flags with optional frame flags. */
typedef signed char s8;
typedef struct {
    char unknown_00[0x34];
    float channel0_first, channel0_second, channel1_first, channel1_second;
    char unknown_44[0x14];
} Output;
typedef struct {
    int count;
    int unknown_04;
    Output *outputs;
} State;
extern State *ship_selected_route;
extern char *ship_lane_table;
extern s8 *ship_channel_flags;
extern int ship_rule_turn;
void ship_combine_channel_flags(int channel) {
    int count, i;
    Output *out;
    if (ship_selected_route == 0)
        return;
    count = ship_selected_route->count;
    out = ship_selected_route->outputs;
    for (i = 0; i < count; i++, out++) {
        s8 *source = (s8 *)(ship_lane_table + channel * 0x211a4 + i * 0x8468);
        int value;
        if (channel == 0) {
            value = 0;
            if (ship_channel_flags)
                value = ship_channel_flags[ship_rule_turn * 16 + i * 2 + channel * 8];
            value |= source[0x8455] | (source[0x8454] << 1);
            out->channel0_first = (float)value;
            if (ship_channel_flags)
                value =
                    ship_channel_flags[ship_rule_turn * 16 + i * 2 + 1 + channel * 8];
            value |= source[0x8457] | (source[0x8456] << 1);
            out->channel0_second = (float)value;
        } else {
            value = 0;
            if (ship_channel_flags)
                value = ship_channel_flags[ship_rule_turn * 16 + i * 2 + channel * 8];
            value |= source[0x8455] | (source[0x8454] << 1);
            out->channel1_first = (float)value;
            if (ship_channel_flags)
                value =
                    ship_channel_flags[ship_rule_turn * 16 + i * 2 + 1 + channel * 8];
            value |= source[0x8457] | (source[0x8456] << 1);
            out->channel1_second = (float)value;
        }
    }
}
