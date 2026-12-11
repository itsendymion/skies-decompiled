typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct PutmodelExAdvanceClockResource {
    u8 pad_00[4];
    u32 value_04;
} PutmodelExAdvanceClockResource;

typedef struct PutmodelExAdvanceClockOwner {
    u8 pad_00[0x50];
    f32 value_50;
    f32 value_54;
    f32 value_58;
    u8 pad_5c[0x8c];
    PutmodelExAdvanceClockResource *resource_e8;
    u8 pad_ec[0x30];
    f32 value_11c;
    f32 value_120;
    f32 value_124;
    u8 pad_128[0x64];
    f32 value_18c;
    f32 value_190;
    u8 pad_194[0x68];
    s16 state_1fc;
    u8 pad_1fe[0x1f];
    u8 mode_21d;
} PutmodelExAdvanceClockOwner;

typedef struct PutmodelExAdvanceClockContext {
    u32 flags_00;
    u8 pad_04[8];
    s32 count_0c;
    u32 value_10;
    u32 value_14;
    u8 pad_18[0xe2];
    s16 limit_fa;
} PutmodelExAdvanceClockContext;

extern f32 lbl_80348F70;
extern f32 lbl_80348F80;
extern f32 lbl_80348FAC;
extern double lbl_80348FB0;

void putmodel_ex_advance_clock(PutmodelExAdvanceClockOwner *owner, PutmodelExAdvanceClockContext *context) {
    if (context->count_0c >= context->limit_fa && owner->state_1fc == 0) {
        if (context->flags_00 & 0x400) {
            context->count_0c = 0;
            context->value_14 = 0;
            context->value_10 = 0;
            owner->mode_21d = 0;
            context->flags_00 &= 0xffffff7f;
            context->flags_00 &= 0xffffdfff;
            owner->value_11c = owner->value_50;
            owner->value_120 = owner->value_54;
            owner->value_124 = owner->value_58;
        } else {
            context->flags_00 |= 1;
        }
    } else {
        context->count_0c++;
    }

    if ((context->flags_00 & 1) == 0 &&
        (context->flags_00 & 0x200) == 0 &&
        owner->resource_e8 != 0 && owner->mode_21d != 3) {
        if (owner->mode_21d == 1) {
            owner->value_18c = lbl_80348F80;
        } else if (owner->mode_21d == 2) {
            owner->value_18c = (f32)owner->resource_e8->value_04 - lbl_80348F70;
        }

        if (lbl_80348F80 < owner->value_190) {
            if (owner->value_18c >=
                (f32)owner->resource_e8->value_04 - lbl_80348FAC) {
                owner->value_190 = lbl_80348F80;
                owner->mode_21d = 3;
            } else if (owner->value_18c + owner->value_190 >
                       (f32)owner->resource_e8->value_04 - lbl_80348F70) {
                owner->mode_21d = 2;
            }
        } else {
            if (owner->value_18c < __fabs(owner->value_190)) {
                if (lbl_80348F80 != owner->value_18c) {
                    owner->mode_21d = 1;
                } else {
                    owner->value_190 = lbl_80348F80;
                    owner->mode_21d = 3;
                }
            } else if (owner->value_18c + owner->value_190 < lbl_80348F80) {
                owner->mode_21d = 1;
            }
        }
    }
}
