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
} Object;
extern Resources menu_resource_root;
extern int reset_in_progress;
extern const float lbl_8034B874, lbl_8034B878, lbl_8034B87C;
extern List *sprite_file_find_group(void *, int);
extern void menu_sprites_draw_list_at_state(Draw *, float *), menu_sprites_draw_list_at_origin(Draw *);
/* Tiled backdrop task callback: draws an 8x10 grid of 64-unit tiles and
 * the overlay lists every frame; shutdown sets completion flag 0x40.
 */
void shop_backdrop_task(Object *object) {
  /* global shutdown request */
  if (reset_in_progress)
    object->phase = 255;
  switch (object->phase) {
  case 0:
  case 254: {
    float depth = lbl_8034B874;
    Draw draw;
    int y, x;
    draw.list = sprite_file_find_group(menu_resource_root.slots[6], 0);
    draw.z = lbl_8034B874;
    draw.rgb = draw.alpha = lbl_8034B878;
    draw.resource = menu_resource_root.slots[3];
    draw.flags = 1;
    draw.color_source = 0;
    for (y = 0; y < 8; y++) {
      for (x = 0; x < 10; x++) {
        float position[2];
        draw.z = depth;
        position[0] = (float)(x * 64);
        position[1] = (float)(y * 64);
        menu_sprites_draw_list_at_state(&draw, position);
        depth += lbl_8034B87C;
      }
    }
    draw.list = sprite_file_find_group(menu_resource_root.slots[5], 0);
    depth += lbl_8034B87C;
    draw.z = depth;
    draw.flags = 3;
    draw.resource = menu_resource_root.slots[3];
    menu_sprites_draw_list_at_origin(&draw);
    draw.flags = 1;
    draw.resource = menu_resource_root.slots[2];
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 0);
    depth += lbl_8034B87C;
    draw.z = depth;
    menu_sprites_draw_list_at_origin(&draw);
    depth += lbl_8034B87C * (float)sprite_file_find_group(menu_resource_root.slots[7], 0)->count;
    draw.z = depth;
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 3);
    menu_sprites_draw_list_at_origin(&draw);
    depth += lbl_8034B87C * (float)sprite_file_find_group(menu_resource_root.slots[7], 3)->count;
    draw.z = depth;
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 1);
    menu_sprites_draw_list_at_origin(&draw);
    draw.z = depth +
             lbl_8034B87C * (float)sprite_file_find_group(menu_resource_root.slots[7], 1)->count;
    draw.list = sprite_file_find_group(menu_resource_root.slots[7], 2);
    menu_sprites_draw_list_at_origin(&draw);
    draw.resource = menu_resource_root.slots[2];
    draw.list = sprite_file_find_group(menu_resource_root.slots[8], 13);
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
