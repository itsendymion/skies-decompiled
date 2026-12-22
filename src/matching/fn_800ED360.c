typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SonarMapModeDispatchState {
    u8 pad_00[0x0A];
    s16 active_0A;
    s16 mode_0C;
} SonarMapModeDispatchState;

typedef struct SonarMapModeDispatchOwner {
    u8 pad_00[0x19];
    u8 state_19;
} SonarMapModeDispatchOwner;

typedef struct SonarMapModeDispatchSelection {
    s16 active_00;
    u8 pad_02[0x02];
    s16 horizontal_04;
    s16 vertical_06;
    u8 pad_08[0x24];
    u8 table_2C[8][9];
    s16 saved_74;
} SonarMapModeDispatchSelection;

extern SonarMapModeDispatchState *sonar_map_data;
extern SonarMapModeDispatchOwner *sonar_map_task;
extern SonarMapModeDispatchSelection sonar_map_grid;
extern u8 event_flag_bits[];
extern const char sonar_map_entry_name1[6];
extern const char sonar_map_entry_name2[6];
extern const char sonar_map_entry_name3[6];
extern const char sonar_map_entry_name4[7];

extern void *script_entry_select_name(const char *name);

static inline void MarkSelection(void)
{
    s16 horizontal;
    s16 vertical;

    horizontal = sonar_map_grid.horizontal_04;
    vertical = sonar_map_grid.vertical_06;
    sonar_map_grid.table_2C[horizontal][vertical] |= 0x40;
}

void sonar_map_mode_dispatch(void)
{
    if (sonar_map_data->active_0A != 0 &&
        ((*(u32 *)(event_flag_bits + 0xCC)) & 0x80000000U) == 0) {
        switch (sonar_map_data->mode_0C) {
        case 0:
            script_entry_select_name(sonar_map_entry_name1);
            if (sonar_map_data != 0 && sonar_map_grid.active_00 != 0) {
                sonar_map_grid.saved_74 = sonar_map_data->active_0A;
                sonar_map_task->state_19 = 3;
                sonar_map_grid.active_00 = 0;
            }
            sonar_map_data->mode_0C = -1;
            MarkSelection();
            break;
        case 1:
            script_entry_select_name(sonar_map_entry_name2);
            sonar_map_data->mode_0C = -1;
            MarkSelection();
            break;
        case 2:
            script_entry_select_name(sonar_map_entry_name3);
            sonar_map_data->mode_0C = -1;
            MarkSelection();
            break;
        case 3:
            script_entry_select_name(sonar_map_entry_name4);
            if (sonar_map_data != 0 && sonar_map_grid.active_00 != 0) {
                sonar_map_grid.saved_74 = sonar_map_data->active_0A;
                sonar_map_task->state_19 = 3;
                sonar_map_grid.active_00 = 0;
            }
            sonar_map_data->mode_0C = -1;
            break;
        default:
            sonar_map_data->active_0A = 0;
            sonar_map_task->state_19 = 1;
            break;
        }
    }
}
