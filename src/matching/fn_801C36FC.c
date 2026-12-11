typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct PanelRecordStartIfTargetChangedInterpolator {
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
} PanelRecordStartIfTargetChangedInterpolator;

extern const f32 lbl_8034BBA8;

s32 panel_record_start_if_target_changed(PanelRecordStartIfTargetChangedInterpolator *interpolator, u16 duration,
                 u16 targetId, f32 target) {
    if (interpolator == 0) {
        return 0;
    }
    if (interpolator->targetX == target) {
        return 0;
    }

    interpolator->targetY = interpolator->currentY;
    interpolator->stepY = lbl_8034BBA8;
    interpolator->targetId = targetId;
    interpolator->targetX = target;
    interpolator->stepX =
        (interpolator->targetX - interpolator->currentX) / duration;
    interpolator->duration = duration;
    return 1;
}
