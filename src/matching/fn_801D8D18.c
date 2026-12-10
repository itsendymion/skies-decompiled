typedef unsigned char u8;
typedef signed int s32;

typedef struct BootstrapResult {
    u8 pad_00[4];
    s32 value;
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1a[0x0a];
    BootstrapResult* result;
} BootstrapTask;

extern BootstrapTask* lbl_80347654;

s32 startup_sequence_result(void) {
    if (lbl_80347654->state == 7) {
        return lbl_80347654->result->value;
    }
    return -1;
}
