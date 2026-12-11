typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldMenuOpenerTaskTask {
    u8 pad_00[0x14];
    void *payload_14;
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *inner_24;
} FieldMenuOpenerTaskTask;

typedef struct FieldMenuOpenerTaskController {
    u8 pad_00[8];
    u32 flags_08;
} FieldMenuOpenerTaskController;

typedef struct FieldMenuOpenerTaskMenu {
    u8 pad_000[0x34C];
    f32 scale_34C;
    f32 scale_350;
    f32 scale_354;
    f32 scale_358;
} FieldMenuOpenerTaskMenu;

extern FieldMenuOpenerTaskTask *lbl_803470FC;
extern s32 lbl_80347154;
extern s32 player_control_locked;
extern u8 event_flag_bits[];
extern s32 screen_fading;
extern s32 field_menu_allowed;
extern s32 lbl_803473E0;
extern s32 field_menu_open;
extern FieldMenuOpenerTaskController *pad_record_table[];
extern const f32 lbl_8034B470;
extern const f32 lbl_8034B474;
extern s32 lbl_80347130;
extern s32 lbl_8034712C;
extern u32 lbl_80308088[27];
extern u32 lbl_8034714C[2];
extern s8 script_byte_variables[];
extern s8 game_progress[];
extern s32 lbl_8034713C;
extern void *lbl_80347100;
extern FieldMenuOpenerTaskMenu menu_screen_table;
extern s32 lbl_80347128;
extern s32 field_fog_enabled;
extern const char lbl_802B45F0[];

extern s32 camera_kind_current(void);
extern void fade_start_to_black(f32 value);
extern void fade_start_from_black(f32 value);
extern s32 rumble_active_controller(void);
extern s32 rumble_stop_and_clear(s32 handle);
extern void sound_sequences_scale_master(s32 value);
extern void camera_save_view(void);
extern void camera_capture_target(void);
extern void ship_equipment_remove_from_inventory(void);
extern void ship_equipment_add_to_inventory(void);
extern void task_set_index_limit(void *value);
extern void route_manager_create(void);
extern void *archive_queue_read(const char *path);
extern void play_time_pause(void);
extern s32 field_menu_ship_target_available(void);
extern void field_menu_recompute_ship_stats(void);
extern s32 archive_read_completed(void *resource);
extern void field_menu_load_archive(void);
extern void menu_sprite_model_load(void);
extern FieldMenuOpenerTaskTask *task_create_after_parent(FieldMenuOpenerTaskTask *parent, void (*callback)(FieldMenuOpenerTaskTask *));
extern void field_menu_screen_task(FieldMenuOpenerTaskTask *task);
extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *destination, s32 value, u32 size);
extern void field_menu_seed_sound_mode(void);
extern void settings_refresh_option_bytes(void);
extern void draw_context_init_default(void *record);
extern s32 draw_context_push(void *record);
extern void camera_restore_view(void);
extern void sound_request_stop_by_id(u32 handle);
extern void sound_sequences_apply_levels(void);
extern void menu_sprite_model_release(void);
extern void field_menu_release_archive(void);
extern void play_time_resume(void);
extern void field_menu_apply_sound_mode(void);
extern void draw_context_pop(s32 mode);
extern void draw_context_reapply_full(void);
extern void route_manager_request_end(void);
extern void task_release(FieldMenuOpenerTaskTask *task);

