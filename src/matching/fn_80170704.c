typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CharacterScreenSlideInPageNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CharacterScreenSlideInPageNode;

/* menu_screen_table: screen globals; node table at 0x10. */
typedef struct CharacterScreenSlideInPageGlobal {
    u8 pad_00[0x10];
    CharacterScreenSlideInPageNode *entries[0x100];
} CharacterScreenSlideInPageGlobal;

typedef struct CharacterScreenSlideInPageState {
    u32 unused_00;
    int selected_04;
    int previous_08;
    u32 selected_mask_0C;
    u8 pad_10[0x14];
    int character_24;
    int previous_character_28;
    u32 character_mask_2C;
    u8 pad_30[0x14];
    int category_44;
} CharacterScreenSlideInPageState;

typedef struct CharacterScreenSlideInPageOwner {
    u8 pad_00[0x24];
    CharacterScreenSlideInPageState **holder_24;
} CharacterScreenSlideInPageOwner;

extern CharacterScreenSlideInPageGlobal menu_screen_table;
extern CharacterScreenSlideInPageOwner *field_menu_root;
extern s8 game_progress[];
extern const f32 lbl_8034ADA4;
extern const f32 lbl_8034ADB0;
extern const f32 lbl_8034ADC0;
extern const f32 lbl_8034ADC4;
extern const f32 lbl_8034ADC8;
extern const f32 lbl_8034ADCC;
extern const f32 lbl_8034ADD0;
extern const f32 lbl_8034ADD4;

extern void panel_record_finish_animation(void *record);
extern void panel_record_start_two_axis(void *record, u16 duration, s16 target, f32 x, f32 y);
extern void panel_record_set_animation_state(void *record, s16 animation, u16 selector);
extern int field_menu_feature_always_on(void);
extern int party_member_knows_any_spell(int category);

/* Slides the character panel and the current category's rows in from the
   left (mode 0, current character) or the right (mode 1, previous
   character); when the character's class changes, also shows the class
   badge (entry 0x20) or, in mode 0, resets the selection cursor. */
void character_screen_slide_in_page(int unused, s8 mode)
{
    int selected;
    s16 transition;
    CharacterScreenSlideInPageState *state;
    int current;
    int i;
    int other;
    int index;
    u8 *record;
    u8 *panel;
    f32 x;
    f32 rowX;
    f32 rowY;
    f32 y;
    f32 specialY;
    f32 endX;
    f32 endY;

    state = field_menu_root->holder_24[0];
    switch (mode) {
    case 0:
        x = lbl_8034ADC8;
        endX = x;
        y = lbl_8034ADC4;
        rowY = y;
        panel = menu_screen_table.entries[state->character_24]->payload_24 + 8;
        selected = state->character_24;
        rowX = lbl_8034ADA4;
        transition = 4;
        endY = lbl_8034ADCC;
        break;
    case 1:
        x = lbl_8034ADC0;
        endX = x;
        y = lbl_8034ADC4;
        rowY = y;
        panel = menu_screen_table.entries[state->previous_character_28]->payload_24 + 8;
        selected = state->previous_character_28;
        rowX = lbl_8034ADB0;
        transition = 5;
        endY = lbl_8034ADCC;
        break;
    }

    record = panel;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, x, y);
    panel_record_set_animation_state(record, 15, 2);

    /* Rows 64 units apart; the last row of categories 0 and 1 sits at the
       footer position. */
    switch (state->category_44) {
    case 0:
        specialY = lbl_8034ADD0 + rowY;
        for (i = 0; i < 4; i++) {
            index = i + 0x23;
            record = menu_screen_table.entries[index]->payload_24 + 8;
            panel_record_finish_animation(record);
            if (i == 3) {
                panel_record_start_two_axis(record, 6, transition, rowX, specialY);
                panel_record_set_animation_state(record, 15, 5);
            } else {
                panel_record_start_two_axis(record, 6, transition, rowX, rowY + (f32)(i * 64));
                panel_record_set_animation_state(record, 15, i);
            }
        }
        if (game_progress[selected + 0x328] == 0 && field_menu_feature_always_on() != 0) {
            record = menu_screen_table.entries[0x32]->payload_24 + 8;
            panel_record_start_two_axis(record, 6, transition, rowX, lbl_8034ADD4 + rowY);
            panel_record_set_animation_state(record, 15, 4);
        }
        break;
    case 1:
        specialY = lbl_8034ADD0 + rowY;
        for (i = 0; i < 5; i++) {
            index = i + 0x27;
            record = menu_screen_table.entries[index]->payload_24 + 8;
            panel_record_finish_animation(record);
            if (i == 4) {
                panel_record_start_two_axis(record, 6, transition, rowX, specialY);
                panel_record_set_animation_state(record, 15, 5);
            } else {
                panel_record_start_two_axis(record, 6, transition, rowX, rowY + (f32)(i * 64));
                panel_record_set_animation_state(record, 15, i);
            }
        }
        break;
    case 2:
        for (i = 0; i < 6; i++) {
            index = i + 0x2C;
            record = menu_screen_table.entries[index]->payload_24 + 8;
            panel_record_finish_animation(record);
            panel_record_start_two_axis(record, 6, transition, rowX, rowY + (f32)(i * 64));
            panel_record_set_animation_state(record, 15, i);
        }
        break;
    }

    other = party_member_knows_any_spell(game_progress[state->previous_character_28 + 0x328]);
    current = party_member_knows_any_spell(game_progress[state->character_24 + 0x328]);
    if (current != other) {
        switch (mode) {
        case 0:
            if (party_member_knows_any_spell(game_progress[state->character_24 + 0x328]) == 1) {
                record = menu_screen_table.entries[0x20]->payload_24 + 8;
                panel_record_finish_animation(record);
                panel_record_start_two_axis(record, 6, -1, endX, endY);
                panel_record_set_animation_state(record, 15, 1);
                state->selected_mask_0C |= 2;
            } else {
                if (state->selected_04 == 1) {
                    state->selected_04 = 0;
                    state->previous_08 = 0;
                    panel_record_set_animation_state(menu_screen_table.entries[0x1F]->payload_24 + 8, 21, 0);
                    panel_record_set_animation_state(menu_screen_table.entries[0x20]->payload_24 + 8, 20, 0);
                }
                state->selected_mask_0C &= ~2u;
            }
            break;
        case 1:
            if (party_member_knows_any_spell(game_progress[state->previous_character_28 + 0x328]) == 1) {
                record = menu_screen_table.entries[0x20]->payload_24 + 8;
                panel_record_finish_animation(record);
                panel_record_start_two_axis(record, 6, -1, endX, endY);
                panel_record_set_animation_state(record, 15, 1);
            }
            break;
        }
    }
}
