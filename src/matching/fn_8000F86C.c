typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8000F86CData {
    u8 padding_00[0x5C];
    s16 value_5C;
} Fn8000F86CData;

typedef struct Fn8000F86CRoot {
    u8 padding_00[0x24];
    Fn8000F86CData *data_24;
} Fn8000F86CRoot;

typedef struct Fn8000F86CFallback {
    u8 padding_00[0x100];
    u8 value_100;
} Fn8000F86CFallback;

extern Fn8000F86CRoot *lbl_80347394;
extern Fn8000F86CFallback *battle_members[];

s32 battle_active_status_value(s8 index) {
    s8 value;

    if (lbl_80347394 != 0) {
        value = lbl_80347394->data_24->value_5C;
        return value;
    }
    return battle_members[index]->value_100;
}
