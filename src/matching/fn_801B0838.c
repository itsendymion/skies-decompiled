typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopDrawMemberLevelHpMpPayload28 {
    u8 pad_00[0x24];
    f32 x_24;
    f32 y_28;
    u8 pad_2c[0x20];
    void *name_4c;
    u8 pad_50[4];
    u16 kind_54;
    u16 member_56;
} ShopDrawMemberLevelHpMpPayload28;

typedef struct ShopDrawMemberLevelHpMpTask {
    u8 pad_00[0x28];
    ShopDrawMemberLevelHpMpPayload28 *payload28;
} ShopDrawMemberLevelHpMpTask;

typedef struct ShopDrawMemberLevelHpMpMember {
    u8 pad_00;
    s8 level_01;
    s8 hp_02;
    s8 mp_03;
    u8 pad_04[8];
    s16 hp_max_0C;
    s16 mp_max_0E;
    u8 pad_10[0x14];
} ShopDrawMemberLevelHpMpMember;

typedef struct ShopDrawMemberLevelHpMpRootData {
    u8 pad_00[0x3C];
    ShopDrawMemberLevelHpMpMember members_3C[1];
} ShopDrawMemberLevelHpMpRootData;

typedef struct ShopDrawMemberLevelHpMpRoot {
    u8 pad_00[0x24];
    ShopDrawMemberLevelHpMpRootData *field_24;
} ShopDrawMemberLevelHpMpRoot;

extern ShopDrawMemberLevelHpMpRoot *shop_screen_task;
__declspec(section ".sdata2") extern char member_panel_level_text[];
__declspec(section ".sdata2") extern char member_panel_hp_text[];
__declspec(section ".sdata2") extern char member_panel_mp_text[];

extern void text_style_set_colour(s32 color);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void text_queue_number(s32 x, s32 y, s32 value, s32 format);

void shop_draw_member_level_hp_mp(ShopDrawMemberLevelHpMpTask *self) {
    text_style_set_colour(0xff201008);
    text_queue_at_position((s32)(86.0f + self->payload28->x_24), (s32)(6.0f + self->payload28->y_28),
                self->payload28->name_4c);
    text_queue_at_position((s32)(224.0f + self->payload28->x_24), (s32)(6.0f + self->payload28->y_28),
                member_panel_level_text);
    text_queue_at_position((s32)(86.0f + self->payload28->x_24), (s32)(30.0f + self->payload28->y_28),
                member_panel_hp_text);
    text_queue_at_position((s32)(224.0f + self->payload28->x_24), (s32)(30.0f + self->payload28->y_28),
                member_panel_mp_text);
    if (self->payload28->kind_54 != 4) {
        text_queue_number((s32)(248.0f + self->payload28->x_24), (s32)(6.0f + self->payload28->y_28),
                    shop_screen_task->field_24->members_3C[self->payload28->member_56].level_01, 0xc002);
        text_queue_number((s32)(248.0f + self->payload28->x_24), (s32)(30.0f + self->payload28->y_28),
                    shop_screen_task->field_24->members_3C[self->payload28->member_56].hp_02, 0xc002);
        text_queue_number((s32)(284.0f + self->payload28->x_24), (s32)(30.0f + self->payload28->y_28),
                    shop_screen_task->field_24->members_3C[self->payload28->member_56].mp_03, 0xc002);
        text_queue_number((s32)(110.0f + self->payload28->x_24), (s32)(30.0f + self->payload28->y_28),
                    shop_screen_task->field_24->members_3C[self->payload28->member_56].hp_max_0C, 0xc004);
        text_queue_number((s32)(170.0f + self->payload28->x_24), (s32)(30.0f + self->payload28->y_28),
                    shop_screen_task->field_24->members_3C[self->payload28->member_56].mp_max_0E, 0xc004);
    }
}
