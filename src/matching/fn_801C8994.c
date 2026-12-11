typedef unsigned int u32;

typedef struct ModelChunkSkipNinjaHeaderFallback {
    u32 value_00;
} ModelChunkSkipNinjaHeaderFallback;

typedef struct ModelChunkSkipNinjaHeaderObject {
    int identifier_00;
    u32 value_04;
    ModelChunkSkipNinjaHeaderFallback fallback_08;
} ModelChunkSkipNinjaHeaderObject;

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
    ModelChunkSkipNinjaHeaderObject *object = (ModelChunkSkipNinjaHeaderObject *)*handle;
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
