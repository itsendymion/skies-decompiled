/* script_cmd_treasure: script opcode OP TREASURE (scpteve.c). 
 * GC/1.3.2, -use_lmw_stmw on: 0x814, 0 differ.
 * Reads a chest actor id, looks up its reward (item/count or gold) in the
 * scpteve.c reward table, formats the result message, sets the chest's
 * collected flag (0x800 + planner slot), grants items/gold up to the caps
 * (99 items, 99,999,999 gold), pushes the return cursor and jumps to one of
 * the two embedded treasure scripts. */
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
} Vector;

typedef struct PlannerSelector {
    s32 type_00;
    u8 pad_04[0x20];
    s32 value_24;
} PlannerSelector;

typedef struct PlannerInfo {
    u8 pad_00[0x10];
    PlannerSelector *selector_10;
} PlannerInfo;

typedef struct BattleActor {
    u8 pad_000[0x1C8];
    PlannerInfo *info_1C8;
} BattleActor;

typedef struct ScriptGlobals {
    u8 pad_0000[0x15C8];
    s32 treasure_opened_15C8;
    u8 pad_15CC[0x2AE];
    s16 return_depth_187A;
    u32 return_cursors_187C[1];
} ScriptGlobals;

typedef struct PartyStore {
    u8 pad_000[0x34C];
    u32 gold_34C;
} PartyStore;

typedef struct RuntimeState {
    u8 pad_00[0x20];
    s32 field_20;
} RuntimeState;

typedef struct BattleMode {
    u8 pad_00[4];
    s32 mode_04;
    s8 code_08;
} BattleMode;

extern PartyStore game_progress;
extern ScriptGlobals field_script_state;
extern u32 event_flag_bits[];
extern BattleMode party_route;
/* Byte view: the typed field read (f32)state.field_20 colours the
 * conversion FPRs differently (8 differ), as in the twin script_cmd_grant_pickup. */
extern u8 live_camera[];
extern char script_award_message_text[];

extern f32 script_eval_expression(u8 **cursor);
extern BattleActor *actor_find_by_id(u16 identifier);
extern s8 inventory_owned_count(s16 item);
extern void *item_data_row(s16 value);
extern void inventory_add_item(s16 value);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern s32 script_object_queue_tag12(u32 identifier, u32 field_1C, u32 field_20, s32 amount);
extern s32 script_object_queue_tag20(u32 identifier, u32 field_1C, u32 field_20, s32 amount, u32 field_2C,
                       f32 value);
extern s32 script_object_queue_tag0a(u32 identifier, const Vector *position, u32 field_28, u32 field_2C,
                       u32 field_30, s32 amount);
extern s32 script_object_queue_tag03(u32 identifier, u32 field_1C);
extern s32 script_object_queue_tag13(u32 identifier, u32 field_1C, u32 field_20, s32 amount);
extern s32 script_task_queue_tag0d(u32 identifier);
extern s32 script_message_show_text(const char *source);
extern s32 script_prerequisite_queue(u32 identifier);
extern void debug_print_compiled_out(const char *format, ...);

#define HAS_SPECIAL_ROUTE(state)                                                           \
    (((state)->mode_04 == 0x1C && (state)->code_08 == 0x62) ||                             \
     ((state)->mode_04 == 0x7A && (state)->code_08 == 0x61) ||                             \
     ((state)->mode_04 == 0x7D && (state)->code_08 == 0x61) ||                             \
     ((state)->mode_04 == 0x7D && (state)->code_08 == 0x62) ||                             \
     ((state)->mode_04 == 0x7D && (state)->code_08 == 0x64))

static inline s32 treasure_collected(u32 word, u32 slot) {
    s32 owned = event_flag_bits[word] & (1 << (slot & 0x1F));
    return owned != 0;
}

typedef struct UnlockChoice {
    s32 result;
    u32 flag;
} UnlockChoice;

typedef struct RewardEntry {
    u32 item;
    u32 count;
} RewardEntry;

/* scpteve.c .rodata pool (retail script_messages_constants + 0x000..0xE70): the code
 * addresses these objects as offsets from one pool base, so they are defined
 * in retail order; contents are extracted game data generated from the local
 * retail image by the data-header generator.  The embedded script is two
 * separate scripts (each starts 0, 0x50000021 and ends 0x5000000A, 0x1D, 0x0C):
 * the plain chest script at 0xC04 and the special-route script at 0xC80. */
