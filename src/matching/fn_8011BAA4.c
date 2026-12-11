typedef unsigned char u8;

typedef struct FadeWipeDrawStepObj {
    char pad_00[0x18];
    u8 flags_18;
} FadeWipeDrawStepObj;

extern FadeWipeDrawStepObj *fade_wipe_node;
extern int fade_wipe_drawing;

/* Per-frame callback of the Eff_FadeWipe draw task (created by fade_wipe_task):
   publishes the task as the payload fade_wipe_draw draws and retires it on a
   kill request. */
void fade_wipe_draw_step(FadeWipeDrawStepObj *obj) {
    fade_wipe_node = obj; /* active fade-wipe task */
    if ((obj->flags_18 & 0x20) != 0) { /* kill requested */
        fade_wipe_drawing = 0; /* renderer inactive */
        fade_wipe_node = 0;
        obj->flags_18 |= 0x40; /* task finished */
    }
}
