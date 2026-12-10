typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn801C37D4Interpolator {
    f32 origin;
    f32 currentX;
    f32 currentY;
    f32 targetX;
    f32 targetY;
    f32 stepX;
    f32 stepY;
    f32 velocityX;
    f32 velocityY;
    f32 minimumX;
    f32 minimumY;
    f32 maximumX;
    f32 maximumY;
    f32 scale;
    f32 phase;
    f32 weight;
    u8 enabled;
    u8 pending;
    u16 duration;
    u16 elapsed;
    u16 easing;
    u16 targetId;
} Fn801C37D4Interpolator;

extern const f32 lbl_8034BBA8;

void panel_record_start_y_move(Fn801C37D4Interpolator *interpolator, u16 duration,
                 u16 targetId, f32 target) {
    interpolator->targetX = interpolator->currentX;
    interpolator->stepX = lbl_8034BBA8;
    interpolator->targetId = targetId;
    interpolator->targetY = target;
    interpolator->stepY =
        (interpolator->targetY - interpolator->currentY) / duration;
    interpolator->duration = duration;
}
