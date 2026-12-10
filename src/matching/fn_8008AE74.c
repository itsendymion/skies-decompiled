typedef unsigned int u32;

typedef struct Fn8008AE74Record {
    char pad[0x10];
    u32 flags;
} Fn8008AE74Record;

extern Fn8008AE74Record* battle_members[];

int battle_ai_pending_bit12(int index) {
    return (battle_members[index]->flags >> 12) & 1;
}
