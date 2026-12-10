typedef unsigned int u32;
typedef unsigned long FileHandle;

typedef struct FileModes {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
} FileModes;

typedef struct FileStates {
    u32 io_state : 3;
    u32 free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} FileStates;

typedef struct RuntimeFile {
    FileHandle handle;
    FileModes file_mode;
    FileStates file_state;
    unsigned char is_dynamically_allocated;
    char char_buffer;
    char char_buffer_overflow;
    char ungetc_buffer[2];
    unsigned short ungetc_wide_buffer[2];
    u32 position;
    unsigned char *buffer;
    u32 buffer_size;
    unsigned char *buffer_ptr;
    u32 buffer_length;
    u32 buffer_alignment;
    u32 save_buffer_length;
    u32 buffer_position;
} RuntimeFile;

extern int lbl_80347C10;

long fn_8025C510(RuntimeFile *file) {
    int buffered = 0;
    long position;
    unsigned char file_kind = file->file_mode.file_kind;

    if (!((file_kind == 1) || (file_kind == 2)) || file->file_state.error) {
        lbl_80347C10 = 40;
        return -1;
    }

    if (file->file_state.io_state == 0) {
        return file->position;
    }

    position = file->buffer_position + (file->buffer_ptr - file->buffer);

    if (file->file_state.io_state >= 3) {
        buffered = file->file_state.io_state - 3 + 1;
        position -= buffered;
    }

    return position;
}
