typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct LensFxRecordRefreshVector {
    u32 x;
    u32 y;
    u32 z;
} LensFxRecordRefreshVector;

typedef struct LensFxRecordRefreshConfig {
    u8 pad_00[0x24];
    u32 value_24;
    void *owner_28;
    LensFxRecordRefreshVector position_2C;
    LensFxRecordRefreshVector rotation_38;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u32 value_50;
    u32 value_54;
    u32 value_58;
    u32 value_5C;
    u32 value_60;
    u32 value_64;
    u32 value_68;
    u32 value_6C;
    u32 value_70;
    u32 value_74;
    u32 value_78;
    u32 value_7C;
    f32 value_80;
    f32 value_84;
    f32 value_88;
    s32 value_8C;
    void *value_90;
    f32 value_94;
    void *value_98;
    f32 value_9C;
    f32 value_A0;
    void *value_A4;
    void *value_A8;
    void *value_AC;
    void *value_B0;
    u32 value_B4;
    u32 value_B8;
    void *value_BC;
    u32 value_C0;
    u32 value_C4;
    u32 value_C8;
    u32 value_CC;
    f32 value_D0;
    u32 value_D4;
    u32 value_D8;
    u32 value_DC;
    u32 value_E0;
    u32 value_E4;
    u32 value_E8;
    u32 value_EC;
    f32 value_F0;
} LensFxRecordRefreshConfig;

typedef struct LensFxRecordRefreshChainValue {
    u32 value_00;
} LensFxRecordRefreshChainValue;

typedef struct LensFxRecordRefreshChainNode {
    struct LensFxRecordRefreshChainNode *value_00;
    u8 pad_04[0x04];
    struct LensFxRecordRefreshChainNode *value_08;
    LensFxRecordRefreshChainValue *value_0C;
} LensFxRecordRefreshChainNode;

typedef struct LensFxRecordRefreshInnerObject {
    u8 pad_00[0x10];
    LensFxRecordRefreshConfig *config;
    u8 pad_14[0x0C];
    LensFxRecordRefreshChainNode *value_20;
} LensFxRecordRefreshInnerObject;

typedef struct LensFxRecordRefreshInner {
    u8 pad_00[0x17A];
    u16 value_17A;
    u8 pad_17C[0x4C];
    LensFxRecordRefreshInnerObject *object_1C8;
    u8 pad_1CC[0x10];
    u32 value_1DC;
} LensFxRecordRefreshInner;

typedef struct LensFxRecordRefreshData {
    u32 flags;
    f32 value_04;
    f32 value_08;
    u32 value_0C;
    u32 value_10;
    u32 value_14;
    u8 value_18;
    u8 value_19;
    u8 value_1A;
    u8 value_1B;
    u8 value_1C;
    u8 value_1D;
    u8 value_1E;
    u8 value_1F;
    u8 value_20;
    u8 value_21;
    u8 value_22;
    u8 value_23;
    u32 value_24;
    u32 value_28;
    u32 value_2C;
    f32 value_30;
    f32 value_34;
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    f32 value_44;
    f32 value_48;
    u8 pad_4C[0x04];
    f32 value_50;
    u16 value_54;
    u16 value_56;
    f32 value_58;
    f32 value_5C;
    f32 value_60;
    f32 value_64;
    f32 value_68;
    f32 value_6C;
    f32 value_70;
    f32 value_74;
    u8 pad_78[0x08];
    u32 value_80;
    u8 pad_84[0x04];
    void *value_88;
    f32 value_8C;
    f32 value_90;
    f32 value_94;
    u32 value_98;
    f32 value_9C;
    f32 value_A0;
    f32 value_A4;
    u32 value_A8;
    f32 value_AC;
    f32 value_B0;
    f32 value_B4;
    u32 value_B8;
    f32 value_BC;
    f32 value_C0;
    f32 value_C4;
    u32 value_C8;
    f32 value_CC;
    u32 value_D0;
    u32 value_D4;
} LensFxRecordRefreshData;

typedef union LensFxRecordRefreshPacked {
    u32 value;
    u8 bytes[4];
} LensFxRecordRefreshPacked;

extern LensFxRecordRefreshData *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 script_object_queue_tag19(u32 value, void *owner, u32 identifier,
                       const void *position, const void *rotation);
extern const f32 lbl_80349FC8;
extern const f32 lbl_80349FCC;
extern const f32 lbl_80349FD0;
extern const f32 lbl_80349FD4;
extern const f32 lbl_80349FD8;
extern const f32 lbl_80349FDC;
extern const f32 lbl_80349FE0;
extern const f32 lbl_80349FE4;
extern const f32 lbl_80349FE8;
extern const f32 lbl_80349FEC;
extern const double lbl_80349FF0;

