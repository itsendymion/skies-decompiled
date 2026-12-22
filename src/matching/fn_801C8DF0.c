typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct EndingRect {
    u32 value;
    f32 coords[8];
} EndingRect;

typedef struct EndingPanel {
    u16 tex;
    u16 quad[4];
    u16 tex2;
    u16 quad2[2];
} EndingPanel;

typedef struct EndingSize {
    f32 width;
    f32 height;
} EndingSize;

typedef struct EndingLayer {
    f32 z;
    f32 alpha;
    s32 id;
    s32 sub;
    f32 x;
    f32 y;
} EndingLayer;

typedef struct EndingWork {
    s32 unk00;
    u32 timer;
    s32 unk08;
    s32 unk0C;
    u32 active;
    s32 frames;
    s32 moving;
    f32 speed;
    s32 table[0x24];
    EndingLayer layers[7];
} EndingWork;

typedef struct EndingObject {
    u8 pad00[0x18];
    u8 flags;
    u8 state;
    u8 pad1A[0x24 - 0x1A];
    EndingWork *work;
} EndingObject;

/* draw_context_fill_defaults render record */
typedef struct EndingRenderRecord {
    u32 flags_00;
    int identifier_04;
    u32 value_08;
    float values_0C[4];
    u32 value_1C;
    u32 value_20;
    u32 value_24;
} EndingRenderRecord;

/* render_camera_set_defaults state */
typedef struct EndingViewState {
    float values[6];
    u16 field_18;
    u16 field_1A;
    u32 field_1C;
} EndingViewState;

typedef struct EndingModelHeader {
    u8 pad00[0x20];
    void *model;
} EndingModelHeader;

typedef struct EndingResource {
    u8 pad00[4];
    EndingModelHeader *header;
} EndingResource;

typedef struct EndingTexture {
    EndingResource *resource;
    void *table;
} EndingTexture;

typedef struct EndingTask {
    u8 pad00[0x24];
    s32 phase;
} EndingTask;

extern EndingTask main_mode_states;
extern s32 reset_in_progress;
extern s32 title_after_ending;
extern void *ending_title_archive;
extern void *ending_picture_archive;
extern EndingObject *ending_credits_task;
extern void *task_layer4;
extern f32 fog_near;
extern f32 fog_far;

extern void camera_request_reset_and_rearm(void);
extern void arena_free_all_list0_clone(void);
extern void arena_free_all_list1(void);
extern void task_reset_with_layer_task(void);
extern void texture_cache_reset(s32 value);
extern void camera_reset_module(void);
extern void scene_light_set_defaults(void);
extern void view_set_near_far(f32 first, f32 second);
extern void boot_store_three_words(u32 red, u32 green, u32 blue);
extern void render_camera_set_defaults(EndingViewState *state);
extern void camera_reset_view_from_eye(void *object);
extern void simple_light2_set_direction(f32 x, f32 y, f32 z);
extern void simple_light2_set_gains(f32 x, f32 y);
extern void draw_context_fill_defaults(int mode, EndingRenderRecord *record);
extern void *archive_load_whole(const char *path);
extern s32 archive_member_size(void *archive, s32 index);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(void *archive, s32 index);
extern void words_copy_block(void *destination, void *source, s32 size);
extern EndingResource *model_load_register_textures(void *data);
extern void texture_cache_register_list(void *model);
extern u32 party_work_out_vyse_title(void);
extern EndingResource *menu_load_model_with_textures(const char *name);
extern void text_reset_display_state(void);
extern EndingObject *task_set_task(void *owner, void (*callback)(EndingObject *obj));
extern void ending_credits(EndingObject *obj);
extern void task_run_scheduler_pass(void);
extern void main_mode_enter(s32 index);
extern void arena_free_list0_clone(void *resource);
extern void texture_cache_release_list(void *model, s32 mode);

