typedef unsigned int u32;

/* Returns the tens digit of a route id in [20000, 28599), else -1. */
int route_id_tens_digit(u32 arg0) {
    int in_range;
    int result;

    result = -1;
    in_range = 0;

    if (arg0 >= 0x4E20 && arg0 < 0x6FB7) {
        in_range = 1;
    }

    if (in_range != 0) {
        result = (arg0 % 100) / 10;
    }

    return result;
}
