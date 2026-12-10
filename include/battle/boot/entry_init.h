#ifndef BATTLE_BOOT_ENTRY_INIT_H
#define BATTLE_BOOT_ENTRY_INIT_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern char growth_file_name[];
extern u8 growth_file[];
extern void* growth_tables;
extern u8 game_progress[];
extern u8 party_derived_stats[];
extern u8 magic_records[];
extern u8 item_records[];
extern u8 ship_item_records[];

extern void* file_load_whole(const char* path);
extern void words_copy_block(void* dst, const void* src, s32 size);
extern void arena_free_list0_clone(void* resource);
extern void party_member_reset_from_growth(s32 index);
extern void party_store_reset(void* ptr);
extern void ship_stats_entry_state_reset(void);
extern void party_refresh_summary(void);
extern void ship_stats_selectors_apply_shared(void);
extern void party_member_apply_item_restore(s32 arg0, s32 arg1, s32 arg2);
extern s32 party_member_record(s32 arg0, s32 arg1, u8 arg2);
extern s32 inventory_owned_count(s32 arg0);
extern s32 inventory_query_compare_priority(void* lhs, void* rhs);
extern void* party_member_exp_to_next_level(s32 slot);
extern void cupil_change_form(s32 arg0);
extern s32 script_cmd_16_stub(void);
extern void inventory_add_to_list(s32 arg0, s32 arg1);
extern void inventory_take_category0(s16 arg0);
extern void inventory_add_category0(s32 arg0);
extern s32 game_rand(void);
extern void inventory_take_item(s16 value);

s32 growth_tables_load(void);
s32 party_use_from_menu(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 ship_item_apply_effect(s32 value, s32 kind);
s32 moonberry_owned_count(void);
s32 resource_group_ids_all_status_one(s32 arg0);

#endif
