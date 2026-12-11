typedef unsigned short u16;

typedef struct ListCursorResetDisplayPositionChild {
  char pad_00[0x08];
  float field_08;
  float field_0C;
  char pad_10[0x0A];
  u16 field_1A;
} ListCursorResetDisplayPositionChild;

typedef struct ListCursorResetDisplayPositionObj {
  char pad_00[0x30];
  ListCursorResetDisplayPositionChild *field_30;
} ListCursorResetDisplayPositionObj;

extern const float lbl_8034B7C4;

/* Resets a list cursor's display position: y = row * 24, x = 0. */
void list_cursor_reset_display_position(ListCursorResetDisplayPositionObj *obj) {
  obj->field_30->field_0C = (float)(obj->field_30->field_1A * 0x18);
  obj->field_30->field_08 = lbl_8034B7C4;
}
