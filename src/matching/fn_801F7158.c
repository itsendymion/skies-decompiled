typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern u8 field_script_state[];
extern void audio_stream_pump_queue(const char *path);
extern u8 *file_open_forward(const char *path);
extern void file_load_into_buffer_waiting(void *object, void *buffer, u32 size);
extern void stepped_loader_release_forward(void *object);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern void *memcpy(void *destination, const void *source, u32 size);
extern char field_script_load_message1[];
extern char field_script_load_message2[];

s32 field_script_load(const char *path)
{
    u8 *object;
    u32 size;
    u32 aligned_size;
    u8 *cursor;
    void *resource;
    u32 table_size;

    audio_stream_pump_queue(path);

    if (*(void **)(field_script_state + 0) != 0) {
        arena_free_list0(*(void **)(field_script_state + 0));
        *(void **)(field_script_state + 0) = 0;
    }

    object = file_open_forward(path);
    if (object != 0) {
        size = *(u32 *)(object + 0x54);
        if (size == 0) {
            debug_print_compiled_out(field_script_load_message1);
        }

        aligned_size = (size + 0x1F) & ~0x1F;
        cursor = arena_allocate_counted_list0(1, aligned_size);
        resource = cursor;
        file_load_into_buffer_waiting(object, cursor, aligned_size);
        stepped_loader_release_forward(object);

        *(u32 *)(field_script_state + 0x824) = *(u32 *)(cursor + 8);
        cursor += 0xC;

        if (*(u32 *)(field_script_state + 0x824) != 0) {
            *(void **)(field_script_state + 0x820) = arena_allocate_counted_list0(
                1, *(u32 *)(field_script_state + 0x824) * 0x14);
            table_size = *(u32 *)(field_script_state + 0x824) * 0x14;
            memcpy(*(void **)(field_script_state + 0x820), cursor, table_size);
            cursor += table_size;
        } else {
            *(void **)(field_script_state + 0x820) = 0;
        }

        aligned_size -= (*(u32 *)(field_script_state + 0x824) * 0x14 + 8);
        *(void **)(field_script_state + 0) = arena_allocate_counted_list0(
            1, ((aligned_size >> 2) + 1) << 2);
        if (*(void **)(field_script_state + 0) == 0) {
            debug_print_compiled_out(field_script_load_message2);
        }

        memcpy(*(void **)(field_script_state + 0), cursor, aligned_size);
        *(void **)(field_script_state + 4) = *(void **)(field_script_state + 0);
        *(u32 *)((u8 *)*(void **)(field_script_state + 0) +
                 (aligned_size & ~3)) = 0xC;

        if (resource != 0) {
            arena_free_list0(resource);
        }
        return 1;
    }
    return 0;
}
