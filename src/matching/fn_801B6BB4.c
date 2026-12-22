typedef signed short s16;
typedef signed char s8;
typedef unsigned short u16;
typedef struct Context {
    float depth;
    char pad4[0x34];
    float scale;
} Context;
typedef struct Globals {
    char pad0[0xC];
    void *draw;
    char pad10[4];
    void *resources;
} Globals;
typedef struct Item0 {
    char pad0[0x11];
    s8 icon;
    char pad12[0xE];
} Item0;
typedef struct Item5 {
    char pad0[0x12];
    s8 icon;
    char pad13[0x11];
} Item5;
typedef struct Packet {
    void *resource;
    float depth,alpha,scale;
    void *draw;
    int mode;
    u16 flags;
} Packet;
extern Globals menu_resource_root;
extern const Item0 weapon_records[];
extern const Item5 ship_cannon_records[];
extern const u16 weapon_icon_sprites[],cannon_icon_sprites[4],item_category_icon_sprites[];
extern const float lbl_8034B9FC;
extern int item_category(int);
extern void *sprite_file_find_group(void *,int);
extern void menu_sprites_draw_list_at_state(Packet *,float *);
extern void menu_sprites_draw_list_state(void *,void *,int,float,float,float,float,float);
void menu_draw_item_icon(Context *context, float *xy, int id, int mode, int dx, int dy, float alpha)
{
 Packet packet;
 float position[2];
 int category;
    if ((s16)id  ==  -1) return;
 category = item_category(id);
    switch (category) {
 case 0:
    position[0] = xy[0] + (s16)dx;
    position[1] = xy[1] + (s16)dy;
    packet.alpha = alpha;
    packet.scale = context->scale;
    packet.draw = menu_resource_root.draw;
    packet.depth = lbl_8034B9FC + context->depth;
    packet.mode = mode;
    packet.flags = 13;
    packet.resource = sprite_file_find_group(menu_resource_root.resources,weapon_icon_sprites[weapon_records[(s16)id].icon]);
    menu_sprites_draw_list_at_state(&packet,position);
    break;
 case 5:
    position[0] = xy[0] + (s16)dx;
    position[1] = xy[1] + (s16)dy;
    packet.alpha = alpha;
    packet.scale = context->scale;
    packet.draw = menu_resource_root.draw;
    packet.depth = lbl_8034B9FC + context->depth;
    packet.mode = mode;
    packet.flags = 13;
    packet.resource = sprite_file_find_group(menu_resource_root.resources,cannon_icon_sprites[ship_cannon_records[(s16)id-0x190].icon]);
    menu_sprites_draw_list_at_state(&packet,position);
    break;
 default:
    menu_sprites_draw_list_state(sprite_file_find_group(menu_resource_root.resources,item_category_icon_sprites[category]),menu_resource_root.draw,1,xy[0] + (s16)dx,xy[1] + (s16)dy,lbl_8034B9FC + context->depth,alpha,context->scale);
    break;
 }
}
