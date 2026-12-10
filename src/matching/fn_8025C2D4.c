typedef unsigned int size_t;
typedef unsigned long FileHandle;
typedef unsigned long FilePosition;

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
typedef int (*PositionProc)(FileHandle, FilePosition *, int, IdleProc);
typedef int (*IoProc)(FileHandle, unsigned char *, size_t *, IdleProc);
typedef int (*CloseProc)(FileHandle);

typedef struct RuntimeFile {
    FileHandle handle;
    FileModes file_mode;
    FileStates file_state;
    unsigned char is_dynamically_allocated;
    char char_buffer;
    char char_buffer_overflow;
    char ungetc_buffer[2];
    unsigned short ungetc_wide_buffer[2];
    FilePosition position;
    unsigned char *buffer;
    size_t buffer_size;
    unsigned char *buffer_ptr;
    size_t buffer_length;
    size_t buffer_alignment;
    size_t save_buffer_length;
    FilePosition buffer_position;
    PositionProc position_fn;
    IoProc read_fn;
    IoProc write_fn;
    CloseProc close_fn;
    IdleProc idle_fn;
    struct RuntimeFile *next_file;
} RuntimeFile;

enum FileKind {
    ClosedFile,
    DiskFile,
    ConsoleFile,
    UnavailableFile
};

enum IoMode {
    ReadMode = 1,
    WriteMode = 2,
    ReadWriteMode = 3,
    AppendMode = 4
};

enum IoState {
    NeutralState,
    WritingState,
    ReadingState,
    RereadingState
};

enum SeekMode {
    SeekSet,
    SeekCurrent,
    SeekEnd
};

extern int lbl_80347C10;
extern int __flush_buffer(RuntimeFile *, size_t *);

static inline FilePosition file_position(RuntimeFile *file)
{
    int undo_count = 0;
    FilePosition position;
    unsigned char kind = file->file_mode.file_kind;

    if (!((kind == DiskFile) || (kind == ConsoleFile)) ||
        file->file_state.error) {
        lbl_80347C10 = 40;
        return -1;
    }

    if (file->file_state.io_state == NeutralState) {
        return file->position;
    }

    position = file->buffer_position + (file->buffer_ptr - file->buffer);

    if (file->file_state.io_state >= RereadingState) {
        undo_count = file->file_state.io_state - RereadingState + 1;
        position -= undo_count;
    }

    return position;
}

static inline void set_file_error(RuntimeFile *file)
{
    file->file_state.error = 1;
    file->buffer_length = 0;
}

int fn_8025C2D4(RuntimeFile *file, FilePosition offset, int mode)
{
    FilePosition position;
    PositionProc position_proc;
    unsigned char kind = file->file_mode.file_kind;

    if (kind != DiskFile || file->file_state.error) {
        lbl_80347C10 = 40;
        return -1;
    }

    if (file->file_state.io_state == WritingState) {
        if (__flush_buffer(file, 0) != 0) {
            set_file_error(file);
            lbl_80347C10 = 40;
            return -1;
        }
    }

    if (mode == SeekCurrent) {
        mode = SeekSet;
        if ((position = file_position(file)) < 0) {
            position = 0;
        }
        offset += position;
    }

    if (mode != SeekEnd && file->file_mode.io_mode != ReadWriteMode &&
        (file->file_state.io_state == ReadingState ||
         file->file_state.io_state == RereadingState)) {
        if (offset >= file->position || offset < file->buffer_position) {
            file->file_state.io_state = NeutralState;
        } else {
            file->buffer_ptr =
                file->buffer + (offset - file->buffer_position);
            file->buffer_length = file->position - offset;
            file->file_state.io_state = ReadingState;
        }
    } else {
        file->file_state.io_state = NeutralState;
    }

    if (file->file_state.io_state == NeutralState) {
        position_proc = file->position_fn;
        if (position_proc != 0 &&
            position_proc(file->handle, &offset, mode, file->idle_fn)) {
            set_file_error(file);
            lbl_80347C10 = 40;
            return -1;
        }

        file->file_state.eof = 0;
        file->position = offset;
        file->buffer_length = 0;
    }

    return 0;
}
