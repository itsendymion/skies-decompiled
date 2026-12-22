typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StorageScreenSendScriptPayloadDispatch {
    u8 pad_00[0x08];
    s32 payload_08;
} StorageScreenSendScriptPayloadDispatch;

extern u8 event_flag_bits[];
extern StorageScreenSendScriptPayloadDispatch storage_rumble_sequence;

extern s32 rumble_default_channel(void);
extern void *ship_handle_sequence_task_create(s32 handle, StorageScreenSendScriptPayloadDispatch *source);

void storage_screen_send_script_payload(s32 mode, s32 payload) {
    s32 handle;

    if ((*(u32*)(event_flag_bits + 0x88) & 0x10) != 0) {
        handle = rumble_default_channel();

        switch (mode) {
            case 0:
                storage_rumble_sequence.payload_08 = payload;
                ship_handle_sequence_task_create(handle, &storage_rumble_sequence);
                break;
            case 1:
                storage_rumble_sequence.payload_08 = payload;
                ship_handle_sequence_task_create(handle, &storage_rumble_sequence);
                break;
            default:
                storage_rumble_sequence.payload_08 = payload;
                ship_handle_sequence_task_create(handle, &storage_rumble_sequence);
                break;
        }
    }
}
