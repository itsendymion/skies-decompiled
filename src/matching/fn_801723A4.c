typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801723A4State {
    u8 pad_00[0x04];
    s32 field_04;
    s32 field_08;
    s32 mode_0C;
    u8 pad_10[0x44 - 0x10];
    s32 member_44;
    u8 pad_48[0x6C - 0x48];
    s32 next_6C;
    s32 step_70;
} Fn801723A4State;

typedef struct Fn801723A4Owner {
    u8 pad_00[0x24];
    Fn801723A4State **slot_24;
} Fn801723A4Owner;

typedef struct Fn801723A4View {
    u8 pad_00[0x08];
    s32 value_08;
    u8 pad_0C[0x04];
    s32 value_10;
} Fn801723A4View;

typedef struct Fn801723A4Panel {
    u8 pad_00[0x5C];
    u32 mask_5C;
} Fn801723A4Panel;

typedef struct Fn801723A4Payload {
    u8 pad_00[0xBC];
    void *view_BC;
} Fn801723A4Payload;

typedef struct Fn801723A4Node {
    u8 pad_00[0x24];
    Fn801723A4Payload *payload_24;
} Fn801723A4Node;

typedef struct Fn801723A4Config {
    u8 pad_000[0x61C];
    s32 member_61C;
} Fn801723A4Config;

extern Fn801723A4Node *menu_screen_table[];
extern Fn801723A4Config menu_page_records;
extern Fn801723A4Owner *field_menu_root;
extern void *lbl_80347154;

extern void member_window_page_animate(s32 member, s32 open);
extern int field_menu_any_node_box_busy(void);
extern s32 menu_input_fires(void *manager, s32 slot);
extern void field_menu_release_node_boxes(void);
extern s32 crew_role_shown_member(s32 member);
extern s32 crew_role_off_duty_member(s32 member);

static inline Fn801723A4View *window_view(s32 index)
{
    return menu_screen_table[index]->payload_24->view_BC;
}

/* Refresh the four member windows and the current member record. */
static inline void refresh_member(Fn801723A4Panel *panel)
{
    Fn801723A4State *member = field_menu_root->slot_24[0];
    Fn801723A4Node *node = menu_screen_table[0x89];
    Fn801723A4View *view = node->payload_24->view_BC;
    Fn801723A4Config *config = &menu_page_records;

    view->value_10 = crew_role_shown_member(member->member_44);
    view = window_view(0x87);
    view->value_08 = crew_role_shown_member(member->member_44);
    view = window_view(0x8A);
    view->value_10 = crew_role_off_duty_member(member->member_44);
    view = window_view(0x88);
    view->value_08 = crew_role_off_duty_member(member->member_44);
    config->member_61C = member->member_44;
    if (panel->mask_5C & (1 << member->member_44)) {
        member->mode_0C = 3;
    } else {
        member->mode_0C = 1;
    }
    member->field_04 = 0;
    member->field_08 = 0;
}

static inline void refresh_panels(void)
{
    Fn801723A4Panel *panel = menu_screen_table[0x86]->payload_24->view_BC;

    refresh_member(panel);
}

void member_window_page_task(void)
{
    Fn801723A4State *state = field_menu_root->slot_24[0];

    switch (state->step_70) {
    case 0:
        member_window_page_animate((s8)state->member_44, 1);
        state->step_70++;
        break;
    case 1:
        if (field_menu_any_node_box_busy() == 0) {
            refresh_panels();
            state->step_70++;
            break;
        }
        if (menu_input_fires(lbl_80347154, 0x11) == 0 && menu_input_fires(lbl_80347154, 0x10) == 0) {
            break;
        }
        field_menu_release_node_boxes();
        refresh_panels();
        state->step_70++;
        break;
    case 2:
        member_window_page_animate((s8)state->member_44, 0);
        state->step_70++;
        break;
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            state->step_70++;
            break;
        }
        if (menu_input_fires(lbl_80347154, 0x11) == 0 && menu_input_fires(lbl_80347154, 0x10) == 0) {
            break;
        }
        field_menu_release_node_boxes();
        state->step_70++;
        break;
    case 4:
        state->step_70 = 0;
        state->next_6C = 2;
        break;
    }
}
