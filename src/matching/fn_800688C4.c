typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct PlayerInner {
    u8 pad_00[0x44];
    s16 field_44;
} PlayerInner;

typedef struct PlayerOuter {
    u8 pad_00[0x24];
    PlayerInner* inner_24;
} PlayerOuter;

extern PlayerOuter* battle_piece_tasks[];

void battle_action_result_set_effect(void* context, s16 index, void* unused, s8 value) {
    (void)context;
    (void)unused;
    battle_piece_tasks[index]->inner_24->field_44 = value;
}
