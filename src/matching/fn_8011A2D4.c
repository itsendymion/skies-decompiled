typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Params {
    u32 id; float x,z,radius,top,bottom,chance; u32 max,flash,step;
} Params;
typedef struct Group { u8 unknown[0x10]; Params *params; } Group;
typedef struct Route {
    u8 unknown00[0x38]; float x,y,z; u8 unknown44[0x184]; Group *group;
    u8 unknown1CC[0x40]; int phase,flashing,alpha;
} Route;
typedef struct Task { u8 unknown00[0x19]; u8 state; u8 unknown1A[6]; float value; Route *route; } Task;
typedef struct Vertex { float x,y,z; u32 color; } Vertex;
typedef struct Context { u32 words[10]; } Context;
extern Vertex rain_screen_quad[4];
extern Route *player_actor;
extern const float lbl_80349EE0,lbl_80349EE4,lbl_80349EE8,lbl_80349EEC,lbl_80349EF0,lbl_80349EF4,lbl_80349EF8,lbl_80349EFC;
extern char fld_rain_message[];
extern void debug_print_compiled_out(const char *, ...);
extern float screen_depth_map_range(float);
extern void draw_context_init_default(Context *);
extern int draw_context_push(Context *);
extern int draw_context_pop(Context *);
extern void primitive_coloured_strip_2d(Vertex *, int, int);
extern int game_rand(void);
extern void sound_effect_play(int,int,int);
extern void route_task_release(Task *);
#define MINIMUM(a,b) ((a)<(b)?(a):(b))
#define MAGNITUDE(a) ((a)<0.0f?-(a):(a))
static inline void draw(Vertex *vertices, Context *context, Route *route, u32 color) {
    vertices[0].color=vertices[1].color=vertices[2].color=vertices[3].color=color;
    draw_context_init_default(context);
    draw_context_push(context);
    if (route->flashing) { context->words[7]=8; context->words[8]=10; }
    primitive_coloured_strip_2d(vertices,4,1);
    draw_context_pop(0);
}
/*
 * "fldRain" handler (lbl_802E2888): while the player is inside the option zone,
 * fade in a dark full-screen quad and randomly flash it white with thunder.
 */
void fld_rain_task(Task *task) {
    Params *params;
    Route *route=task->route;
    Vertex *vertices=rain_screen_quad;
    Context context;
    float dx,dz,x,z;
    /* Allocation clears phase; this callback keeps it in 0..2. */
    u32 color;
    params=route->group->params;
    if (!player_actor) return;
    dx=params->x-player_actor->x;
    dz=params->z-player_actor->z;
    /* World wrap 16800 x 14400; only positive deltas wrap. */
    x=MAGNITUDE(MINIMUM(dx,lbl_80349EE0-dx));
    z=MAGNITUDE(MINIMUM(dz,lbl_80349EE8-dz));
    switch ((int)task->state) {
    case 0:
        /* "fldRain Option Num Error": needs 10 option values. */
        if (params->id<10) debug_print_compiled_out(fld_rain_message);
        vertices[0].x=lbl_80349EE4;
        vertices[0].y=lbl_80349EE4;
        vertices[1].x=lbl_80349EE4;
        vertices[1].y=lbl_80349EEC;
        vertices[2].x=lbl_80349EF0;
        vertices[2].y=lbl_80349EE4;
        vertices[3].x=lbl_80349EF0;
        vertices[3].y=lbl_80349EEC;
        /* 640x480 screen quad at depth screen_depth_map_range(-2.0). */
        vertices[0].z=vertices[1].z=vertices[2].z=vertices[3].z=screen_depth_map_range(lbl_80349EF4);
        vertices[0].color=vertices[1].color=vertices[2].color=vertices[3].color=0xFFFFFFFF;
        task->value=lbl_80349EF8;
        task->state++;
        break;
    case 1:
        if (x<params->radius && z<params->radius && player_actor->y<params->top && player_actor->y>params->bottom) task->state=2;
        break;
    /* Fade in (dark 0x202020) to max, then state 4. */
    case 2:
        if (x>params->radius || z>params->radius || player_actor->y>params->top || player_actor->y<params->bottom) task->state=3;
        if (route->flashing) {
            route->alpha-=params->step;
            if (route->alpha<0) {route->alpha=0;route->flashing=0;}
            color=((u32)route->alpha<<24)|0xFFFFFF;
        } else {
            if (route->alpha+params->step<params->max) route->alpha+=params->step;
            else {route->alpha=params->max;task->state=4;}
            color=((u32)route->alpha<<24)|0x202020;
        }
        draw(vertices,&context,route,color);
        break;
    /* Fade out to 0, then back to state 1. */
    case 3:
        if (x<params->radius && z<params->radius && player_actor->y<params->top && player_actor->y>params->bottom) task->state=2;
        if (route->flashing) {
            route->alpha-=params->step;
            if (route->alpha<0) {route->alpha=0;route->flashing=0;task->state=1;}
            color=((u32)route->alpha<<24)|0xFFFFFF;
        } else {
            if (route->alpha-(int)params->step>0) route->alpha-=params->step;
            else {route->alpha=0;task->state=1;}
            color=((u32)route->alpha<<24)|0x202020;
        }
        draw(vertices,&context,route,color);
        break;
    /* Active: random lightning flash with thunder sound. */
    case 4:
        if (x>params->radius || z>params->radius || player_actor->y>params->top || player_actor->y<params->bottom) task->state=3;
        switch (route->phase) {
        case 0:
            if ((u32)route->alpha<params->max) route->alpha+=params->step;
            /* rand() / 32768 < chance. */
            if (lbl_80349EFC*(float)game_rand()<params->chance) {sound_effect_play(8,5,12);route->phase=1;}
            color=((u32)route->alpha<<24)|0x202020;
            break;
        case 1:
            route->flashing=1;
            route->alpha=params->flash;
            route->phase=2;
            color=0;
            break;
        case 2:
            route->alpha-=params->step;
            if (route->alpha<0) {route->alpha=0;route->flashing=0;route->phase=0;}
            color=((u32)route->alpha<<24)|0xFFFFFF;
            break;
        }
        draw(vertices,&context,route,color);
        break;
    case 255: route_task_release(task); break;
    }
}
