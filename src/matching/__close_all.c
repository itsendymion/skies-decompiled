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

extern FILE __files[];
extern int fn_8025C1F4(FILE *);
extern void fn_8025A9EC(void *);

void __close_all(void) {
    FILE *file = &__files[0];
    FILE *last_file;

    while (file != 0) {
        if (file->file_mode.file_kind != __closed_file)
            fn_8025C1F4(file);

        last_file = file;
        file = file->next_file;

        if (last_file->is_dynamically_allocated) {
            fn_8025A9EC(last_file);
        } else {
            last_file->file_mode.file_kind = __unavailable_file;
            if (file != 0 && file->is_dynamically_allocated)
                last_file->next_file = 0;
        }
    }
}
