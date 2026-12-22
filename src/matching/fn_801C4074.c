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
    u8 unknown[8];
    f32 x,y;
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
    f32 z,rgb,alpha;
    Resource *resource;
    u32 color_source;
    u16 flags;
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
extern void menu_sprite_quad_fill(void *,Source *,Model *,u32,f32,f32,f32);
extern void primitive_textured_strip_2d(void *,u32,u32);
/*
 * Draws every model of event->list as a textured quad at the list's x/y,
 * stepping depth by 0.05 per model. Flags 2/4 push a temporary render state;
 * flag 1 is passed to the vertex submit.
 */
void menu_sprites_draw_list_at_origin(Event *event) {
    Context context;
    u8 bytes[4];
    u32 original;
    int i;
    void *output;
    Source *source;
    Model *model;
    f32 z;
    if(event->list==0)return;
    if(event->flags&6) {
    draw_context_init_default(&context);
    context.flags|=(event->flags>>2)&1;
    if(event->flags&2){context.mode=8;context.operation=10;}
    draw_context_push(&context);
    }
    render_texture_select_list(event->resource);
    output=menu_sprite_output;
    for(i=0;(u32)i<event->list->count;i++) {
    /* lbl_8034BBD4 = 0.05f depth step per model. */
    z=lbl_8034BBD4*(f32)i+event->z;
    model=&event->list->models[i];
    source=&event->list->sources[model->source];
    original=model->color;
    /* Retail quirk: these scaled bytes are unused; the unscaled colour is drawn. */
    packed_colour_scale_bytes(original,bytes,event->rgb,event->alpha);
    menu_sprite_quad_fill(output,source,model,model->color,event->list->x,event->list->y,z);
    render_texture_bind_by_key(*event->resource->entries[source->texture].texture->data);
    primitive_textured_strip_2d(output,4,event->flags&1);
    model->color=original;
    }
    if(event->flags&6){draw_context_pop(0);draw_context_reapply_full();}
}
