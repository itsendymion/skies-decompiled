typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct State80069B58 {
    unsigned char pad_00[0x3C];
    s32 result;
    unsigned char pad_40[4];
    s16 value;
} State80069B58;

typedef struct Object80069B58 {
    unsigned char pad_00[0x24];
    State80069B58 *state;
} Object80069B58;

typedef struct Slot80069B58 {
    unsigned char pad_00[6];
    s16 resource;
    unsigned char pad_08[0x18];
} Slot80069B58;

typedef struct Data80069B58 {
    unsigned char pad_00[0x1C];
    s8 mode;
    unsigned char pad_1D[3];
    unsigned char pad_20[0x64];
    s16 value_84;
} Data80069B58;

typedef struct Resource80069B58 {
    unsigned char pad_00[0x1C];
    u8 mode;
    unsigned char pad_1D[7];
} Resource80069B58;

extern Slot80069B58 battle_command_records[];
extern Object80069B58 *battle_piece_tasks[];
extern Data80069B58 *battle_members[];
extern Resource80069B58 enemy_moves[];

extern s32 battle_roll_scaled_amount(s32 angle, s8 mode, Data80069B58 *source,
                       Data80069B58 *target);

void battle_action_rolled_result_both(s16 source, s16 target, int unused2, s8 value)
{
    Resource80069B58 *resource;
    s32 result;

    resource = &enemy_moves[
        (s16)(battle_command_records[source].resource + 0x24)];
    result = battle_roll_scaled_amount(
        (s16)(battle_members[source]->value_84 * 2), resource->mode,
        battle_members[source], battle_members[target]);
    battle_piece_tasks[source]->state->result = result;
    battle_piece_tasks[target]->state->result = result;
    battle_piece_tasks[target]->state->value = value;
    (void)unused2;
}
