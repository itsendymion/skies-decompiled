/* battle_trail_ribbon_task: trail/ribbon effect task callback.
 * */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Vec3 { float x,y,z; } Vec3;
typedef struct Color { u8 a,r,g,b; } Color;
typedef struct Related { u8 unknown0[0x154]; void *model; u8 unknown158[0x99]; u8 color; } Related;
typedef struct ContextData { u8 unknown0[0x4c]; Related *related; } ContextData;
typedef struct Context { u8 unknown0[0x24]; ContextData *data; } Context;
typedef struct Child {
 s16 tick; u8 unknown2[2]; Context *context; void *transform; u32 unknownC;
 u32 flags; u8 fadeStep; u8 unknown15; s16 value; Vec3 *historyA,*historyB;
 u8 owner20[8]; void *handle; u32 unknown2C; u32 renderFlags;
 s16 start,end,fadeDiv,count,period,transformIndex;
 Vec3 endpointA,endpointB,anchor;
 u8 alpha,r,g,b; u32 unknown68; s16 drawArgument; u8 unknown6E[2];
} Child;
typedef struct Payload { u8 unknown0[8]; void *resource; u8 unknownC[0x40]; Child *child; void *handle; int value; } Payload;
typedef struct Task { u8 unknown0[0x18]; u8 flags,state; u8 unknown1A[6]; float depth; Payload *payload; } Task;
typedef struct Globals { u8 unknown0[0x1c4]; int count; } Globals;
typedef struct DrawRecord { u32 unknown0; Vec3 points[4]; s16 value; u8 unknown36[2]; u32 field38; Color colors[4]; u8 unknown4C[0x10]; void *resource; } DrawRecord;
typedef struct RenderState { u32 flags; int identifier; u32 value8; float values[4]; u32 value1C,value20,value24; } RenderState;
/* Spline descriptor passed to curve_bezier_any_degree, which reads only the count pointer at +4.
 * Retail reserves 12 bytes at sp+0x1C..0x27 (count pointer stored at sp+0x20, anchor
 * starts at sp+0x28); the third word is not referenced by this caller or the helper.
 * Matching-only storage: unused8 reproduces that slot. */
