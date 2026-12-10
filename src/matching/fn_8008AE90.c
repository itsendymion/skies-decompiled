typedef unsigned int u32;

typedef struct Fn8008AE90Record {
    char pad[0x10];
    u32 flags;
} Fn8008AE90Record;

extern Fn8008AE90Record* battle_members[];

int battle_ai_pending_bit11(int index) {
    return (battle_members[index]->flags >> 11) & 1;
}
