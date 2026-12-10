typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80069FF4Inner {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn80069FF4Inner;

typedef struct Fn80069FF4Object {
    u8 pad_00[0x3C];
    s32 field_3C;
    u8 pad_40[4];
    s16 field_44;
} Fn80069FF4Object;

typedef struct Fn80069FF4Owner {
    u8 pad_00[0x24];
    Fn80069FF4Object *object_24;
} Fn80069FF4Owner;

extern Fn80069FF4Owner *battle_piece_tasks[];
extern Fn80069FF4Inner *battle_members[];
extern void battle_action_status_roll(u32 arg0, s16 index, u32 arg2, s8 code);

void battle_action_effect_1e_or_status_roll(u32 arg0, s16 index, u32 arg2, s8 code)
{
    battle_piece_tasks[index]->object_24->field_3C = -1;

    if ((battle_members[index]->flags_1C & 0x2100) != 0) {
        battle_piece_tasks[index]->object_24->field_44 = -1;
    } else if (code == 0x1E) {
        battle_piece_tasks[index]->object_24->field_44 = code;
    } else {
        battle_action_status_roll(arg0, index, arg2, code);
    }
}
