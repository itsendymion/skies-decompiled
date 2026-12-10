typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8008B55CRecord {
    u8 pad0[0x1C];
    u32 flags;
} Fn8008B55CRecord;

/* AI condition (ai_tests[16]): the acting record has status bit 0x200. */
u32 battle_ai_actor_status_200(void* unused, Fn8008B55CRecord* record) {
    return (record->flags >> 9) & 1;
}