#include "generated/scpteve_rodata.h"
static const char pool_text_000[] = SCPTEVE_TEXT_000;
static const char pool_text_0EC[] = SCPTEVE_TEXT_0EC;
static const char pool_text_1F4[] = SCPTEVE_TEXT_1F4;
static const UnlockChoice unlock_choices[21] = SCPTEVE_UNLOCK_CHOICES;
static const RewardEntry pool_rewards_3A0[119] = SCPTEVE_REWARDS;
static const char pool_text_758[] = SCPTEVE_TEXT_758;
static const char pool_text_7CC[] = SCPTEVE_TEXT_7CC;
static const char pool_text_838[] = SCPTEVE_TEXT_838;
static const char pool_text_880[] = SCPTEVE_TEXT_880;
static const char pool_text_8CC[] = SCPTEVE_TEXT_8CC;
static const char pool_text_948[] = SCPTEVE_TEXT_948;
static const char pool_text_994[] = SCPTEVE_TEXT_994;
static const char pool_text_9E8[] = SCPTEVE_TEXT_9E8;
static const char pool_text_A60[] = SCPTEVE_TEXT_A60;
static const char pool_text_ADC[] = SCPTEVE_TEXT_ADC;
static const char pool_text_B38[] = SCPTEVE_TEXT_B38;
static const char pool_text_BD0[] = SCPTEVE_TEXT_BD0;
static const u32 pool_script_C04[31] = SCPTEVE_SCRIPT_C04;
static const u32 pool_script_C80[15] = SCPTEVE_SCRIPT_C80;
static const char pool_text_CBC[] = SCPTEVE_TEXT_CBC;
static const char pool_text_CD8[] = SCPTEVE_TEXT_CD8;
static const char pool_text_CF4[] = SCPTEVE_TEXT_CF4;
static const char pool_text_D1C[] = SCPTEVE_TEXT_D1C;
static const char pool_text_D40[] = SCPTEVE_TEXT_D40;
static const char pool_text_D78[] = SCPTEVE_TEXT_D78;
static const char pool_text_DA8[] = SCPTEVE_TEXT_DA8;
static const char pool_text_DC8[] = SCPTEVE_TEXT_DC8;
static const char pool_text_DE4[] = SCPTEVE_TEXT_DE4;
static const char pool_text_E20[] = SCPTEVE_TEXT_E20;
static const char pool_text_E5C[] = SCPTEVE_TEXT_E5C;

