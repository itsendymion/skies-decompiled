typedef unsigned int u32;

typedef struct Fn801C8930Fallback {
    u32 value_00;
} Fn801C8930Fallback;

typedef struct Fn801C8930Object {
    int identifier_00;
    u32 value_04;
    Fn801C8930Fallback fallback_08;
} Fn801C8930Object;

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

void *model_chunk_skip_known_header(Fn801C8930Object *object) {
    if (object == 0) {
        return 0;
    }

    if (identifier_is_known(object->identifier_00) != 1) {
        return object;
    }
    return &object->fallback_08;
}
