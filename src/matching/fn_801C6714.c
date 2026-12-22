typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct LoaderStepAklzHeader {
    u8 tag_00[4];
    u32 magic_04;
    f32 version_08;
    s32 size_0C;
} LoaderStepAklzHeader;

typedef struct LoaderStepAklzReader {
    s32 state_00;
    u8 file_04[0x34];
    u32 length_38;
    u8 pad_3C[4];
    s32 compressed_40;
    s32 mode_44;
    void *buffer_48;
    void **result_4C;
    s32 owned_50;
    u32 aligned_54;
    s32 offset_58;
    u8 step_5C;
    u8 flag_5D;
    u8 pad_5E[2];
    s32 total_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    void *chunk_70;
    s32 window_74;
    union {
        LoaderStepAklzHeader *header;
        u8 *bytes;
    } buffer_78;
    u8 pad_7C[4];
    s32 field_80;
} LoaderStepAklzReader;

__declspec(section ".sdata2") extern const char loader_source_name[];
extern f32 lbl_8034BC1C;
extern char loader_state_message[];
extern char loader_step_message[];
extern s32 loader_drive_status;

extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern void fn_8023AB88(void *file, void *address, u32 length, u32 offset, void (*callback)(void),
                        s32 priority);
extern s32 fn_8023CD10(void *file);
extern void fn_8023CE18(void *file, s32 mode);
extern void *arena_allocate_tracked(u32 size);
extern void arena_free_list0_clone(void *block);
extern void aklz_decode_slice(LoaderStepAklzReader *reader);

static inline void clear_window(LoaderStepAklzReader *reader)
{
    s32 i;

    for (i = 0; i < 0xFEE; i++) {
        reader->buffer_78.bytes[i] = 0;
    }
}

s32 loader_step_aklz(LoaderStepAklzReader *reader)
{
    s32 status;
    s32 ready;
    s32 valid;
    s32 i;
    s32 chunk;
    u32 aligned;
    LoaderStepAklzHeader *header;

    if (reader->state_00 == 4 || reader->state_00 == 0) {
        return reader->state_00;
    }
    if (reader->state_00 == 1) {
        reader->state_00 = 0;
        boot_report_fatal_error(loader_source_name, 0x2D0, loader_state_message);
        return reader->state_00;
    }
    if (reader->result_4C == 0) {
        reader->state_00 = 0;
        boot_report_fatal_error(loader_source_name, 0x2D8, loader_step_message);
        return reader->state_00;
    }
    if (reader->mode_44 == 1) {
        reader->step_5C = 8;
        reader->aligned_54 = -1;
    } else {
        reader->state_00 = 3;
    }
    switch (reader->step_5C) {
    case 1:
        fn_8023AB88(reader->file_04, reader->buffer_78.header, 0x20, 0, 0, 2);
        reader->step_5C = 2;
    case 2:
        status = fn_8023CD10(reader->file_04);
        loader_drive_status = status;
        switch (status) {
        case 0:
            ready = 1;
            break;
        case 4:
        case 5:
        default:
            ready = 0;
            break;
        }
        if (ready == 1) {
            header = reader->buffer_78.header;
            if (header->magic_04 != 0x7E3F5164) {
                valid = 0;
            } else if (header->tag_00[0] != 'A' || header->tag_00[1] != 'K' ||
                       header->tag_00[2] != 'L' || header->tag_00[3] != 'Z') {
                valid = 0;
            } else if (lbl_8034BC1C != header->version_08) {
                valid = 0;
            } else {
                valid = 1;
            }
            reader->compressed_40 = valid;
            if (valid == 0) {
                reader->aligned_54 = (reader->length_38 + 0x1F) & ~0x1F;
                reader->step_5C = 3;
                reader->offset_58 = 0;
                reader->chunk_70 = 0;
                arena_free_list0_clone(reader->buffer_78.header);
                reader->buffer_78.header = 0;
            } else {
                reader->aligned_54 = (reader->buffer_78.header->size_0C + 0x1F) & ~0x1F;
                reader->offset_58 = 0x10;
                reader->step_5C = 5;
                if (reader->total_60 < 0x20000) {
                    reader->chunk_70 = arena_allocate_tracked(reader->total_60);
                } else {
                    reader->chunk_70 = arena_allocate_tracked(0x20000);
                }
                if (reader->chunk_70 == 0) {
                    boot_report_fatal_error(loader_source_name, 0x31A, 0);
                }
            }
            if (*reader->result_4C == 0) {
                reader->buffer_48 = arena_allocate_tracked(reader->aligned_54);
                reader->owned_50 = 1;
            } else {
                reader->buffer_48 = *reader->result_4C;
                reader->owned_50 = 0;
            }
        }
        break;
    case 3:
        fn_8023AB88(reader->file_04, reader->buffer_48, reader->aligned_54, 0, 0, 2);
        reader->step_5C = 4;
    case 4:
        status = fn_8023CD10(reader->file_04);
        loader_drive_status = status;
        switch (status) {
        case 0:
            reader->state_00 = 4;
            reader->step_5C = 0;
            break;
        case 4:
        case 5:
        default:
            break;
        }
        break;
    case 5:
        reader->field_64 = 0x10;
        reader->field_68 = 0;
        reader->field_6C = 0;
        reader->window_74 = 0xFEE;
        clear_window(reader);
        reader->field_80 = 0;
        reader->step_5C = 6;
        reader->flag_5D = 1;
    case 6:
        if (reader->offset_58 >= reader->total_60) {
            reader->step_5C = 0;
        } else {
            if (reader->offset_58 + 0x20000 >= reader->total_60) {
                chunk = reader->total_60 - reader->offset_58;
            } else {
                chunk = 0x20000;
            }
            aligned = (chunk + 0x1F) & ~0x1F;
            fn_8023AB88(reader->file_04, reader->chunk_70, aligned, reader->offset_58, 0, 2);
            reader->offset_58 += aligned;
            reader->step_5C = 7;
        }
    case 7:
        status = fn_8023CD10(reader->file_04);
        loader_drive_status = status;
        switch (status) {
        case 0:
            reader->step_5C = 9;
            ready = 1;
            break;
        case 4:
        case 5:
        default:
            ready = 0;
            break;
        }
        if (ready) {
        case 9:
            aklz_decode_slice(reader);
        }
        break;
    case 8:
        fn_8023CE18(reader->file_04, 0);
        reader->state_00 = 4;
        reader->step_5C = 0;
        break;
    }
    if (reader->state_00 == 4) {
        *reader->result_4C = reader->buffer_48;
    }
    return reader->state_00;
}
