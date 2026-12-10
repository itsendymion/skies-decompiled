typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801CBD48Entry {
    u8 pad_00[0x4C];
    void *buffer_4C;
    u8 pad_50[0x38];
    s32 state_88;
} Fn801CBD48Entry;

typedef struct Fn801CBD48Request {
    u8 pad_00[4];
    Fn801CBD48Entry *entry_04;
    u8 buffer_08[8];
    s32 result_10;
    s32 state_14;
    u8 pad_18[8];
    s32 flag_20;
} Fn801CBD48Request;

extern s32 loader_start_stepped(Fn801CBD48Entry *entry);

s32 file_request_step(Fn801CBD48Request *request) {
    s32 finished = 0;
    Fn801CBD48Entry *entry;
    s32 status;

    if (request->flag_20 == 1) {
        request->state_14 = 4;
    }
    entry = request->entry_04;
    if (entry != 0) {
        entry->state_88 = 5;
    }
    switch (request->state_14) {
    case 0:
        entry->buffer_4C = request->buffer_08;
        request->state_14 = 2;
        break;
    case 2:
        status = loader_start_stepped(entry);
        if (status == 3) {
            status = 1;
        } else if (status == 4) {
            status = 2;
        } else {
            status = 0;
        }
        if (status == 2) {
            request->result_10 = -1;
            request->state_14 = 4;
        }
        break;
    case 4:
        finished = 1;
        break;
    }
    return finished ? 2 : 1;
}
