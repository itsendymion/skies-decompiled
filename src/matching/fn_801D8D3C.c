typedef unsigned char u8;

typedef struct BootstrapTask {
    u8 pad_00[0x19];
    u8 state;
} BootstrapTask;

extern BootstrapTask* lbl_80347660;

void title_menu_request_end(void) {
    if (lbl_80347660 != 0) {
        lbl_80347660->state = 10;
    }
}
