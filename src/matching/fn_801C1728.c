typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShopPreviewShipPartStats {
    s16 id_00;
    s16 category_02;
    s16 unknown_04;
    s16 values_06[9];
} ShopPreviewShipPartStats;

typedef struct ShopPreviewShipPartWork {
    ShopPreviewShipPartStats current_00;
    u32 current_colors_18[9];
    ShopPreviewShipPartStats next_3C;
    u32 next_colors_54[9];
    ShopPreviewShipPartStats scratch_78;
    ShopPreviewShipPartStats scratch_90;
} ShopPreviewShipPartWork;

typedef struct ShopPreviewShipPartWeapon {
    s16 id_00;
    s16 value_02;
    s16 attack_04;
    s16 hit_06;
    s8 bonus_08;
    s8 bonus_09;
} ShopPreviewShipPartWeapon;

typedef struct ShopPreviewShipPartMember {
    u8 pad_00[0xCE];
    s16 stat_CE;
    s16 stat_D0;
    u8 pad_D2[6];
    ShopPreviewShipPartWeapon weapons_D8[4];
    u8 pad_100[0xA];
    s16 accessories_10A[4];
    s16 stat_112;
    s16 stat_114;
    s16 stat_116;
} ShopPreviewShipPartMember;

typedef struct ShopPreviewShipPartMenu {
    u8 pad_000[0x270];
    ShopPreviewShipPartWork works_270[4];
} ShopPreviewShipPartMenu;

typedef struct ShopPreviewShipPartRoot {
    u8 pad_00[0x24];
    ShopPreviewShipPartMember *member_24;
    ShopPreviewShipPartMenu *menu_28;
} ShopPreviewShipPartRoot;

typedef struct ShopPreviewShipPartParty {
    u8 pad_0000[0x1580];
    s16 weapons_1580[5];
    s16 accessories_158A[4];
} ShopPreviewShipPartParty;

extern ShopPreviewShipPartRoot *shop_screen_task;
extern ShopPreviewShipPartParty game_progress;
extern char shop_preview_ship_part_message[];

extern void debug_print_compiled_out(const char *format, ...);
extern s32 item_category(s32 id);
extern s32 shop_fill_ship_part_stats(ShopPreviewShipPartStats *stats, s32 id);
extern void ship_stats_selectors_apply_shared(void);
extern void shop_copy_ship(void);

static inline s32 fn_801C1728_kind(s32 id)
{
    if ((s16)id == -1) {
        return -1;
    }
    return item_category(id);
}

static inline void fn_801C1728_common(ShopPreviewShipPartStats *stats)
{
    stats->values_06[4] = shop_screen_task->member_24->stat_112;
    stats->values_06[1] = shop_screen_task->member_24->stat_CE;
    stats->values_06[2] = shop_screen_task->member_24->stat_D0;
    stats->values_06[7] = shop_screen_task->member_24->stat_114;
    stats->values_06[8] = shop_screen_task->member_24->stat_116;
}

static inline void fn_801C1728_weapon_stats(ShopPreviewShipPartStats *stats, u8 slot)
{
    stats->values_06[0] = shop_screen_task->member_24->weapons_D8[slot].attack_04;
    stats->values_06[3] = shop_screen_task->member_24->weapons_D8[slot].hit_06;
    stats->values_06[6] = shop_screen_task->member_24->weapons_D8[slot].bonus_08;
    stats->values_06[5] = shop_screen_task->member_24->weapons_D8[slot].bonus_09;
    fn_801C1728_common(stats);
}

static inline void fn_801C1728_accessory_stats(ShopPreviewShipPartStats *stats)
{
    stats->values_06[5] = 0;
    stats->values_06[6] = 0;
    stats->values_06[3] = 0;
    stats->values_06[0] = 0;
    fn_801C1728_common(stats);
}

static inline u32 fn_801C1728_color(s16 value, s16 other)
{
    u32 color;

    if (value == other) {
        color = 0xFF201008;
    } else if (value < other) {
        color = 0xFF00A000;
    } else {
        color = 0xFFA00000;
    }
    return color;
}

static inline s16 fn_801C1728_weapon_id(u16 index)
{
    return shop_screen_task->member_24->weapons_D8[index].id_00;
}

