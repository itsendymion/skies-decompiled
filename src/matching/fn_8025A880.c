typedef signed int s32;
typedef unsigned int u32;

extern s32 lbl_80347BF0;

extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void *heap_init_descriptors(void *, void *, s32);
extern void OSSetArenaLo(void *);
extern s32 heap_create(void *, void *);
extern s32 heap_set_current(s32 heap_index);
extern void heap_free(s32, void *);

static inline void init_default_heap(void)
{
    void *arenaLo;
    void *arenaHi;

    arenaLo = OSGetArenaLo();
    arenaHi = OSGetArenaHi();
    arenaLo = heap_init_descriptors(arenaLo, arenaHi, 1);
    OSSetArenaLo(arenaLo);
    arenaLo = (void *)(((u32)arenaLo + 0x1F) & ~0x1F);
    arenaHi = (void *)((u32)arenaHi & ~0x1F);
    heap_set_current(heap_create(arenaLo, arenaHi));
    OSSetArenaLo(arenaLo = arenaHi);
    lbl_80347BF0 = 1;
}

void fn_8025A880(void *pointer)
{
    if (lbl_80347BF0 == 0) {
        init_default_heap();
    }

    heap_free(0, pointer);
}