static const EndingRect ending_layer_rects[18] = {
    {0, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {0, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {1, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {1, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {2, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {2, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {3, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {3, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {4, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {4, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {5, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {5, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {6, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {6, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {7, {0.0f, 0.0f, 256.0f, 512.0f, 0.0f, 0.0f, 0.5f, 1.0f}},
    {7, {0.0f, 0.0f, 256.0f, 512.0f, 0.5f, 0.0f, 1.0f, 1.0f}},
    {8, {0.0f, 0.0f, 256.0f, 256.0f, 0.0f, 0.0f, 1.0f, 1.0f}},
    {9, {0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f}},
};

static const s32 ending_credit_entry_kinds[22] = {
    0x08, 0x13, 0x09, 0x14, 0x0A, 0x15, 0x0B, 0x16, 0x17, 0x0C, 0x0D,
    0x19, 0x0E, 0x18, 0x1A, 0x0F, 0x12, 0x11, 0x10, 0x1B, 0x1D, 0x1C,
};

static const EndingPanel ending_panel_pictures[34] = {
    {0x00, {0, 1, 3, 4}, 0, {2, 5}},
    {0x01, {0, 1, 2, 3}, 0, {2, 5}},
    {0x02, {0, 1, 2, 3}, 0, {2, 5}},
    {0x03, {0, 1, 2, 3}, 0, {2, 5}},
    {0x04, {0, 1, 2, 3}, 0, {2, 5}},
    {0x05, {0, 1, 2, 3}, 0, {2, 5}},
    {0x06, {0, 1, 2, 3}, 0, {2, 5}},
    {0x07, {0, 1, 2, 3}, 0, {2, 5}},
    {0x08, {0, 1, 2, 3}, 0, {2, 5}},
    {0x09, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0A, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0B, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0C, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0D, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0E, {0, 1, 2, 3}, 0, {2, 5}},
    {0x0F, {0, 1, 2, 3}, 0, {2, 5}},
    {0x10, {0, 1, 2, 3}, 0, {2, 5}},
    {0x11, {0, 1, 2, 3}, 0, {2, 5}},
    {0x12, {0, 1, 2, 3}, 0, {2, 5}},
    {0x13, {0, 1, 2, 3}, 0, {2, 5}},
    {0x14, {0, 1, 2, 3}, 0, {2, 5}},
    {0x15, {0, 1, 2, 3}, 0, {2, 5}},
    {0x16, {0, 1, 2, 3}, 0, {2, 5}},
    {0x17, {0, 1, 2, 3}, 0, {2, 5}},
    {0x18, {0, 1, 2, 3}, 0, {2, 5}},
    {0x19, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1A, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1B, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1C, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1D, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1E, {0, 1, 2, 3}, 0, {2, 5}},
    {0x1F, {0, 1, 2, 3}, 0, {2, 5}},
    {0x20, {0, 1, 2, 3}, 0, {2, 5}},
    {0x21, {0, 1, 3, 4}, 0x21, {2, 5}},
};

static const EndingSize ending_quad_corners[3] = {
    {256.0f, 256.0f},
    {128.0f, 128.0f},
    {64.0f, 64.0f},
};

static EndingRenderRecord ending_draw_context;
static EndingViewState lbl_80308510;
static EndingTexture ending_pictures[0x24];

static inline void *CopyArchiveEntry(void *archive, s32 index)
{
    s32 size = archive_member_size(archive, index);
    void *copy = arena_allocate_tracked(size);
    void *source = archive_member_data(archive, index);

    words_copy_block(copy, source, size);
    return copy;
}

static inline void ReleaseModel(void **model)
{
    if (*model) {
        texture_cache_release_list(*model, 1);
    }
    *model = 0;
}

static inline void ReleaseResource(EndingResource **resource)
{
    if (*resource) {
        arena_free_list0_clone(*resource);
    }
    *resource = 0;
}

/* Matching-only emission-order aid: the retail unit lays these .bss objects
 * out record, view, textures; the selector drops this helper's text. */
void *fn_801C8DF0_state(u32 which)
{
    if (which == 0) {
        return &ending_draw_context;
    }
    if (which == 1) {
        return &lbl_80308510;
    }
    return ending_pictures;
}

void ending_task_step(void)
{

    if (reset_in_progress == 1) {
        main_mode_states.phase = 3;
    }

    switch (main_mode_states.phase) {
    case 0:
        camera_request_reset_and_rearm();
        arena_free_all_list0_clone();
        arena_free_all_list1();
        task_reset_with_layer_task();
        texture_cache_reset(0x400);
        camera_reset_module();
        scene_light_set_defaults();
        fog_near = -1.0f;
        fog_far = -10000.0f;
        view_set_near_far(fog_near, fog_far);
        boot_store_three_words(0xFF000000, 0xFF000000, 0xFF000000);
        render_camera_set_defaults(&lbl_80308510);
        camera_reset_view_from_eye(&lbl_80308510);
        simple_light2_set_direction(0.0f, 0.0f, 1.0f);
        simple_light2_set_gains(1.0f, 0.5f);
        draw_context_fill_defaults(1, &ending_draw_context);
        ending_draw_context.value_08 |= 0x100;
        ending_picture_archive = archive_load_whole("/ending/sr.mll");
        ending_title_archive = archive_load_whole("/ending/srok.mll");
        {
        s32 i;
        for (i = 0; i < 0x22; i++) {
            ending_pictures[i].resource = model_load_register_textures(CopyArchiveEntry(ending_picture_archive, i));
            texture_cache_register_list(ending_pictures[i].resource->header->model);
            ending_pictures[i].table = ending_pictures[i].resource->header->model;
        }
        }
        ending_pictures[0x22].resource =
            model_load_register_textures(CopyArchiveEntry(ending_title_archive, party_work_out_vyse_title() & 0x1F));
        texture_cache_register_list(ending_pictures[0x22].resource->header->model);
        ending_pictures[0x22].table = ending_pictures[0x22].resource->header->model;
        ending_pictures[0x23].resource = menu_load_model_with_textures("/ending/staff.mld");
        texture_cache_register_list(ending_pictures[0x23].resource->header->model);
        ending_pictures[0x23].table = ending_pictures[0x23].resource->header->model;
        text_reset_display_state();
        main_mode_states.phase = 1;
        ending_credits_task = task_set_task(task_layer4, ending_credits);
        ending_credits_task->work = arena_allocate_tracked(sizeof(EndingWork));
        break;
    case 1:
        if (ending_credits_task->state == 0xFF) {
            main_mode_states.phase = 2;
        }
        task_run_scheduler_pass();
        break;
    case 2:
        main_mode_enter(3);
        main_mode_states.phase = 2;
        title_after_ending = 1;
    case 3:
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        task_run_scheduler_pass();
        {
        s32 i;
        for (i = 0; i < 0x22; i++) {
            ReleaseModel(&ending_pictures[i].table);
            ReleaseResource(&ending_pictures[i].resource);
        }
        }
        ReleaseModel(&ending_pictures[0x23].table);
        ReleaseResource(&ending_pictures[0x23].resource);
        ReleaseModel(&ending_pictures[0x22].table);
        ReleaseResource(&ending_pictures[0x22].resource);
        arena_free_list0_clone(ending_picture_archive);
        ending_picture_archive = 0;
        arena_free_list0_clone(ending_title_archive);
        ending_title_archive = 0;
        arena_free_all_list0_clone();
        break;
    }
}
