typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_80348E88;
extern const f32 lbl_80348EF4;
extern const f32 lbl_80348F1C;

extern int game_rand(void);

typedef struct Node Node;

struct Node {
    u32 flags_00;
    u8 pad_04[0x44 - 0x04];
    f32 value_44;
    u8 pad_48[0x58 - 0x48];
    s32 available_58;
    u8 pad_5C[0x60 - 0x5C];
    f32 scale_60;
    u8 pad_64[0x68 - 0x64];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    Node *child_74;
    u8 pad_78[0x7C - 0x78];
    Node *next_7C;
};

typedef struct Output {
    u32 flags_00;
    u8 pad_04[0x44 - 0x04];
    f32 scale_44;
    f32 field_48;
    u8 pad_4C[0x5C - 0x4C];
    s16 frame_5C;
    s16 end_frame_5E;
    s16 current_frame_60;
    s16 field_62;
    u8 pad_64[0x6B - 0x64];
    u8 delay_6B;
    s16 depth_6C;
    u8 pad_6E;
    s8 state_6F;
    u8 delay_reset_70;
    u8 field_71;
    u8 pad_72[0x74 - 0x72];
    s16 spawn_count_74;
    u8 pad_76[0x110 - 0x76];
    Node *node_110;
} Output;

typedef struct Record {
    u8 pad_000[0x1FC];
    s16 depth_1FC;
    u8 pad_1FE[0x22E - 0x1FE];
    u16 remaining_22E;
    u16 delay_230;
} Record;

void radial_mesh_put_out_rings(Record *record, Output *output) {
    int i;
    Node *node;
    Node *base;
    Node *current;

    if (output->frame_5C == 0) {
        if (record->delay_230 != 0) {
            record->delay_230--;
            return;
        } else {
            record->delay_230 = output->delay_reset_70;
        }
    }

    if (record->remaining_22E != 0) {
        i = 0;
        while (i < output->spawn_count_74) {
            node = 0;
            if (record->remaining_22E == 0) {
                break;
            }
            while (node == 0) {
                Node *next;
                int count;

                base = output->node_110;
                current = base;
                count = (int)((lbl_80348F1C * (f32)game_rand()) *
                              (f32)(record->depth_1FC * 6));
                while (count != 0) {
                    next = current->next_7C;
                    if (next == 0 || next->child_74 != 0) {
                        break;
                    }
                    current = next;
                    count--;
                }

                if (lbl_80348EF4 == current->value_44 && base->available_58 != 0) {
                    node = current;
                    record->remaining_22E--;
                    if ((output->flags_00 & 0x2) != 0) {
                        current->flags_00 |= 2;
                        current->scale_60 =
                            output->scale_44 * (lbl_80348F1C * (f32)game_rand());
                    }
                    if ((output->flags_00 & 0x4) != 0) {
                        current->flags_00 |= 4;
                    }
                    if ((output->flags_00 & 0x8) != 0) {
                        current->flags_00 |= 8;
                    }
                }
            }

            node->value_44 = lbl_80348E88;
            if (record->remaining_22E == 0) {
                if (record->depth_1FC != 0) {
                    record->depth_1FC--;
                    record->remaining_22E = record->depth_1FC * 6;
                    if (record->remaining_22E == 0) {
                        record->remaining_22E = 1;
                    }
                    output->node_110 = output->node_110->child_74;
                }
            }
            i++;
        }
    }

    if (output->current_frame_60 <= output->end_frame_5E) {
        if ((output->flags_00 & 0x20) != 0) {
            if (output->frame_5C >= output->delay_6B) {
                output->frame_5C = 0;
                output->field_62 = 0;
                output->end_frame_5E = 0;
                output->state_6F = 1;
            }
        } else {
            output->frame_5C = 0;
            output->field_62 = 0;
            output->end_frame_5E = 0;
            output->state_6F = 1;
        }
        record->depth_1FC = output->depth_6C;
    }
}
