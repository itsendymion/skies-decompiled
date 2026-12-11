typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SonarMapTaskStepOwner {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
} SonarMapTaskStepOwner;

typedef struct SonarMapTaskStepTween {
    u8 pad_00[0x50];
} SonarMapTaskStepTween;

typedef struct SonarMapTaskStepSlot {
    u8 active_00;
    u8 pad_01;
    u16 value_02;
} SonarMapTaskStepSlot;

typedef struct SonarMapTaskStepState {
    u8 pad_00[0x0A];
    s16 active_0A;
    u8 pad_0C[0x2058 - 0x0C];
    SonarMapTaskStepTween tweens_2058[8][9];
    u8 pad_36D8[0x4C38 - 0x36D8];
    SonarMapTaskStepSlot slots_4C38[8][9];
} SonarMapTaskStepState;

typedef struct SonarMapTaskStepResource {
    u8 pad_00[0x20];
    void *table_20;
} SonarMapTaskStepResource;

typedef struct SonarMapTaskStepHandle {
    u8 pad_00[4];
    SonarMapTaskStepResource *resource_04;
} SonarMapTaskStepHandle;

extern s16 sonar_map_open;
extern SonarMapTaskStepHandle *sonar_map_model;
extern SonarMapTaskStepState *sonar_map_data;
extern SonarMapTaskStepOwner *sonar_map_task;

extern void sonar_map_setup(void);
extern void sonar_map_sprites_setup(void);
extern void sonar_map_mode_dispatch(void);
extern s16 sonar_map_lock_mode(void);
extern void stepped_values_start_one(SonarMapTaskStepTween *, u32, s32, f32, f32);
extern s32 texture_cache_release_list(void *, s32);
extern void arena_free_list0_clone(void *);

static inline void fn_800EB754_reset(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 9; j++) {
            if (sonar_map_data->slots_4C38[i][j].active_00 != 0) {
                sonar_map_data->slots_4C38[i][j].active_00 = 0;
                sonar_map_data->slots_4C38[i][j].value_02 = 0;
                stepped_values_start_one(&sonar_map_data->tweens_2058[i][j], 1, 0, 0.8f, 0.8f);
            }
        }
    }
}

void sonar_map_task_step(void)
{
    s16 result;

    sonar_map_open = 0;
    switch (sonar_map_task->state_19) {
    case 0:
    case 0xFE:
        sonar_map_setup();
        sonar_map_sprites_setup();
        sonar_map_task->state_19 = 1;
        sonar_map_open = 1;
        break;
    case 1:
    case 2:
        sonar_map_mode_dispatch();
        result = sonar_map_lock_mode();
        if (result != 2) {
            if (result == 4) {
                sonar_map_task->state_19 = 3;
            }
        }
        sonar_map_open = 1;
        break;
    case 3:
        sonar_map_data->active_0A = 0;
        fn_800EB754_reset();
        if (sonar_map_model != 0) {
            texture_cache_release_list(sonar_map_model->resource_04->table_20, 1);
            arena_free_list0_clone(sonar_map_model);
            sonar_map_model = 0;
        }
        sonar_map_open = 1;
        sonar_map_task->state_19 = 4;
        break;
    case 4:
    case 0xFF:
        sonar_map_task->flags_18 |= 0x40;
        break;
    }
}
