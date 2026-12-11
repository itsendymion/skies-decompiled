typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

typedef struct BattleTargetIsSelectableSlot {
    u8 pad_00[0x04];
    s8 kind_04;
    u8 pad_05[0x1B];
} BattleTargetIsSelectableSlot;

extern BattleTargetIsSelectableSlot battle_command_records[];
extern s8 acting_battle_slot;

extern u8 battle_move_targeting_code(s32 index);

s32 battle_target_is_selectable(s32 index)
{
    s32 self;
    s32 mode;

    self = battle_command_records[acting_battle_slot].kind_04;
    mode = (u8)battle_move_targeting_code(acting_battle_slot);
    if (index == self) {
        return 1;
    }
    switch (mode) {
    case 2:
        if (index < 4) {
            return 1;
        }
        break;
    case 4:
        if (index >= 4) {
            return 1;
        }
        break;
    case 6:
        return 1;
    }
    if (index >= 0x20 && index < 0x60 && index >= 4) {
        return 1;
    }
    if (index >= 0x60 && index < 4) {
        return 1;
    }
    return 0;
}
