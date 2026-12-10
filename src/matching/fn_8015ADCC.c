typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Entry {
    s8 type, side;
    char pad_02[2];
    s8 selector;
    char pad_05;
    s8 value;
    s8 attribute;
    s16 id;
    char pad_0A[6];
} Entry;
typedef struct Packet { s16 count; char pad_02[14]; Entry entries[1]; } Packet;
typedef struct Slot { int enabled, index, value, kind, locked; int unknown[2]; } Slot;
typedef struct Output { int category, index, value; int unknown[2]; Slot slots[4]; } Output;
typedef struct Globals { char pad_00[0x10E]; u8 locked; s8 first, second; } Globals;
extern Globals script_byte_variables;

/* .data pool 0x802E6F58..0x802E7050, declared in retail order; the
 * initialisers are extracted game data generated from the local retail image
 * (config/GEAE8P/generated_data.json).  This unit reads
 * item_names, map_7 and map_1EA through the pool base; the other objects are
 * read by label from neighbouring functions of the same module. */
#include "generated/battle_command_data.h"
static s32 kind_index[4] = BATTLE_COMMAND_KIND_INDEX;
static const char *item_names[25] = BATTLE_COMMAND_ITEM_NAMES;
static const char *status_names[9] = BATTLE_COMMAND_STATUS_NAMES;
static const char *action_names[3] = BATTLE_COMMAND_ACTION_NAMES;
static s32 range_index[3] = BATTLE_COMMAND_RANGE_INDEX;
static s8 map_7[15] = BATTLE_COMMAND_MAP_7;
static s8 map_1EA[17] = BATTLE_COMMAND_MAP_1EA;
static const char *fixed_names[9] = BATTLE_COMMAND_FIXED_NAMES;
extern char magic_records[][0x30];
extern int ship_state_map_sparse(int);
extern int ship_id_1e4_to_index(u32);
extern int fn_8025EF88(const char *, const char *);

static inline int find_name_in(const char **names, const char *name) {
    u32 i;
    for (i = 0; i < 25; i++) {
        if (fn_8025EF88(names[i], name) == 0) return i;
    }
    return -1;
}
static inline int find_name(const char **names, s32 id) {
    return find_name_in(names, magic_records[id]);
}
static inline void set_kind(Slot *slot, s8 attribute) {
    if (attribute == 1) {
        slot->kind = 3;
        slot->locked = 1;
        script_byte_variables.locked = 1;
    } else if (attribute == 2) {
        slot->kind = 6;
        slot->locked = 1;
        script_byte_variables.locked = 1;
    } else {
        slot->kind = 7;
        slot->locked = 0;
    }
}
static inline int special_id(u32 id) {
    int result = 15;
    if (id == 0xF4) result = 18;
    else if (id == 0xF5) result = 19;
    else if (id == 0xF6) result = 15;
    return result;
}
static inline void select_item(Slot *slot, Entry *entry) {
    slot->enabled = 1;
    slot->index = find_name(item_names, entry->id);
    if (slot->index == -1) {
        slot->index = find_name(item_names, ship_id_1e4_to_index(entry->id));
    }
    slot->value = entry->value;
    set_kind(slot, entry->attribute);
}
static inline int kind_1EA(u32 id) {
    if ((id -= 0x1EA) >= 17) return 1;
    return map_1EA[id];
}
static inline int kind_7(u32 id) {
    if ((id -= 7) >= 15) return 1;
    return map_7[id];
}
void ship_command_packet_decode(Output *out, Packet *packet) {
    int i;
    Slot *slots = out->slots;
    out->category = 1;
    out->index = 1;
    out->value = 6;
    script_byte_variables.locked = 0;
    for (i = packet->count - 1; i >= 0; i--) {
        Entry *entry = &packet->entries[i];
        switch (entry->type) {
        case 4:
            if (entry->selector == 0 || entry->selector == 1) {
                Slot *slot;
                if (entry->attribute == 4) break;
                slot = &slots[entry->selector != 0];
                if (slot->locked == 1) break;
                slot->enabled = 1;
                slot->index = -1;
                slot->value = 6;
                set_kind(slot, entry->attribute);
            } else if (entry->selector == 2) {
                if (entry->attribute == 3) {
                    slots[2].enabled = 1;
                    slots[2].index = -1;
                    slots[2].value = 6;
                    slots[2].kind = 7;
                    slots[2].locked = 0;
                } else {
                    Slot *slot = &slots[3];
                    if (slot->locked == 1) break;
                    slot->enabled = 0;
                    slot->index = -1;
                    slot->value = 6;
                    set_kind(slot, entry->attribute);
                }
            }
            break;
        case 5:
            out->category = 4;
            out->index = ship_state_map_sparse(entry->id);
            out->value = entry->value;
            if (entry->side == 0) script_byte_variables.first = entry->id;
            else script_byte_variables.second = entry->id;
            if (entry->attribute != 4 && entry->attribute != 0 && out->index == 1) {
                select_item(slots, entry);
            }
            break;
        case 3: out->index = 2; break;
        case 6: out->category = 3; break;
        case 1:
            {
                out->category = 5;
                out->index = kind_1EA(entry->id);
                out->value = entry->value;
                if (entry->attribute != 4 && out->index == 1) {
                    select_item(slots, entry);
                }
            }
            break;
        case 2:
            out->category = 5;
            out->index = special_id(entry->id);
            out->value = entry->value;
            break;
        case 7:
            {
                out->category = 6;
                out->index = kind_7(entry->id);
                out->value = entry->value;
            }
            break;
        }
    }
}