typedef struct CurveDescriptor { void *unused0; int *count; void *unused8; } CurveDescriptor;
extern Globals battle_state;
extern void battle_mld_add_reference(void*);
extern void battle_mld_file_id_release(void*);
extern void *arena_allocate_tracked(int);
extern void arena_free_list0_clone(void*);
extern void battle_motion_matrix_push(void*,void*,u16,int);
extern void battle_motion_matrix_remove_by_node(void*,void*,u16);
extern void battle_point_transform_optional(Vec3*,Vec3*,void*);
extern int battle_command_task_abort_check(void*,u8*);
extern void *memset(void*,int,unsigned long);
/* Caller passes a zero-extended byte; formal signedness needs reconciliation. */
extern u32 battle_palette_colour(u8,int,Color*);
extern void draw_context_init_default(RenderState*);
extern int draw_context_push(RenderState*);
extern void draw_context_pop(int);
extern int arena_allocate_filled(void*,int,u8);
extern void curve_bezier_any_degree(Vec3*,Vec3*,CurveDescriptor*,float);
extern void vec3_pair_move_toward_each_other(Vec3*,Vec3*,float);
/* Retail caller emits r4 even though this wrapper does not consume it. */
extern void battle_ribbon_submit_segment(DrawRecord*,s16);
#define COMPONENTS(dst,src) do { (dst).x=(src).x; (dst).y=(src).y; (dst).z=(src).z; } while(0)
void battle_trail_ribbon_task(Task *task) {
 Payload *payload=task->payload;
 Child *child=payload->child;
 Related *related=child->context->data->related;
 DrawRecord draw;
 RenderState state;
 Vec3 endpointA,endpointB,anchorResult,anchor;
 CurveDescriptor descriptor;
 Vec3 *tempA,*tempB,*samplesA,*samplesB;
 int count;
 s16 i,j;
 int next;
 int k;
 float t;
 u8 delta;
 switch(task->state) {
 case 0:
  if(payload->resource) {
   battle_mld_add_reference(child->handle);
   task->payload->handle=child->handle;
   task->payload->value=-1;
  }
  task->state=1;
  /* fall through */
 case 1:
  child->transform=arena_allocate_tracked(0x40);
  battle_motion_matrix_push(child->transform,related->model,(u16)child->transformIndex,0);
  if(child->count>10) child->count=10;
  child->historyA=arena_allocate_tracked(12*child->count);
  child->historyB=arena_allocate_tracked(12*child->count);
  task->depth=-1000.0f;
  task->state=2;
  break;
 case 2:
  if(child->tick<child->start) break;
  battle_point_transform_optional(&child->endpointA,&endpointA,child->transform);
  battle_point_transform_optional(&child->endpointB,&endpointB,child->transform);
  for(i=0;i<child->count;i++) {
   COMPONENTS(child->historyA[i],endpointA);
   COMPONENTS(child->historyB[i],endpointB);
  }
  if(child->fadeDiv) child->fadeStep=child->alpha/child->fadeDiv;
  else child->fadeStep=child->alpha;
  task->state=4;
  break;
 case 4:
  if(child->tick>=child->end) {
   child->flags|=0x80000000;
   if(child->alpha>child->fadeStep) child->alpha-=child->fadeStep;
   else { child->alpha=0; task->state=0xfa; }
  }
  if(!(child->flags&0x80000000)) {
   battle_point_transform_optional(&child->endpointA,&endpointA,child->transform);
   battle_point_transform_optional(&child->endpointB,&endpointB,child->transform);
   COMPONENTS(child->historyA[0],endpointA);
   COMPONENTS(child->historyB[0],endpointB);
  }
  if(child->anchor.x || child->anchor.y || child->anchor.z) {
   battle_point_transform_optional(&child->anchor,&anchorResult,child->transform);
   COMPONENTS(anchor,anchorResult);
  }
  /* Requires the retail caller's nonzero-period domain; no invented guard. */
  if(child->tick%child->period==0) {
   for(i=1;i<child->count;i++) {
    if(child->historyA[i].x!=child->historyA[i-1].x ||
       child->historyA[i].y!=child->historyA[i-1].y ||
       child->historyA[i].z!=child->historyA[i-1].z) break;
   }
   if(i!=1 && !(child->flags&0x80000000)) {
    for(j=1;j<(u16)i-1;j++) {
     child->historyA[j]=child->historyA[0];
     child->historyB[j]=child->historyB[0];
    }
   } else if(!(child->flags&0x80000000)) {
    for(j=child->count-1;j>0;j--) {
     child->historyA[j]=child->historyA[j-1];
     child->historyB[j]=child->historyB[j-1];
    }
   }
  }
  memset(&draw,0,0x60);
  draw.value=child->value;
  draw.resource=payload->resource;
  draw.field38=0;
  for(i=0;i<4;i++) {
   draw.colors[i].a=child->alpha;
   if(!(child->renderFlags&0x8000)) {
    draw.colors[i].r=child->r;draw.colors[i].g=child->g;draw.colors[i].b=child->b;
   } else battle_palette_colour(related->color,0,&draw.colors[i]);
  }
  draw_context_init_default(&state);
  if(child->renderFlags&0x20000000) { state.value1C=8;state.value20=10; }
  if(!draw_context_push(&state)) break;
  arena_allocate_filled(&tempA,12*child->count,0);
  arena_allocate_filled(&tempB,12*child->count,0);
  /* Retail keeps separate source/destination offsets (r8/r9) with an s16 counter. */
  for(i=0,k=0;i<child->count;i++,k++) {
   COMPONENTS(tempA[k],child->historyA[i]);
   COMPONENTS(tempB[k],child->historyB[i]);
  }
  count=child->count;
  descriptor.count=&count;
  arena_allocate_filled(&samplesA,0xf0,0);
  arena_allocate_filled(&samplesB,0xf0,0);
  for(i=0;i<20;i++) {
   t=0.05f*(float)i;
   if(t<=0.0f) t=0.01f;
   if(t>=1.0f) t=0.09f;
   curve_bezier_any_degree(tempA,&samplesA[i],&descriptor,t);
   curve_bezier_any_degree(tempB,&samplesB[i],&descriptor,t);
   if(!(child->renderFlags&0x00800000))
    vec3_pair_move_toward_each_other(&samplesA[i],&samplesB[i],(float)i/19.0f);
  }
  for(j=0;j<19;j++) {
   delta=child->alpha/20;
   for(k=0;k<4;k++) {
    switch(k) {
    case 0: case 1: draw.colors[k].a=draw.colors[2].a;break;
    case 2:
     if(draw.colors[k].a>=delta) draw.colors[k].a-=delta;
     else draw.colors[k].a=0;
     break;
    case 3: draw.colors[k].a=draw.colors[2].a;break;
    }
   }
   COMPONENTS(draw.points[0],samplesB[j]);
   COMPONENTS(draw.points[1],samplesA[j]);
   /* Retail computes (j + 1) * 12 per segment rather than a second induction offset. */
   next=j+1;
   COMPONENTS(draw.points[2],samplesA[next]);
   COMPONENTS(draw.points[3],samplesB[next]);
   battle_ribbon_submit_segment(&draw,child->drawArgument);
   if(j==0) {
    draw.points[0]=child->historyB[0];
    COMPONENTS(draw.points[1],samplesB[j]);
    COMPONENTS(draw.points[2],samplesA[j]);
    draw.points[3]=child->historyA[0];
    battle_ribbon_submit_segment(&draw,child->drawArgument);
    if(child->anchor.x || child->anchor.y || child->anchor.z) {
     draw.points[0]=anchor;
     COMPONENTS(draw.points[1],samplesA[j]);
     COMPONENTS(draw.points[2],samplesB[j]);
     COMPONENTS(draw.points[3],samplesB[j]);
     battle_ribbon_submit_segment(&draw,child->drawArgument);
    }
   }
  }
  arena_free_list0_clone(samplesA); arena_free_list0_clone(samplesB);
  arena_free_list0_clone(tempB); arena_free_list0_clone(tempA);
  draw_context_pop(0);
  break;
 case 0xf9: case 0xfa:
  if(payload->resource) battle_mld_file_id_release(child->handle);
  battle_motion_matrix_remove_by_node(child->transform,related->model,(u16)child->transformIndex);
  arena_free_list0_clone(child->historyA); arena_free_list0_clone(child->historyB);
  arena_free_list0_clone(child);
  task->flags|=0x40;
  battle_state.count--;
  return;
 }
 child->tick++;
 battle_command_task_abort_check(child->owner20,&task->state);
}

