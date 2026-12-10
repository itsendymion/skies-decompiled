typedef unsigned int u32;

/* Returns the hundreds field of a route id in [20000, 28599) after
 * subtracting its block base (20000, 23000 or 26000), else -1. */
int gate_id_hundreds(u32 arg0) {
    int in_range;
    int result;

    result = -1;
    in_range = 0;

    if (arg0 >= 0x4E20 && arg0 < 0x6FB7) {
        in_range = 1;
    }

    if (in_range != 0) {
        u32 value;

        if (arg0 < 0x59D8) {
            value = arg0 - 0x4E20;
        } else if (arg0 < 0x6590) {
            value = arg0 - 0x59D8;
        } else {
            value = arg0 - 0x6590;
        }

        result = (value % 10000) / 100;
    }

    return result;
}
