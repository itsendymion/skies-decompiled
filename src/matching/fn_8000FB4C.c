typedef signed short s16;

typedef struct {
    char pad0[0x1e0];
    void *value_1e0;
    void *value_1e4;
} ValueBlock;

typedef struct {
    char pad0[0x4c];
    ValueBlock *values;
} Inner;

typedef struct {
    char pad0[0x24];
    Inner *inner;
} Outer;

/* Returns attachment slot 1 (+0x1E0) or 2 (+0x1E4) of an object through
   *out. Returns 0 when the slot is empty or the mode is unknown. */
int battle_character_attachment_task(Outer *obj, void **out, int mode) {
    s16 narrowed = (s16)mode;
    ValueBlock *values = obj->inner->values;
    void *value;

    switch (narrowed) {
    case 1:
        value = values->value_1e0;
        if (value != 0) {
            *out = value;
            return 1;
        }
        break;
    case 2:
        value = values->value_1e4;
        if (value != 0) {
            *out = value;
            return 1;
        }
        break;
    }

    return 0;
}
