typedef unsigned int u32;

int gate_id_block(u32 arg0) {
    int result = -1;
    int in_range = 0;

    if (arg0 >= 0x4E20 && arg0 < 0x6FB7) {
        in_range = 1;
    }

    if (in_range != 0) {
        result = arg0 >= 0x59D8;
    }

    return result;
}
