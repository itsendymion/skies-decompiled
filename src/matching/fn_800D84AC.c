typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EncounterSceneTaskStartRuntimeState {
    u8 pad_00[0x84];
    u32 flags_84;
} EncounterSceneTaskStartRuntimeState;

typedef struct EncounterSceneTaskStartTask {
    u8 pad_00[0x24];
    u8 *payload_24;
} EncounterSceneTaskStartTask;

extern EncounterSceneTaskStartRuntimeState event_flag_bits;
extern s32 encounter_scheduler_state;
extern s32 field_menu_open;
extern s32 player_input_diverted;
extern s32 field_menu_allowed;
extern s32 ship_menu_open_to_map;
extern void *task_layer0;

extern void *texture_cache_find_record(s32 arg0);
extern s32 deferred_callback_register(void *callback, u32 arg1);
extern EncounterSceneTaskStartTask *task_create_payload_after_parent(void *parent, void *callback, s32 size);
extern void encounter_scene_frame_hook(void);
extern void worldmap_ship_menu_task(void *arg0);

s32 encounter_scene_task_start(s32 arg0) {
    s32 result = 0;
    EncounterSceneTaskStartTask *task;

    if (encounter_scheduler_state == 0 &&
        (event_flag_bits.flags_84 & 0x80000000U) == 0 &&
        field_menu_open == 0 &&
        player_input_diverted == 0) {
        if (texture_cache_find_record(0x1869E) != 0 &&
            deferred_callback_register(encounter_scene_frame_hook, 0) != 0) {
            task = task_create_payload_after_parent(task_layer0, worldmap_ship_menu_task, 0x44);
            if (task != 0) {
                task->payload_24 = (u8 *)task + 0x28;
                field_menu_allowed = 0;
                player_input_diverted = 1;
                ship_menu_open_to_map = arg0;
                result = 1;
            }
        }
    }

    return result;
}
