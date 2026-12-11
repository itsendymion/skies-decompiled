typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct SfxTasksStopAllEntry SfxTasksStopAllEntry;

typedef struct SfxTasksStopAllLink {
    u32 kind;
    void *owner;
    u32 state;
    u32 flags;
    u32 priority;
    u32 category;
    u32 sequence;
    u32 frame;
    u32 group;
    u32 layer;
    u32 tag;
    u32 generation;
    u32 status;
    SfxTasksStopAllEntry *next;
} SfxTasksStopAllLink;

struct SfxTasksStopAllEntry {
    u32 state;
    u32 flags;
    u32 priority;
    u32 category;
    u32 sequence;
    u32 frame;
    u32 group;
    u32 layer;
    u32 status;
    SfxTasksStopAllLink *link;
};

extern u64 sound_emitter_previous_pans;
extern u64 sound_emitter_pans;
extern SfxTasksStopAllEntry *sound_emitter_list;
extern void task_release(SfxTasksStopAllEntry *entry);
void *memset(void *destination, int value, u32 length);

void sfx_tasks_stop_all(void) {
    SfxTasksStopAllEntry *entry;

    entry = sound_emitter_list;
    while (entry != 0) {
        SfxTasksStopAllEntry *next = entry->link->next;
        task_release(entry);
        entry = next;
    }

    memset(&sound_emitter_pans, 0x40, sizeof(sound_emitter_pans));
    memset(&sound_emitter_previous_pans, 0x40, sizeof(sound_emitter_previous_pans));
}
