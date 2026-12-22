typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct BootstrapResult {
    u8 state;
    u8 pad_01[3];
    s32 value;
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1a[0x0a];
    BootstrapResult* result;
} BootstrapTask;

extern char startup_disc_directory;
extern f32 lbl_8034BE50;
extern s32 screen_fading;
extern s32 card_menu_result;
extern void* task_layer4;
extern BootstrapResult* startup_state;
extern BootstrapTask* startup_task;

extern void card_menu_open_to_load(void* owner, s32 value);
extern void fade_set_black_now(void);
extern void fade_start_from_black(f32 value);
extern void fade_start_to_black(f32 value);
extern int disc_change_directory(char* path);
extern void disc_change_to_saved_directory(void);
extern void capture_release_texture(void);
extern void capture_find_or_setup_texture(s32 value);

void startup_sequence_step(void) {
    BootstrapTask* task;

    task = startup_task;
    switch (task->state) {
    case 0:
    case 0xFE:
        disc_change_directory(&startup_disc_directory);
        capture_find_or_setup_texture(0);
        startup_state->state = 0;
        fade_set_black_now();
        task->state = 3;
        break;
    case 1:
        fade_start_from_black(lbl_8034BE50);
        task->state = 2;
        break;
    case 2:
        if (screen_fading != 1) {
            task->state = 3;
        }
        break;
    case 3:
        card_menu_open_to_load(task_layer4, 1);
        task->state = 4;
        break;
    case 4:
        if (card_menu_result != 0) {
            if (card_menu_result == 1) {
                task->result->value = 0;
            } else {
                task->result->value = 1;
            }
            task->state = 7;
        }
        break;
    case 5:
        fade_start_to_black(lbl_8034BE50);
        task->state = 6;
        break;
    case 6:
        if (screen_fading != 1) {
            task->state = 7;
        }
        break;
    case 7:
        capture_release_texture();
        disc_change_to_saved_directory();
        task->state = 8;
        break;
    case 8:
    case 0xFF:
        task->flags |= 0x40;
        break;
    }
}
