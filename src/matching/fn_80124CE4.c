typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef s32 Angles[3];
typedef struct Sample {
    Vec3 position;
    Angles rotation;
} Sample;
typedef union TransformObject {
    u32 alignment;
    u8 bytes[0x270];
} TransformObject;
/* Opaque ranges preserve observed member offsets, not inferred semantics. */
typedef struct Primary {
    u8 before_transform[0x40];
    u8 transform[0x94];
    Sample first;
    u8 gap[0xc];
    Sample second;
    u8 before_delta[0xa74 - 0x110];
    Vec3 delta;
} Primary;
typedef struct Params {
    s32 count;
    s32 values[15];
} Params;
typedef struct AnimationTable {
    s32 count;
    void *entries[1];
} AnimationTable;
typedef struct Resources {
    u8 unknown00[0x10];
    Params *params;
    u8 unknown14[8];
    AnimationTable *animations;
} Resources;
typedef struct Entry {
    s8 mode;
    u8 unknown01;
    s8 state;
    u8 unknown03[15];
    s16 frame;
} Entry;
typedef struct Object {
    s32 active;
    s8 kind, state, previous, countdown;
    u8 unknown08[4];
    s16 frame, input;
    s8 buttons; /* s8 as in accepted ship_selector_advance_to_wanted_row (mode_10) */
    s8 entry, locked;
    u8 unknown13[4];
    s8 selected, count;
    u8 unknown19;
    s16 changing;
    u8 unknown1c[8];
    u32 flags;
    u8 unknown28[0x44];
    u8 selection_table[0x48];
    Entry entries[6];
    u8 unknown12c[8];
    s32 mask_or_rank;
} Object;
typedef struct LeaderRoute {
    u8 unknown000[0x23c];
    Object **object;
} LeaderRoute;
typedef struct Leader {
    u8 unknown00[0x24];
    LeaderRoute *route;
} Leader;
typedef struct Context {
    u8 unknown000[0x38];
    Vec3 position;
    s32 rotation[3];
    u8 unknown050[0x98];
    void *animation;
    u8 unknown0ec[4];
    void *previous_animation;
    u8 unknown0f4[0x86];
    u16 id;
    u8 unknown17c[0x10];
    f32 frame;
    u8 unknown190[8];
    s32 transition, transition_frame;
    f32 previous_frame, blend;
    u8 unknown1a8[0x20];
    Resources *resources;
    u8 unknown1cc[0x1c];
    Leader *leader;
    u8 unknown1ec[0x84];
} Context;
typedef struct Bundle {
    Object *event;
    Primary *primary, *secondary;
    void *sound;
} Bundle;
/* Matching-only sample extent: retail reserves 0x24 bytes at each sample
 * slot although ship_lane_table_sample only writes the first 0x18 bytes. */
