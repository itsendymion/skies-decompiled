typedef signed short s16;
typedef struct Fn8002CA88Record {
    s16 field_0;
    s16 field_2;
    char pad_4[0xA];
    s16 flags_E;
    char pad_10[0xC];
    int flags_1C;
} Fn8002CA88Record;

typedef struct Fn8002CA88Inner {
    char pad_0[0x3C];
    int field_3C;
} Fn8002CA88Inner;

typedef struct Fn8002CA88Outer {
    char pad_0[0x24];
    Fn8002CA88Inner *inner_24;
} Fn8002CA88Outer;

extern Fn8002CA88Record *battle_members[];
extern Fn8002CA88Outer *battle_piece_tasks[];

void battle_effect_set_status_40000(void *unused, s16 index) {
    Fn8002CA88Record *record = battle_members[index];

    (void)unused;
    record->flags_E |= 0x200;
    record->flags_1C |= 0x40000;
    record->field_2 = battle_piece_tasks[index]->inner_24->field_3C;
    record->field_0 = record->field_2;
}
