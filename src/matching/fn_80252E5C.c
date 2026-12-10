typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Record {
    u32 value;
} Record;

extern u8 display_cache_initialized;
extern void* heap_current_index;
extern u8 tpl_file_cache[];

extern void heap_free(void* heap, u32 value);
extern void fn_802530E4(u8* table, u32 value);

void tpl_release_palette(Record* arg0) {
    if (display_cache_initialized != 0) {
        fn_802530E4(tpl_file_cache, arg0->value);
    } else {
        heap_free(heap_current_index, arg0->value);
        arg0->value = 0;
    }
}
