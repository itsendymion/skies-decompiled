typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CallbackState {
    u32 word0;
    u32 word1;
    u32 word2;
    u32 word3;
    u32 word4;
    u16 half5;
    u8 byte6;
} CallbackState;

extern int devkit_report_enabled;
extern u32 gpu_stall_retrace_count;
extern u32 video_retrace_last_token;
extern u32 video_end_wait_retraces;
extern CallbackState lbl_802C41E0;
extern char lbl_802C428C[];

extern void video_report_hang(void);
extern void fn_8024C980(u8* active, u8* bp, u8* cp, u8* xf, u8* vcache);
extern u32 fn_8024CC34(void);
extern void OSReport(char* fmt, ...);

void video_retrace_callback(void) {
    u8 active;
    u8 bp;
    CallbackState state;
    u32 token;

    state.word0 = lbl_802C41E0.word0;
    state.word1 = lbl_802C41E0.word1;
    state.word2 = lbl_802C41E0.word2;
    state.word3 = lbl_802C41E0.word3;
    state.word4 = lbl_802C41E0.word4;
    state.half5 = lbl_802C41E0.half5;
    state.byte6 = lbl_802C41E0.byte6;
    video_end_wait_retraces++;

    fn_8024C980(&active, &bp, &bp, &bp, &bp);
    token = fn_8024CC34();

    if (active != 0 && token == video_retrace_last_token) {
        gpu_stall_retrace_count++;
        if (gpu_stall_retrace_count >= 2) {
            if (devkit_report_enabled != 0) {
                OSReport(lbl_802C428C, &state);
            }
            video_report_hang();
            for (;;) {}
        }
    } else {
        video_retrace_last_token = token;
        gpu_stall_retrace_count = 0;
    }
}
