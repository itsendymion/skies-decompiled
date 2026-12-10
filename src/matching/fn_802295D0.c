typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn802295D0Slot {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 value_34;
    u8 pad_38[0x18];
} Fn802295D0Slot;

typedef struct Fn802295D0Resource {
    u8 pad_00[0x20];
    void *field_20;
} Fn802295D0Resource;

typedef struct Fn802295D0Holder {
    u8 pad_00[4];
    Fn802295D0Resource *resource_04;
} Fn802295D0Holder;

typedef struct Fn802295D0Root {
    u8 pad_000[0x128];
    Fn802295D0Slot slots_128[5];
    u8 pad_2B8[0xA4];
    Fn802295D0Holder *holder_35C;
} Fn802295D0Root;

typedef struct Fn802295D0Controller {
    u8 pad_00[8];
    u32 flags_08;
} Fn802295D0Controller;

typedef struct Fn802295D0List {
    u8 pad_00[0x14];
    f32 limit_14;
} Fn802295D0List;

extern Fn802295D0Root *lbl_8034784C;
extern Fn802295D0Controller *pad_record_table[];
extern Fn802295D0List lbl_802F8C50;
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C658;

extern void sprite_group_emit_to_ring_logo(void *list, f32, f32, f32, f32, u32, u32, f32, f32, void *);
extern void stepped_values_start_one(Fn802295D0Slot *record, u32 duration, s32 delay, f32 first, f32 second);

s32 title_start_fade_list(void)
{
    s32 started = 0;
    Fn802295D0Root *root;
    s32 count;
    s32 i;

    lbl_802F8C50.limit_14 = lbl_8034C658;
    sprite_group_emit_to_ring_logo(&lbl_802F8C50, lbl_8034C640, lbl_8034C640, lbl_8034C644, lbl_8034C648, 0, 0,
                lbl_8034C640, lbl_8034784C->slots_128[2].value_34,
                lbl_8034784C->holder_35C->resource_04->field_20);

    if ((pad_record_table[0]->flags_08 & 0x1000) != 0) {
        for (i = 0; i < 5; i++) {
            if ((lbl_8034784C->slots_128[i].flags_00 & 1) != 0) {
                lbl_8034784C->slots_128[i].flags_00 |= 0x80;
            }
        }
    }

    root = lbl_8034784C;
    count = 0;
    for (i = 0; i < 5; i++) {
        if ((root->slots_128[i].flags_00 & 1) != 0) {
            count++;
        }
    }

    if (count == 0) {
        stepped_values_start_one(&root->slots_128[2], 30, 20, lbl_8034C640, lbl_8034C648);
        started = 1;
        lbl_8034784C->slots_128[2].flags_00 |= 6;
    }

    return started;
}