static inline s16 fn_801C1728_accessory_id(u16 index)
{
    return shop_screen_task->member_24->accessories_10A[index];
}

void shop_preview_ship_part(s32 id, u16 slot)
{
    u16 index;
    s16 previous;
    ShopPreviewShipPartWork *work;

    if (slot >= 4) {
        debug_print_compiled_out(shop_preview_ship_part_message, slot);
    }
    index = slot;
    work = &shop_screen_task->menu_28->works_270[index];
    switch (fn_801C1728_kind(id)) {
    case 5:
        previous = fn_801C1728_weapon_id(index);
        shop_fill_ship_part_stats(&work->scratch_78, fn_801C1728_weapon_id(index));
        fn_801C1728_weapon_stats(&work->current_00, slot);
        game_progress.weapons_1580[index] = id;
        ship_stats_selectors_apply_shared();
        shop_copy_ship();
        shop_fill_ship_part_stats(&work->scratch_90, id);
        fn_801C1728_weapon_stats(&work->next_3C, slot);
        game_progress.weapons_1580[index] = previous;
        ship_stats_selectors_apply_shared();
        shop_copy_ship();
        break;
    case 6:
        previous = fn_801C1728_accessory_id(index);
        shop_fill_ship_part_stats(&work->scratch_78, fn_801C1728_accessory_id(index));
        fn_801C1728_accessory_stats(&work->current_00);
        game_progress.accessories_158A[index] = id;
        ship_stats_selectors_apply_shared();
        shop_copy_ship();
        shop_fill_ship_part_stats(&work->scratch_90, id);
        fn_801C1728_accessory_stats(&work->next_3C);
        game_progress.accessories_158A[index] = previous;
        ship_stats_selectors_apply_shared();
        shop_copy_ship();
        break;
    default:
        shop_fill_ship_part_stats(&work->scratch_78, -1);
        shop_fill_ship_part_stats(&work->scratch_90, -1);
        break;
    }
    work->current_colors_18[0] = fn_801C1728_color(work->current_00.values_06[0], work->next_3C.values_06[0]);
    work->current_colors_18[1] = fn_801C1728_color(work->current_00.values_06[1], work->next_3C.values_06[1]);
    work->current_colors_18[2] = fn_801C1728_color(work->current_00.values_06[2], work->next_3C.values_06[2]);
    work->current_colors_18[3] = fn_801C1728_color(work->current_00.values_06[3], work->next_3C.values_06[3]);
    work->current_colors_18[4] = fn_801C1728_color(work->current_00.values_06[4], work->next_3C.values_06[4]);
    work->current_colors_18[5] = fn_801C1728_color(work->next_3C.values_06[5], work->current_00.values_06[5]);
    work->current_colors_18[6] = fn_801C1728_color(work->current_00.values_06[6], work->next_3C.values_06[6]);
    work->current_colors_18[7] = fn_801C1728_color(work->current_00.values_06[7], work->next_3C.values_06[7]);
    work->current_colors_18[8] = fn_801C1728_color(work->current_00.values_06[8], work->next_3C.values_06[8]);
    work->next_colors_54[0] = fn_801C1728_color(work->next_3C.values_06[0], work->current_00.values_06[0]);
    work->next_colors_54[1] = fn_801C1728_color(work->next_3C.values_06[1], work->current_00.values_06[1]);
    work->next_colors_54[2] = fn_801C1728_color(work->next_3C.values_06[2], work->current_00.values_06[2]);
    work->next_colors_54[3] = fn_801C1728_color(work->next_3C.values_06[3], work->current_00.values_06[3]);
    work->next_colors_54[4] = fn_801C1728_color(work->next_3C.values_06[4], work->current_00.values_06[4]);
    work->next_colors_54[5] = fn_801C1728_color(work->current_00.values_06[5], work->next_3C.values_06[5]);
    work->next_colors_54[6] = fn_801C1728_color(work->next_3C.values_06[6], work->current_00.values_06[6]);
    work->next_colors_54[7] = fn_801C1728_color(work->next_3C.values_06[7], work->current_00.values_06[7]);
    work->next_colors_54[8] = fn_801C1728_color(work->next_3C.values_06[8], work->current_00.values_06[8]);
}