void field_menu_opener_task(FieldMenuOpenerTaskTask *task)
{
    u32 record[10];
    u32 handle;
    s32 status;
    s32 i;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        lbl_803470FC = 0;
        task->state_19 = 1;
        lbl_80347154 = 0;
        break;
    case 1:
        if (player_control_locked == 1) {
            break;
        }
        if (*(u32 *)(event_flag_bits + 0x84) & 0x80000000) {
            break;
        }
        if ((s8)camera_kind_current() == 0x0C) {
            break;
        }
        if (screen_fading == 1) {
            break;
        }
        if (field_menu_allowed != 1) {
            break;
        }
        if (!(pad_record_table[lbl_80347154]->flags_08 & 0x400)) {
            break;
        }
        fade_start_to_black(lbl_8034B470);
        lbl_80347130 = 0;
        lbl_8034712C = 0;
        status = rumble_active_controller();
        if (status != -1) {
            handle = status;
            do {
                status = rumble_stop_and_clear(handle);
                if (status == 0) {
                    break;
                }
            } while (status != -2);
        }
        sound_sequences_scale_master(-0x1F);
        for (i = 0; i < 27; i++) {
            lbl_80308088[i] = 0;
        }
        lbl_8034714C[0] = 0;
        lbl_8034714C[1] = 0;
        camera_save_view();
        camera_capture_target();
        if ((script_byte_variables[6] == 0x0C || (script_byte_variables[6] >= 0 && script_byte_variables[6] <= 4)) &&
            game_progress[0x328] == 0) {
            ship_equipment_remove_from_inventory();
        }
        task_set_index_limit(task->payload_14);
        field_menu_open = 1;
        lbl_8034713C = 0;
        route_manager_create();
        lbl_80347100 = archive_queue_read(lbl_802B45F0);
        play_time_pause();
        if (field_menu_ship_target_available() != 0) {
            field_menu_recompute_ship_stats();
        }
        task->state_19 = 3;
        break;
    case 3:
        if (screen_fading != 1 && archive_read_completed(lbl_80347100) == 1) {
            fade_start_from_black(lbl_8034B470);
            field_menu_load_archive();
            menu_sprite_model_load();
            lbl_803470FC = task_create_after_parent(task, field_menu_screen_task);
            lbl_803470FC->inner_24 = arena_allocate_tracked(4);
            *(FieldMenuOpenerTaskMenu **)lbl_803470FC->inner_24 = &menu_screen_table;
            memset(&menu_screen_table, 0, 0x35C);
            menu_screen_table.scale_34C = lbl_8034B474;
            menu_screen_table.scale_350 = lbl_8034B474;
            menu_screen_table.scale_354 = lbl_8034B474;
            menu_screen_table.scale_358 = lbl_8034B474;
            lbl_80347128 = 0;
            rumble_stop_and_clear(0);
            field_menu_seed_sound_mode();
            settings_refresh_option_bytes();
            field_fog_enabled = 0;
            draw_context_init_default(record);
            draw_context_push(record);
            task->state_19 = 4;
        }
        camera_capture_target();
        break;
    case 4:
        if (screen_fading != 1) {
            task->state_19 = 5;
        }
        camera_capture_target();
        break;
    case 5:
        if ((player_control_locked == 1 || (pad_record_table[lbl_80347154]->flags_08 & 0x400)) && lbl_803473E0 == 1) {
            fade_start_to_black(lbl_8034B470);
            task->state_19 = 6;
        }
        camera_capture_target();
        break;
    case 6:
        if (screen_fading != 1) {
            lbl_803470FC->state_19 = 3;
            lbl_803470FC = 0;
            fade_start_from_black(lbl_8034B470);
            task->state_19 = 7;
            camera_restore_view();
            camera_capture_target();
        } else {
            camera_capture_target();
        }
        break;
    case 7:
        task_set_index_limit((void *)0x7FFFFFFF);
        for (i = 0; i < 27; i++) {
            if (lbl_80308088[i] != 0) {
                sound_request_stop_by_id(lbl_80308088[i]);
                lbl_80308088[i] = 0;
            }
        }
        for (i = 0; i < 2; i++) {
            if (lbl_8034714C[i] != 0) {
                sound_request_stop_by_id(lbl_8034714C[i]);
                lbl_8034714C[i] = 0;
            }
        }
        sound_sequences_apply_levels();
        player_control_locked = 0;
        field_menu_open = 0;
        menu_sprite_model_release();
        field_menu_release_archive();
        if ((script_byte_variables[6] == 0x0C || (script_byte_variables[6] >= 0 && script_byte_variables[6] <= 4)) &&
            game_progress[0x328] == 0) {
            ship_equipment_add_to_inventory();
        }
        play_time_resume();
        rumble_stop_and_clear(0);
        field_menu_apply_sound_mode();
        draw_context_pop(0);
        draw_context_reapply_full();
        route_manager_request_end();
        task->state_19 = 1;
        break;
    case 0xFF:
        if (lbl_803470FC != 0) {
            task_release(lbl_803470FC);
        }
        task->flags_18 |= 0x40;
        break;
    case 2:
        break;
    }
}
