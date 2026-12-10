typedef float f32;
typedef signed char s8;

extern char *ship_status_gauge;
extern const f32 lbl_8034A3B8;
extern const f32 lbl_8034A3BC;

void ship_status_gauge_init_payload(void) {
    int zero = 0;
    int one = 1;
    int three = 3;
    int minus_one = -1;
    f32 zero_float = lbl_8034A3BC;
    f32 scale = lbl_8034A3B8;

    *(char *)(*(char **)(ship_status_gauge + 0x24) + 0x00) = zero;
    *(char *)(*(char **)(ship_status_gauge + 0x24) + 0x01) = one;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x04) = scale;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x08) = scale;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x0c) = zero;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x10) = three;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x14) = zero;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x18) = zero;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x1c) = scale;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x20) = zero;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x24) = scale;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x28) = scale;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x2c) = scale;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x30) = zero;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x34) = scale;
    *(int *)(*(char **)(ship_status_gauge + 0x24) + 0x38) = zero;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x3c) = scale;
    *(f32 *)(*(char **)(ship_status_gauge + 0x24) + 0x40) = zero_float;
    *(s8 *)(*(char **)(ship_status_gauge + 0x24) + 0x44) = minus_one;
}
