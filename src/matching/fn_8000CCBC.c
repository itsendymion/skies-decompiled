typedef unsigned char u8;
typedef unsigned int u32;
typedef struct State {
    u8 pad[8];
    u32 flags;
    u32 reserved;
    float primary, secondary;
    u32 color;
    float amount;
} State;
typedef struct Model {
    u8 pad[0x10];
    float value10, value14, value18, value1C;
    u8 pad20[0x20];
    int enabled;
    u32 color;
    float amount;
    u32 reserved;
    u32 flags;
} Model;
typedef struct Inner {
    u8 pad[0x4C];
    Model *model;
} Inner;
typedef struct Task {
    u8 pad[0x24];
    Inner *inner;
} Task;
extern State battle_stage_state;
int battle_model_fade_channel_step(Task *task, short channel) {
    Model *model = task->inner->model;
    int visible = 1;
    int mask = 0;
    short mode = 0;
    float step;
    if (channel == 0) {
        step = battle_stage_state.secondary;
        if (battle_stage_state.flags & 0x20000000u) {
            mode = 2;
            mask = 0x20000000u;
        } else if (battle_stage_state.flags & 0x10000000u) {
            mode = 1;
            mask = 0x10000000u;
        }
    } else {
        step = battle_stage_state.primary;
        if (battle_stage_state.flags & 0x80000000u) {
            mode = 2;
            mask = 0x80000000u;
        } else if (battle_stage_state.flags & 0x40000000u) {
            mode = 1;
            mask = 0x40000000u;
        }
    }
    if (mode == 2) {
        if (!(battle_stage_state.flags & 0x01000000u)) {
            model->value10 += step;
            if (model->value10 <= -1.0f) {
                model->value10 = -1.0f;
                visible = 0;
            }
        } else {
            model->color = 255;
            model->amount -= step;
            if (model->amount >= 1.0f) {
                model->enabled = 0;
                model->amount = 1.0f;
                visible = 0;
            } else
                model->enabled = 1;
        }
    } else if (mode == 1) {
        if (!(battle_stage_state.flags & 0x01000000u)) {
            model->value10 += step;
            if (model->value10 >= 0.0f) {
                model->value10 = 0.0f;
                battle_stage_state.flags &= ~mask;
            }
        } else {
            model->enabled = 1;
            model->color = 255;
            model->amount -= step;
            if (model->amount <= 0.0f) {
                model->enabled = 0;
                model->amount = 0.0f;
                battle_stage_state.flags &= ~mask;
            } else
                model->enabled = 1;
        }
    } else {
        if (!(model->flags & 0x80000000u))
            model->value10 = 0.0f;
        model->value14 = 0.0f;
        model->value18 = 0.0f;
        model->value1C = 0.0f;
        if (battle_stage_state.flags & 0x01000000u) {
            if (battle_stage_state.flags & 0x08000000u) {
                model->enabled = 1;
                model->color = battle_stage_state.color;
                model->amount = battle_stage_state.amount;
            } else {
                model->enabled = 0;
                model->amount = 0.0f;
            }
        }
    }
    return visible;
}
