typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Fn800906E8Args {
    void *field_00;
    void *field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
} Fn800906E8Args;

typedef struct Fn8019CB80Child {
    void *field_00;
    Fn800906E8Args args_04;
    f32 value_30;
    f32 value_34;
    f32 value_38;
    s32 value_3C;
    s32 value_40;
    s32 value_44;
    f32 scale_48;
    f32 step_4C;
    s32 counter_50;
} Fn8019CB80Child;

typedef struct Fn8019CB80Task {
    u8 pad_00[0x08];
    struct Fn8019CB80Task *parent_08;
    u8 pad_0C[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8019CB80Child *child_24;
} Fn8019CB80Task;

extern void model_draw_posed_lit(Fn800906E8Args *args);

void field_spray_child(Fn8019CB80Task *task) {
    Fn8019CB80Child *child;

    child = task->child_24;
    if ((task->parent_08->flags_18 & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }

    switch (task->state_19) {
    case 0:
        child->args_04.field_08 += child->value_30;
        child->args_04.field_0C += child->value_34;
        child->args_04.field_10 += child->value_38;
        child->args_04.field_14 += child->value_3C;
        child->args_04.field_18 += child->value_40;
        child->args_04.field_1C += child->value_44;
        child->value_34 -= child->step_4C;
        child->value_30 *= child->scale_48;
        child->value_38 *= child->scale_48;
        model_draw_posed_lit(&child->args_04);
        child->counter_50--;
        if (child->counter_50 <= 0) {
            task->state_19 = 0xff;
        }
        break;
    case 0xff:
        task->flags_18 |= 0x40;
        break;
    }
}
