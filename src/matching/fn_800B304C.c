#include "msl_sqrtf.h"
typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct { f32 x,y,z; } Vec3;
typedef struct { s32 x,y,z; } Angles;
typedef struct { Vec3 position; u32 color; } Vertex;
typedef struct { Vertex vertices[6]; } Packet;
typedef struct { u32 words[10]; } RenderState;
typedef struct Node Node;
struct Node {
    u32 flags;
    f32 matrix[16];
    f32 value, fade, amplitude, fadeStep;
    s16 timer, nextTimer;
    s32 available;
    u8 unknown5C[4];
    f32 velocity;
    u8 unknown64[4];
    s32 rotateX, rotateY, rotateZ;
    Node *child74, *child, *next;
};
typedef struct Output {
    u32 flags;
    Vec3 translation;
    Angles rotation;
    u8 unknown1C[12];
    f32 grow, shrink, scale30, offset, gravity, scaleTarget;
    s32 rotation40;
    f32 scale44, field48, alpha;
    s32 range[3];
    s16 frame, end, current, finished;
    u8 unknown64[6];
    u8 fadeTicks, delay;
    s16 depth;
    u8 gravityCap;
    s8 mode;
    u8 delay70, delay71;
    s8 rotationMode, motionMode;
    s16 spawn74, spawn76;
    u32 blendColor;
    s32 baseTime;
    Packet packet;
    RenderState context;
    Node *head;
} Output;
typedef struct { u8 unknown[0x1A0]; s32 enabled; } Task;
typedef struct {
    u8 unknown00[8]; s32 depthFade; f32 nearDepth, farDepth;
    u8 unknown14[0x3C]; Vec3 scale;
    u8 unknown5C[0x128]; s32 drawBlock;
    u8 unknown188[0x50]; Task *task;
} Record;
typedef struct { s32 previousRoute, route; u8 letter; u8 unknown09[3]; void *field0C, *field10; } RouteState;
extern RouteState party_route;
extern u32 radial_ring_blend_colour(Output *,u32,f32,int);
extern int draw_context_push(const RenderState *);
extern int draw_context_pop(RenderState *);
extern void render_matrix_push(void),light_bank1_to_view_space(void),light_bank2_to_view_space(void),render_matrix_pop(void);
extern void render_matrix_current_translate(Vec3 *),render_matrix_current_scale(Vec3 *);
extern void render_matrix_current_rotate_euler(Angles *,s32);
extern void render_matrix_copy_current_out(void *),render_matrix_copy(void *,void *),render_matrix_multiply(void *,void *);
extern void render_matrix_rotate_y(void *,s32),render_set_depth_test(s32,s32,s32);
extern void render_matrix_transform_point(void *,Vec3 *,Vec3 *);
extern void primitive_begin_coloured_strip_3d(void *),primitive_draw_coloured_strip_3d(Vertex *,s32),primitive_end_coloured_strip_3d(void);
static inline void blend(Output *output,Packet *packet,f32 amount,int preserve) {
    u32 color=radial_ring_blend_colour(output,packet->vertices[0].color,amount,preserve);
    packet->vertices[0].color=packet->vertices[1].color=packet->vertices[4].color=color;
    color=radial_ring_blend_colour(output,packet->vertices[2].color,amount,preserve);
    packet->vertices[2].color=packet->vertices[3].color=packet->vertices[5].color=color;
}
static inline void setAlpha(Packet *packet,u32 alpha) {
    u32 color=(packet->vertices[0].color&0xFFFFFF)|alpha;
    packet->vertices[0].color=packet->vertices[1].color=packet->vertices[4].color=color;
    color=(packet->vertices[2].color&0xFFFFFF)|alpha;
    packet->vertices[2].color=packet->vertices[3].color=packet->vertices[5].color=color;
}
void radial_mesh_draw_nodes(Record *record,Output *output) {
    Node *node;
    s32 mode=output->mode;
    u32 savedAlpha;
    int updateAlpha=1, draw=0;
    f32 fadeRate, inverseRange;
    Packet packet;
    f32 matrix[16];
    Vec3 fallTranslation, growTranslation, growScale, motionTranslation;
    Angles angles;
    Vec3 motionScale, transformed;
    if ((record->task ? record->task->enabled : 1)==0 && record->drawBlock==0) draw=1;
    if (!draw && output->mode==1) return;
    node=output->head;
    packet=output->packet;
    inverseRange=1.0f/(record->farDepth-record->nearDepth);
    switch(mode) {
    case 0:
        if (output->flags&0x10) fadeRate=1.0f/(f32)output->fadeTicks;
        if ((output->flags&0x20) && output->current<=output->end) {
            int preserve=output->flags&0x40;
            output->frame++;
            updateAlpha=0;
            fadeRate=1.0f-(f32)(output->frame-1)/(f32)output->delay;
            fadeRate*=sqrtf(fadeRate);
            blend(output,&packet,fadeRate,preserve);
        }
        break;
    case 2:
        if (output->motionMode==1 || output->motionMode==3) fadeRate=1.0f/(f32)output->baseTime;
        break;
    }
    draw_context_push(&output->context);
    render_matrix_push(); light_bank1_to_view_space(); light_bank2_to_view_space();
    render_matrix_current_translate(&output->translation); render_matrix_current_rotate_euler(&output->rotation,0);
    render_matrix_current_scale(&record->scale); render_matrix_copy_current_out(matrix);
    if (party_route.previousRoute!=0x20C && party_route.previousRoute!=0x203 && party_route.previousRoute!=0x1FA) render_set_depth_test(1,3,0);
    for (;node;node=node->next) {
        while (node->value==-1.0f) { node=node->next; if (!node) break; }
        if (!node || (!node->child && !node->next)) break;
        if (updateAlpha) {
            u32 alpha=(u32)(s32)(output->alpha*node->value)<<24;
            u32 color=(output->packet.vertices[0].color&0xFFFFFF)|alpha;
            packet.vertices[0].color=packet.vertices[1].color=packet.vertices[4].color=color;
            color=(output->packet.vertices[2].color&0xFFFFFF)|alpha;
            packet.vertices[2].color=packet.vertices[3].color=packet.vertices[5].color=color;
        }
        switch(mode) {
        case 0:
            if (output->frame!=0) {
                node->flags&=~1u; node->fade=-1.0f; node->value=1.0f;
            } else if (node->value<1.0f) {
                node->value+=output->grow;
                if (node->value>=1.0f) {
                    node->value=1.0f; node->velocity=0.0f;
                    node->flags&=~2u; node->flags&=~4u; node->flags&=~8u;
                    if(output->flags&0x10) { node->fade=1.0f; node->flags|=1; }
                    else output->finished++;
                    output->end++;
                }
            } else if(node->flags&1) {
                int preserve=output->flags&0x40;
                blend(output,&packet,node->fade*node->fade,preserve);
                node->fade-=fadeRate;
                if(node->fade<=0.0f) { output->finished++; node->flags&=~1u; node->fade=-1.0f; }
            }
            break;
        case 1:
            if(node->fade>=0.0f) {
                int preserve=output->flags&0x40;
                f32 amount=node->amplitude*(node->fade*node->fade);
                fadeRate=node->fadeStep/(f32)node->timer;
                blend(output,&packet,amount,preserve);
                node->fade-=fadeRate;
                if(node->timer<0) {
                    if(node->fade>=1.0f) { node->fade=1.0f; node->fadeStep=1.0f; node->timer=node->nextTimer; node->nextTimer=0; }
                } else if(node->fade<=0.0f) { node->fade=-1.0f; node->timer=0; }
            }
            break;
        case 2:
            if((node->flags&0x10) && node->value!=-1.0f) {
                if(node->timer>=0) {
                    node->value-=output->shrink;
                    if(node->value<=0.0f) { node->value=-1.0f; output->finished++; }
                    else if(output->motionMode==1 || output->motionMode==3) {
                        int preserve=output->flags&0x40;
                        blend(output,&packet,1.0f,preserve);
                    }
                } else if(output->motionMode==1 || output->motionMode==3) {
                    int preserve=output->flags&0x40;
                    blend(output,&packet,fadeRate*(f32)node->timer+1.0f,preserve);
                }
                node->timer++;
            }
            break;
        }
        render_matrix_copy(0,matrix);
        switch(output->mode) {
        case 0: {
            f32 fraction=1.0f-node->value;
            if(output->rotationMode==1 && (node->flags&4)) render_matrix_rotate_y(0,(s32)((f32)output->rotation40*fraction));
            break;
        }
        case 2:
            if(node->flags&0x10) {
                s32 time=node->timer+output->baseTime;
                if(output->flags&0x80) {
                    fallTranslation.x=fallTranslation.z=0.0f; fallTranslation.y=node->velocity*(f32)time;
                    if(time<output->gravityCap) fallTranslation.y+=output->gravity*((0.5*time)*(time+1));
                    else fallTranslation.y+=output->gravity*((0.5*output->gravityCap)*(output->gravityCap+1));
                    render_matrix_current_translate(&fallTranslation);
                }
                if((output->flags&0x100) && (output->motionMode==1 || output->motionMode==2 || output->motionMode==3)) render_matrix_rotate_y(0,node->rotateY*time);
            }
            break;
        }
        render_matrix_multiply(0,node->matrix);
        switch(output->mode) {
        case 0: {
            f32 fraction=1.0f-node->value;
            if(node->flags&2) { growTranslation.x=growTranslation.z=0.0f; growTranslation.y=node->velocity*fraction; render_matrix_current_translate(&growTranslation); }
            if(output->rotationMode==0 && (node->flags&4)) render_matrix_rotate_y(0,(s32)((f32)output->rotation40*fraction));
            if(node->flags&8) { growScale.x=growScale.y=growScale.z=output->scaleTarget*fraction+node->value; render_matrix_current_scale(&growScale); }
            break;
        }
        case 2:
            if(node->flags&0x10) {
                s32 time=node->timer+output->baseTime;
                if((output->flags&0x80) && (output->motionMode==2 || output->motionMode==3)) {
                    motionTranslation.x=motionTranslation.z=0.0f; motionTranslation.y=node->velocity*(f32)time;
                    if(time<output->gravityCap) motionTranslation.y+=output->gravity*((0.5*time)*(time+1));
                    else motionTranslation.y+=output->gravity*((0.5*output->gravityCap)*(output->gravityCap+1));
                    render_matrix_current_translate(&motionTranslation);
                }
                if(output->motionMode==1) { motionScale.x=motionScale.y=motionScale.z=node->value; render_matrix_current_scale(&motionScale); }
                if(output->flags&0x100) {
                    angles.x=node->rotateX*time; angles.z=node->rotateZ*time;
                    if(output->motionMode==1 || output->motionMode==2 || output->motionMode==3) angles.y=0;
                    else angles.y=node->rotateY*time;
                    render_matrix_current_rotate_euler(&angles,1);
                }
            }
            break;
        }
        if(record->depthFade==1) {
            f32 depth,factor;
            render_matrix_transform_point(0,&packet.vertices[0].position,&transformed);
            depth=1.1f*transformed.z;
            if(depth<record->nearDepth && depth>record->farDepth) factor=1.0f-inverseRange*(depth-record->nearDepth);
            else if(depth>record->nearDepth) factor=1.0f;
            else factor=0.0f;
            savedAlpha=packet.vertices[0].color&0xFF000000;
            setAlpha(&packet,(u32)(s32)((f32)(packet.vertices[0].color>>24)*factor)<<24);
        }
        if(draw && node->value>0.0f) { primitive_begin_coloured_strip_3d((void*)1); primitive_draw_coloured_strip_3d(packet.vertices,6); primitive_end_coloured_strip_3d(); }
        if(record->depthFade==1) setAlpha(&packet,savedAlpha);
    }
    render_set_depth_test(1,3,1); render_matrix_pop(); draw_context_pop(0);
}
