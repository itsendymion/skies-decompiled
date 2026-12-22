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
extern CallbackState video_constants;
extern char video_retrace_message[];

extern void video_report_hang(void);
extern void fn_8024C980(u8* active, u8* bp, u8* cp, u8* xf, u8* vcache);
extern u32 fn_8024CC34(void);
extern void OSReport(char* fmt, ...);

void video_retrace_callback(void) {
    u8 active;
    u8 bp;
    CallbackState state;
    u32 token;

    state.word0 = video_constants.word0;
    state.word1 = video_constants.word1;
    state.word2 = video_constants.word2;
    state.word3 = video_constants.word3;
    state.word4 = video_constants.word4;
    state.half5 = video_constants.half5;
    state.byte6 = video_constants.byte6;
    video_end_wait_retraces++;

    fn_8024C980(&active, &bp, &bp, &bp, &bp);
    token = fn_8024CC34();

    if (active != 0 && token == video_retrace_last_token) {
        gpu_stall_retrace_count++;
        if (gpu_stall_retrace_count >= 2) {
            if (devkit_report_enabled != 0) {
                OSReport(video_retrace_message, &state);
            }
            video_report_hang();
            for (;;) {}
        }
    } else {
        video_retrace_last_token = token;
        gpu_stall_retrace_count = 0;
    }
}
