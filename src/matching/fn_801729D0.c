typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CardScreenOpenListPageOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} CardScreenOpenListPageOwner;

typedef struct CardScreenOpenListPageNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CardScreenOpenListPageNode;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern CardScreenOpenListPageOwner *field_menu_root;

extern void menu_record_set_five_flags(u8 *state, s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 crew_role_shown_member(void *record);
extern s32 crew_role_off_duty_member(void *record);
extern void *crew_member_description(s8 value);
extern void field_menu_set_help_text(void *value);

static inline u8 *Fn80176D70Entry(u32 index, u32 offset)
{
    return menu_screen_table[index + offset];
}

static inline void fn_801729d0_body(void)
{
    u8 *state = field_menu_root->slot_24[0];
    u8 *config = menu_page_records;
    u8 *payload = *(u8 **)(((CardScreenOpenListPageNode *)menu_screen_table[0x86])->payload_24 + 0xBC);
    u8 *view;
    u8 *child;

    *(u32 *)(state + 0x0C) = 0;
    if (*(u32 *)(payload + 0x5C) & (1 << *(u32 *)(config + 0x61C))) {
        *(u32 *)(state + 0x0C) = 3;
    } else {
        *(u32 *)(state + 0x0C) = 1;
    }
    *(u32 *)(state + 0x04) = 0;
    *(u32 *)(state + 0x08) = 0;
    *(u32 *)(state + 0x4C) = *(u32 *)(payload + 0x58);
    *(u32 *)(state + 0x44) = *(u32 *)(config + 0x61C);
    menu_record_set_five_flags(state, 1, 0, 0, 0, 1);
    child = field_menu_root->slot_24[0];
    view = *(u8 **)(((CardScreenOpenListPageNode *)menu_screen_table[0x89])->payload_24 + 0xBC);
    *(s32 *)(view + 0x10) = crew_role_shown_member(*(void **)(child + 0x44));
    view = *(u8 **)(((CardScreenOpenListPageNode *)menu_screen_table[0x87])->payload_24 + 0xBC);
    *(s32 *)(view + 0x08) = crew_role_shown_member(*(void **)(child + 0x44));
    view = *(u8 **)(((CardScreenOpenListPageNode *)menu_screen_table[0x8A])->payload_24 + 0xBC);
    *(s32 *)(view + 0x10) = crew_role_off_duty_member(*(void **)(child + 0x44));
    view = *(u8 **)(((CardScreenOpenListPageNode *)menu_screen_table[0x88])->payload_24 + 0xBC);
    *(s32 *)(view + 0x08) = crew_role_off_duty_member(*(void **)(child + 0x44));
    view = *(u8 **)(((CardScreenOpenListPageNode *)Fn80176D70Entry((s8)*(u32 *)(state + 0x04), 0x89))->payload_24 + 0xBC);
    field_menu_set_help_text(crew_member_description((s8)*(u32 *)(view + 0x10)));
}

void card_screen_open_list_page(void)
{
    fn_801729d0_body();
}
