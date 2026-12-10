typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801E735CItem Fn801E735CItem;
typedef struct Fn801E735CList Fn801E735CList;
typedef struct Fn801E735CListOwner Fn801E735CListOwner;
typedef struct Fn801E735CState Fn801E735CState;

struct Fn801E735CItem {
    u32 pad_0;
    u32 count_4;
};

struct Fn801E735CList {
    u32 count_0;
    Fn801E735CItem *items_4[];
};

struct Fn801E735CListOwner {
    unsigned char pad_0[0x1C];
    Fn801E735CList *list_1C;
};

struct Fn801E735CState {
    unsigned char pad_0[0xE8];
    Fn801E735CItem *current_E8;
    unsigned char pad_EC[4];
    Fn801E735CItem *previous_F0;
    unsigned char pad_F4[0x98];
    f32 phase_18C;
    f32 value_190;
    unsigned char pad_194[4];
    s32 mode_198;
    s32 flag_19C;
    f32 previous_phase_1A0;
    f32 offset_1A4;
    unsigned char pad_1A8[0x20];
    Fn801E735CListOwner *list_owner_1C8;
};

extern const f32 lbl_8034BFF0;
extern const f32 lbl_8034C004;

void actor_switch_motion(s32 index, Fn801E735CState *state, f32 value) {
    f32 previous_phase;
    Fn801E735CList *list;
    Fn801E735CList *entries;
    Fn801E735CItem **items;

    previous_phase = state->phase_18C;
    state->previous_phase_1A0 = previous_phase;
    state->phase_18C = lbl_8034BFF0;
    state->value_190 = value;
    state->offset_1A4 = lbl_8034BFF0;
    state->mode_198 = 0;
    state->flag_19C = 0;

    list = state->list_owner_1C8->list_1C;
    if (index < list->count_0) {
        entries = list + 1;
        items = (Fn801E735CItem **)entries;
        if (items[index] != 0) {
            state->previous_F0 = state->current_E8;
            state->current_E8 = items[index];
        } else {
            state->current_E8 = 0;
        }
    } else {
        state->current_E8 = 0;
    }

    if (state->current_E8 != 0 && lbl_8034BFF0 > value) {
        state->phase_18C = (f32)state->current_E8->count_4 - lbl_8034C004;
    }
}
