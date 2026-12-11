typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipStatusGaugeAnimateBarGauge {
    u8 pad_00[0x14];
    s32 mode_14;
    s32 phase_18;
    f32 step_1C;
    s32 counter_20;
    f32 max_24;
    f32 current_28;
    f32 target_2C;
    u32 color_30;
    f32 width_34;
    u32 color_38;
    f32 width_3C;
} ShipStatusGaugeAnimateBarGauge;

typedef struct ShipStatusGaugeAnimateBarRoot {
    u8 pad_00[0x24];
    ShipStatusGaugeAnimateBarGauge *gauge_24;
} ShipStatusGaugeAnimateBarRoot;

extern ShipStatusGaugeAnimateBarRoot *ship_status_gauge;

void ship_status_gauge_animate_bar(void)
{
    ShipStatusGaugeAnimateBarGauge *gauge;
    f32 step;
    f32 max;
    f32 target;
    f32 current;
    f32 width;
    f32 delta;
    s32 counter;

    gauge = ship_status_gauge->gauge_24;
    max = gauge->max_24;
    current = gauge->current_28;
    target = gauge->target_2C;
    step = gauge->step_1C;
    counter = gauge->counter_20;
    if (current > max) {
        current = max;
    }
    if (current < 0.0f) {
        current = 0.0f;
    }
    if (target > max) {
        target = max;
    }
    if (target < 0.0f) {
        target = 0.0f;
    }
    width = gauge->width_34;
    delta = gauge->width_3C;
    if (gauge->mode_14 == 1) {
        switch (gauge->phase_18) {
        case 0:
            step = target - current;
            step /= 30.0f;
            width = 500.0f * (current / max);
            delta = 0.0f;
            gauge->step_1C = step;
            ship_status_gauge->gauge_24->phase_18 = 1;
            break;
        case 1:
            counter++;
            if ((f32)counter > 30.0f) {
                gauge->phase_18 = 2;
                current = target;
                counter = 0;
                step = 0.0f;
            }
            current += step;
            width = 500.0f * (current / max);
            delta = 0.0f;
            break;
        case 2:
            gauge->mode_14 = 0;
            break;
        }
        if (step >= 0.0f) {
            if (target < current) {
                current = target;
            }
        } else {
            if (target > current) {
                current = target;
            }
        }
    } else {
        width = 500.0f * (target / max);
        delta = 500.0f * ((current - target) / max);
    }
    ship_status_gauge->gauge_24->max_24 = max;
    ship_status_gauge->gauge_24->target_2C = target;
    ship_status_gauge->gauge_24->current_28 = current;
    ship_status_gauge->gauge_24->counter_20 = counter;
    if (width - (f32)(s16)width >= 0.5f) {
        ship_status_gauge->gauge_24->width_34 = 1.0f + (f32)(s16)width;
    } else {
        ship_status_gauge->gauge_24->width_34 = (f32)(s16)width;
    }
    if (delta - (f32)(s16)delta > 0.5f) {
        ship_status_gauge->gauge_24->width_3C = 1.0f + (f32)(s16)delta;
    } else {
        ship_status_gauge->gauge_24->width_3C = (f32)(s16)delta;
    }
    ship_status_gauge->gauge_24->color_30 = 0xFF20E820;
    ship_status_gauge->gauge_24->color_38 = 0xFFE82020;
}
