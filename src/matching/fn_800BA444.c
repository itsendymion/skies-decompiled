typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef short s16;

typedef struct Fn800BA444Node Fn800BA444Node;

typedef struct Fn800BA444Output {
    f32 value_00;
    f32 value_04;
    u8 pad_08[0x0c];
    u8 value_14;
} Fn800BA444Output;

struct Fn800BA444Node {
    u8 pad_00[0x18];
    f32 value_18;
    f32 value_1c;
    u8 pad_20[0x4];
    f32 value_24;
    f32 value_28;
    u8 pad_2c[0x2];
    s16 value_2e;
    u8 pad_30[0x4];
    Fn800BA444Node *next_34;
};

typedef struct Fn800BA444Owner {
    u8 pad_000[0x260];
    Fn800BA444Node *nodes_260;
} Fn800BA444Owner;

typedef struct Fn800BA444Context {
    u8 pad_000[0x70];
    u8 output_070[0x15];
    u8 pad_085[0x8b];
    s16 limit_110;
    u8 pad_112[0x6];
    u32 color_118;
    f32 gate_11c;
} Fn800BA444Context;

extern const f32 lbl_80348F80;
extern void fog_set_linear(u32 color, f32 scale);
extern u8 negative_float_to_alpha(f32 value);
extern void effect_quad_draw_offset(Fn800BA444Output *output, Fn800BA444Node *node,
                        void *payload);
extern void arena_free_list0(void *resource);
extern void fog_turn_off(void);

void putmodel_ex_draw_sprite_afterimages(Fn800BA444Owner *owner, Fn800BA444Context *context) {
    Fn800BA444Output *output;
    Fn800BA444Node *current;
    Fn800BA444Node *previous;
    Fn800BA444Node *next;

    previous = 0;
    output = (Fn800BA444Output *)context->output_070;
    current = owner->nodes_260;
    if (context->gate_11c != lbl_80348F80) {
        fog_set_linear(context->color_118, context->gate_11c);
    }
    while (current != 0) {
        current->value_2e--;
        if (current->value_2e <= context->limit_110) {
            output->value_00 = current->value_18;
            output->value_04 = current->value_1c;
            output->value_14 = negative_float_to_alpha(current->value_24);
            effect_quad_draw_offset(output, current, &current->pad_00[0x0c]);
            next = current->next_34;

            if (current->value_2e <= 0) {
                if (current != 0) {
                    arena_free_list0(current);
                    current = 0;
                }
                if (previous != 0) {
                    previous->next_34 = 0;
                } else {
                    owner->nodes_260 = 0;
                }
            } else {
                current->value_24 -= current->value_28;
                previous = current;
                current = next;
            }
        } else {
            previous = current;
            current = current->next_34;
        }
    }
    if (context->gate_11c != lbl_80348F80) {
        fog_turn_off();
    }
}
