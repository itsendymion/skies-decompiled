/* Dispatch selection-screen creation, close request, and ten-frame motion. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct RuntimeObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    void *data_24;
} RuntimeObject;

typedef struct Interpolation4Record {
    u32 active;
    f32 start_x;
    f32 start_y;
    f32 start_z;
    f32 start_w;
    f32 end_x;
    f32 end_y;
    f32 end_z;
    f32 end_w;
    f32 step_x;
    f32 step_y;
    f32 step_z;
    f32 step_w;
    f32 current_x;
    f32 current_y;
    f32 current_z;
    f32 current_w;
    u32 duration;
    u32 elapsed;
    s32 delay;
} Interpolation4Record;

typedef struct RuntimeData {
    u32 value_00;
    u8 pad_04[0x06];
    s16 value_0A;
    u8 pad_0C[0x1C98 - 0x0C];
    Interpolation4Record interpolation_1C98;
} RuntimeData;

typedef struct SelectionState {
    s16 selected_00;
    u8 pad_02[0x72];
    s16 selected_74;
} SelectionState;

extern RuntimeObject *sonar_map_task;
extern RuntimeData *sonar_map_data;
extern void *sonar_map_sprite_data;
extern u16 sonar_map_open;
extern void *task_layer4;
extern SelectionState sonar_map_grid;

extern RuntimeObject *task_set_task(void *list, void (*callback)(void));
extern void sonar_map_task_step(void);
extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *dst, s32 value, u32 size);
extern void stepped_values_start_four(
    Interpolation4Record *record,
    u32 duration,
    s32 delay,
    f32 start_x,
    f32 start_y,
    f32 start_z,
    f32 start_w,
    f32 end_x,
    f32 end_y,
    f32 end_z,
    f32 end_w
);

s32 selection_screen_dispatch(s32 value) {
    RuntimeData *data;
    f32 zero;

    switch (value) {
    case 1:
        sonar_map_task = task_set_task(task_layer4, sonar_map_task_step);
        sonar_map_task->data_24 = arena_allocate_tracked(0x4D58);
        memset(sonar_map_task->data_24, 0, 0x4D58);
        sonar_map_task->state_19 = 0;
        sonar_map_data = sonar_map_task->data_24;
        sonar_map_sprite_data = (u8 *)sonar_map_data + 0x10;
        *(u32 *)sonar_map_data = 0;
        sonar_map_open = 1;
        break;
    case 2:
        sonar_map_task = task_set_task(task_layer4, sonar_map_task_step);
        sonar_map_task->data_24 = arena_allocate_tracked(0x4D58);
        memset(sonar_map_task->data_24, 0, 0x4D58);
        sonar_map_task->state_19 = 0;
        sonar_map_data = sonar_map_task->data_24;
        sonar_map_sprite_data = (u8 *)sonar_map_data + 0x10;
        *(u32 *)sonar_map_data = 1;
        sonar_map_open = 1;
        break;
    case 3:
        data = sonar_map_data;
        if (data != 0 && sonar_map_grid.selected_00 != 0) {
            sonar_map_grid.selected_74 = data->value_0A;
            sonar_map_task->state_19 = 3;
            sonar_map_grid.selected_00 = 0;
        }
        break;
    case 4:
        data = sonar_map_data;
        zero = 0.0f;
        {
        stepped_values_start_four(&data->interpolation_1C98, 10, 0,
                    data->interpolation_1C98.current_x,
                    data->interpolation_1C98.current_y,
                    zero, zero, zero, -224.0f, zero, zero);
        }
        break;
    case 5:
        data = sonar_map_data;
        zero = 0.0f;
        {
        stepped_values_start_four(&data->interpolation_1C98, 10, 0,
                    data->interpolation_1C98.current_x,
                    data->interpolation_1C98.current_y,
                    zero, zero, 200.0f, -224.0f, zero, zero);
        }
        break;
    }

    return 0;
}
