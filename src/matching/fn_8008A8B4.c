typedef unsigned int u32;

typedef struct Fn8008A8B4Record {
    char pad[0x10];
    u32 flags;
} Fn8008A8B4Record;

extern Fn8008A8B4Record *battle_members[];

int battle_ai_take_pending_100(int index) {
    Fn8008A8B4Record *record = battle_members[index];
    u32 flags = record->flags;

    if (flags & 0x100) {
        record->flags = flags & ~0x100u;
        return 1;
    }

    return 0;
}
