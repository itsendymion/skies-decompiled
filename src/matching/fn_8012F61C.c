typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipNameCaptionDrawFramePayload {
    unsigned char pad_00[2];
    s8 field_02;
} ShipNameCaptionDrawFramePayload;

typedef struct ShipNameCaptionDrawFrameResource {
    void *field_00;
    unsigned char pad_04[0x10];
    f32 field_14;
    f32 field_18;
} ShipNameCaptionDrawFrameResource;

typedef struct ShipNameCaptionDrawFrameRecord {
    ShipNameCaptionDrawFrameResource *field_00;
} ShipNameCaptionDrawFrameRecord;

typedef struct ShipNameCaptionDrawFrameState {
    unsigned char pad_00[0x24];
    ShipNameCaptionDrawFramePayload *field_24;
    ShipNameCaptionDrawFrameRecord *field_28;
} ShipNameCaptionDrawFrameState;

typedef struct ShipNameCaptionDrawFrameArg {
    void *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} ShipNameCaptionDrawFrameArg;

extern ShipNameCaptionDrawFrameState *ship_name_caption;
static const f32 lbl_8034A518 = 16.0f;
static const f32 lbl_8034A51C = -1.1f;
static const f32 lbl_8034A520 = 1.0f;
extern const double lbl_8034A528;

extern void ship_draw_sprite_group_context_f0(ShipNameCaptionDrawFrameArg *arg);

void ship_name_caption_draw_frame(void) {
    ShipNameCaptionDrawFrameArg arg;
    s8 value;

    arg.list = ship_name_caption->field_28->field_00;
    value = ship_name_caption->field_24->field_02 == 1;

    ((ShipNameCaptionDrawFrameResource *)arg.list)->field_14 = lbl_8034A518;
    ((ShipNameCaptionDrawFrameResource *)arg.list)->field_18 = (f32)(value * -100 + 0x182);
    arg.field_04 = lbl_8034A51C;
    arg.field_08 = lbl_8034A520;
    arg.flags = 0;
    arg.mode = 0;
    arg.field_14 = lbl_8034A520;
    arg.field_18 = lbl_8034A520;
    ship_draw_sprite_group_context_f0(&arg);
}
