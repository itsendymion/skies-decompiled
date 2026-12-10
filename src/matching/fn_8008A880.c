typedef unsigned int u32;

typedef struct Fn8008A880Record {
    char pad[0x10];
    u32 flags;
} Fn8008A880Record;

extern Fn8008A880Record* battle_members[];

int battle_ai_take_pending_20000(int index) {
    Fn8008A880Record* record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x20000) {
        record->flags = flags & ~0x20000u;
        return 1;
    }

    return 0;
}
