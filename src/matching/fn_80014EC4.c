typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80014EC4Object {
    u8 pad_00[0x134];
    u32 field_134;
} Fn80014EC4Object;

typedef struct Fn80014EC4Child {
    u8 pad_00[0x4C];
    Fn80014EC4Object *object_4C;
} Fn80014EC4Child;

typedef struct Fn80014EC4Root {
    u8 pad_00[0x24];
    Fn80014EC4Child *child_24;
} Fn80014EC4Root;

typedef struct Fn80014EC4Input {
    s8 index_00;
    u8 pad_01[0x47];
    s8 selected_48;
} Fn80014EC4Input;

extern int battle_resources_ready(void);
extern Fn80014EC4Root *battle_character_find_by_id(s8 index);

int battle_input_selected_object_ready(Fn80014EC4Input *input)
{
    Fn80014EC4Root *root;
    int result;

    if (input->selected_48 != input->index_00) {
        if (battle_resources_ready() == 0) {
            result = 0;
        } else {
            root = battle_character_find_by_id(input->selected_48);
            if (root != 0) {
                result = root->child_24->object_4C->field_134 != 0;
            } else {
                result = 1;
            }
        }
    } else {
        result = 1;
    }

    return result;
}
