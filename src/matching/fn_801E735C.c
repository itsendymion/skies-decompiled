typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ActorSwitchMotionItem ActorSwitchMotionItem;
typedef struct ActorSwitchMotionList ActorSwitchMotionList;
typedef struct ActorSwitchMotionListOwner ActorSwitchMotionListOwner;
typedef struct ActorSwitchMotionState ActorSwitchMotionState;

struct ActorSwitchMotionItem {
    u32 pad_0;
    u32 count_4;
};

struct ActorSwitchMotionList {
    u32 count_0;
    ActorSwitchMotionItem *items_4[];
};

struct ActorSwitchMotionListOwner {
    unsigned char pad_0[0x1C];
    ActorSwitchMotionList *list_1C;
};

struct ActorSwitchMotionState {
    unsigned char pad_0[0xE8];
    ActorSwitchMotionItem *current_E8;
    unsigned char pad_EC[4];
    ActorSwitchMotionItem *previous_F0;
    unsigned char pad_F4[0x98];
    f32 phase_18C;
    f32 value_190;
    unsigned char pad_194[4];
    s32 mode_198;
    s32 flag_19C;
    f32 previous_phase_1A0;
    f32 offset_1A4;
    unsigned char pad_1A8[0x20];
    ActorSwitchMotionListOwner *list_owner_1C8;
};

extern const f32 lbl_8034BFF0;
extern const f32 lbl_8034C004;

void actor_switch_motion(s32 index, ActorSwitchMotionState *state, f32 value) {
    f32 previous_phase;
    ActorSwitchMotionList *list;
    ActorSwitchMotionList *entries;
    ActorSwitchMotionItem **items;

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
        items = (ActorSwitchMotionItem **)entries;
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
