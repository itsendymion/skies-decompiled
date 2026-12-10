typedef unsigned int u32;

/* Returns 1 for a route-gate id, 20000 <= value < 28599. */
int route_gate_id_valid(u32 value) {
    int result = 0;

    if (value >= 0x4e20U && value < 0x6fb7U) {
        result = 1;
    }

    return result;
}
