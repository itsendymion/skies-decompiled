typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
  float x, y, z;
} Vec;
typedef struct Task Task;
typedef struct {
  u32 unknown00, frames;
} Animation;
typedef struct {
  u8 unknown00[8];
  void *model;
  char name[1];
} Resource;
typedef struct {
  void *handle;
  u8 unknown04[4];
  void *texture;
  Animation *animation;
  Resource *resource;
  u16 unknown14;
  s16 selector;
  u8 unknown18[4];
  Vec position;
  int rotation[3];
  u8 unknown34[0x10];
  u8 opacity;
  u8 unknown45[7];
} Model;
typedef struct Actor {
  s8 index;
  u8 unknown01[0x153];
  void *model;
  u8 unknown158[12];
  float opacity;
  u8 unknown168[0x78];
  Task *first, *second, *third;
  u32 flags;
  s8 variant, color;
} Actor;
typedef struct {
  Model model;
  Actor *actor;
} OwnerPayload;
typedef struct {
  u8 unknown00[0x24];
  OwnerPayload *payload;
} OwnerTask;
typedef struct {
  s16 frame;
  u8 unknown02[2];
  u32 flags;
  OwnerTask *owner;
  void *controller;
  float opacity;
  s16 counter;
  u8 unknown16[0x12];
  u32 options;
  s16 transform;
  u8 unknown2E[2];
  Vec position, rotation;
  s16 variant;
  s8 color;
  u8 unknown4B;
  float animation;
} State;
typedef struct {
  Model model;
  State *state;
} Payload;
struct Task {
  u8 unknown00[0x18];
  u8 flags, phase;
  u8 unknown1A[10];
  Payload *payload;
};
typedef struct {
  u8 unknown00[0xB6];
  s16 variant;
  u8 unknownB8[0x48];
  s8 color;
} ActorInfo;
typedef struct {
  u8 unknown00[0x5C];
  s16 color;
} SelectedPayload;
typedef struct {
  u8 unknown00[0x24];
  SelectedPayload *payload;
} Selected;
typedef struct {
  u32 words[10];
} Context;
extern ActorInfo *battle_members[];
extern Selected *battle_debug_root;
extern int battle_attachment_saved_mode;
extern u32 attachment_model_loading;
extern char ninja_tree_primary_colors[];
extern const float lbl_8034816C, lbl_80348170, lbl_80348174, lbl_80348178;
extern void battle_model_apply_palette_colour(void *, s8), battle_motion_matrix_push(void *, void *, u16, int),
    battle_motion_matrix_remove_by_node(void *, void *, u16);
extern void *arena_allocate_tracked(int);
extern void battle_vector_copy(Vec *, Vec *),
    battle_model_record_read_chunk_value(void *, Animation **, int, s16), draw_context_init_default(Context *);
extern u32 battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(u32), battle_effect_render_context_init(Context *, float, u32, u8 *);
extern int draw_context_push(Context *);
extern void render_texture_select_list(void *),
    battle_model_reference_draw_with_motion(Model *, int, void *, Animation *, float), draw_context_pop(int);
extern s8 battle_active_byte_value_normalised(s8), battle_name_classify_six_pairs(char *);
extern void battle_resource_node_drop_reference(Resource *, int), fn_8025CB24(char *, char *, ...),
    battle_parse_save_command_name(char *, void **), battle_model_reference_load_by_id(void *, Model *),
    arena_free_list0_clone(void *);
