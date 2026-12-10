typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80245990Context {
    int state_00;
    int status_04;
    char pad_08[4];
    u32 block_size_0c;
} Fn80245990Context;

typedef struct Fn80245990Descriptor {
    char pad_00[6];
    u16 block_count_06;
} Fn80245990Descriptor;

typedef struct Fn80245990Record {
    char pad_00[8];
    u8 marker_08;
    char pad_09[0x40 - 9];
} Fn80245990Record;

int fn_80245844(int index, void **out_context);
Fn80245990Descriptor *fn_802470C0(Fn80245990Context *context);
Fn80245990Record *fn_802474C4(Fn80245990Context *context);
u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);

int fn_80245990(int index, u32 *out_block_bytes, u32 *out_free_records) {
    Fn80245990Context *context;
    Fn80245990Descriptor *descriptor;
    Fn80245990Record *records;
    Fn80245990Record *record;
    Fn80245990Context *locked_context;
    /* Reserves the original 0x30-byte frame shape without emitted accesses. */
    volatile u32 stack_pad;
    u32 enabled;
    u32 slot;
    int status;

    status = fn_80245844(index, (void **)&context);
    if (status < 0) {
        return status;
    }

    descriptor = fn_802470C0(context);
    records = fn_802474C4(context);

    if (descriptor == 0 || records == 0) {
        locked_context = context;
        enabled = OSDisableInterrupts();
        if (locked_context->state_00 != 0) {
            locked_context->status_04 = -6;
        } else if (locked_context->status_04 == -1) {
            locked_context->status_04 = -6;
        }
        OSRestoreInterrupts(enabled);
        return -6;
    }

    if (out_block_bytes != 0) {
        *out_block_bytes = context->block_size_0c * descriptor->block_count_06;
    }

    if (out_free_records != 0) {
        *out_free_records = 0;
        slot = 0;
        record = records;
        while ((u16)slot < 0x7f) {
            if (record->marker_08 == 0xff) {
                *out_free_records = *out_free_records + 1;
            }
            record++;
            slot++;
        }
    }

    locked_context = context;
    enabled = OSDisableInterrupts();
    if (locked_context->state_00 != 0) {
        locked_context->status_04 = 0;
    } else if (locked_context->status_04 == -1) {
        locked_context->status_04 = 0;
    }
    OSRestoreInterrupts(enabled);

    return 0;
}
