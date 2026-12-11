typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct PutmodelExDrawAfterimagesResource {
    u8 pad_00[4];
    u32 value_04;
} PutmodelExDrawAfterimagesResource;

typedef struct PutmodelExDrawAfterimagesTriple {
    u32 x;
    u32 y;
    u32 z;
} PutmodelExDrawAfterimagesTriple;

typedef struct PutmodelExDrawAfterimagesNode {
    PutmodelExDrawAfterimagesTriple value_00;
    PutmodelExDrawAfterimagesTriple value_0c;
    PutmodelExDrawAfterimagesTriple value_18;
    f32 value_24;
    f32 value_28;
    s16 value_2c;
    s16 duration_2e;
    f32 value_30;
    struct PutmodelExDrawAfterimagesNode *next_34;
} PutmodelExDrawAfterimagesNode;

typedef struct PutmodelExDrawAfterimagesOwner {
    u8 pad_00[0x1c];
    f32 value_1c;
    u8 pad_20[0x0c];
    u32 value_2c;
    u8 pad_30[0x08];
    PutmodelExDrawAfterimagesTriple value_38;
    PutmodelExDrawAfterimagesTriple value_44;
    PutmodelExDrawAfterimagesTriple value_50;
    u8 pad_5c[0xa4];
    PutmodelExDrawAfterimagesResource *resource_100;
    u8 pad_104[0x88];
    f32 value_18c;
    u8 pad_190[0xd0];
    PutmodelExDrawAfterimagesNode *nodes_260;
} PutmodelExDrawAfterimagesOwner;

typedef struct PutmodelExDrawAfterimagesContext {
    u8 pad_00[0x110];
    s16 limit_110;
    u8 pad_112[6];
    u32 color_118;
    f32 gate_11c;
} PutmodelExDrawAfterimagesContext;

typedef struct PutmodelExDrawAfterimagesSaved {
    u32 value_44;
    u32 value_48;
    u32 value_4c;
    u32 value_50;
    u32 value_54;
    u32 value_58;
    u32 value_38;
    u32 value_3c;
    u32 value_40;
} PutmodelExDrawAfterimagesSaved;

extern const f32 lbl_80348F80;
extern void fog_set_linear(u32 color, f32 scale);
extern void fog_turn_off(void);
extern void effect_object_draw_offset(PutmodelExDrawAfterimagesOwner *owner, s16 index, u32 resource);
extern void arena_free_list0(void *resource);

void putmodel_ex_draw_afterimages(PutmodelExDrawAfterimagesOwner *owner, PutmodelExDrawAfterimagesContext *context) {
    PutmodelExDrawAfterimagesNode *current;
    PutmodelExDrawAfterimagesNode *previous;
    PutmodelExDrawAfterimagesNode *next;
    PutmodelExDrawAfterimagesSaved saved;
    PutmodelExDrawAfterimagesSaved *saved_ptr = &saved;
    f32 saved_value = owner->value_1c;

    saved_ptr->value_38 = owner->value_38.x;
    saved_ptr->value_3c = owner->value_38.y;
    saved_ptr->value_40 = owner->value_38.z;
    saved_ptr->value_44 = owner->value_44.x;
    saved_ptr->value_48 = owner->value_44.y;
    saved_ptr->value_4c = owner->value_44.z;
    saved_ptr->value_50 = owner->value_50.x;
    saved_ptr->value_54 = owner->value_50.y;
    saved_ptr->value_58 = owner->value_50.z;
    current = owner->nodes_260;
    previous = 0;
    owner->value_2c = 0;
    if (context->gate_11c != lbl_80348F80) {
        fog_set_linear(context->color_118, context->gate_11c);
    }
    while (current != 0) {
        current->duration_2e--;
        if (current->duration_2e <= context->limit_110) {
            owner->value_38 = current->value_00;
            owner->value_44 = current->value_0c;
            owner->value_50 = current->value_18;
            owner->value_18c = current->value_30;
            owner->value_1c = current->value_24;
            effect_object_draw_offset(owner, current->value_2c,
                        owner->resource_100->value_04);
            next = current->next_34;
            if (current->duration_2e <= 0) {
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
    owner->value_1c = saved_value;
    owner->value_38.x = saved_ptr->value_38;
    owner->value_38.y = saved_ptr->value_3c;
    owner->value_38.z = saved_ptr->value_40;
    owner->value_44.x = saved_ptr->value_44;
    owner->value_44.y = saved_ptr->value_48;
    owner->value_44.z = saved_ptr->value_4c;
    owner->value_50.x = saved_ptr->value_50;
    owner->value_50.y = saved_ptr->value_54;
    owner->value_50.z = saved_ptr->value_58;
}
