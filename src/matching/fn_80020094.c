typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80020094Record {
    s16 kind_00;
    s16 type_02;
    s16 slot_04;
    u8 pad_06[6];
    s16 value_0C;
    u8 pad_0E[0x0A];
} Fn80020094Record;

typedef struct Fn80020094State {
    u8 pad_00[0xDC];
    Fn80020094Record *records_DC;
    void *resource_E0;
    u8 pad_E4[8];
    u32 flags_EC;
} Fn80020094State;

typedef struct Fn80020094Middle {
    u8 pad_00[0x4C];
    Fn80020094State *state_4C;
} Fn80020094Middle;

extern void *battle_task_kind_callback(s16 index);

s16 battle_actor_find_record_with_callback(Fn80020094Middle *middle, s16 kind, s16 value, s8 flag)
{
    s16 i;
    Fn80020094State *state;
    Fn80020094Record *records;

    i = 0;
    state = middle->state_4C;
    if (kind == 0x16) {
        kind = 0x15;
    }
    records = state->records_DC;
    for (; records[i].type_02 != 3; i++) {
        if (state->records_DC[i].kind_00 == kind) {
            switch (kind) {
            case 0x18:
            case 0x1D:
            case 0x1E:
                if (state->records_DC[i].value_0C != value) {
                    continue;
                }
                if (flag == 0) {
                    state->resource_E0 = battle_task_kind_callback(state->records_DC[i].slot_04);
                }
                return i;
            case 0x0E:
                if (flag == 0) {
                    state->resource_E0 = battle_task_kind_callback(0x0D);
                } else {
                    state->flags_EC |= 2;
                }
                return i;
            case 0x09:
                if (flag == 0) {
                    state->resource_E0 = battle_task_kind_callback(0x0B);
                }
                return i;
            case 0x0A:
                if (flag == 0) {
                    state->resource_E0 = battle_task_kind_callback(0x0C);
                }
                return i;
            default:
                if (flag == 0) {
                    state->resource_E0 = battle_task_kind_callback(state->records_DC[i].slot_04);
                }
                return i;
            }
        }
    }
    if (kind == 0x0E && flag == 0) {
        state->resource_E0 = battle_task_kind_callback(0x0D);
        return 0;
    }
    if (kind == 0x25 && flag == 0) {
        state->resource_E0 = battle_task_kind_callback(0x0E);
        return 0;
    }
    return -1;
}
