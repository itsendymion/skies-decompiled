typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[8];
    u32 length;
    u32 position;
} TRKBuffer;

int fn_802541B8(TRKBuffer *buffer, u32 position) {
    int result = 0;

    if (position > 0x880U) {
        result = 0x301;
    } else {
        buffer->position = position;
        if (position > buffer->length) {
            buffer->length = position;
        }
    }

    return result;
}
