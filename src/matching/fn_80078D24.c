typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotPartyScreenIndexActor {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleSlotPartyScreenIndexActor;

extern BattleSlotPartyScreenIndexActor *battle_members[];
extern s8 battle_item_targets[4];

extern s8 battle_slot_command_resource_byte(s16 index);

s32 battle_slot_party_screen_index(s32 slot)
{
    s32 target;
    s32 i;
    s8 kind;

    kind = battle_slot_command_resource_byte(slot);
    target = slot;
    switch (kind) {
    case 0x1D:
    case 0x1E:
        for (i = 0; i < 4; i++) {
            if (battle_members[i] != 0 && (battle_members[i]->flags_1C & 0x85E80)) {
                target = i;
                break;
            }
        }
        break;
    case 0x1B:
    case 0x1C:
    case 0x2F:
        for (i = 0; i < 4; i++) {
            if (battle_members[i] != 0 && (battle_members[i]->flags_1C & 0x2100)) {
                target = i;
                break;
            }
        }
        break;
    }
    for (i = 0; i < 4; i++) {
        if (battle_item_targets[i] == target) {
            return i;
        }
    }
    return 0;
}
