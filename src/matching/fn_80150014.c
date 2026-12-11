typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ShipCameraPushPoseHistoryInts {
    s32 a;
    s32 b;
    s32 c;
} ShipCameraPushPoseHistoryInts;

typedef struct ShipCameraPushPoseHistoryInput {
    Vec3 position;
    ShipCameraPushPoseHistoryInts values;
} ShipCameraPushPoseHistoryInput;

typedef struct ShipCameraPushPoseHistoryHistory {
    Vec3 position_00;
    ShipCameraPushPoseHistoryInts values_0C;
    f32 timer_18;
    Vec3 direction_1C;
    Vec3 previous_direction_28;
    Vec3 previous_position_34;
    ShipCameraPushPoseHistoryInts previous_values_40;
} ShipCameraPushPoseHistoryHistory;

typedef struct ShipCameraPushPoseHistoryCamera {
    s32 current_00;
    s32 previous_04;
    s32 field_08;
    s32 cooldown_0C;
    u8 *entries_10;
    u8 pad_14[0x200];
    Vec3 out_position_214;
    ShipCameraPushPoseHistoryInts out_values_220;
    f32 out_22C;
} ShipCameraPushPoseHistoryCamera;

typedef struct ShipCameraPushPoseHistoryState {
    u8 pad_00[0x18];
    s32 selected_18;
} ShipCameraPushPoseHistoryState;

extern ShipCameraPushPoseHistoryHistory ship_camera_pose_history;
extern void *ship_camera_pose_entry;
extern ShipCameraPushPoseHistoryCamera *ship_camera_manager;
extern ShipCameraPushPoseHistoryState *ship_camera_selection;
extern void *ship_camera_table_entries;
extern void *ship_auto_camera_table;
extern const f32 lbl_8034A7E0;

extern s32 ship_route_advance_progress(ShipCameraPushPoseHistoryState *state);
extern void ship_camera_init_current_entry(ShipCameraPushPoseHistoryState *state, void *table, void *extra);
extern void ship_camera_save_working_block(void *object);
extern void ship_camera_state_clear_word_168(void *object);
extern void ship_camera_track_step(void *object, s32 mode);
extern void ship_blend_three_angles(ShipCameraPushPoseHistoryCamera *manager);

static inline void select_entry(void) {
    ShipCameraPushPoseHistoryCamera *manager;
    u8 *entry;
    s32 selected;

    ship_camera_init_current_entry(ship_camera_selection, ship_camera_table_entries, ship_auto_camera_table);
    selected = ship_camera_selection->selected_18;
    manager = ship_camera_manager;
    manager->previous_04 = manager->current_00;
    manager->current_00 = selected;
    if (manager->previous_04 != manager->current_00) {
        if (manager->current_00 != 0) {
            entry = manager->entries_10 + manager->current_00 * 0x214;
            ship_camera_save_working_block(entry + 0x20);
            ship_camera_state_clear_word_168(entry + 0x20);
        }
        manager->cooldown_0C = 0;
        manager->field_08 = 0;
    } else {
        manager->cooldown_0C = 0;
        manager->field_08 = 0;
        manager->previous_04 = 0;
    }
}

void ship_camera_push_pose_history(ShipCameraPushPoseHistoryInput *input, f32 *out, const Vec3 *direction) {
    ShipCameraPushPoseHistoryCamera *manager;

    ship_camera_pose_history.previous_direction_28.x = ship_camera_pose_history.direction_1C.x;
    ship_camera_pose_history.previous_direction_28.y = ship_camera_pose_history.direction_1C.y;
    ship_camera_pose_history.previous_direction_28.z = ship_camera_pose_history.direction_1C.z;
    ship_camera_pose_history.direction_1C.x = direction->x;
    ship_camera_pose_history.direction_1C.y = direction->y;
    ship_camera_pose_history.direction_1C.z = direction->z;
    ship_camera_pose_history.previous_position_34.x = ship_camera_pose_history.position_00.x;
    ship_camera_pose_history.previous_position_34.y = ship_camera_pose_history.position_00.y;
    ship_camera_pose_history.previous_position_34.z = ship_camera_pose_history.position_00.z;
    ship_camera_pose_history.position_00.x = input->position.x;
    ship_camera_pose_history.position_00.y = input->position.y;
    ship_camera_pose_history.position_00.z = input->position.z;
    ship_camera_pose_history.previous_values_40.a = ship_camera_pose_history.values_0C.a;
    ship_camera_pose_history.previous_values_40.b = ship_camera_pose_history.values_0C.b;
    ship_camera_pose_history.previous_values_40.c = ship_camera_pose_history.values_0C.c;
    ship_camera_pose_history.values_0C.a = input->values.a;
    ship_camera_pose_history.values_0C.b = input->values.b;
    ship_camera_pose_history.values_0C.c = input->values.c;
    ship_camera_pose_history.timer_18 = lbl_8034A7E0;

    if (ship_route_advance_progress(ship_camera_selection) != 0) {
        select_entry();
    }

    manager = ship_camera_manager;
    if (manager->cooldown_0C != 0) {
        manager->cooldown_0C--;
    }
    if (manager->current_00 != 0) {
        ship_camera_track_step(manager->entries_10 + manager->current_00 * 0x214 + 0x20, 1);
    }
    if (manager->previous_04 != 0) {
        ship_camera_track_step(manager->entries_10 + manager->previous_04 * 0x214 + 0x20, 1);
    }
    ship_camera_pose_entry = ship_camera_manager->entries_10 + ship_camera_manager->current_00 * 0x214 + 0x20;
    ship_blend_three_angles(ship_camera_manager);
    input->position.x = ship_camera_manager->out_position_214.x;
    input->position.y = ship_camera_manager->out_position_214.y;
    input->position.z = ship_camera_manager->out_position_214.z;
    input->values.a = ship_camera_manager->out_values_220.a;
    input->values.b = ship_camera_manager->out_values_220.b;
    input->values.c = ship_camera_manager->out_values_220.c;
    *out = ship_camera_manager->out_22C;
}
