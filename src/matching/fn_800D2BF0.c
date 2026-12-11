typedef signed int s32;
typedef unsigned int u32;

typedef struct LightAreaReleaseFileState {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0C;
    u32 color_10;
    u32 word_14;
    u32 value_18;
    u32 value_1C;
    u32 value_20;
    u32 value_24;
    u32 word_28;
    u32 secondary_value;
    u32 primary_value;
    void *secondary_owner;
    void *primary_owner;
    u32 entry_count;
} LightAreaReleaseFileState;

extern LightAreaReleaseFileState fade_layer_current;

s32 light_area_release_file(void *owner) {
    s32 released = 0;

    if (fade_layer_current.primary_owner == owner) {
        fade_layer_current.primary_owner = 0;
        fade_layer_current.primary_value = 0;
        released = 1;
    }

    if (fade_layer_current.secondary_owner == owner) {
        fade_layer_current.secondary_owner = 0;
        fade_layer_current.secondary_value = 0;
        released = 1;
    }

    return released;
}
