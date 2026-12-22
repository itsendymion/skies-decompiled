typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MemberWindowPageTaskState {
    u8 pad_00[0x04];
    s32 field_04;
    s32 field_08;
    s32 mode_0C;
    u8 pad_10[0x44 - 0x10];
    s32 member_44;
    u8 pad_48[0x6C - 0x48];
    s32 next_6C;
    s32 step_70;
} MemberWindowPageTaskState;

typedef struct MemberWindowPageTaskOwner {
    u8 pad_00[0x24];
    MemberWindowPageTaskState **slot_24;
} MemberWindowPageTaskOwner;

typedef struct MemberWindowPageTaskView {
    u8 pad_00[0x08];
    s32 value_08;
    u8 pad_0C[0x04];
    s32 value_10;
} MemberWindowPageTaskView;

typedef struct MemberWindowPageTaskPanel {
    u8 pad_00[0x5C];
    u32 mask_5C;
} MemberWindowPageTaskPanel;

typedef struct MemberWindowPageTaskPayload {
    u8 pad_00[0xBC];
    void *view_BC;
} MemberWindowPageTaskPayload;

typedef struct MemberWindowPageTaskNode {
    u8 pad_00[0x24];
    MemberWindowPageTaskPayload *payload_24;
} MemberWindowPageTaskNode;

typedef struct MemberWindowPageTaskConfig {
    u8 pad_000[0x61C];
    s32 member_61C;
} MemberWindowPageTaskConfig;

extern MemberWindowPageTaskNode *menu_screen_table[];
extern MemberWindowPageTaskConfig menu_page_records;
extern MemberWindowPageTaskOwner *field_menu_root;
extern void *menu_pad_index;

extern void member_window_page_animate(s32 member, s32 open);
extern int field_menu_any_node_box_busy(void);
extern s32 menu_input_fires(void *manager, s32 slot);
extern void field_menu_release_node_boxes(void);
extern s32 crew_role_shown_member(s32 member);
extern s32 crew_role_off_duty_member(s32 member);

static inline MemberWindowPageTaskView *window_view(s32 index)
{
    return menu_screen_table[index]->payload_24->view_BC;
}

/* Refresh the four member windows and the current member record. */
static inline void refresh_member(MemberWindowPageTaskPanel *panel)
{
    MemberWindowPageTaskState *member = field_menu_root->slot_24[0];
    MemberWindowPageTaskNode *node = menu_screen_table[0x89];
    MemberWindowPageTaskView *view = node->payload_24->view_BC;
    MemberWindowPageTaskConfig *config = &menu_page_records;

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
    MemberWindowPageTaskPanel *panel = menu_screen_table[0x86]->payload_24->view_BC;

    refresh_member(panel);
}

void member_window_page_task(void)
{
    MemberWindowPageTaskState *state = field_menu_root->slot_24[0];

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
        if (menu_input_fires(menu_pad_index, 0x11) == 0 && menu_input_fires(menu_pad_index, 0x10) == 0) {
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
        if (menu_input_fires(menu_pad_index, 0x11) == 0 && menu_input_fires(menu_pad_index, 0x10) == 0) {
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
