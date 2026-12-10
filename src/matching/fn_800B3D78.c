typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_80348E70;
extern const f32 lbl_80348F1C;

extern int game_rand(void);

typedef struct Node Node;

struct Node {
    u32 flags_00;
    u8 pad_04[0x44 - 0x04];
    f32 value_44;
    u8 pad_48[0x54 - 0x48];
    s16 field_54;
    u8 pad_56[0x58 - 0x56];
    s32 available_58;
    u8 pad_5C[0x60 - 0x5C];
    f32 scale_60;
    u8 pad_64[0x68 - 0x64];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    u8 pad_74[0x78 - 0x74];
    Node *child_78;
    Node *next_7C;
};

typedef struct Output {
    u32 flags_00;
    u8 pad_04[0x30 - 0x04];
    f32 scale_30;
    f32 offset_34;
    u8 pad_38[0x50 - 0x38];
    s32 range_50;
    s32 range_54;
    s32 range_58;
    u8 pad_5C[0x5E - 0x5C];
    s16 end_frame_5E;
    s16 current_frame_60;
    s16 field_62;
    u8 pad_64[0x66 - 0x64];
    s16 max_depth_66;
    u8 pad_68[0x6F - 0x68];
    s8 state_6F;
    u8 pad_70;
    u8 delay_reset_71;
    u8 pad_72[0x76 - 0x72];
    s16 spawn_count_76;
    u8 pad_78[0x7C - 0x78];
    s32 field_7C;
    u8 pad_80[0x110 - 0x80];
    Node *node_110;
} Output;

typedef struct Record {
    u8 pad_000[0x1FC];
    s16 depth_1FC;
    u8 pad_1FE[0x22E - 0x1FE];
    u16 remaining_22E;
    u16 delay_230;
} Record;

void radial_mesh_light_rings(Record *record, Output *output)
{
    int i;
    Node *node;
    Node *base;

    if (output->current_frame_60 <= output->end_frame_5E) {
        if (output->current_frame_60 <= output->field_62) {
            output->state_6F = 3;
        }
        return;
    }

    if (record->delay_230 != 0) {
        record->delay_230--;
        return;
    }
    record->delay_230 = output->delay_reset_71;

    if (record->remaining_22E != 0) {
        i = 0;
        while (i < output->spawn_count_76) {
            f32 factor;

            node = 0;
            if (record->remaining_22E == 0) {
                break;
            }
            while (node == 0) {
                Node *next;
                int count;
                Node *current;

                base = output->node_110;
                current = base;
                count = (int)((lbl_80348F1C * (f32)game_rand()) * (f32)(record->depth_1FC * 6));
                while (count != 0) {
                    next = current->next_7C;
                    if (next == 0 || next->child_78 != 0) {
                        break;
                    }
                    current = next;
                    count--;
                }

                if ((current->flags_00 & 0x10) == 0 && base->available_58 != 0 &&
                    lbl_80348E70 == current->value_44) {
                    node = current;
                    record->remaining_22E--;
                }
            }

            node->flags_00 |= 0x10;
            factor = lbl_80348F1C * (f32)game_rand();
            node->field_68 = (int)((f32)output->range_50 * factor);
            node->field_6C = (int)((f32)output->range_54 * factor);
            node->field_70 = (int)((f32)output->range_58 * factor);
            node->scale_60 = output->scale_30 * factor + output->offset_34;
            output->end_frame_5E++;
            node->field_54 = -output->field_7C;
            if (record->remaining_22E == 0) {
                if (record->depth_1FC < output->max_depth_66 - 1) {
                    record->depth_1FC++;
                    record->remaining_22E = record->depth_1FC * 6;
                    if (record->remaining_22E == 0) {
                        record->remaining_22E = 1;
                    }
                    output->node_110 = output->node_110->child_78;
                }
            }
            i++;
        }
    }
}
