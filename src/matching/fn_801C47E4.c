typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;
typedef struct Source {
    u32 texture;
    f32 u0,v0,u1,v1;
} Source;
typedef struct Model {
    u32 source;
    f32 x0,y0,x1,y1;
    u32 color;
    u8 rest[0x1c];
} Model;
typedef struct List {
    Source *sources;
    Model *models;
    u32 count;
} List;
typedef struct Texture {
    u8 pad[0xc];
    void **data;
} Texture;
typedef struct TextureEntry {
    u32 unknown[2];
    Texture *texture;
} TextureEntry;
typedef struct Resource {
    TextureEntry *entries;
} Resource;
typedef struct Event {
    List *list;
    Resource *resource;
    u32 color_source;
    f32 x,y,z,rgb,alpha;
    f32 scale,angle;
    u16 flags;
    u16 kind;
} Event;
typedef struct Packet {
    u8 *output;
    Source *source;
    Model *model;
    f32 x,y,z;
    u32 color;
} Packet;
typedef struct Context {
    u32 a,b,flags;
    u8 unknown[0x10];
    u32 mode,operation,other;
} Context;
extern u8 menu_sprite_output[];
extern const f32 lbl_8034BBD4;
extern void draw_context_init_default(Context *),draw_context_push(Context *);
extern void draw_context_pop(int),draw_context_reapply_full(void);
extern void render_texture_select_list(Resource *),render_texture_bind_by_key(void *);
extern void packed_colour_scale_bytes(u32,u8 *,f32,f32);
extern void menu_sprite_quad_fill_scaled(Packet *,u8,f32,f32);
extern void primitive_textured_strip_2d(void *,u32,u32);
static inline u32 pack(const u8 *bytes) {
    return ((u32)bytes[0]<<24)+((u32)bytes[1]<<16)+((u32)bytes[2]<<8)+bytes[3];
}
/*
 * Draws every model of event->list through the scaled/rotated quad builder
 * menu_sprite_quad_fill_scaled; flag 8 uses event->color_source scaled by rgb/alpha instead of
 * each model's colour. Returns the list count.
 */
u32 menu_sprites_draw_list_scaled_rotated(Event *event) {
    Context context;
    u8 bytes[4];
    Packet packet;
    int i;
    if(event->list!=0) {
    if(event->flags&6) {
    draw_context_init_default(&context);
    context.flags|=(event->flags>>2)&1;
    if(event->flags&2){context.mode=8;context.operation=10;}
    draw_context_push(&context);
    }
    render_texture_select_list(event->resource);
    packet.output=menu_sprite_output;
    for(i=0;(u32)i<event->list->count;i++) {
    packet.x=event->x;
    packet.y=event->y;
    packet.z=lbl_8034BBD4*(f32)i+event->z;
    packet.model=&event->list->models[i];
    packet.source=&event->list->sources[packet.model->source];
    /* Flag 8: event colour scaled by rgb/alpha; otherwise the model colour. */
    if(event->flags&8) {
    packet.color=packet.model->color;
    packed_colour_scale_bytes(event->color_source,bytes,event->rgb,event->alpha);
    packet.color=pack(bytes);
    } else {
    packet.color=packet.model->color;
    }
    menu_sprite_quad_fill_scaled(&packet,(u8)event->kind,event->scale,event->angle);
    render_texture_bind_by_key(*event->resource->entries[packet.source->texture].texture->data);
    primitive_textured_strip_2d(packet.output,4,event->flags&1);
    }
    if(event->flags&6){draw_context_pop(0);draw_context_reapply_full();}
    /* Retail has no return value on the null-list path (r3 = event). */
    return event->list->count;
    }
}
