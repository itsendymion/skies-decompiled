typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleInputSelectedObjectReadyObject {
    u8 pad_00[0x134];
    u32 field_134;
} BattleInputSelectedObjectReadyObject;

typedef struct BattleInputSelectedObjectReadyChild {
    u8 pad_00[0x4C];
    BattleInputSelectedObjectReadyObject *object_4C;
} BattleInputSelectedObjectReadyChild;

typedef struct BattleInputSelectedObjectReadyRoot {
    u8 pad_00[0x24];
    BattleInputSelectedObjectReadyChild *child_24;
} BattleInputSelectedObjectReadyRoot;

typedef struct BattleInputSelectedObjectReadyInput {
    s8 index_00;
    u8 pad_01[0x47];
    s8 selected_48;
} BattleInputSelectedObjectReadyInput;

extern int battle_resources_ready(void);
extern BattleInputSelectedObjectReadyRoot *battle_character_find_by_id(s8 index);

int battle_input_selected_object_ready(BattleInputSelectedObjectReadyInput *input)
{
    BattleInputSelectedObjectReadyRoot *root;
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
