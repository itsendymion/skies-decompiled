typedef signed int s32;
typedef signed short s16;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct StorageState {
  s32 state_00;
  u8 pad_04[4];
  s32 mode_08;
  s32 input_state_0C;
  s32 field_10;
  u8 pad_14[8];
  s32 flag_1C;
} StorageState;
typedef struct Controller {
  u8 pad_00[8];
  u32 flags_08;
} Controller;
extern const char storage_screen_strings[];
extern const char *storage_messages[];
extern const s8 storage_slot_letters[3];
extern Controller *pad_record_table[];
extern void *text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern void *text_queue_at_position(s16 x, s16 y, const char *text);
extern s32 memory_card_poll_both_slots(void *value);
/* Storage state 1: "insufficient space" messages (status 7) or "card
 * detected"; re-polls every frame and fades out with result 0 on A. */
void storage_state1_no_space_or_card(StorageState *state) {
  const char *messages = storage_screen_strings;
  if (state->input_state_0C == 7) { /* no room, existing save present */
    text_add_debug_line(24, 200, messages + 0x5D4, storage_slot_letters[state->field_10]); /* 'A' or 'B' */
    text_queue_at_position(24, 272, messages + 0x624);
    text_queue_at_position(24, 344, messages + 0x678);
    text_queue_at_position(24, 392, messages + 0x6A8);
  } else {
    text_queue_at_position(24, 320, storage_messages[18]);
  }
  state->input_state_0C = memory_card_poll_both_slots(&state->field_10);
  if (state->input_state_0C != 0 && state->input_state_0C != 7) {
    state->state_00 = 2;
  } else if (state->flag_1C == 0 && (pad_record_table[0]->flags_08 & 0x100)) {
    state->flag_1C = 3;
    state->mode_08 = 0;
  }
}
