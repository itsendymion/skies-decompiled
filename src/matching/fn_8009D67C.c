typedef struct EffectChunkSelectTable {
    int count;
    void *items[];
} EffectChunkSelectTable;

typedef struct EffectChunkSelectOwner {
    char pad0[0xEC];
    void *selected;
    char padF0[0xD8];
    struct {
        char pad0[0x1C];
        EffectChunkSelectTable *table;
    } *context;
} EffectChunkSelectOwner;

/* Publishes entry `index` of the owner's context table (+0x1C8 -> +0x1C,
 * {count, items[]}) at owner +0xEC, or null when out of range or empty. */
void effect_chunk_select(EffectChunkSelectOwner *owner, int index) {
    EffectChunkSelectTable *table = owner->context->table;
    void *selected;

    if (table->count > index) {
        selected = table->items[index];
    } else {
        selected = 0;
    }

    if (selected != 0) {
        owner->selected = selected;
        return;
    }

    owner->selected = 0;
}