s32 script_cmd_treasure(u32 flags, ParserState *state) {
    u8 *cursor;
    u32 word_offset;
    s32 planner_slot;
    s32 actor_id;
    s32 command_id;
    s32 requested_amount;
    s32 index;
    u32 available;
    s32 amount;
    s32 parsed;
    s32 valid;
    s32 active;
    s32 special;
    u32 bit_index;
    u32 next_cursor;
    f32 height;
    char first[0x18];
    char second[0x18];
    Vector vector;

    if ((flags & 1) != 0) {

        cursor = (u8 *)state->cursor_1C;
        cursor += 4;
        if (3.4028235e+38f == *(f32 *)cursor) {
            cursor += 4;
            parsed = 0x7FFFFFFF;
        } else {
            parsed = (s32)script_eval_expression(&cursor);
        }
        actor_id = (u16)parsed;
        state->cursor_1C = (u32)cursor;

        {
            BattleActor *actor;
            PlannerSelector *selector;
            actor = actor_find_by_id(actor_id);
            if (actor == 0) {
                debug_print_compiled_out(pool_text_E5C);
            }
            selector = actor->info_1C8->selector_10;
            if (selector->type_00 > 8) {
                planner_slot = selector->value_24;
            } else {
                planner_slot = 0;
            }
        }

        {
            const RewardEntry *choice = pool_rewards_3A0;
            command_id = choice[planner_slot].item;
            requested_amount = choice[planner_slot].count;
        }
        if (command_id < 0x200) {
            available = inventory_owned_count((s16)command_id);
            fn_8025CB24(first, "%d", requested_amount);
            fn_8025CB24(second, "%s", first);
        } else {
            fn_8025CB24(first, "%d", requested_amount);
            fn_8025CB24(second, "%s gold", first);
            available = game_progress.gold_34C;
        }

        bit_index = (u32)planner_slot + 0x800U;
        word_offset = (bit_index >> 5);
        field_script_state.treasure_opened_15C8 = 1;
        active = treasure_collected(word_offset, bit_index);
        if (active == 1) {
            if (command_id < 0x200) {
                fn_8025CB24(script_award_message_text, pool_text_D40, item_data_row((s16)command_id),
                            second);
            } else {
                fn_8025CB24(script_award_message_text, pool_text_D78, second);
            }
            script_message_show_text(script_award_message_text);

            field_script_state.return_cursors_187C[++field_script_state.return_depth_187A] = state->cursor_1C;

            if (HAS_SPECIAL_ROUTE(&party_route)) {
                script_prerequisite_queue(0xFFFF);
                if (party_route.mode_04 == 0x1C && party_route.code_08 == 0x62) {
                    script_object_queue_tag12(0xFFFF, 1, 0, 100);
                }
                state->cursor_1C = (u32)pool_script_C80;
            } else {
                script_object_queue_tag12(0xFFFF, 1, 0, 100);
                script_object_queue_tag20(0xFFFF, 1, 0x7FFFFFFF, 100, 1, 5.0f);
                state->cursor_1C = (u32)pool_script_C04;
            }
        } else {

            valid = 0;
            if (command_id < 0x200) {
                if ((u32)available < 0x63) {
                    valid = 1;
                }
            } else if ((u32)available < 0x05F5E0FF) {
                valid = 1;
            }

            if (valid != 0) {
                amount = requested_amount;
                if (command_id < 0x200) {
                    if ((u32)(available + amount) > 0x63) {
                        amount = 0x63 - available;
                    } else {
                        amount = requested_amount;
                    }
                } else if ((u32)(available + amount) > 0x05F5E0FF) {
                    amount = 0x05F5E0FF - available;
                } else {
                    amount = requested_amount;
                }

                if (command_id < 0x200) {
                    fn_8025CB24(script_award_message_text, pool_text_DA8, item_data_row((s16)command_id),
                                second);
                } else {
                    fn_8025CB24(script_award_message_text, pool_text_DC8, second);
                }
                script_message_show_text(script_award_message_text);
                event_flag_bits[word_offset] |= 1 << (bit_index & 0x1F);

                if (command_id < 0x200) {
                    index = 0;
                    while (index < amount) {
                        inventory_add_item((s16)command_id);
                        index++;
                    }
                } else {
                    game_progress.gold_34C += amount;
                }

                script_object_queue_tag13(actor_id, 0, 0x7FFFFFFF, 100);
                if (HAS_SPECIAL_ROUTE(&party_route)) {
                    script_prerequisite_queue(0xFFFF);
                    if (party_route.mode_04 == 0x1C && party_route.code_08 == 0x62) {
                        script_object_queue_tag12(0xFFFF, 1, 0, 100);
                    }
                } else {
                    script_object_queue_tag12(0xFFFF, 1, 0, 100);
                    height = 0.005493164f * (f32)*(s32 *)(live_camera + 0x20);
                    vector.x = vector.z = 0.0f;
                    vector.y = height;
                    script_object_queue_tag0a(0xFFFF, &vector, 5, 2, 0x7FFFFFFF, 200);
                    script_object_queue_tag03(0xFFFF, 1);
                    script_object_queue_tag13(0xFFFF, 0x32, 0x7FFFFFFF, 100);
                }
                script_task_queue_tag0d(actor_id);
            } else {
                if (HAS_SPECIAL_ROUTE(&party_route)) {
                    script_prerequisite_queue(0xFFFF);
                    if (party_route.mode_04 == 0x1C && party_route.code_08 == 0x62) {
                        script_object_queue_tag12(0xFFFF, 1, 0, 100);
                    }
                } else {
                    script_object_queue_tag12(0xFFFF, 1, 0, 100);
                }
                if (command_id < 0x200) {
                    fn_8025CB24(script_award_message_text, pool_text_DE4, item_data_row((s16)command_id),
                                second);
                } else {
                    fn_8025CB24(script_award_message_text, pool_text_E20, second);
                }
                script_message_show_text(script_award_message_text);
            }

            field_script_state.return_cursors_187C[++field_script_state.return_depth_187A] = state->cursor_1C;
            special = HAS_SPECIAL_ROUTE(&party_route);
            next_cursor = (u32)pool_script_C04;
            if (special != 0) {
                next_cursor = (u32)pool_script_C80;
            }
            state->cursor_1C = next_cursor;
        }
    }
    return 0;
}
