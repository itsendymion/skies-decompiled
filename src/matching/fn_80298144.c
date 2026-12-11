typedef signed int s32;

typedef struct RenderTextureClearReleasedRecordChild {
    s32 field00;
    s32 field04;
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    unsigned char pad24[0x20];
    s32 field44;
} RenderTextureClearReleasedRecordChild;

typedef struct RenderTextureClearReleasedRecordState {
    s32 field00;
    s32 field04;
    s32 field08;
    RenderTextureClearReleasedRecordChild *child;
    s32 field10;
    s32 field14;
} RenderTextureClearReleasedRecordState;

extern s32 render_texture_live_count;

void render_texture_clear_released_record(RenderTextureClearReleasedRecordState *state) {
    RenderTextureClearReleasedRecordChild *child = state->child;

    if (child->field44 <= 0) {
        child->field00 = -1;
        child->field04 = 0;
        child->field08 = 0;
        child->field0C = 0;
        child->field10 = 0;
        child->field14 = 0;
        child->field18 = 0;
        child->field1C = 0;
        child->field20 = 0;
        render_texture_live_count--;
    }

    if (state->field10 <= 0) {
        state->field08 = -1;
        state->field00 = 0;
        state->field04 = 0;
        state->child = 0;
        state->field14 = 0;
    }
}
