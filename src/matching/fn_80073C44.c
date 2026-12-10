typedef signed char s8;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn80073C44State {
    u8 index_00;
    char pad_01[0x163];
    f32 value_164;
} Fn80073C44State;

typedef struct Fn80073C44Inner {
    char pad_00[0x4C];
    Fn80073C44State *state_4C;
} Fn80073C44Inner;

typedef struct Fn80073C44Object {
    char pad_00[0x24];
    Fn80073C44Inner *inner_24;
} Fn80073C44Object;

extern Fn80073C44Object *battle_character_tasks[12];
extern f32 lbl_80348A60;
extern int battle_object_is_ma_model(Fn80073C44Object *object);
extern int battle_characters_on_opposite_sides(u8 index, Fn80073C44Object *object);

void battle_objects_apply_side_mode(Fn80073C44Object *object, s8 mode) {
    s8 index;

    index = 0;
    while (index < 12) {
        if (battle_character_tasks[index] != 0 &&
            battle_object_is_ma_model(battle_character_tasks[index]) == 0) {
            Fn80073C44State *state = battle_character_tasks[index]->inner_24->state_4C;

            switch (mode) {
            case 0:
                if (battle_characters_on_opposite_sides(state->index_00, object) == 0) {
                    state->value_164 = lbl_80348A60;
                }
                break;
            case 1:
                if (battle_characters_on_opposite_sides(state->index_00, object) != 0) {
                    state->value_164 = lbl_80348A60;
                }
                break;
            }
        }
        index++;
    }
}