static inline int enabled(State *state, Actor *actor) {
  if (state->flags & 0x80000000u) {
    if (actor->flags & 0x80000000u)
      return 0;
    return 1;
  }
  if (state->flags & 0x40000000u) {
    if (actor->flags & 0x40000000u)
      return 0;
    return 1;
  }
  return 1;
}
static inline s8 color(s8 index) {
  if (battle_debug_root)
    return (s8)battle_debug_root->payload->color;
  return battle_members[index]->color;
}
void battle_attachment_model_task(Task *task) {
  char *formats = ninja_tree_primary_colors;
  Actor *actor;
  Payload *payload;
  State *state;
  OwnerPayload *owner_payload;
  payload = task->payload;
  state = payload->state;
  owner_payload = state->owner->payload;
  actor = owner_payload->actor;
  switch (task->phase) {
  case 0: {
    Actor *owner;
    state->variant = actor->variant;
    state->color = actor->color;
    battle_model_apply_palette_colour(payload->model.handle, state->color);
    state->controller = arena_allocate_tracked(0x40);
    owner = state->owner->payload->actor;
    battle_motion_matrix_push(state->controller, owner->model, (u16)state->transform, 0);
    battle_vector_copy(&state->position, &payload->model.position);
    payload->model.rotation[0] = (int)(lbl_8034816C * state->rotation.x);
    payload->model.rotation[1] = (int)(lbl_8034816C * state->rotation.y);
    payload->model.rotation[2] = (int)(lbl_8034816C * state->rotation.z);
    state->counter = 5;
    if (!owner->first) {
      owner->first = task;
      state->flags |= 0x80000000u;
    } else if (!owner->second) {
      owner->second = task;
      state->flags |= 0x40000000u;
    } else if (!owner->third) {
      owner->third = task;
      state->flags |= 0x20000000u;
    }
    battle_model_record_read_chunk_value(payload->model.resource->model, &payload->model.animation, 0,
                payload->model.selector);
    task->phase = 2;
    break;
  }
  case 2: {
    s8 variant, selected_color;
    if (!(state->flags & 0x08000000u))
      state->opacity = actor->opacity;
    if (enabled(state, state->owner->payload->actor) &&
        state->opacity > lbl_80348170) {
      Context context;
      u8 opacity;
      draw_context_init_default(&context);
      battle_attachment_saved_mode = 0;
      if (battle_members[actor->index]->variant == 29) {
        battle_attachment_saved_mode = battle_render_get_secondary_mode();
        battle_render_set_secondary_mode(0x40000000u);
      }
      opacity = payload->model.opacity;
      battle_effect_render_context_init(&context, state->opacity, state->options,
                  &payload->model.opacity);
      if (draw_context_push(&context)) {
        render_texture_select_list(payload->model.texture);
        battle_model_reference_draw_with_motion(&payload->model, -1, state->controller,
                    payload->model.animation, state->animation);
        draw_context_pop(0);
      }
      payload->model.opacity = opacity;
      if (battle_attachment_saved_mode)
        battle_render_set_secondary_mode(battle_attachment_saved_mode);
    } else
      task->phase = 3;
    if (state->options & 0x00400000u)
      task->phase = 5;
    if (payload->model.animation) {
      state->animation += lbl_80348174;
      if (state->animation >=
          (float)payload->model.animation->frames - lbl_80348174)
        state->animation = lbl_80348178;
    }
    variant = battle_active_byte_value_normalised(actor->index);
    if ((variant == 16 || variant == 17) && variant != actor->variant)
      task->phase = 4;
    else if ((actor->variant == 16 || actor->variant == 17) &&
             variant != actor->variant)
      task->phase = 4;
    else if ((state->flags & 0x80000000u) && variant != actor->variant)
      task->phase = 4;
    selected_color = color(actor->index);
    if (selected_color != state->color) {
      state->color = selected_color;
      battle_model_apply_palette_colour(payload->model.handle, state->color);
      actor->color = selected_color;
    }
    break;
  }
  case 4: {
    s8 owner_id = battle_name_classify_six_pairs(owner_payload->model.resource->name);
    s8 variant = battle_active_byte_value_normalised(actor->index);
    if (variant != state->variant) {
      char name[32];
      void *resource;
      Model replacement;
      battle_resource_node_drop_reference(payload->model.resource, 1);
      if (state->flags & 0x80000000u)
        fn_8025CB24(name, formats + 0xAC, owner_id, variant);
      else if (variant == 16 || variant == 17)
        fn_8025CB24(name, formats + 0xBC, owner_id, variant);
      else
        fn_8025CB24(name, formats + 0xCC, owner_id);
      battle_parse_save_command_name(name, &resource);
      attachment_model_loading = 1;
      battle_model_reference_load_by_id(resource, &replacement);
      attachment_model_loading = 0;
      payload->model = replacement;
      battle_vector_copy(&state->position, &payload->model.position);
      payload->model.rotation[0] = (int)(lbl_8034816C * state->rotation.x);
      payload->model.rotation[1] = (int)(lbl_8034816C * state->rotation.y);
      payload->model.rotation[2] = (int)(lbl_8034816C * state->rotation.z);
      battle_model_record_read_chunk_value(payload->model.resource->model, &payload->model.animation, 0,
                  payload->model.selector);
      state->variant = variant;
      actor->variant = variant;
      state->color = color(actor->index);
      battle_model_apply_palette_colour(payload->model.handle, state->color);
    }
    task->phase = 2;
    break;
  }
  case 3:
    if (enabled(state, actor))
      task->phase = 2;
    break;
  case 5:
    if (state->controller)
      battle_motion_matrix_remove_by_node(state->controller, actor->model, (u16)state->transform);
    arena_free_list0_clone(state);
    task->flags |= 0x40;
    break;
  }
  state->frame++;
}
