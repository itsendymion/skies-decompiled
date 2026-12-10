typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Entry8001D14C {
    s8 index;
    unsigned char pad_001[0x1F];
    s16 value;
    unsigned char pad_022[0xCA];
    u32 flags;
    unsigned char pad_0F0[0x44];
    u32 state;
    unsigned char pad_138[0xA4];
    void *handle;
} Entry8001D14C;

typedef struct GlobalEntry8001D14C {
    unsigned char pad_00[9];
    unsigned char active;
    unsigned char pad_0A[6];
} GlobalEntry8001D14C;

extern GlobalEntry8001D14C battle_slots[];
extern void battle_character_history_push(Entry8001D14C *entry, s8 value);

void battle_character_finish_history_entry(Entry8001D14C *entry)
{
    if ((entry->flags & 0x10) != 0) {
        if (entry->handle != 0) {
            battle_character_history_push(entry, (s8)entry->value);
            battle_slots[entry->index].active = 1;
        }
        entry->flags &= 0xFFFFFFEFu;
        entry->state = 1;
    }
    entry->flags &= 0xFFFBFFFFu;
}
