typedef struct Work {
    char pad[0x50];
    int identifier;
    int mask;
} Work;

typedef struct Task {
    char pad[0x24];
    Work *work;
} Task;

typedef struct MaskEntry {
    int identifier;
    int mask;
} MaskEntry;

extern int battle_secondary_render_flags;
extern int battle_draw_mask_saved;
extern MaskEntry battle_resource_draw_masks[];

static inline int suppress_default_mask(int identifier) {
    int suppress = 0;

    switch (identifier) {
    case 0x194B8: case 0x194B9: case 0x194BC:
    case 0x19BB9: case 0x19BBA: case 0x19BBB: case 0x19BBC:
    case 0x19BCB: case 0x16EFE0: case 0x175A8F:
    case 0x75F544: case 0x75F545: case 0x75F546: case 0x75F547: case 0x75F548:
        suppress = 1;
        break;
    }
    return suppress;
}

static inline int find_mask(int identifier) {
    const MaskEntry *entry = battle_resource_draw_masks;
    int i = 0;
    int result = -1;

    do {
        if (identifier == entry->identifier) {
            result = battle_resource_draw_masks[i].mask;
            break;
        }
        ++i;
        ++entry;
    } while (entry->identifier != -1);
    return result;
}

void battle_effect_set_draw_mask(int enabled, Task *task) {
    if (enabled) {
        Work *work;

        battle_draw_mask_saved = battle_secondary_render_flags;
        work = task->work;
        if (0x195DC <= work->identifier && work->identifier <= 0x1963F) {
            battle_secondary_render_flags = 0;
        } else if (0x198FC <= work->identifier && work->identifier <= 0x1995F) {
            battle_secondary_render_flags = 0;
        } else if (suppress_default_mask(work->identifier)) {
            battle_secondary_render_flags = 0;
        } else if (5200000 <= work->identifier && work->identifier <= 5200999) {
            battle_secondary_render_flags = 0x20000000;
        } else {
            battle_secondary_render_flags = 0x85000;
        }

        if (task->work->mask == -1) {
            task->work->mask = find_mask(task->work->identifier);
        }
        if (task->work->mask != -1) {
            battle_secondary_render_flags = task->work->mask;
        }
    } else {
        battle_secondary_render_flags = battle_draw_mask_saved;
    }
}
