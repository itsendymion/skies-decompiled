typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Child { u8 pad[0x50]; float x,y,z; } Child;
typedef struct State {
    u32 flags;
    u8 pad04[0xC];
    int frame,age;
    u8 pad18[0x14];
    float x,y,z;
    int duration,decay;
    Child *child;
} State;
extern u8 discovery_step_knots_a[],discovery_step_knots_b[];
extern const float lbl_8034A03C,lbl_8034A040,lbl_8034A044,lbl_8034A048;
extern void bspline_value_1d(void *,int,int,float *,float);
void discovery_step_position(State *state) {
    float sample;
    float duration = state->duration;
    float progress = (float)state->frame / duration;
    float amplitude = lbl_8034A03C - (float)state->age / lbl_8034A040;
    Child *child = state->child;
    float horizontal,vertical;
    bspline_value_1d(discovery_step_knots_a,9,3,&sample,progress);
    sample *= amplitude;
    horizontal = lbl_8034A044 * (lbl_8034A048 + sample);
    bspline_value_1d(discovery_step_knots_b,9,3,&sample,progress);
    sample *= amplitude;
    vertical = lbl_8034A044 * (lbl_8034A048 + sample);
    child->x = horizontal;
    state->x = horizontal;
    child->y = vertical;
    state->y = vertical;
    child->z = horizontal;
    state->z = horizontal;
    if ((float)++state->frame >= duration) {
        state->frame = 0;
        state->duration = (int)(duration - (float)state->decay);
    }
    if (++state->age >= 20) state->flags &= ~8u;
}
