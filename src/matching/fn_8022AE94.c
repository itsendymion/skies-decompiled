typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct FloatRecord {
  u16 field_00;
  u8 pad_02[2];
  f32 field_04;
  f32 field_08;
  f32 field_0c;
  s32 field_10;
  s32 field_14;
  f32 field_18;
  f32 field_1c;
  s32 field_20;
  s32 field_24;
  s32 field_28;
  s32 field_2c;
  s32 field_30;
  f32 field_34;
  f32 field_38;
  f32 field_3c;
  f32 field_40;
  f32 field_44;
  f32 field_48;
} FloatRecord;

typedef struct MenuState {
  s32 state_00, field_04, result_08, input_0C, field_10, field_14, active_18,
      phase_1C;
} MenuState;
typedef struct Screen {
  u8 pad_00[0x28];
  f32 width_28, height_2C;
} Screen;
typedef struct Inner {
  u8 pad_00[0x20];
  void *resource_20;
} Inner;
typedef struct Resource {
  u8 pad_00[4];
  Inner *inner_04;
} Resource;
extern MenuState storage_screen_state;
extern Screen projection_state;
extern Resource *boot_screen_model;
extern void (*storage_states[])(MenuState *state);
extern void (*storage_phases[])(MenuState *state);
extern void plain_sprite_set_placement(FloatRecord *, f32, f32, f32, f32, f32, f32, f32);
extern void sprite_draw_textured_quad(void *, FloatRecord *);
extern void text_style_set_colour(s32);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32);
/* One frame of the memory-card (storage) screen: background quad, state
 * handler (storage_states) and fade-phase handler (storage_phases). Returns 2
 * while running, else the result (0 = continue, 1 = back to boot screens). */
s32 storage_screen_run_frame(void) {
  MenuState *state = &storage_screen_state;
  f32 saved_depth;
  if (state->state_00 != 0 && state->state_00 != 7) { /* not first poll / exit */
    FloatRecord rectangle;
    plain_sprite_set_placement(&rectangle, -10000.0f, 0.0f, 0.0f, projection_state.width_28,
                projection_state.height_2C, 0.0f, 0.0f);
    rectangle.field_24 = 0xFF000000;
    rectangle.field_28 = 0xFF808080;
    rectangle.field_2c = 0xFF808080;
    rectangle.field_30 = 0xFF000000;
    sprite_draw_textured_quad(boot_screen_model->inner_04->resource_20, &rectangle);
  }
  text_style_set_colour(-1); /* text colour white */
  saved_depth = text_style_get_depth();
  text_style_set_depth(-100.0f);
  storage_states[state->state_00](state);
  text_style_set_depth(saved_depth);
  if (state->active_18 != 0) {
    storage_phases[state->phase_1C](state);
    if (state->phase_1C != 5) /* phase 5 = fade-out finished */
      return 2;
    else
      return state->result_08;
  } else
    return state->result_08;
}
