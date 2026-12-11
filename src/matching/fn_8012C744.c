typedef unsigned char u8;

typedef struct ShipCommandWheelTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
} ShipCommandWheelTaskState;

extern void ship_command_wheel_load_resources(void);
extern void ship_command_wheel_layout(void);
extern int ship_command_wheel_resource_step(ShipCommandWheelTaskState *state);

void ship_command_wheel_task(ShipCommandWheelTaskState *state) {
    switch (state->state_19) {
    case 0:
    case 0xFE:
        ship_command_wheel_load_resources();
        ship_command_wheel_layout();
        state->state_19 = 1;
        break;
    case 1:
        if (ship_command_wheel_resource_step(state) == 0) {
            state->state_19 = 2;
        }
        break;
    case 2:
        state->state_19 = 0xFF;
        break;
    case 0xFF:
        state->flags_18 |= 0x40;
        break;
    }
}
