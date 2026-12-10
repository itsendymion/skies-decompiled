typedef unsigned char u8;
typedef unsigned int u32;

typedef struct FileState {
    u8 pad000[0x18];
    u32 position;
    u32 buffer_start;
    u32 buffer_size;
    u32 active_buffer;
    u32 available;
    u32 position_mask;
    u8 pad030[4];
    u32 saved_position;
} FileState;

void __prep_buffer(FileState *file) {
    file->active_buffer = file->buffer_start;
    file->available = file->buffer_size;
    file->available -= file->position & file->position_mask;
    file->saved_position = file->position;
}
