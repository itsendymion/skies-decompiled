typedef unsigned int u32;

typedef struct Fn80168B7CEntry Fn80168B7CEntry;

typedef struct Fn80168B7CLink {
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
    Fn80168B7CEntry *next;
} Fn80168B7CLink;

struct Fn80168B7CEntry {
    u32 state;
    u32 flags;
    u32 priority;
    u32 category;
    u32 sequence;
    u32 frame;
    u32 group;
    u32 layer;
    u32 status;
    Fn80168B7CLink *link;
};

extern Fn80168B7CEntry *sound_emitter_list;
extern void task_release(Fn80168B7CEntry *entry);

void sfx_task_stop_sequence(void *owner) {
    Fn80168B7CLink *link;
    Fn80168B7CEntry *entry;

    if (owner == 0) {
        return;
    }

    entry = sound_emitter_list;
    while (entry != 0) {
        Fn80168B7CEntry *next;

        link = entry->link;
        next = link->next;
        if (link->owner == owner) {
            task_release(entry);
            break;
        }
        entry = next;
    }
}