typedef struct LocalSample {
    Sample sample;
    u8 unused[12];
} LocalSample;
typedef struct SelectionState {
    u8 unknown00[0xc0];
    s8 selected;
} SelectionState;
extern SelectionState script_byte_variables;
extern void *party_ship_id;
extern const f32 lbl_8034A19C, lbl_8034A1A0, lbl_8034A1A4, lbl_8034A1C8;
extern const char ship_no_leader_message[];
extern void ship_map_cursor_state_step(void *, void *);
extern void ship_selector_advance_to_wanted_row(void *, void *);
extern void ship_selector_pick_row_by_range(void *, void *);
extern void ship_record_sync_position(void *, void *);
extern void ship_lane_table_sample(Sample *, s32, f32);
extern void ship_gun_display_post_sound(void *, f32, f32, f32);
extern void ship_selector_pose_models(void *, void *);
extern void render_matrix_set_identity(void *);
extern void ship_context_apply_position_rotation(void *, void *);
extern void ship_selector_spring_bank_yaw_pitch(void *, void *);
extern void ship_crew_entry_find(void *);
extern void scene_light_direction_angles(Vec3 *, Angles *);
/* Retail passes the flags word in r5; ship_record_publish_wrapped_coordinates never reads it. */
extern void ship_record_publish_wrapped_coordinates(void *, void *, u32);
extern void ship_menu_cursor_hold_step(void *, void *);
extern void ship_selector_blend_angles_to_sample(void *, void *);
extern void *route_chain_list_word(void *, s32);
extern void ship_object_copy_transform_state(void *, void *);
extern void ship_actor_sample_animation_into(void *, void *);
extern void ship_owner_bind_matrices(s32, void *, void *);
extern Leader *field_record_spawned_object(u32);
extern void debug_print_compiled_out(const char *, ...);
static inline void turn_toward(Context *context, s32 *angles, s32 *difference) {
    s16 i;
    for (i = 0; i < 3; i++) {
        difference[i] = (u32)angles[i] - (u32)context->rotation[i];
        if (difference[i] >= 32768)
            difference[i] = (u32)difference[i] - 65536u;
        if (difference[i] <= -32768)
            difference[i] = (u32)difference[i] + 65536u;
        context->rotation[i] = (u32)context->rotation[i] + (u32)difference[i];
    }
}
void ship_selector_update(Context *context, Bundle *bundle) {
    Object *object = bundle->event;
    Object *linked;
    Primary *primary, *target, *secondary;
    TransformObject transform;
    /* Matching-only Route-sized storage, using the proven ship_selector_create_work_slot mechanism.
     * The only accessed member is leader at 0x1e8. */
    Context scratch;
    Context *work;
    /* Matching-only declaration layout maps samples to retail +74/+98 and
     * +2c/+50, with delta +08, angles +14 and differences +20. */
    LocalSample b, a, d, c;
    Angles difference, angles;
    Vec3 delta;
    work = &scratch;
    ship_map_cursor_state_step(context, object);
    if (object->flags & 0x40)
        ship_selector_advance_to_wanted_row(context, object);
    else {
        ship_selector_pick_row_by_range(context, object);
        ship_record_sync_position(context, object);
        if (object->countdown != 0)
            object->countdown--;
    }
    if ((object->flags & 8) && !(((object->buttons & 0x7f) != 0) | (object->input != 0)) &&
        object->locked == 0) {
        ship_lane_table_sample(&a.sample, 1, lbl_8034A19C);
        ship_lane_table_sample(&b.sample, 1, lbl_8034A1A0);
        if (object->selected <= 1) {
            if (a.sample.position.y - b.sample.position.y >= lbl_8034A1A4)
                object->selected = 1;
            else
                object->selected = 0;
        }
        script_byte_variables.selected = object->selected;
    }
    if (object->flags & 0x4000) {
        s32 selected = (s8)script_byte_variables.selected;
        if (selected != object->selected &&
            !((selected < 0) | (selected >= object->count))) {
            object->selected = selected;
            object->state = (s8)object->selection_table[selected * 14];
            object->changing = 0;
        }
    }
    if (object->flags & 0x10) {
        void *sound = bundle->sound;
        Entry *entries = object->entries;
        Entry *entry = &entries[object->entry];
        if (object->state == entry->state && object->frame == (s8)entry->frame)
            ship_gun_display_post_sound(sound, context->position.x, context->position.y,
                        context->position.z);
    }
    {
        Primary *model = bundle->primary;
        if (object->flags & 0x10000)
            ship_selector_pose_models(context, model);
        else {
            render_matrix_set_identity(model);
            ship_context_apply_position_rotation(model, context);
        }
    }

    if (object->flags & 0x20) {
        secondary = bundle->secondary;
        if (object->flags & 0x400) {
            context->rotation[0] = 0;
            context->rotation[1] = 0;
            context->rotation[2] = 0;
        } else
            ship_selector_spring_bank_yaw_pitch(context, secondary);
        primary = bundle->primary;
        ship_lane_table_sample(&secondary->first, 1, lbl_8034A19C);
        ship_lane_table_sample(&secondary->second, 1, lbl_8034A1C8);
        primary->delta.x =
            secondary->first.position.x - secondary->second.position.x;
        primary->delta.y =
            secondary->first.position.y - secondary->second.position.y;
        primary->delta.z =
            secondary->first.position.z - secondary->second.position.z;
    }
    if (object->flags & 0x1000)
        context->rotation[1] = (u32)context->rotation[1] + 0x8000u;
    switch (object->kind) {
    case 28:
    case 36:
        ship_crew_entry_find(party_ship_id);
        ship_lane_table_sample(&c.sample, 0, lbl_8034A19C);
        ship_lane_table_sample(&d.sample, 1, lbl_8034A19C);
        delta.x = c.sample.position.x - d.sample.position.x;
        delta.y = c.sample.position.y - d.sample.position.y;
        delta.z = c.sample.position.z - d.sample.position.z;
        scene_light_direction_angles(&delta, &angles);
        turn_toward(context, angles, difference);
        break;
    }
    if (object->flags & 0x380)
        ship_record_publish_wrapped_coordinates(context, object, object->flags);

    if (!(object->flags & 0x8000)) {
        if (object->countdown != 0)
            object->countdown--;
        if (object->changing == 0 && object->state != object->previous) {
            if ((object->kind == 26) | (object->kind == 27))
                object->countdown = 1;
            else
                object->countdown = 5;
        }
    }
    if (object->flags & 1) {
        switch (object->entries[object->entry].mode) {
        case 0:
            ship_menu_cursor_hold_step(context, object);
            break;
        case 1:
            ship_selector_blend_angles_to_sample(context, object);
            break;
        }
    }
    if (object->changing == 0 && object->state != object->previous) {
        s8 state;
        Resources *resources;
        object->changing = 1;
        if (object->state == -1)
            object->state = 0;
        object->previous = object->state;
        state = object->state;
        resources = context->resources;
        if (object->countdown != 0) {
            void *animation = route_chain_list_word(context, state);
            context->transition = 0;
            context->previous_animation = context->animation;
            context->animation = animation;
            context->transition_frame = 0;
            context->previous_frame = context->frame;
            context->frame = lbl_8034A19C;
            context->blend = lbl_8034A19C;
        } else {
            AnimationTable *table;
            context->frame = lbl_8034A19C;
            table = resources->animations;
            context->animation = (table->count > state) ? table->entries[state] : 0;
        }
        ship_object_copy_transform_state(context, object);
    }
    if (!(object->flags & 0x2000)) {
        target = bundle->primary;
        if (object->flags & 0x10000)
            ship_selector_pose_models(context, target);
        else {
            render_matrix_set_identity(target->transform);

            ship_context_apply_position_rotation(target->transform, context);
            if (context->animation != 0) {
                ship_actor_sample_animation_into(context, &transform);
                ship_context_apply_position_rotation(target->transform, &transform);
            }
            ship_owner_bind_matrices(1, target, target->transform);
        }
        if ((object->flags & 0x1800) && (s32)(u8)object->selected == 2)
            object->mask_or_rank = 0;
    } else {
        Params *table = context->resources->params;
        s32 identifier;
        if (table->count > 14)
            identifier = table->values[14];
        else
            identifier = 0;
        work->leader = field_record_spawned_object(identifier);
        if (work->leader == 0)
            debug_print_compiled_out(ship_no_leader_message, context->id);
        linked = *work->leader->route->object;
        if (object->state != object->previous)
            object->changing = 0;
        {
            s8 selected = linked->selected;
            if (selected < object->count && object->selected != selected)
                object->selected = selected;
        }
        {
            s32 index = object->mask_or_rank;
            s32 mask = linked->mask_or_rank;
            u32 bit = 1;
            if (mask != 0) {
                bit <<= index;
                if (bit & mask)
                    object->active = 0;
            }
        }
    }
}
