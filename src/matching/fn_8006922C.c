typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn8006922CResult {
    u8 pad_00[0x3C];
    s32 damage_3C;
    u8 pad_40[0x04];
    s16 value_44;
} Fn8006922CResult;

typedef struct Fn8006922CObject {
    u8 pad_00[0x24];
    Fn8006922CResult *result_24;
} Fn8006922CObject;

typedef struct Fn8006922CSlot {
    u8 pad_00[0x06];
    s16 resource_06;
    u8 pad_08[0x18];
} Fn8006922CSlot;

typedef struct Fn8006922CWeapon {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[0x12];
} Fn8006922CWeapon;

typedef struct Fn8006922CItem {
    u8 pad_00[0x1C];
    s16 power_1C;
    u8 pad_1E[0x06];
} Fn8006922CItem;

extern Fn8006922CObject *battle_piece_tasks[];
extern Fn8006922CSlot battle_command_records[];
extern const Fn8006922CWeapon magic_records[];
extern const Fn8006922CItem item_records[];

void battle_action_publish_power(s16 source, s16 target, s32 kind, s8 flag, s16 value)
{
    switch (kind) {
    case 4: {
        s32 index = battle_command_records[source].resource_06 - 0xF0;
        const Fn8006922CItem *item = item_records + index;

        value = item->power_1C;
        break;
    }
    case 1: {
        s32 index = battle_command_records[source].resource_06;
        const Fn8006922CWeapon *weapon = magic_records + index;

        value = weapon->power_1C;
        break;
    }
    }
    battle_piece_tasks[target]->result_24->damage_3C = value;
    battle_piece_tasks[target]->result_24->value_44 = flag;
}
