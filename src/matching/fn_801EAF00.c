typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RouteObjectMessageTransitionObject {
    u8 pad_0000[0x1EC];
    s8 state_01EC;
    u8 pad_01ED[0x1B];
    s16 field_0208;
} RouteObjectMessageTransitionObject;

typedef struct RouteObjectMessageTransitionBlock {
    u32 field_00;
    u8 pad_04[4];
    const char *field_08;
} RouteObjectMessageTransitionBlock;

typedef struct RouteObjectMessageTransitionGlobal {
    u8 pad_0000[0x15C8];
    s32 field_15C8;
} RouteObjectMessageTransitionGlobal;

extern s32 field_puzzle_mode;
extern RouteObjectMessageTransitionBlock *field_puzzle_message_block;
extern const char puzzle_transition_text[];
extern RouteObjectMessageTransitionGlobal field_script_state;

extern void *sound_effect_play(s32 first, s32 enabled, s32 second);
extern RouteObjectMessageTransitionBlock *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 field_message_post(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void field_record_remove_by_kind(s32 value);
extern void inventory_add_item(s16 value);

void route_object_message_transition(RouteObjectMessageTransitionObject *object)
{
    switch (object->state_01EC) {
    case 3:
        if (field_puzzle_mode != 2) {
            sound_effect_play(4, 1, 11);
            field_puzzle_message_block = arena_allocate_counted_list0(1, 12);
            field_puzzle_message_block->field_00 = 0;
            field_puzzle_message_block->field_08 = puzzle_transition_text;
            field_script_state.field_15C8 = 1;
            field_message_post(5, 0, 0, (u32)field_puzzle_message_block);
        }
        object->state_01EC = 4;
        break;
    case 4:
        if (field_puzzle_mode != 2) {
            if (field_puzzle_message_block->field_00 != 2) {
                break;
            }
            field_record_remove_by_kind(5);
            inventory_add_item(360);
            object->state_01EC = 5;
            field_script_state.field_15C8 = 0;
            object->field_0208 = 1;
        } else {
            object->state_01EC = 5;
            object->field_0208 = 1;
        }
        break;
    default:
        break;
    }
}
