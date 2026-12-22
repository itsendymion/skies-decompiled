typedef unsigned char u8;

typedef struct FormationScreenFollowModeChangeEntry {
    u8 pad_00[0x24];
    u8 *payload_24;
} FormationScreenFollowModeChangeEntry;

typedef struct FormationScreenFollowModeChangeOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} FormationScreenFollowModeChangeOwner;

extern u8 menu_screen_table[];
extern FormationScreenFollowModeChangeOwner *field_menu_root;
extern int formation_mode_changed;
extern int formation_mode;

extern const float lbl_8034B224;
extern const float lbl_8034B228;
extern const float lbl_8034B22C;

extern int flags_ac8_count_set(void);
extern void field_menu_resolve_resource_slot(int slot);
extern void panel_record_set_position(float *record, float first, float second);
extern void panel_record_set_target(float *record, float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);
extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float first, float second);
extern void panel_record_reset_to_lower(void *record);

void formation_screen_follow_mode_change(void)
{
    int mode;
    int previous;
    u8 *state;
    u8 *payload;
    float *record;

    state = field_menu_root->slot_24[0];
    mode = flags_ac8_count_set();
    previous = formation_mode;
    if (mode != previous) {
        formation_mode_changed = 1;
        if (previous == 1) {
            payload = ((FormationScreenFollowModeChangeEntry **)menu_screen_table)[0x20]->payload_24;
            *(int *)payload = 1;
            record = (float *)(((FormationScreenFollowModeChangeEntry **)menu_screen_table)[0x20]->payload_24 + 8);
            panel_record_start_two_axis(record, 6, 5, lbl_8034B224, lbl_8034B228);
            panel_record_set_animation_state(record, 10, 0);
            *(int *)(state + 0x0C) &= ~4;
            if (*(int *)(state + 4) == 2) {
                *(int *)(state + 4) = 0;
                record = (float *)(((FormationScreenFollowModeChangeEntry **)menu_screen_table)[0x1E]->payload_24 + 8);
                panel_record_set_animation_state(record, 21, 0);
                field_menu_resolve_resource_slot(4);
            }
        } else {
            payload = ((FormationScreenFollowModeChangeEntry **)menu_screen_table)[0x20]->payload_24;
            *(int *)payload = 1;
            record = (float *)(((FormationScreenFollowModeChangeEntry **)menu_screen_table)[0x20]->payload_24 + 8);
            panel_record_set_target(record, lbl_8034B224, lbl_8034B228);
            panel_record_set_position(record, lbl_8034B224, lbl_8034B228);
            panel_record_reset_to_lower(record);
            panel_record_start_two_axis(record, 6, 4, lbl_8034B22C, lbl_8034B228);
            panel_record_set_animation_state(record, 15, 0);
            *(int *)(state + 0x0C) |= 4;
            if (*(int *)(state + 4) == 2) {
                panel_record_set_animation_state(record, 10, 0);
            }
        }
    }
    formation_mode = mode;
}
