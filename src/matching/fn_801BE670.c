typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopScreenTaskStepData {
    u8 field_00;
    u8 field_01;
    u8 field_02;
    u8 pad_03[3];
    u16 field_06;
    u32 pad_08[0x45];
    u32 field_11c;
    u32 field_120;
    u8 pad_124[8];
    u8 field_12c;
    u8 pad_12d[0xc7];
    void *field_1f4;
    void *field_1f8;
    void *field_1fc;
    u32 field_200;
    void *field_204;
    void *field_208;
    void *field_20c;
    void *field_210;
} ShopScreenTaskStepData;

typedef struct ShopScreenTaskStepRecord {
    u8 pad_00[0x14];
    s32 field_14;
    u8 flags18;
    u8 state19;
    u8 pad_1a[2];
    s32 field_1c;
    u8 pad_20[4];
    void *field_24;
} ShopScreenTaskStepRecord;

extern const f32 lbl_8034BB70;
extern const f32 lbl_8034BB74;
extern const f32 lbl_8034BB78;
extern const f32 lbl_8034BB7C;
extern const f32 lbl_8034BB80;
extern s32 screen_fading;
extern u8 shop_kind;
extern u32 shop_screen_task;
extern u32 shop_screen_open;
extern char shop_screen_task_step_path[];

extern void menu_input_repeat_reset(void);
extern void fade_start_to_black(f32 value);
extern void sound_sequences_scale_master(s32 value);
extern void menu_save_field_view(void);
extern void task_set_index_limit(s32 value);
extern void menu_resource_root_load(void *descriptor);
extern void menu_texture_table_set(void);
extern void *shop_create_backdrop_task(void *owner);
extern void sound_slots_pause(void);
extern void fade_start_from_black(f32 value);
extern void *shop_create_detail_window(void *owner);
extern void *shop_gold_window_create(void *owner);
extern void *shop_description_window_create(void *owner, s32 index, f32 value);
extern void discovery_flags_refresh(void);
extern void shop_screen_three_choice_menu(ShopScreenTaskStepRecord *owner);
extern void shop_screen_four_choice_menu(ShopScreenTaskStepRecord *owner);
extern void shop_buy_and_equip_menu(ShopScreenTaskStepRecord *owner);
extern void shop_item_transaction_menu(ShopScreenTaskStepRecord *owner);
extern void shop_buy_menu_task(ShopScreenTaskStepRecord *owner);
extern void shop_item_exchange_menu(ShopScreenTaskStepRecord *owner);
extern void shop_wanted_list_choice(ShopScreenTaskStepRecord *owner);
extern void shop_wanted_poster_view(ShopScreenTaskStepRecord *owner);
extern void shop_release_child_task_slot(void *owner, u16 index);
extern void music_resume_set_aside_copy(void);
extern void menu_restore_field_view(void);
extern void sound_sequences_apply_levels(void);
extern void menu_resource_root_release(void);
extern void menu_texture_table_release(void);

