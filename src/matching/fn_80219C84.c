typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 audio_stream_right_names[];
extern s32 sound_initialised;
extern int heap_current_index;
extern int sound_heap;

extern void fn_80285704(void *record);
extern int fn_80286EC0(void **record);
extern void fn_8026DFA4(u8 studio, void *aux_a, void *user_a, u8 midi_a,
                        unsigned int sequence_a, void *aux_b, void *user_b,
                        u8 midi_b, unsigned int sequence_b);
extern void audio_manager_stream_shutdown(void);
extern void fn_80270A98(void *handle);
extern void heap_free(int heap_index, void *allocation);
extern void fn_8027BA84(void);
extern void fn_80281464(void);

void audio_system_shutdown(void)
{
    u8 *base = audio_stream_right_names;
    u32 i;
    s32 j;
    u8 *resource;
    u8 *entry;

    if (sound_initialised != 0) {
        fn_80285704(base + 0x590);
        fn_80286EC0((void **)(base + 0x4F4));
        fn_8026DFA4(0, 0, 0, 0xFF, 0, 0, 0, 0xFF, 0);
        audio_manager_stream_shutdown();

        i = 0;
        resource = base + 0x2C0;
        for (; i < 4; i++) {
            fn_80270A98(*(void **)(resource + 0x54));
            heap_free(heap_current_index, *(void **)(resource + 0x60));
            resource += 0x80;
        }

        j = 0;
        entry = base + 0x860;
        for (; j < 11; j++) {
            if (*(s32 *)(entry + 0x10) >= 0) {
                fn_8027BA84();
                heap_free(sound_heap, *(void **)entry);
            }
            entry += 0x3C;
        }

        fn_80281464();
        sound_initialised = 0;
    }
}
