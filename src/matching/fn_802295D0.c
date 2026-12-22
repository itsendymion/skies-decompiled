typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleStartFadeListSlot {
    u32 flags_00;
    u8 pad_04[0x30];
    f32 value_34;
    u8 pad_38[0x18];
} TitleStartFadeListSlot;

typedef struct TitleStartFadeListResource {
    u8 pad_00[0x20];
    void *field_20;
} TitleStartFadeListResource;

typedef struct TitleStartFadeListHolder {
    u8 pad_00[4];
    TitleStartFadeListResource *resource_04;
} TitleStartFadeListHolder;

typedef struct TitleStartFadeListRoot {
    u8 pad_000[0x128];
    TitleStartFadeListSlot slots_128[5];
    u8 pad_2B8[0xA4];
    TitleStartFadeListHolder *holder_35C;
} TitleStartFadeListRoot;

typedef struct TitleStartFadeListController {
    u8 pad_00[8];
    u32 flags_08;
} TitleStartFadeListController;

typedef struct TitleStartFadeListList {
    u8 pad_00[0x14];
    f32 limit_14;
} TitleStartFadeListList;

extern TitleStartFadeListRoot *title_screen_root;
extern TitleStartFadeListController *pad_record_table[];
extern TitleStartFadeListList title_start_group;
extern const f32 lbl_8034C640;
extern const f32 lbl_8034C644;
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C658;

extern void sprite_group_emit_to_ring_logo(void *list, f32, f32, f32, f32, u32, u32, f32, f32, void *);
extern void stepped_values_start_one(TitleStartFadeListSlot *record, u32 duration, s32 delay, f32 first, f32 second);

s32 title_start_fade_list(void)
{
    s32 started = 0;
    TitleStartFadeListRoot *root;
    s32 count;
    s32 i;

    title_start_group.limit_14 = lbl_8034C658;
    sprite_group_emit_to_ring_logo(&title_start_group, lbl_8034C640, lbl_8034C640, lbl_8034C644, lbl_8034C648, 0, 0,
                lbl_8034C640, title_screen_root->slots_128[2].value_34,
                title_screen_root->holder_35C->resource_04->field_20);

    if ((pad_record_table[0]->flags_08 & 0x1000) != 0) {
        for (i = 0; i < 5; i++) {
            if ((title_screen_root->slots_128[i].flags_00 & 1) != 0) {
                title_screen_root->slots_128[i].flags_00 |= 0x80;
            }
        }
    }

    root = title_screen_root;
    count = 0;
    for (i = 0; i < 5; i++) {
        if ((root->slots_128[i].flags_00 & 1) != 0) {
            count++;
        }
    }

    if (count == 0) {
        stepped_values_start_one(&root->slots_128[2], 30, 20, lbl_8034C640, lbl_8034C648);
        started = 1;
        title_screen_root->slots_128[2].flags_00 |= 6;
    }

    return started;
}
