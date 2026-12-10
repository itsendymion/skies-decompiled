typedef unsigned int u32;

typedef struct Fn801C8994Fallback {
    u32 value_00;
} Fn801C8994Fallback;

typedef struct Fn801C8994Object {
    int identifier_00;
    u32 value_04;
    Fn801C8994Fallback fallback_08;
} Fn801C8994Object;

extern u32 ninja_chunk_tags[];

static inline int identifier_is_known(int identifier) {
    if (identifier > 0) {
        u32 *entry = ninja_chunk_tags;

        while (*entry != 0 && (u32)identifier != *entry) {
            entry++;
        }
        return *entry != 0;
    }
    return 0;
}

int model_chunk_skip_ninja_header(void **handle) {
    Fn801C8994Object *object = (Fn801C8994Object *)*handle;
    int known;

    if (object == 0) {
        *handle = 0;
        return 0;
    }

    known = identifier_is_known(object->identifier_00);
    if (known == 1) {
        *handle = &object->fallback_08;
    }
    return known;
}