s32 lens_fx_record_refresh(LensFxRecordRefreshInner *inner, LensFxRecordRefreshData *data, s32 mode) {
    LensFxRecordRefreshConfig *config;
    LensFxRecordRefreshChainNode *nested;
    const void *position;
    void *allocation;
    LensFxRecordRefreshPacked packed;
    u8 *packed_cursor;
    u32 nested_value;
    f32 color_value;

    config = inner->object_1C8->config;
    if (mode == 0) {
        data->flags = 0;
        position = &config->position_2C;
        script_object_queue_tag19(config->value_24, config->owner_28,
                    inner->value_17A + inner->value_1DC,
                    position, (const u8 *)position + 0x0C);
        data->value_24 = config->rotation_38.y;
        data->value_28 = config->rotation_38.z;
        data->value_2C = data->value_24 + data->value_28;
        allocation = arena_allocate_counted_list0(1, data->value_2C * 0x60);
        if (allocation == 0)
            return 0;
        data->value_88 = allocation;
    } else {
        data->flags = (data->flags >> 13) << 13;
    }

    data->value_0C = config->value_44;
    data->value_19 = config->value_48;
    data->value_1A = config->value_4C;
    data->value_1B = config->value_50;
    data->value_18 = config->value_54;
    data->value_10 = config->value_58;
    data->value_1D = config->value_5C;
    data->value_1E = config->value_60;
    data->value_1F = config->value_64;
    data->value_1C = config->value_68;
    data->value_14 = config->value_6C;
    data->value_21 = config->value_70;
    data->value_22 = config->value_74;
    data->value_23 = config->value_78;
    data->value_20 = config->value_7C;
    data->value_34 = config->value_84;
    data->value_38 = config->value_88;
    data->value_30 = lbl_80349FCC / (lbl_80349FCC + data->value_34);
    data->value_40 = lbl_80349FD0 / config->value_94;
    data->value_3C = config->value_80;
    data->value_58 = lbl_80349FC8;
    data->value_5C = lbl_80349FC8;
    data->value_60 = lbl_80349FD4;
    data->value_64 = (f32)config->value_E4;
    data->value_68 = lbl_80349FD8;
    data->value_6C = (f32)config->value_E8;
    data->value_70 = lbl_80349FDC;
    data->value_74 = lbl_80349FDC;
    data->value_54 = config->value_B4;
    data->value_56 = config->value_B8;
    data->value_44 = config->value_9C;
    data->value_48 = config->value_A0;
    data->value_50 = config->value_F0;
    data->value_04 = lbl_80349FE0;
    data->value_08 = lbl_80349FE4;

    switch (config->value_8C) {
    case 1:
        data->flags |= 2;
        break;
    case 2:
        data->flags |= 4;
        break;
    case 3:
        data->flags |= 8;
        break;
    default:
        break;
    }
    if (config->value_90 != 0)
        data->flags |= 0x10;
    if (config->value_98 != 0)
        data->flags |= 0x20;
    if (config->value_A4 != 0)
        data->flags |= 0x40;
    if (config->value_A8 != 0)
        data->flags |= 0x80;
    if (config->value_AC != 0)
        data->flags |= 0x01000000U;
    if (config->value_B0 != 0)
        data->flags |= 1;
    if (config->value_BC != 0)
        data->flags |= 0x100;
    if (config->value_D4 != 0)
        data->flags |= 0x200;
    if (config->value_DC != 0)
        data->flags |= 0x400;
    if (config->value_E0 != 0)
        data->flags |= 0x800;
    if (config->value_EC != 0)
        data->flags |= 0x1000;

    nested = inner->object_1C8->value_20;
    if (nested != 0) {
        nested = nested->value_00;
        nested = nested->value_08;
    } else {
        nested = 0;
    }
    nested_value = nested->value_0C->value_00;
    data->value_80 = nested_value;
    data->value_CC = config->value_D0;
    data->value_9C = lbl_80349FC8;
    data->value_8C = lbl_80349FC8;
    data->value_B0 = lbl_80349FC8;
    data->value_90 = lbl_80349FC8;
    data->value_BC = lbl_80349FE8;
    data->value_AC = lbl_80349FE8;
    data->value_C0 = lbl_80349FEC;
    data->value_A0 = lbl_80349FEC;
    color_value = data->value_CC;
    data->value_C4 = color_value;
    data->value_B4 = color_value;
    data->value_A4 = color_value;
    data->value_94 = color_value;
    packed_cursor = &packed.bytes[2];
    *packed_cursor-- = config->value_C0;
    *packed_cursor-- = config->value_C4;
    *packed_cursor = config->value_C8;
    packed.bytes[3] = config->value_CC;
    data->value_D0 = config->value_CC;
    data->value_C8 = packed.value;
    data->value_B8 = packed.value;
    data->value_A8 = packed.value;
    data->value_98 = packed.value;
    if ((data->flags & 0x200) != 0)
        data->value_D4 = config->value_D8 & 0xFF;
    else
        data->value_D4 = 0;
    return 1;
}
