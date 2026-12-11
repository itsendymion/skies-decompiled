typedef signed int s32;
typedef float f32;

typedef struct InterpolationStepTwoAxisInterpolation {
    f32 currentX;
    f32 currentY;
    f32 targetX;
    f32 targetY;
    f32 stepX;
    f32 stepY;
    s32 remainingSteps;
} InterpolationStepTwoAxisInterpolation;

s32 interpolation_step_two_axis(InterpolationStepTwoAxisInterpolation *interpolation) {
    if (interpolation->remainingSteps <= 0) {
        interpolation->currentX = interpolation->targetX;
        interpolation->currentY = interpolation->targetY;
        return 1;
    }

    interpolation->currentX += interpolation->stepX;
    interpolation->currentY += interpolation->stepY;
    interpolation->remainingSteps--;
    return 0;
}
