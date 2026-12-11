typedef unsigned int u32;

typedef struct ModelChunkSkipKnownHeaderFallback {
    u32 value_00;
} ModelChunkSkipKnownHeaderFallback;

typedef struct ModelChunkSkipKnownHeaderObject {
    int identifier_00;
    u32 value_04;
    ModelChunkSkipKnownHeaderFallback fallback_08;
} ModelChunkSkipKnownHeaderObject;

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

void *model_chunk_skip_known_header(ModelChunkSkipKnownHeaderObject *object) {
    if (object == 0) {
        return 0;
    }

    if (identifier_is_known(object->identifier_00) != 1) {
        return object;
    }
    return &object->fallback_08;
}
