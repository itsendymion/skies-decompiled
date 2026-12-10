typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8012F61CPayload {
    unsigned char pad_00[2];
    s8 field_02;
} Fn8012F61CPayload;

typedef struct Fn8012F61CResource {
    void *field_00;
    unsigned char pad_04[0x10];
    f32 field_14;
    f32 field_18;
} Fn8012F61CResource;

typedef struct Fn8012F61CRecord {
    Fn8012F61CResource *field_00;
} Fn8012F61CRecord;

typedef struct Fn8012F61CState {
    unsigned char pad_00[0x24];
    Fn8012F61CPayload *field_24;
    Fn8012F61CRecord *field_28;
} Fn8012F61CState;

typedef struct Fn8012F61CArg {
    void *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} Fn8012F61CArg;

extern Fn8012F61CState *ship_name_caption;
static const f32 lbl_8034A518 = 16.0f;
static const f32 lbl_8034A51C = -1.1f;
static const f32 lbl_8034A520 = 1.0f;
extern const double lbl_8034A528;

extern void ship_draw_sprite_group_context_f0(Fn8012F61CArg *arg);

void ship_name_caption_draw_frame(void) {
    Fn8012F61CArg arg;
    s8 value;

    arg.list = ship_name_caption->field_28->field_00;
    value = ship_name_caption->field_24->field_02 == 1;

    ((Fn8012F61CResource *)arg.list)->field_14 = lbl_8034A518;
    ((Fn8012F61CResource *)arg.list)->field_18 = (f32)(value * -100 + 0x182);
    arg.field_04 = lbl_8034A51C;
    arg.field_08 = lbl_8034A520;
    arg.flags = 0;
    arg.mode = 0;
    arg.field_14 = lbl_8034A520;
    arg.field_18 = lbl_8034A520;
    ship_draw_sprite_group_context_f0(&arg);
}
