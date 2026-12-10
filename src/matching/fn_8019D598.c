typedef unsigned char u8;
typedef signed int s32;

typedef struct Fn8019D598Child Fn8019D598Child;
typedef struct Fn8019D598Task Fn8019D598Task;

struct Fn8019D598Child {
    u8 pad_00[0x7C];
    float value_7C;
    float value_80;
    float value_84;
    s32 counter_88;
};

struct Fn8019D598Task {
    u8 pad_00[0x08];
    Fn8019D598Task *parent_08;
    u8 pad_0C[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8019D598Child *child_24;
};

extern const double lbl_8034B600;
extern void effect_quad_draw(int mode, Fn8019D598Child *child);

void field_ripple_child(Fn8019D598Task *task) {
    Fn8019D598Child *child;

    child = task->child_24;
    if ((task->parent_08->flags_18 & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }

    switch (task->state_19) {
    case 0:
        child->value_7C += lbl_8034B600;
        child->value_80 += lbl_8034B600;
        child->value_84 += lbl_8034B600;
        effect_quad_draw(1, child);
        child->counter_88--;
        if (child->counter_88 <= 0) {
            task->state_19 = 0xFF;
        }
        break;

    case 0xFF:
        task->flags_18 |= 0x40;
    }
}
