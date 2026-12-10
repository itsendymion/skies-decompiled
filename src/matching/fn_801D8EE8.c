typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;

typedef struct BootstrapResult {
    u8 field_00;
    s8 terminal_result;
    u8 pad_02[3];
    s8 active_result;
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1a[0x0a];
    BootstrapResult* result;
} BootstrapTask;

extern BootstrapTask* lbl_80347660;

s32 title_menu_choice(void) {
    if (lbl_80347660->state == 10) {
        return lbl_80347660->result->terminal_result;
    }
    return lbl_80347660->result->active_result;
}
