typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8022A548ModelOwner {
    u8 pad_00[0x20];
    void* model_20;
} Fn8022A548ModelOwner;

typedef struct Fn8022A548Resource {
    u8 pad_00[0x04];
    Fn8022A548ModelOwner* owner_04;
} Fn8022A548Resource;

typedef struct Fn8022A548State {
    u8 pad_00[0x0C];
    s32 field_0C;
} Fn8022A548State;

extern char lbl_802D973C[];
extern char lbl_802D9750[];
extern Fn8022A548State main_mode_states;
extern s32 lbl_80347820;
extern s32 lbl_80347824;
extern Fn8022A548Resource* lbl_80347850;
extern Fn8022A548Resource* lbl_80347854;

extern void fade_clear_now(void);
extern void fade_restart_with_idle_dimmer(void);
extern Fn8022A548Resource* model_load_with_textures(char* name);
extern void boot_store_three_words(u32 red, u32 green, u32 blue);
extern void texture_cache_register_list(void* model);

/* Mode-3 state 2: load the two boot-screen models ("/title/ts900026.mld",
 * "/title/warning.mld"), register their textures, reset the fade and enter
 * state 3 with the title_front_fade_screen phase/counter cleared. */
void title_state2_load_boot_models(void) {
    Fn8022A548Resource* resource;
    Fn8022A548State* state;
    s32 zero;

    resource = model_load_with_textures(lbl_802D973C);
    lbl_80347854 = resource;
    texture_cache_register_list(resource->owner_04->model_20);

    resource = model_load_with_textures(lbl_802D9750);
    lbl_80347850 = resource;
    texture_cache_register_list(resource->owner_04->model_20);

    boot_store_three_words(0xFF000000, 0xFF000000, 0xFF000000);
    fade_restart_with_idle_dimmer();
    fade_clear_now();

    state = &main_mode_states;
    zero = 0;
    state->field_0C = 3; /* state 3: title_boot_screen_wait_timer */
    lbl_80347820 = zero;
    lbl_80347824 = zero;
}
