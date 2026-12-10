typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8022B8BCDispatch {
    u8 pad_00[0x08];
    s32 payload_08;
} Fn8022B8BCDispatch;

extern u8 event_flag_bits[];
extern Fn8022B8BCDispatch lbl_802F92D8;

extern s32 rumble_default_channel(void);
extern void *ship_handle_sequence_task_create(s32 handle, Fn8022B8BCDispatch *source);

void storage_screen_send_script_payload(s32 mode, s32 payload) {
    s32 handle;

    if ((*(u32*)(event_flag_bits + 0x88) & 0x10) != 0) {
        handle = rumble_default_channel();

        switch (mode) {
            case 0:
                lbl_802F92D8.payload_08 = payload;
                ship_handle_sequence_task_create(handle, &lbl_802F92D8);
                break;
            case 1:
                lbl_802F92D8.payload_08 = payload;
                ship_handle_sequence_task_create(handle, &lbl_802F92D8);
                break;
            default:
                lbl_802F92D8.payload_08 = payload;
                ship_handle_sequence_task_create(handle, &lbl_802F92D8);
                break;
        }
    }
}
