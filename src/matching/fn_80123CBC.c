typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipFieldToBattleTransitionTaskTask {
    u8 pad_00[0x14];
    u32 handle_14;
    u8 flags_18;
    u8 state_19;
} ShipFieldToBattleTransitionTaskTask;

extern s32 save_at_world_map;
extern s32 save_requested;
extern s32 card_menu_result;
extern s32 screen_fading;
extern void *task_layer0;
extern f32 lbl_8034A168;
extern s8 script_byte_variables[];
extern u8 party_route[];

extern s32 rumble_active_controller(void);
extern s32 rumble_stop_and_clear(s32 handle);
extern void fade_start_to_black(f32 value);
extern void fade_start_from_black(f32 value);
extern void camera_capture_target(void);
extern void sound_sequences_scale_master(s32 value);
extern void ship_battle_transition_hook_stub(void);
extern void card_menu_open_to_save(void *target, s32 value);
extern void task_set_index_limit(s32 value);
extern void sound_sequences_apply_levels(void);

void ship_field_to_battle_transition_task(ShipFieldToBattleTransitionTaskTask *task)
{
    s32 handle;
    s32 result;
    u16 value;

    if (task->state_19 > 1) {
        result = rumble_active_controller();
        if (result != -1) {
            handle = result;
            do {
                result = rumble_stop_and_clear(handle);
            } while (result != 0 && result != -2);
        }
    }
    switch (task->state_19) {
    case 0:
    case 0xFE:
        task->state_19 = 1;
    case 1:
        if (save_requested == 1) {
            fade_start_to_black(lbl_8034A168);
            task->state_19 = 2;
        }
        break;
    case 2:
        if (screen_fading != 1) {
            task->state_19 = 3;
        }
        break;
    case 3:
        camera_capture_target();
        sound_sequences_scale_master(-0x1F);
        ship_battle_transition_hook_stub();
        if (save_at_world_map == 1) {
            value = 0x3C;
        } else {
            value = (s16)script_byte_variables[0x2C];
        }
        card_menu_open_to_save(task_layer0, value);
        if (*(s32 *)(party_route + 4) != 99) {
            task_set_index_limit(task->handle_14);
        }
        task->state_19 = 4;
        break;
    case 4:
        if (card_menu_result == 1) {
            fade_start_from_black(lbl_8034A168);
            task->state_19 = 5;
        }
        camera_capture_target();
        break;
    case 5:
        sound_sequences_apply_levels();
        if (*(s32 *)(party_route + 4) != 99) {
            task_set_index_limit(0x7FFFFFFF);
        }
        save_requested = 0;
        task->state_19 = 1;
        break;
    case 0xFF:
        task->flags_18 |= 0x40;
        break;
    }
}