void shop_screen_task_step(ShopScreenTaskStepRecord *self) {
    u32 index;

    switch (self->state19) {
    case 0:
    case 0xfe:
        self->state19 = 1;
        menu_input_repeat_reset();
        fade_start_to_black(lbl_8034BB70);
        sound_sequences_scale_master(-0x1f);
        break;
    case 1:
        if (screen_fading != 0) {
            break;
        }
        menu_save_field_view();
        self->state19 = 2;
        break;
    case 2:
        task_set_index_limit(self->field_14);
        self->state19 = 3;
        break;
    case 3:
        menu_resource_root_load(shop_screen_task_step_path);
        menu_texture_table_set();
        self->field_1c = 0;
        ((ShopScreenTaskStepData *)self->field_24)->field_12c = 0;
        ((ShopScreenTaskStepData *)self->field_24)->field_11c = 0;
        ((ShopScreenTaskStepData *)self->field_24)->field_120 = 0;
        ((ShopScreenTaskStepData *)self->field_24)->field_1f4 = shop_create_backdrop_task(self);
        sound_slots_pause();
        fade_start_from_black(lbl_8034BB70);
        self->state19 = 4;
        break;
    case 4:
        if (screen_fading != 0) {
            break;
        }
        switch (shop_kind) {
        case 0:
            self->state19 = 5;
            ((ShopScreenTaskStepData *)self->field_24)->field_1f8 = shop_create_detail_window(self);
            ((ShopScreenTaskStepData *)self->field_24)->field_1fc = shop_gold_window_create(self);
            ((ShopScreenTaskStepData *)self->field_24)->field_204 = shop_description_window_create(self, 0, lbl_8034BB74);
            ((ShopScreenTaskStepData *)self->field_24)->field_208 = shop_description_window_create(self, 1, lbl_8034BB78);
            ((ShopScreenTaskStepData *)self->field_24)->field_20c = shop_description_window_create(self, 2, lbl_8034BB7C);
            ((ShopScreenTaskStepData *)self->field_24)->field_01 = 0;
            ((ShopScreenTaskStepData *)self->field_24)->field_02 = 0;
            ((ShopScreenTaskStepData *)self->field_24)->field_06 = 0x50;
            break;
        case 1:
            self->state19 = 5;
            ((ShopScreenTaskStepData *)self->field_24)->field_1f8 = shop_create_detail_window(self);
            ((ShopScreenTaskStepData *)self->field_24)->field_1fc = shop_gold_window_create(self);
            ((ShopScreenTaskStepData *)self->field_24)->field_204 = shop_description_window_create(self, 3, lbl_8034BB74);
            ((ShopScreenTaskStepData *)self->field_24)->field_208 = shop_description_window_create(self, 4, lbl_8034BB78);
            ((ShopScreenTaskStepData *)self->field_24)->field_20c = shop_description_window_create(self, 5, lbl_8034BB7C);
            ((ShopScreenTaskStepData *)self->field_24)->field_210 = shop_description_window_create(self, 2, lbl_8034BB80);
            ((ShopScreenTaskStepData *)self->field_24)->field_01 = 0;
            ((ShopScreenTaskStepData *)self->field_24)->field_02 = 0;
            ((ShopScreenTaskStepData *)self->field_24)->field_06 = 0x50;
            discovery_flags_refresh();
            break;
        case 2:
            self->state19 = 0xc;
            break;
        }
        break;
    case 5:
        if (shop_kind == 0) {
            shop_screen_three_choice_menu(self);
        } else if (shop_kind == 1) {
            shop_screen_four_choice_menu(self);
        }
        break;
    case 6:
        shop_buy_and_equip_menu(self);
        break;
    case 7:
        shop_item_transaction_menu(self);
        break;
    case 8:
        shop_buy_menu_task(self);
        break;
    case 9:
        shop_item_exchange_menu(self);
        break;
    case 10:
        shop_wanted_list_choice(self);
        break;
    case 11:
        shop_wanted_poster_view(self);
        break;
    case 12:
        fade_start_to_black(lbl_8034BB70);
        for (index = 0; index < 0x13; index++) {
            shop_release_child_task_slot(self, (u16)index);
        }
        self->state19 = 0xd;
        break;
    case 13:
        if (screen_fading != 0) {
            break;
        }
        for (index = 0; index < 0x13; index++) {
            shop_release_child_task_slot(self, (u16)index);
        }
        ((u8 *)((ShopScreenTaskStepData *)self->field_24)->field_1f4)[0x18] |= 0x40;
        ((ShopScreenTaskStepData *)self->field_24)->field_1f4 = 0;
        menu_restore_field_view();
        sound_sequences_apply_levels();
        menu_resource_root_release();
        menu_texture_table_release();
        task_set_index_limit(0x7fffffff);
        fade_start_from_black(lbl_8034BB70);
        self->state19 = 0xff;
        break;
    case 0xff:
        music_resume_set_aside_copy();
        if (screen_fading == 0) {
            self->flags18 |= 0x40;
            shop_screen_task = 0;
            shop_screen_open = 0;
        }
        break;
    }
}
