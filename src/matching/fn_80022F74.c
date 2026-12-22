typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleStatusPanelTaskOwner {
    s8 *kinds_00;
} BattleStatusPanelTaskOwner;

typedef struct BattleStatusPanelTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x6];
    f32 depth_20;
    BattleStatusPanelTaskOwner *owner_24;
    void **handles_28;
} BattleStatusPanelTaskTask;

extern u8 game_progress[];
extern s32 battle_status_panel_count;
extern s32 ring_status_panel_view;
extern s32 battle_party_left_to_act;
extern s32 battle_selected_slot;
extern void *party_window_sprites;
extern const f32 lbl_80348344;

extern void *arena_allocate_tracked(u32 size);
extern void *sprite_file_find_group(void *pool, s32 index);
extern void *sprite_copy_draw_context_head(void *resource);
extern void sprite_arena_release(void *handle);
extern void battle_status_draw_member_row(s8 *kinds, void **handles, s8 member, s8 slot);

void battle_status_panel_task(BattleStatusPanelTaskTask *task) {
    s8 *kinds;
    s32 count;
    s32 i;
    s32 kind;
    s32 selected;
    void *portrait;
    void *name;

    kinds = task->owner_24->kinds_00;
    switch (task->state_19) {
    case 0:
    case 0xFE:
        for (i = 0, kind = 0; kind != -1 && i < 4; i++) {
            kind = (s8)game_progress[0x328 + i];
        }
        count = i;
        if (kind == -1) {
            count = i - 1;
        }
        battle_status_panel_count = count;
        task->handles_28 = arena_allocate_tracked(count * 0x70);
        for (i = 0; i < battle_status_panel_count; i++) {
            task->handles_28[i * 28] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0));
            switch ((s8)game_progress[0x328 + i]) {
            case 0:
                portrait = sprite_file_find_group(party_window_sprites, 0x22);
                name = sprite_file_find_group(party_window_sprites, 1);
                break;
            case 1:
                portrait = sprite_file_find_group(party_window_sprites, 0x23);
                name = sprite_file_find_group(party_window_sprites, 2);
                break;
            case 2:
                portrait = sprite_file_find_group(party_window_sprites, 0x24);
                name = sprite_file_find_group(party_window_sprites, 3);
                break;
            case 3:
                portrait = sprite_file_find_group(party_window_sprites, 0x25);
                name = sprite_file_find_group(party_window_sprites, 4);
                break;
            case 4:
                portrait = sprite_file_find_group(party_window_sprites, 0x26);
                name = sprite_file_find_group(party_window_sprites, 5);
                break;
            case 5:
                portrait = sprite_file_find_group(party_window_sprites, 0x27);
                name = sprite_file_find_group(party_window_sprites, 6);
                break;
            case -1:
            case 6:
                portrait = sprite_file_find_group(party_window_sprites, 0x22);
                name = sprite_file_find_group(party_window_sprites, 1);
                break;
            }
            task->handles_28[i * 28 + 1] = sprite_copy_draw_context_head(portrait);
            task->handles_28[i * 28 + 2] = sprite_copy_draw_context_head(name);
            task->handles_28[i * 28 + 3] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x14));
            task->handles_28[i * 28 + 4] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x12));
            task->handles_28[i * 28 + 5] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x13));
            task->handles_28[i * 28 + 6] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x1F));
            task->handles_28[i * 28 + 7] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 7));
            task->handles_28[i * 28 + 8] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 8));
            task->handles_28[i * 28 + 9] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 9));
            task->handles_28[i * 28 + 10] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 10));
            task->handles_28[i * 28 + 11] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 11));
            task->handles_28[i * 28 + 12] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 12));
            task->handles_28[i * 28 + 13] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 13));
            task->handles_28[i * 28 + 14] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 14));
            task->handles_28[i * 28 + 15] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 15));
            task->handles_28[i * 28 + 16] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 16));
            task->handles_28[i * 28 + 17] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x15));
            task->handles_28[i * 28 + 18] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x16));
            task->handles_28[i * 28 + 19] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x17));
            task->handles_28[i * 28 + 20] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x18));
            task->handles_28[i * 28 + 21] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x19));
            task->handles_28[i * 28 + 22] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x1A));
            task->handles_28[i * 28 + 23] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x1B));
            task->handles_28[i * 28 + 24] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x1C));
            task->handles_28[i * 28 + 25] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x1D));
            task->handles_28[i * 28 + 26] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x1E));
            task->handles_28[i * 28 + 27] = sprite_copy_draw_context_head(sprite_file_find_group(party_window_sprites, 0x20));
        }
        ring_status_panel_view = 0;
        task->depth_20 = lbl_80348344;
        task->state_19 = 1;
        break;
    case 1:
        if (battle_party_left_to_act != 0) {
            break;
        }
        kind = kinds[0];
        selected = battle_selected_slot;
        ring_status_panel_view = kind;
        if (kind == 0) {
            battle_status_draw_member_row(kinds, task->handles_28, (s8)selected, 0);
            break;
        }
        for (i = 0; i < battle_status_panel_count; i++) {
            battle_status_draw_member_row(kinds, task->handles_28, i, i);
        }
        break;
    case 2:
        for (i = 0; i < battle_status_panel_count * 28; i++) {
            sprite_arena_release(task->handles_28[i]);
            task->handles_28[i] = 0;
        }
        task->state_19 = 0xFF;
        break;
    case 0xFF:
        task->flags_18 |= 0x40;
        break;
    }
}
