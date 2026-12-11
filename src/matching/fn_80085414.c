typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePartySlotPickItemPayload {
    u8 pad_00[0x02];
    s16 kind_02;
} BattlePartySlotPickItemPayload;

typedef struct BattlePartySlotPickItemObject {
    u8 pad_00[0x24];
    BattlePartySlotPickItemPayload *payload_24;
} BattlePartySlotPickItemObject;

typedef struct BattlePartySlotPickItemAction {
    s32 type_00;
    s8 target_04;
    u8 pad_05;
    s16 item_06;
    u8 pad_08[0x18];
} BattlePartySlotPickItemAction;

typedef struct BattlePartySlotPickItemItem {
    u8 pad_00[0x16];
    u8 kind_16;
    u8 pad_17[0x19];
} BattlePartySlotPickItemItem;

extern BattlePartySlotPickItemObject *battle_piece_tasks[];
extern BattlePartySlotPickItemAction battle_command_records[];
extern BattlePartySlotPickItemItem magic_records[];
extern u8 game_progress[];

extern s32 party_member_has_learned(u8 *record, s8 selector);
extern u32 game_rand(void);
extern s32 battle_board_pick_first_candidate(s32 index, s32 flags);

void battle_party_slot_pick_item(s16 slot)
{
    s32 list[3];
    s32 item;
    s32 count;
    u8 *record;
    s32 pick;
    s32 result;
    BattlePartySlotPickItemItem *entry;

    record = game_progress + battle_piece_tasks[slot]->payload_24->kind_02 * 0x5C;
    list[0] = -1;
    list[1] = -1;
    list[2] = -1;
    item = 0x24;
    count = 0;
    for (; item <= 0x31; item++) {
        if (party_member_has_learned(record, item) != 0) {
            list[count++] = item;
        }
    }
    switch (count) {
    case 1:
        item = list[0];
        battle_command_records[slot].item_06 = item;
        break;
    case 2:
        item = list[game_rand() & 1];
        battle_command_records[slot].item_06 = item;
        break;
    case 3:
        if (game_rand() & 1) {
            pick = 2;
        } else if (game_rand() & 1) {
            pick = 1;
        } else {
            pick = 0;
        }
        item = list[pick];
        battle_command_records[slot].item_06 = item;
        break;
    }
    entry = &magic_records[item];
    if (entry->kind_16 == 4) {
        result = -1;
    } else {
        result = battle_board_pick_first_candidate(slot, 1);
    }
    battle_command_records[slot].target_04 = result;
}
