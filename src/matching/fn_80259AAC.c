typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;

typedef struct TRKInputBuffer {
    s32 input_pending;
    s32 position;
    s32 length;
    s32 unused;
    u8 data[0x110A];
} TRKInputBuffer;

typedef struct DBCommTable {
    void *initialize_func;
    void *initinterrupts_func;
    s32 (*peek_func)(void);
    s32 (*read_func)(u8 *buffer, s32 length);
    void *write_func;
} DBCommTable;

extern TRKInputBuffer lbl_8031AFE0;
extern DBCommTable gDBCommTable;

static inline s32 TRKReadUARTN(u8 *bytes, s32 length) {
    s32 read_error = gDBCommTable.read_func(bytes, length);
    return read_error == 0 ? 0 : -1;
}

s32 fn_80259AAC(s8 *value) {
    TRKInputBuffer *input = &lbl_8031AFE0;
    s32 result = 4;
    s32 count;

    if (input->position >= input->length) {
        input->position = 0;
        count = input->length = gDBCommTable.peek_func();
        if (count > 0) {
            if (count > 0x110A) {
                input->length = 0x110A;
            }
            result = TRKReadUARTN(input->data, input->length);
            if (result != 0) {
                input->length = 0;
            }
        }
    }
    if (input->position < input->length) {
        *value = input->data[input->position++];
        result = 0;
    }
    return result;
}
