typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleActionItemParametersPayload {
    u8 pad_00[0x3C];
    s32 first_3C;
    s32 second_40;
    s16 flag_44;
} BattleActionItemParametersPayload;

typedef struct BattleActionItemParametersObject {
    u8 pad_00[0x24];
    BattleActionItemParametersPayload *payload_24;
} BattleActionItemParametersObject;

typedef struct BattleActionItemParametersSlot {
    u8 pad_00[6];
    s16 item_06;
    u8 pad_08[0x18];
} BattleActionItemParametersSlot;

typedef struct BattleActionItemParametersItem {
    u8 pad_00[0x1C];
    s16 first_1C;
    s16 second_1E;
    u8 pad_20[4];
} BattleActionItemParametersItem;

extern BattleActionItemParametersSlot battle_command_records[];
extern const BattleActionItemParametersItem item_records[];
extern BattleActionItemParametersObject *battle_piece_tasks[];

/*
 * Battle action handler (battle_action_handlers table entry, called as (source, target, kind, mode)).
 * Kind 4 reads the source slot's item (item_records[slot.item_06 - 0xF0]) and publishes its two
 * s16 values to the target's result payload. Other kinds store never-assigned `first`/`second`
 * (retail UB: whatever r5/r9 hold) — recovered as retail does, no initialiser.
 */
void battle_action_item_parameters(s16 source, s16 target, s32 kind, s8 mode)
{
    s16 first;
    s16 second;

    switch (kind) {
    case 4: {
        const BattleActionItemParametersItem *item = item_records + (battle_command_records[source].item_06 - 0xF0);
        first = item->first_1C;
        second = item->second_1E;
        break;
    }
    }
    battle_piece_tasks[target]->payload_24->first_3C = first;
    battle_piece_tasks[target]->payload_24->second_40 = second;
    battle_piece_tasks[target]->payload_24->flag_44 = mode;
}
