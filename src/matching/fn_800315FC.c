typedef signed char s8;
typedef signed int s32;

typedef struct Obj315FCData {
    s8 index;
} Obj315FCData;

typedef struct Obj315FCInner {
    char pad0[0x10];
    char *path;
    char pad14[0x38];
    Obj315FCData *data;
} Obj315FCInner;

typedef struct Obj315FC {
    char pad0[0x24];
    Obj315FCInner *inner;
} Obj315FC;

typedef struct Obj315FCLoopState {
    Obj315FCData *data;
    Obj315FC **table;
} Obj315FCLoopState;

extern Obj315FC *battle_character_tasks[12];

extern s8 battle_side_with_characters_left(void);
extern s8 battle_name_classify_six_pairs(char *arg0);
extern void battle_slot_activity_mode(s32 arg0);
extern void battle_status_window_set_activity(s32 arg0, s8 arg1, s32 arg2, s32 arg3);

void battle_actors_mark_by_model_kind(void) {
    s8 mode = battle_side_with_characters_left();
    Obj315FCLoopState state;
    s8 i;

    if (mode != 0) {
        state.table = battle_character_tasks;
        for (i = 0; i < 12; i++) {
            Obj315FC *obj = state.table[i];

            if (obj != 0) {
                Obj315FCInner *inner = obj->inner;
                state.data = inner->data;

                if (battle_name_classify_six_pairs(inner->path + 0xC) < 0) {
                    if (mode == 2) {
                        s32 index = state.data->index;
                        battle_slot_activity_mode(index);
                        battle_status_window_set_activity(index, 3, 30, 1);
                    }
                } else if (mode == 1) {
                    s32 index = state.data->index;
                    battle_slot_activity_mode(index);
                    battle_status_window_set_activity(index, 3, 30, 1);
                }
            }
        }
    }
}
