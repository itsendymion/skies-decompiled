typedef unsigned long size_t;
typedef unsigned long __file_handle;
typedef unsigned long fpos_t;

typedef struct FileModes {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} FileModes;

typedef struct FileStates {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} FileStates;

typedef void (*IdleProc)(void);
typedef int (*PositionProc)(__file_handle, fpos_t *, int, IdleProc);
typedef int (*IoProc)(__file_handle, unsigned char *, size_t *, IdleProc);
typedef int (*CloseProc)(__file_handle);

typedef struct File {
    __file_handle handle;
    FileModes file_mode;
    FileStates file_state;
    unsigned char is_dynamically_allocated;
    char char_buffer;
    char char_buffer_overflow;
    char ungetc_buffer[2];
    unsigned short ungetc_wide_buffer[2];
    unsigned long position;
    unsigned char *buffer;
    unsigned long buffer_size;
    unsigned char *buffer_ptr;
    unsigned long buffer_length;
    unsigned long buffer_alignment;
    unsigned long save_buffer_length;
    unsigned long buffer_position;
    PositionProc position_fn;
    IoProc read_fn;
    IoProc write_fn;
    CloseProc close_fn;
    IdleProc idle_fn;
    struct File *next_file;
} File;

static inline void PrepBuffer(File *file)
{
    file->buffer_ptr = file->buffer;
    file->buffer_length = file->buffer_size;
    file->buffer_length -= file->position & file->buffer_alignment;
    file->buffer_position = file->position;
}

int __flush_buffer(File *file, size_t *bytes_flushed)
{
    size_t buffer_length;
    int result;

    buffer_length = file->buffer_ptr - file->buffer;

    if (buffer_length != 0) {
        file->buffer_length = buffer_length;

        result = file->write_fn(file->handle, file->buffer,
                                &file->buffer_length, file->idle_fn);

        if (bytes_flushed != 0) {
            *bytes_flushed = file->buffer_length;
        }

        if (result != 0) {
            return result;
        }

        file->position += file->buffer_length;
    }

    PrepBuffer(file);
    return 0;
}
