typedef unsigned int size_t;
typedef unsigned long __file_handle;
typedef unsigned long fpos_t;

enum __file_kinds { __closed_file, __disk_file, __console_file, __unavailable_file };

typedef struct _file_modes {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} file_modes;

enum __io_modes { __read = 1, __write = 2, __read_write = 3, __append = 4 };
enum __io_states { __neutral, __writing, __reading, __rereading };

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

extern int fn_8025AF54(void);
extern int fn_8025C510(FILE *);
extern int __flush_buffer(FILE *, size_t *);

int fn_8025C0BC(FILE *file) {
    int result;

    if (file == 0)
        return fn_8025AF54();

    if (file->file_state.error || file->file_mode.file_kind == __closed_file)
        return -1;

    if (file->file_mode.io_mode == __read)
        return 0;

    if (file->file_state.io_state >= __rereading)
        file->file_state.io_state = __reading;

    if (file->file_state.io_state == __reading)
        file->buffer_length = 0;

    if (file->file_state.io_state != __writing) {
        file->file_state.io_state = __neutral;
        return 0;
    }

    if ((unsigned int)file->file_mode.file_kind != __disk_file)
        result = 0;
    else
        result = fn_8025C510(file);

    if (__flush_buffer(file, 0) != 0) {
        file->file_state.error = 1;
        file->buffer_length = 0;
        return -1;
    }

    file->file_state.io_state = __neutral;
    file->position = result;
    file->buffer_length = 0;
    return 0;
}
