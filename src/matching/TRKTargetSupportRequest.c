typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKEvent {
    u8 data[12];
} TRKEvent;

typedef struct ProcessorState {
    u32 GPR[32];
} ProcessorState;

extern ProcessorState gTRKCPUState;

extern void fn_80253468(TRKEvent *event, u8 type);
extern void fn_80253480(TRKEvent *event);
extern int fn_80257148(u32 handle, u32 *position, u8 mode, u8 *io_result);
extern int fn_802572D8(u32 handle, u8 *io_result);
extern int fn_802573F8(char *name, u8 mode, u32 *handle, u8 *io_result);
extern int fn_80257744(u32 handle, u8 *data, u32 *length, u8 *io_result,
                      int need_reply, int read);
extern void fn_80257AF8(u32 address, u32 size);

int TRKTargetSupportRequest(void) {
    int error;
    u32 position;
    u32 *length;
    u32 command;
    TRKEvent event;
    u8 io_result;
    command = (u8)gTRKCPUState.GPR[3];
    if (command != 0xD1 && command != 0xD0 && command != 0xD2 &&
        command != 0xD3 && command != 0xD4) {
        fn_80253468(&event, 4);
        fn_80253480(&event);
        return 0;
    }

    if (command == 0xD2) {
        error = fn_802573F8((char *)gTRKCPUState.GPR[4],
                            (u8)gTRKCPUState.GPR[5],
                            (u32 *)gTRKCPUState.GPR[6], &io_result);
        if (io_result == 0 && error != 0) {
            io_result = 1;
        }
        gTRKCPUState.GPR[3] = io_result;
    } else if (command == 0xD3) {
        error = fn_802572D8(gTRKCPUState.GPR[4], &io_result);
        if (io_result == 0 && error != 0) {
            io_result = 1;
        }
        gTRKCPUState.GPR[3] = io_result;
    } else if (command == 0xD4) {
        position = *(u32 *)gTRKCPUState.GPR[5];
        error = fn_80257148(gTRKCPUState.GPR[4], &position,
                            (u8)gTRKCPUState.GPR[6], &io_result);
        if (io_result == 0 && error != 0) {
            io_result = 1;
        }
        gTRKCPUState.GPR[3] = io_result;
        *(u32 *)gTRKCPUState.GPR[5] = position;
    } else {
        length = (u32 *)gTRKCPUState.GPR[5];
        error = fn_80257744((u8)gTRKCPUState.GPR[4],
                            (u8 *)gTRKCPUState.GPR[6], length, &io_result, 1,
                            command == 0xD1);
        if (io_result == 0 && error != 0) {
            io_result = 1;
        }
        gTRKCPUState.GPR[3] = io_result;
        if (command == 0xD1) {
            fn_80257AF8(gTRKCPUState.GPR[6], *length);
        }
    }

    *(u32 *)((u8 *)&gTRKCPUState + 0x80) += 4;
    return error;
}
