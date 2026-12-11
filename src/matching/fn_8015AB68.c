typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipCommandSummaryFromListSlot {
    s32 value;
    u8 pad_04[0x18];
} ShipCommandSummaryFromListSlot;

typedef struct ShipCommandSummaryFromListResult {
    s32 result_00;
    s32 flag_04;
    s32 kind_08;
    u8 pad_0C[8];
    ShipCommandSummaryFromListSlot slots_14[4];
} ShipCommandSummaryFromListResult;

typedef struct ShipCommandSummaryFromListEntry {
    u8 pad_00[0x10];
    s8 kind_10;
    u8 pad_11[3];
    s8 sub_14;
    u8 pad_15;
    s8 value_16;
    s8 flag_17;
    s16 id_18;
} ShipCommandSummaryFromListEntry;

typedef struct ShipCommandSummaryFromListList {
    s16 count_00;
} ShipCommandSummaryFromListList;

extern s8 ship_card_kinds[];
extern s8 ship_command_pool_tail[];
extern s32 ship_state_map_sparse(s32 value);

void ship_command_summary_from_list(ShipCommandSummaryFromListResult *out, ShipCommandSummaryFromListList *list)
{
    ShipCommandSummaryFromListEntry *entry;
    s32 i;
    ShipCommandSummaryFromListSlot *slots;
    s8 sub;
    s32 result;
    u32 index;
    u32 id;

    out->result_00 = 1;
    slots = out->slots_14;
    out->flag_04 = 1;
    out->kind_08 = 6;
    for (i = list->count_00 - 1, entry = (ShipCommandSummaryFromListEntry *)((s8 (*)[0x10])list + i); i >= 0; entry = (ShipCommandSummaryFromListEntry *)((s8 (*)[0x10])entry - 1), i--) {
        switch (entry->kind_10) {
        case 4:
            sub = entry->sub_14;
            if (sub == 0 || sub == 1) {
                if (entry->flag_17 != 4) {
                    slots[sub != 0].value = 2;
                }
            } else if (sub == 2) {
                if (entry->flag_17 == 3) {
                    slots[2].value = 2;
                } else {
                    slots[3].value = 3;
                }
            }
            break;
        case 5:
            out->result_00 = ship_state_map_sparse(entry->id_18);
            out->flag_04 = 1;
            out->kind_08 = entry->value_16;
            if (out->result_00 == 1 && entry->flag_17 != 4 && entry->flag_17 != 0) {
                slots[0].value = 2;
            }
            break;
        case 3:
            out->result_00 = 2;
            break;
        case 6:
            out->result_00 = 1;
            break;
        case 1:
            index = entry->id_18;
            index -= 0x1EA;
            if (index >= 0x11) {
                result = 1;
            } else {
                result = ship_command_pool_tail[index];
            }
            out->result_00 = result;
            out->flag_04 = 1;
            out->kind_08 = entry->value_16;
            if (out->result_00 == 1 && entry->flag_17 != 4) {
                slots[0].value = 2;
            }
            break;
        case 2:
            id = entry->id_18;
            result = 0xF;
            if (id == 0xF4) {
                result = 0x12;
            } else if (id == 0xF5) {
                result = 0x13;
            } else if (id == 0xF6) {
                result = 0xF;
            }
            out->result_00 = result;
            out->flag_04 = 1;
            out->kind_08 = entry->value_16;
            break;
        case 7:
            index = entry->id_18;
            index -= 7;
            if (index >= 0xF) {
                result = 1;
            } else {
                result = ship_card_kinds[index];
            }
            out->result_00 = result;
            out->flag_04 = 1;
            out->kind_08 = entry->value_16;
            break;
        }
    }
}
