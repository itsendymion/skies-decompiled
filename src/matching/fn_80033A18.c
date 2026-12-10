typedef signed short s16;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef struct { float x,y,z; } Vec3f;
typedef struct { s32 x,y,z; } Angles;
typedef struct { u8 red,green,blue,alpha; } Color;
typedef struct {
    u32 header;
    Vec3f position, direction;
    u32 field1C,field20,field24;
    float width,height;
    s32 roll;
    s16 count;
    u16 field36,field38,field3A;
    Color colors[4];
    void *owner;
} Packet;
typedef struct { float x,y,z,u,v; u32 color; } Record;
extern float lbl_80348598,lbl_803485A0,lbl_803485A4,lbl_803485A8,lbl_803485AC;
typedef struct { float u,v; } UV;
typedef struct { UV vertex[4]; } TextureCoords;
extern TextureCoords battle_rectangle_uvs[];
extern s32 render_submit_flags;
extern void battle_point_transform_optional(Vec3f *,Vec3f *,void *);
extern void battle_vector_copy(Vec3f *,Vec3f *);
extern void direction_angles_from_a_to_b(Angles *,Vec3f *,Vec3f *);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(void *,float,float,float);
extern void render_matrix_rotate_yxz(void *,s32,s32,s32);
extern void render_matrix_rotate_zyx(void *,s32,s32,s32);
extern void effect_draw_textured_strip(void *,s16,Record *,s32,s32,s32);
extern void render_matrix_pop(void);
/* Draws a camera-oriented effect quad: transforms the packet position, picks
   depth by mode, UVs by index, rolls by packet->roll or by index (4..7 = 45,
   135, 225, 315 degrees) and submits it with effect_draw_textured_strip. */
void battle_draw_camera_facing_quad(Packet *packet,s16 index,void *transform,s32 mode) {
    float depth;
    Vec3f position;
    Angles angles;
    Record records[4];
    float width,height;
    s16 uv_index;
    TextureCoords *uv;
    if(packet->owner==0) return;
    /* Depth offsets: 1 = -5, 2 = -10, 3 = -15, default 0. */
    switch((s8)mode) {
    case 1: depth=lbl_803485A4; break;
    case 2: depth=lbl_803485A8; break;
    case 3: depth=lbl_803485AC; break;
    default: depth=lbl_80348598; break;
    }
    if(transform!=0) battle_point_transform_optional(&packet->position,&position,transform);
    else battle_vector_copy(&packet->position,&position);
    direction_angles_from_a_to_b(&angles,&position,&packet->direction);
    width=packet->width/2.0f;
    height=packet->height/2.0f;
    uv_index=index;
    if(index>=4) uv_index=0;
    /* Four UV sets of four corners; index >= 4 uses set 0. */
    uv=&battle_rectangle_uvs[uv_index];
    records[0].u=uv->vertex[0].u;
    records[0].v=uv->vertex[0].v;
    records[1].u=uv->vertex[1].u;
    records[1].v=uv->vertex[1].v;
    records[2].u=uv->vertex[2].u;
    records[2].v=uv->vertex[2].v;
    records[3].u=uv->vertex[3].u;
    records[3].v=uv->vertex[3].v;
    records[0].x=-width;
    records[0].y=height;
    records[1].x=-width;
    records[1].y=-height;
    records[2].x=width;
    records[2].y=height;
    records[3].x=width;
    records[3].y=-height;
    records[0].z=depth;
    records[0].color=((u32)packet->colors[0].red<<24) |
        ((u32)packet->colors[0].green<<16) |
        ((u32)packet->colors[0].blue<<8) | packet->colors[0].alpha;
    records[1].z=depth;
    records[1].color=((u32)packet->colors[1].red<<24) |
        ((u32)packet->colors[1].green<<16) |
        ((u32)packet->colors[1].blue<<8) | packet->colors[1].alpha;
    records[2].z=depth;
    records[2].color=((u32)packet->colors[2].red<<24) |
        ((u32)packet->colors[2].green<<16) |
        ((u32)packet->colors[2].blue<<8) | packet->colors[2].alpha;
    records[3].z=depth;
    records[3].color=((u32)packet->colors[3].red<<24) |
        ((u32)packet->colors[3].green<<16) |
        ((u32)packet->colors[3].blue<<8) | packet->colors[3].alpha;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0,position.x,position.y,position.z);
    if(packet->roll!=0) {
        render_matrix_rotate_yxz(0,angles.x,angles.y,packet->roll);
    } else if(index>3) {
        /* lbl_803485A0 = 65536/360: degrees to binary angle units. */
        angles.z=(s32)(lbl_803485A0*((index-4)*90+45));
        render_matrix_rotate_yxz(0,angles.x,angles.y,angles.z);
    } else {
        render_matrix_rotate_zyx(0,angles.x,angles.y,angles.z);
    }
    effect_draw_textured_strip(packet->owner,packet->count,records,4,1,render_submit_flags);
    render_matrix_pop();
}
