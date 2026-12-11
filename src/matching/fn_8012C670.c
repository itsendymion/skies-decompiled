typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct ShipCommandWheelCreateTaskInner {
    u8 field_00;
    u8 field_01;
    u8 pad_02[4];
    s8 field_06;
    u8 pad_07[0x49];
    int field_50;
    f32 field_54;
    f32 field_58;
    u8 field_5c;
    u8 field_5d;
} ShipCommandWheelCreateTaskInner;

typedef struct ShipCommandWheelCreateTaskRoot {
    u8 pad_00[0x24];
    ShipCommandWheelCreateTaskInner *inner;
} ShipCommandWheelCreateTaskRoot;

extern void *task_layer4;
extern ShipCommandWheelCreateTaskRoot *ship_command_wheel;
extern const f32 lbl_8034A430;
extern const f32 lbl_8034A434;

extern ShipCommandWheelCreateTaskRoot *task_set_task(void *, void (*)(void *));
extern ShipCommandWheelCreateTaskInner *arena_allocate_tracked(int);
extern void ship_command_wheel_task(void *);

void ship_command_wheel_create_task(void) {
    ship_command_wheel = task_set_task(task_layer4, ship_command_wheel_task);
    ship_command_wheel->inner = arena_allocate_tracked(0x6c);

    if (ship_command_wheel != 0) {
        ship_command_wheel->inner->field_00 = 1;
    }
    if (ship_command_wheel != 0) {
        ship_command_wheel->inner->field_01 = 0;
    }
    if (ship_command_wheel != 0) {
        ship_command_wheel->inner->field_06 = -1;
    }

    ship_command_wheel->inner->field_54 = lbl_8034A430;
    ship_command_wheel->inner->field_58 = lbl_8034A434;
    ship_command_wheel->inner->field_5c = 3;
    ship_command_wheel->inner->field_5d = 3;
    ship_command_wheel->inner->field_50 = 0;
}
