typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipSideClassifyCardEntry {
    s8 kind_00;
    u8 pad_01[3];
    s8 sub_04;
    u8 pad_05[2];
    s8 flag_07;
    s16 id_08;
    u8 pad_0A[2];
    void *value_0C;
} ShipSideClassifyCardEntry;

typedef struct ShipSideClassifyCardOwner {
    u8 pad_00[8];
    void *value_08;
} ShipSideClassifyCardOwner;

extern s8 ship_card_kinds[];
extern s8 ship_command_pool_tail[];
extern char ship_side_card_error[];

extern void ship_party_slot_set_value(s32 slot, void *value);
extern s32 ship_state_map_sparse(s32 value);
extern s32 ship_id_1e4_to_index(s32 identifier);
extern void debug_print_compiled_out(char *format, ...);

static inline s32 flag_result(s8 flag)
{
    if (flag == 0) {
        return 0;
    }
    if (flag == 4) {
        return 1;
    }
    return -1;
}

s32 ship_side_classify_card(s32 slot, ShipSideClassifyCardOwner *owner, ShipSideClassifyCardEntry *entry)
{
    s8 flag;
    s8 sub;
    s16 id;
    s32 result;
    u32 index;
    s32 kind;

    if (entry->kind_00 == 4) {
        flag = entry->flag_07;
        if (flag == 0) {
            return 0;
        }
        if (flag == 4) {
            return 1;
        }
        if (flag != 3) {
            ship_party_slot_set_value(slot, entry->value_0C);
            return 2;
        }
        sub = entry->sub_04;
        if (sub != 2) {
            debug_print_compiled_out(ship_side_card_error, sub);
        }
        return -1;
    }
    if (entry->kind_00 == 5) {
        result = ship_state_map_sparse(entry->id_08);
        if (result == 1) {
            flag = entry->flag_07;
            if (flag == 0) {
                return 0;
            }
            if (flag == 4) {
                return 1;
            }
            if (entry->id_08 == 4 || entry->id_08 == 5 || entry->id_08 == 2) {
                return -1;
            }
            ship_party_slot_set_value(slot, entry->value_0C);
            return 2;
        }
        if (result == 0xB || result == 0xC || result == 0xD) {
            return flag_result(entry->flag_07);
        }
        ship_party_slot_set_value(slot, owner->value_08);
        return 3;
    }
    if (entry->kind_00 == 1) {
        result = ship_id_1e4_to_index(entry->id_08);
        if (result != -1 || entry->id_08 == 0x1E0 || entry->id_08 == 0x1E1 || entry->id_08 == 0x1E2 || entry->id_08 == 0x1E3) {
            flag = entry->flag_07;
            if (flag == 0) {
                return 0;
            }
            if (flag == 4) {
                return 1;
            }
            ship_party_slot_set_value(slot, entry->value_0C);
            return 2;
        }
        index = entry->id_08 - 0x1EA;
        if (index >= 0x11) {
            kind = 1;
        } else {
            kind = ship_command_pool_tail[index];
        }
        if (kind == 7 || (u32)(kind - 8) <= 1 || kind == 0xA) {
            ship_party_slot_set_value(slot, owner->value_08);
            return 3;
        }
        if (kind == 0xB || kind == 0xC || kind == 0xD) {
            if (entry->flag_07 == 0) {
                return 0;
            }
        }
        return -1;
    }
    if (entry->kind_00 == 2) {
        return -1;
    }
    if (entry->kind_00 == 7) {
        index = entry->id_08;
        index -= 7;
        if (index >= 0xF) {
            kind = 1;
        } else {
            kind = ship_card_kinds[index];
        }
        if (kind == 0xA) {
            ship_party_slot_set_value(slot, owner->value_08);
            return 3;
        }
        if (kind == 0xB) {
            if (entry->flag_07 == 0) {
                return 0;
            }
        }
        return -1;
    }
    return -1;
}
