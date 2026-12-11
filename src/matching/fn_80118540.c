typedef signed int s32;
typedef float f32;

typedef struct RouteCommandResetState {
    s32 value_00;
    s32 limit_04;
    f32 values_08[6];
} RouteCommandResetState;

extern RouteCommandResetState placement_command_block;
extern const f32 lbl_80349E90;

void route_command_reset(void) {
    placement_command_block.value_00 = 0;
    placement_command_block.limit_04 = 0x7FFFFFFF;
    placement_command_block.values_08[0] = lbl_80349E90;
    placement_command_block.values_08[1] = lbl_80349E90;
    placement_command_block.values_08[2] = lbl_80349E90;
    placement_command_block.values_08[3] = lbl_80349E90;
    placement_command_block.values_08[4] = lbl_80349E90;
    placement_command_block.values_08[5] = lbl_80349E90;
}
