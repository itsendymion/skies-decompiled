typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsUpdateMemberPanelsMember {
    u8 active_00;
    u8 pad_01;
    u8 flags_02;
    u8 pad_03[0x14];
    u8 pending_17;
    u8 cursor_18;
    u8 toggle_19;
    s8 pairs_1A[4];
    s8 queue_1E[0x24];
} BattleResultsUpdateMemberPanelsMember;

typedef struct BattleResultsUpdateMemberPanelsEntry {
    s16 side_00;
    s8 shown_02[2];
    s16 kind_04[2];
    s16 index_08[2];
    f32 value_0C[2];
} BattleResultsUpdateMemberPanelsEntry;

typedef struct BattleResultsUpdateMemberPanelsObject {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsUpdateMemberPanelsObject;

typedef struct BattleResultsUpdateMemberPanelsEvent {
    u8 pad_00[4];
    s16 kind_04;
    s16 value_06;
    s16 flags_08;
    s16 field_0A;
} BattleResultsUpdateMemberPanelsEvent;

typedef struct BattleResultsUpdateMemberPanelsState {
    u8 pad_00[0x0C];
    s32 count_0C;
    u8 pad_10[0x1B0];
    BattleResultsUpdateMemberPanelsMember members_1C0[4];
    BattleResultsUpdateMemberPanelsEntry entries_2C8[4];
    u8 pad_318[0x10];
    f32 first_328[4];
    f32 second_338[4];
    u8 pad_348[0x238];
    BattleResultsUpdateMemberPanelsObject objects_580[0x16];
    u8 pad_EC8[0x628];
    s16 head_14F0;
    u8 pad_14F2[0x46];
    BattleResultsUpdateMemberPanelsEvent events_1538[15];
} BattleResultsUpdateMemberPanelsState;

extern BattleResultsUpdateMemberPanelsState *battle_results_state;
extern const f32 lbl_80349778;
extern const f32 lbl_80349788;

extern void panel_record_start_two_axis(void *record, u16 duration, s16 target, f32 x, f32 y);
extern void panel_record_set_animation_state(void *record, u16 duration, u16 selector);

static inline void move_object(s32 index, f32 x, f32 y, f32 target_x, f32 target_y, u16 length,
                               u16 which)
{
    BattleResultsUpdateMemberPanelsObject *object;

    object = &battle_results_state->objects_580[index];
    object->x_04 = x;
    object->y_08 = y;
    panel_record_start_two_axis(object, length, -1, target_x, target_y);
    panel_record_set_animation_state(object, 0xF, which);
}

s32 battle_results_update_member_panels(s32 kind, s32 duration, s32 selector)
{
    u16 length;
    u16 which;
    s32 total;
    s16 slot;
    s32 added;
    s32 i;
    s16 add;
    s16 show;
    s32 mode;
    BattleResultsUpdateMemberPanelsEntry *entry;
    BattleResultsUpdateMemberPanelsState *state;
    BattleResultsUpdateMemberPanelsMember *member;
    BattleResultsUpdateMemberPanelsEvent *event;
    s16 side;
    s16 head;
    s32 index;
    BattleResultsUpdateMemberPanelsEntry *current;
    u8 flags;
    u8 toggle;

    /* The callees take the durations as u16; the sum is stored as a s16 event
     * value. `mode` keeps its previous value for kinds outside 1..7 (retail). */
    added = 0;
    length = duration;
    which = selector;
    total = duration + selector;
    /* `slot` is the s16 view of the counter used for the display indices. */
    for (i = 0; (slot = i) < battle_results_state->count_0C; i++) {
        state = battle_results_state;
        entry = &state->entries_2C8[i];
        add = 1;
        show = 1;
        switch (kind) {
        case 1:
            mode = kind;
            break;
        case 2:
        case 3:
        case 4:
            flags = state->members_1C0[i].flags_02;
            if (flags & 1) {
                state->members_1C0[i].flags_02 = flags & ~1;
                mode = kind;
            } else if (flags & 2) {
                state->members_1C0[i].flags_02 = flags & ~2;
                mode = 3;
            } else if (flags & 4) {
                state->members_1C0[i].flags_02 = flags & ~4;
                mode = 4;
            } else {
                add = 0;
            }
            break;
        case 5:
            if (state->members_1C0[i].active_00 == 0) {
                add = 0;
            }
            mode = kind;
            break;
        case 6:
        case 7:
            member = &state->members_1C0[i];
            if (member->pending_17 != 0) {
                if (member->pending_17 >= 2) {
                    member->pairs_1A[member->toggle_19 * 2] = member->queue_1E[member->cursor_18];
                    member->pairs_1A[member->toggle_19 * 2 + 1] = member->queue_1E[member->cursor_18 + 1];
                    member->pending_17 -= 2;
                    member->cursor_18 += 2;
                } else {
                    member->pairs_1A[member->toggle_19 * 2] = member->queue_1E[member->cursor_18];
                    member->pairs_1A[member->toggle_19 * 2 + 1] = -1;
                    member->pending_17 -= 1;
                    member->cursor_18 += 1;
                }
                toggle = member->toggle_19;
                member->toggle_19 = toggle ^ 1;
                mode = kind + toggle;
            } else {
                add = 0;
                if (entry->kind_04[state->entries_2C8[i].side_00] != 5) {
                    show = 0;
                }
            }
            break;
        }
        if (show) {
            side = battle_results_state->entries_2C8[i].side_00;
            if (entry->shown_02[side] != 0) {
                move_object(battle_results_state->entries_2C8[i].index_08[side], lbl_80349778, lbl_80349778,
                            lbl_80349788, lbl_80349778, length, which);
                entry->shown_02[battle_results_state->entries_2C8[i].side_00] = 0;
            }
        }
        if (add) {
            current = &battle_results_state->entries_2C8[i];
            index = slot + 8;
            current->value_0C[current->side_00] = battle_results_state->second_338[i];
            current->side_00 ^= 1;
            if (current->side_00 == 0) {
                index = slot + 4;
            }
            current->index_08[current->side_00] = index;
            current->kind_04[current->side_00] = mode;
            current->value_0C[current->side_00] = battle_results_state->first_328[i];
            move_object(battle_results_state->entries_2C8[i].index_08[battle_results_state->entries_2C8[i].side_00],
                        lbl_80349788, lbl_80349778, lbl_80349778, lbl_80349778, length, which);
            added++;
            entry->shown_02[battle_results_state->entries_2C8[i].side_00] = 1;
            head = battle_results_state->head_14F0;
            if (head < 14) {
                battle_results_state->head_14F0 = head + 1;
            } else {
                battle_results_state->head_14F0 = 0;
            }
            event = &battle_results_state->events_1538[head];
            event->kind_04 = 4;
            event->value_06 = total;
            event->flags_08 = 0;
            event->flags_08 |= 1;
            event->field_0A = 0;
        }
    }
    return added;
}
