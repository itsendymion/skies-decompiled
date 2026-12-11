typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundBankCompleteLoadHeader {
    u16 first_00;
    u16 second_02;
    u16 third_04;
} SoundBankCompleteLoadHeader;

typedef struct SoundBankCompleteLoadLoader {
    SoundBankCompleteLoadHeader *header_00;
    void *buffer_04;
    s32 id_08;
    s32 kind_0C;
    s32 serial_10;
    u8 pad_14[0x20];
    s32 flags_34;
} SoundBankCompleteLoadLoader;

extern SoundBankCompleteLoadLoader *sound_track_loading;
extern s32 sound_track_loaded_count;
extern int heap_current_index;

extern void heap_free(int heap_index, void *block);
extern void arena_free_list0_clone(void *buffer);
extern void fn_8027B758(u8 *entry, u16 id, void *buffer, u8 *third, u8 *first);

s32 sound_bank_complete_load(void)
{
    SoundBankCompleteLoadLoader *loader;
    u8 *header;
    u8 *first;
    u8 *entry;
    u8 *third;
    s32 offset;
    s32 serial;

    loader = sound_track_loading;
    if (loader == 0) {
        return 0;
    }
    if ((loader->flags_34 & 3) != 3) {
        return 1;
    }
    if (loader->flags_34 & 0x10) {
        heap_free(heap_current_index, loader->header_00);
        arena_free_list0_clone(loader->buffer_04);
        sound_track_loading = 0;
        return 0;
    }
    header = (u8 *)loader->header_00;
    first = header + loader->header_00->first_00 * 4;
    third = header + loader->header_00->third_04 * 4;
    entry = header + loader->header_00->second_02 * 4;
    loader->id_08 = entry[5] + (entry[4] << 8);
    offset = *(s32 *)(entry + 0x24);
    loader->kind_0C = entry[offset + 1] + (entry[offset] << 8);
    fn_8027B758(entry, loader->id_08, loader->buffer_04, third, first);
    arena_free_list0_clone(loader->buffer_04);
    serial = sound_track_loaded_count++;
    loader->serial_10 = serial;
    sound_track_loading = 0;
    return 0;
}
