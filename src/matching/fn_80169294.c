typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct Fn80169294Entry Fn80169294Entry;

typedef struct Fn80169294Link {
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
    Fn80169294Entry *next;
} Fn80169294Link;

struct Fn80169294Entry {
    u32 state;
    u32 flags;
    u32 priority;
    u32 category;
    u32 sequence;
    u32 frame;
    u32 group;
    u32 layer;
    u32 status;
    Fn80169294Link *link;
};

extern u64 sound_emitter_previous_pans;
extern u64 sound_emitter_pans;
extern Fn80169294Entry *sound_emitter_list;
extern void task_release(Fn80169294Entry *entry);
void *memset(void *destination, int value, u32 length);

void sfx_tasks_stop_all(void) {
    Fn80169294Entry *entry;

    entry = sound_emitter_list;
    while (entry != 0) {
        Fn80169294Entry *next = entry->link->next;
        task_release(entry);
        entry = next;
    }

    memset(&sound_emitter_pans, 0x40, sizeof(sound_emitter_pans));
    memset(&sound_emitter_previous_pans, 0x40, sizeof(sound_emitter_previous_pans));
}
