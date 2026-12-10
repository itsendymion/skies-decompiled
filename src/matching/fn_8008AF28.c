typedef unsigned int u32;

typedef struct Fn8008AF28Record {
    char pad[0x10];
    u32 flags;
} Fn8008AF28Record;

extern Fn8008AF28Record* battle_members[];

int battle_ai_pending_bit9(int index) {
    return (battle_members[index]->flags >> 9) & 1;
}
