typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct List {
  void *sources, *models;
  u32 count;
} List;
typedef struct Draw {
  List *list;
  float z, rgb, alpha;
  void *resource;
  u32 color_source;
  u16 flags;
} Draw;
typedef struct Resources {
  void *slots[10];
} Resources;
typedef struct Object {
  u8 pad0[8];
  struct Object *parent;
  u8 padc[12];
  u8 flags, phase;
  u8 pad1a[10];
  void *payload;
} Object;
extern Resources menu_resource_root;
extern int reset_in_progress;
extern const float lbl_8034B6B0, lbl_8034B6B4, lbl_8034B6B8;
extern List *sprite_file_find_group(void *, int);
extern void menu_sprites_draw_list_at(Draw *, float *), menu_sprites_draw_list_at_origin(Draw *);
extern const float lbl_8034B6BC, lbl_8034B6C0, lbl_8034B6C4, lbl_8034B6C8, lbl_8034B6CC;
void save_display_backdrop_task(Object *object) {
  if (reset_in_progress)
    object->phase = 255;
  switch (object->phase) {
  case 0:
  case 254: {
    float depth = lbl_8034B6B0;
    Draw draw;
    int y, x;
    draw.list = sprite_file_find_group(menu_resource_root.slots[6], 0);
    draw.z = lbl_8034B6B0;
    draw.alpha = lbl_8034B6B4;
    draw.rgb = *(float *)((u8 *)object->parent->payload + 0x18);
    draw.resource = menu_resource_root.slots[3];
    draw.flags = 0;
    draw.color_source = 0;
    for (y = 0; y < 8; y++) {
      for (x = 0; x < 10; x++) {
        float position[2];
        draw.z = depth;
        position[0] = (float)(x * 64);
        position[1] = (float)(y * 64);
        menu_sprites_draw_list_at(&draw, position);
        depth += lbl_8034B6B8;
      }
    }
    draw.list = sprite_file_find_group(menu_resource_root.slots[5], 0);
    draw.z = lbl_8034B6BC;
    draw.flags = 3;
    draw.resource = menu_resource_root.slots[3];
    menu_sprites_draw_list_at_origin(&draw);
    draw.flags = 1;
    draw.resource = menu_resource_root.slots[2];
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 0);
    draw.z = lbl_8034B6C0;
    menu_sprites_draw_list_at_origin(&draw);
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 3);
    draw.z = lbl_8034B6C4;
    menu_sprites_draw_list_at_origin(&draw);
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 1);
    draw.z = lbl_8034B6C8;
    menu_sprites_draw_list_at_origin(&draw);
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 2);
    draw.z = lbl_8034B6CC;
    menu_sprites_draw_list_at_origin(&draw);
    draw.resource = menu_resource_root.slots[2];
    draw.list = sprite_file_find_group(menu_resource_root.slots[8], 0);
    menu_sprites_draw_list_at_origin(&draw);
    if (object->parent->flags & 0x40)
      object->flags |= 0x40;
    break;
  }
  case 255:
    object->flags |= 0x40;
    break;
  }
}
