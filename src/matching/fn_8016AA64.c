typedef float f32;
typedef signed int s32;

typedef struct InterpolationTargetSetSixState {
    f32 currentX;
    f32 currentY;
    f32 targetX;
    f32 targetY;
    f32 stepX;
    f32 stepY;
    s32 remainingSteps;
} InterpolationTargetSetSixState;

/* Set a new interpolation target reached in six equal steps. */
void interpolation_target_set_six(InterpolationTargetSetSixState *state, f32 targetX, f32 targetY)
{
    f32 dx;
    f32 dy;

    state->targetX = targetX;
    state->targetY = targetY;
    dx = targetX - state->currentX;
    dy = targetY - state->currentY;
    dx /= 6.0f;
    dy /= 6.0f;
    state->stepX = dx;
    state->stepY = dy;
    state->remainingSteps = 6;
}
