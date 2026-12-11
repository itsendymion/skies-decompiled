typedef unsigned int u32;

typedef struct SfxTaskStopSequenceEntry SfxTaskStopSequenceEntry;

typedef struct SfxTaskStopSequenceLink {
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
    SfxTaskStopSequenceEntry *next;
} SfxTaskStopSequenceLink;

struct SfxTaskStopSequenceEntry {
    u32 state;
    u32 flags;
    u32 priority;
    u32 category;
    u32 sequence;
    u32 frame;
    u32 group;
    u32 layer;
    u32 status;
    SfxTaskStopSequenceLink *link;
};

extern SfxTaskStopSequenceEntry *sound_emitter_list;
extern void task_release(SfxTaskStopSequenceEntry *entry);

void sfx_task_stop_sequence(void *owner) {
    SfxTaskStopSequenceLink *link;
    SfxTaskStopSequenceEntry *entry;

    if (owner == 0) {
        return;
    }

    entry = sound_emitter_list;
    while (entry != 0) {
        SfxTaskStopSequenceEntry *next;

        link = entry->link;
        next = link->next;
        if (link->owner == owner) {
            task_release(entry);
            break;
        }
        entry = next;
    }
}
