typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct TitleState2LoadBootModelsModelOwner {
    u8 pad_00[0x20];
    void* model_20;
} TitleState2LoadBootModelsModelOwner;

typedef struct TitleState2LoadBootModelsResource {
    u8 pad_00[0x04];
    TitleState2LoadBootModelsModelOwner* owner_04;
} TitleState2LoadBootModelsResource;

typedef struct TitleState2LoadBootModelsState {
    u8 pad_00[0x0C];
    s32 field_0C;
} TitleState2LoadBootModelsState;

extern char title_state2_load_boot_models_path1[];
extern char title_state2_load_boot_models_path2[];
extern TitleState2LoadBootModelsState main_mode_states;
extern s32 title_fade_mode;
extern s32 title_fade_tick;
extern TitleState2LoadBootModelsResource* warning_screen_model;
extern TitleState2LoadBootModelsResource* boot_screen_model;

extern void fade_clear_now(void);
extern void fade_restart_with_idle_dimmer(void);
extern TitleState2LoadBootModelsResource* model_load_with_textures(char* name);
extern void boot_store_three_words(u32 red, u32 green, u32 blue);
extern void texture_cache_register_list(void* model);

/* Mode-3 state 2: load the two boot-screen models ("/title/ts900026.mld",
 * "/title/warning.mld"), register their textures, reset the fade and enter
 * state 3 with the title_front_fade_screen phase/counter cleared. */
void title_state2_load_boot_models(void) {
    TitleState2LoadBootModelsResource* resource;
    TitleState2LoadBootModelsState* state;
    s32 zero;

    resource = model_load_with_textures(title_state2_load_boot_models_path1);
    boot_screen_model = resource;
    texture_cache_register_list(resource->owner_04->model_20);

    resource = model_load_with_textures(title_state2_load_boot_models_path2);
    warning_screen_model = resource;
    texture_cache_register_list(resource->owner_04->model_20);

    boot_store_three_words(0xFF000000, 0xFF000000, 0xFF000000);
    fade_restart_with_idle_dimmer();
    fade_clear_now();

    state = &main_mode_states;
    zero = 0;
    state->field_0C = 3; /* state 3: title_boot_screen_wait_timer */
    title_fade_mode = zero;
    title_fade_tick = zero;
}
