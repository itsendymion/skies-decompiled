typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Fn801A2304Payload {
  u8 field_00;
  u8 field_01;
  u8 pad_02[8];
  u8 field_0A;
  u8 pad_0B[0x0D];
  f32 field_18;
  u8 pad_1C[0x1F0];
  void *fields_20C[16];
} Fn801A2304Payload;

typedef struct Fn801A2304Object {
  u8 pad_00[0x24];
  Fn801A2304Payload *payload_24;
} Fn801A2304Object;

extern void *default_texture_list;
extern s32 card_menu_result;
extern const f32 lbl_8034B658;

extern void card_menu_task(Fn801A2304Object *object);
extern Fn801A2304Object *task_create_after_parent(Fn801A2304Object *owner,
                                     void (*callback)(Fn801A2304Object *));
extern Fn801A2304Payload *arena_allocate_counted_flagged_list0(s32 count, s32 size);

Fn801A2304Object *card_menu_open_to_load(Fn801A2304Object *owner, s32 value) {
  void *previous;
  Fn801A2304Object *object;
  s32 i;

  previous = default_texture_list;
  card_menu_result = 0;
  if (previous == 0) {
    return 0;
  }

  object = task_create_after_parent(owner, card_menu_task);
  object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x270);
  object->payload_24->field_01 = 1;
  object->payload_24->field_18 = lbl_8034B658;
  for (i = 0; i < 16; i++) {
    object->payload_24->fields_20C[i] = 0;
  }
  object->payload_24->field_0A = 0;
  object->payload_24->field_00 = value;

  return object;
}