#define offsetof(T,F) ((unsigned long)&(((T *)0)->F))
#define OFFSET(T,F,N) typedef char check_##T##_##F[(offsetof(T,F)==N)?1:-1]
OFFSET(Child,context,4); OFFSET(Child,transform,8); OFFSET(Child,flags,0x10);
OFFSET(Child,historyA,0x18); OFFSET(Child,handle,0x28);
OFFSET(Child,renderFlags,0x30); OFFSET(Child,count,0x3a);
OFFSET(Child,endpointA,0x40); OFFSET(Child,anchor,0x58);
OFFSET(Child,alpha,0x64); OFFSET(Child,drawArgument,0x6c);
OFFSET(Related,color,0x1f1); OFFSET(Payload,child,0x4c);
OFFSET(Task,state,0x19); OFFSET(Task,depth,0x20); OFFSET(Task,payload,0x24);
OFFSET(DrawRecord,points,4); OFFSET(DrawRecord,colors,0x3c);
OFFSET(DrawRecord,resource,0x5c); OFFSET(RenderState,value20,0x20);
typedef char check_child_size[(sizeof(Child)==0x70)?1:-1];
typedef char check_draw_size[(sizeof(DrawRecord)==0x60)?1:-1];
typedef char check_state_size[(sizeof(RenderState)==0x28)?1:-1];
