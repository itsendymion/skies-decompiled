typedef signed int s32;
typedef signed short s16;
typedef signed char s8;
extern char crew_role_names[];
extern char lbl_803467B0[8];
extern s32 field_menu_table_cell_is_set(s32 entries[][2], s32 row, s32 column);
extern const char *crew_member_record(s8 index);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 count);
extern void *text_queue_at_position(s16 x, s16 y, const char *text);

/*
 * Draws the crew role table: 11 rows (role names at crew_role_names, 9-byte
 * strings) with two crew-name columns each. An entry of -1 is empty and
 * draws the placeholder lbl_803467B0 instead.
 */
void item_panel_draw_crew_roles(s16 x, s16 y, s32 entries[][2]) {
  s32 row_y = y + 30;
  s32(*row_entries)[2] = entries;
  s32 label_x = x + 36;
  s32 first_x = x + 158;
  s32 second_x = x + 326;
  s32 row, column;
  for (row = 0; row < 11; row++, row_y += 24, row_entries++) {
    if (field_menu_table_cell_is_set(entries, row, 0)) {
      text_colour_stack_push();
      /* Filled row: role name in colour 0xFF201008. */
      text_style_set_colour(0xFF201008);
      text_queue_at_position(label_x, row_y, crew_role_names + row * 9);
    } else {
      text_colour_stack_push();
      /* Empty row: placeholder in colour 0x40201008 (only the top byte differs). */
      text_style_set_colour(0x40201008);
      text_queue_at_position(label_x, row_y, lbl_803467B0);
    }
    for (column = 0; column < 2; column++) {
      s16 draw_x, draw_y;
      if (column == 0) {
        draw_x = first_x;
        draw_y = row_y;
      } else {
        draw_x = second_x;
        draw_y = row_y;
      }
      if (field_menu_table_cell_is_set(entries, row, column)) {
        /* Crew name from the 0x24-byte crew table crew_records. */
        text_queue_at_position(draw_x, draw_y, crew_member_record((s8)(*row_entries)[column]));
      } else {
        text_queue_at_position(draw_x, draw_y, lbl_803467B0);
      }
    }
    text_colour_stack_pop(1);
  }
}
