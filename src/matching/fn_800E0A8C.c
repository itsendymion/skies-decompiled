typedef struct ClearTarget {
    char pad0[0x110];
    int field_110;
    int field_114;
    int field_118;
} ClearTarget;

/* Route gate "init" callback (housein1_gate_name slot 0): zeroes the words at
   +0x110, +0x114 and +0x118. */
void route_gate_init_callback(ClearTarget *target) {
    if (target != 0) {
        target->field_110 = 0;
        target->field_114 = 0;
        target->field_118 = 0;
    }
}
