typedef signed char s8;
typedef signed short s16;

typedef struct State80068F68 {
    unsigned char pad_00[0x3C];
    int resource_value;
    unsigned char pad_40[4];
    s16 value;
} State80068F68;

typedef struct Object80068F68 {
    unsigned char pad_00[0x24];
    State80068F68 *state;
} Object80068F68;

typedef struct Slot80068F68 {
    unsigned char pad_00[6];
    s16 resource;
    unsigned char pad_08[0x18];
} Slot80068F68;

typedef struct Resource80068F68 {
    unsigned char pad_00[0x18];
    s16 value;
    unsigned char pad_1A[0xA];
} Resource80068F68;

typedef struct Data80068F68 {
    unsigned char pad_00[0x1C];
    int flags;
} Data80068F68;

extern Slot80068F68 battle_command_records[];
extern Object80068F68 *battle_piece_tasks[];
extern Data80068F68 *battle_members[];
extern Resource80068F68 enemy_moves[];

void battle_action_hold_target(s16 slot, s16 index, int unused2, s8 value)
{
    Resource80068F68 *resource =
        &enemy_moves[(s16)(battle_command_records[slot].resource + 0x24)];

    battle_piece_tasks[slot]->state->value = value;
    battle_piece_tasks[slot]->state->resource_value = resource->value;
    battle_members[index]->flags |= 0x01000000;
    battle_members[index]->flags |= 0x00000400;
    battle_members[index]->flags |= 0x00040000;
    (void)unused2;
}
