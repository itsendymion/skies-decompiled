typedef unsigned int size_t;
typedef unsigned long __file_handle;
typedef unsigned long fpos_t;

enum __file_kinds { __closed_file, __disk_file, __console_file, __unavailable_file };
enum __file_orientations { __unoriented, __char_oriented, __wide_oriented };

typedef struct _file_modes {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} file_modes;

typedef struct _file_states {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} file_states;

typedef void (*__idle_proc)(void);
typedef int (*__pos_proc)(__file_handle, fpos_t *, int, __idle_proc);
typedef int (*__io_proc)(__file_handle, unsigned char *, size_t *, __idle_proc);
typedef int (*__close_proc)(__file_handle);

typedef struct _FILE {
    __file_handle handle;
    file_modes file_mode;
    file_states file_state;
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
    __pos_proc position_fn;
    __io_proc read_fn;
    __io_proc write_fn;
    __close_proc close_fn;
    __idle_proc idle_fn;
    struct _FILE *next_file;
} FILE;

int fwide(FILE *stream, int mode) {
    int orientation;
    int result;

    if (stream == 0 || stream->file_mode.file_kind == __closed_file)
        return 0;

    orientation = stream->file_mode.file_orientation;
    switch (orientation) {
    case __unoriented:
        if (mode > 0)
            stream->file_mode.file_orientation = __wide_oriented;
        else if (mode < 0)
            stream->file_mode.file_orientation = __char_oriented;
        result = mode;
        break;
    case __wide_oriented:
        result = 1;
        break;
    case __char_oriented:
        result = -1;
        break;
    }

    return result;
}
