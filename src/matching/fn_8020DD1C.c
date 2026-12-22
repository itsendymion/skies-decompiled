typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* 0x44-byte discovery banner state allocated by the first run. */
typedef struct DiscoveryObject {
    Vec3 position;          /* 0x00 */
    Vec3 rotation;          /* 0x0C */
    f32 camera[6];          /* 0x18: x, y, z, three angles in degrees */
    f32 banner_x;           /* 0x30 */
    f32 banner_alpha;       /* 0x34 */
    s16 entry_count;        /* 0x38 */
    s16 selected_entry;     /* 0x3A */
    u32 *entries;           /* 0x3C */
    void *wait_handle;      /* 0x40 */
} DiscoveryObject;

typedef struct ScriptTask {
    s32 active;             /* 0x00 */
    u32 field_04;           /* 0x04 */
    s32 is_new;             /* 0x08 */
    void *object_0C;        /* 0x0C */
    s16 field_10;           /* 0x10 */
    s16 field_12;           /* 0x12 */
    u32 field_14;           /* 0x14 */
    u32 field_18;           /* 0x18 */
    u8 *cursor;             /* 0x1C */
    u32 discovery;          /* 0x20 */
    u32 started;            /* 0x24 */
    s32 phase;              /* 0x28 */
    s32 timer;              /* 0x2C */
    DiscoveryObject *object; /* 0x30 */
} ScriptTask;

typedef struct ActorEntryList {
    u8 pad_00[0x10];
    u32 *entries;           /* 0x10: count, then identifiers */
} ActorEntryList;

typedef struct DiscoveryActor {
    u8 pad_000[0x1C8];
    ActorEntryList *list;   /* 0x1C8 */
    u8 pad_1CC[0x30];
    s16 selected_entry;     /* 0x1FC */
} DiscoveryActor;

typedef struct UnlockChoice {
    s32 result;
    u32 flag;
} UnlockChoice;

typedef struct RewardEntry {
    u32 item;
    u32 count;
} RewardEntry;

typedef struct DiscoveryInfo {
    char *name;             /* 0x00 */
    char *title;            /* 0x04 */
    u8 pad_08[4];
    u16 rank;               /* 0x0C */
    u8 pad_0E[0x1A];
} DiscoveryInfo;

typedef struct ActorSlot {
    s32 active;
    u32 identifier;
} ActorSlot;

typedef struct ScriptGlobals {
    u8 pad_0000[0x0A];
    s16 mode;               /* 0x000A */
    u8 pad_000C[0x0C];
    ActorSlot slots[0x100]; /* 0x0018 */
    u8 pad_0818[0xD64];
    void *wait_handle;      /* 0x157C */
} ScriptGlobals;

typedef struct Controller {
    u8 pad_00[8];
    u32 pressed;            /* 0x08 */
} Controller;

typedef struct FieldState {
    s32 field_00;
    s32 map;                /* 0x04 */
    u8 pad_08[0x0C];
} FieldState;

typedef struct CameraTarget {
    u8 pad_00[0x38];
    f32 x;                  /* 0x38 */
    f32 y;                  /* 0x3C */
    f32 z;                  /* 0x40 */
    s32 angle_x;            /* 0x44 */
    s32 angle_y;            /* 0x48 */
    s32 angle_z;            /* 0x4C */
} CameraTarget;

typedef struct ActorModel {
    u8 pad_000[0x1BC];
    void *motion;           /* 0x1BC */
} ActorModel;

#define FLAG_WORD(flag) (event_flag_bits[(u32)(flag) >> 5])
#define FLAG_MASK(flag) (1U << ((u32)(flag) & 0x1F))
#define SET_FLAG(flag) (FLAG_WORD(flag) |= FLAG_MASK(flag))
#define CLEAR_FLAG(flag) (FLAG_WORD(flag) &= ~FLAG_MASK(flag))

#define FLAG_DISCOVERY_ACTIVE 0x44F
#define FLAG_UNLOCK_SCAN_OFF 0x416
#define FLAG_DISCOVERED 0xB54
#define FLAG_DISCOVERY_RANKED 0xBAE
#define DISCOVERY_COUNT 88
#define ACTOR_DISCOVERY_BASE 0x1194

extern u32 event_flag_bits[];
extern u16 discovery_event_object_ids[];
/* scpteve.c .rodata pool (retail script_messages_constants + 0x000..0xFB4): discovery
 * descriptions, the unlock and reward tables, the embedded discovery script
 * and message strings.  The code addresses these objects as offsets from one
 * pool base, so they are defined here in retail order (the function's own
 * message SCPTEVE_TEXT_FE8 follows them); their contents are
 * extracted game data, generated from the local retail image by
 * config/GEAE8P/generated_data.json. */
#include "generated/scpteve_rodata.h"
static const char pool_text_000[] = SCPTEVE_TEXT_000;
static const char pool_text_0EC[] = SCPTEVE_TEXT_0EC;
static const char pool_text_1F4[] = SCPTEVE_TEXT_1F4;
static const UnlockChoice unlock_choices[21] = SCPTEVE_UNLOCK_CHOICES;
static const RewardEntry pool_rewards_3A0[119] = SCPTEVE_REWARDS;
static const char pool_text_758[] = SCPTEVE_TEXT_758;
static const char pool_text_7CC[] = SCPTEVE_TEXT_7CC;
static const char pool_text_838[] = SCPTEVE_TEXT_838;
static const char pool_text_880[] = SCPTEVE_TEXT_880;
static const char pool_text_8CC[] = SCPTEVE_TEXT_8CC;
static const char pool_text_948[] = SCPTEVE_TEXT_948;
static const char pool_text_994[] = SCPTEVE_TEXT_994;
static const char pool_text_9E8[] = SCPTEVE_TEXT_9E8;
static const char pool_text_A60[] = SCPTEVE_TEXT_A60;
static const char pool_text_ADC[] = SCPTEVE_TEXT_ADC;
static const char pool_text_B38[] = SCPTEVE_TEXT_B38;
static const char pool_text_BD0[] = SCPTEVE_TEXT_BD0;
/* Embedded script programs (script_cmd_grant_pickup sets its cursor to pool + 0xC04). */
static const u32 pool_script_C04[31] = SCPTEVE_SCRIPT_C04;
static const u32 pool_script_C80[15] = SCPTEVE_SCRIPT_C80;
static const char pool_text_CBC[] = SCPTEVE_TEXT_CBC;
static const char pool_text_CD8[] = SCPTEVE_TEXT_CD8;
static const char pool_text_CF4[] = SCPTEVE_TEXT_CF4;
static const char pool_text_D1C[] = SCPTEVE_TEXT_D1C;
static const char pool_text_D40[] = SCPTEVE_TEXT_D40;
static const char pool_text_D78[] = SCPTEVE_TEXT_D78;
static const char pool_text_DA8[] = SCPTEVE_TEXT_DA8;
static const char pool_text_DC8[] = SCPTEVE_TEXT_DC8;
static const char pool_text_DE4[] = SCPTEVE_TEXT_DE4;
static const char pool_text_E20[] = SCPTEVE_TEXT_E20;
static const char pool_text_E5C[] = SCPTEVE_TEXT_E5C;
static const char pool_text_E70[] = SCPTEVE_TEXT_E70;
static const char pool_text_E90[] = SCPTEVE_TEXT_E90;
static const char pool_text_EAC[] = SCPTEVE_TEXT_EAC;
static const char pool_text_ECC[] = SCPTEVE_TEXT_ECC;
static const char pool_text_EE8[] = SCPTEVE_TEXT_EE8;
static const char pool_text_F08[] = SCPTEVE_TEXT_F08;
static const char pool_text_F24[] = SCPTEVE_TEXT_F24;
static const char pool_text_F48[] = SCPTEVE_TEXT_F48;
static const char pool_text_F68[] = SCPTEVE_TEXT_F68;
static const char pool_text_F90[] = SCPTEVE_TEXT_F90;
static const char pool_text_FA8[] = SCPTEVE_TEXT_FA8;
extern DiscoveryInfo discovery_entries[];
extern u8 script_byte_variables[];
extern ScriptGlobals field_script_state;
extern char script_award_message_text[];
extern u32 active_pad_index;
extern Controller *pad_record_table[];
extern u32 button_action_masks[];
extern FieldState party_route;
extern void *player_actor;

extern void *field_index_spawned_object(u32 key);
extern s32 script_request_queue(u32 identifier);
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_take_live_pose(void);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void script_pose_set_position_rotation(const Vec3 *position, const Vec3 *rotation);
extern DiscoveryActor *actor_find_by_id(u16 identifier);
extern void debug_print_compiled_out(char *format, ...);
extern void script_request_queue_tag1(u32 identifier);
extern s32 script_object_queue_tag0f(u32 value, void *owner);
extern void sound_effect_start_keep(s32 first, s32 second, s32 third, s32 fourth);
extern void fn_8025CB24(char *destination, const char *format, ...);
extern void *named_file_request(char *path);
extern void discovery_resources_start_load(void *object);
extern s32 named_file_take_if_loaded(char *path);
extern void field_data_unload_base_name(char *path);
extern void discovery_archive_release(void);
extern void *actor_script_target(void *root);
extern void actor_morph_step(void *object, s32 mode);
extern s16 script_slot_find_by_id(u32 identifier);
extern s32 script_task_uses_callback(u32 callback_index);
extern void discovery_banner_draw(f32 y, f32 timer, s32 index);
extern s32 sound_handle_is_playing(void *handle);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_opt1000_byte(s32 value);
extern void camera_request_set_flag0(s32 value);
extern s32 player_collision_list_touches(void *motion);
extern s32 script_task_queue_tag0d(u32 identifier);
extern void arena_free_list0(void *block);
extern void sound_handle_fade_volume(u32 object, s8 value, s16 mode);
extern void discovery_card_start_particles(u32 identifier);
extern s32 script_message_show_text(const char *source);

static inline u8 bit_is_set(u32 bit)
{
    return (event_flag_bits[bit >> 5] & (1U << (bit & 0x1F))) != 0;
}

/* Same-TU script_unlock_choice_highest, inlined: highest unlock choice whose flag is set. */
static inline s32 find_unlock_choice(void)
{
    s32 index;
    s32 is_set;
    u32 bit;

    for (index = 19; index >= 0; index--) {
        bit = unlock_choices[index].flag;
        is_set = bit_is_set(bit);
        if (is_set == 1 && index >= 0) {
            return unlock_choices[index].result;
        }
    }
    return 0;
}

static inline void acquire_resources(void)
{
    u32 index;

    for (index = 0; index < 9; index++) {
        if (field_index_spawned_object(discovery_event_object_ids[index]) != 0) {
            script_request_queue(discovery_event_object_ids[index]);
        }
    }
}

static inline void release_resources(void)
{
    u32 index;

    for (index = 0; index < 9; index++) {
        if (field_index_spawned_object(discovery_event_object_ids[index]) != 0) {
            script_request_queue_tag1(discovery_event_object_ids[index]);
        }
    }
}

static inline s32 input_pressed(void)
{
    return (button_action_masks[0] & pad_record_table[active_pad_index]->pressed) != 0;
}

s32 script_cmd_hakken(u16 flags, ScriptTask *task)
{
    DiscoveryObject *object;
    u32 discovery;

    if (flags & 1) {
        u8 *cursor;
        u32 mask;
        u32 found;
        u32 *word;
        u32 index;
        DiscoveryActor *actor;

        cursor = task->cursor;
        cursor += 4;
        SET_FLAG(FLAG_DISCOVERY_ACTIVE);

        acquire_resources();

        if (3.4028235e+38f == *(f32 *)cursor) {
            cursor += 4;
            discovery = 0x7FFFFFFF;
        } else {
            discovery = (s32)script_eval_expression(&cursor);
        }

        script_camera_take_live_pose();
        object = arena_allocate_counted_list0(1, sizeof(DiscoveryObject));
        task->object = object;
        object->position.x = script_eval_expression(&cursor);
        object->position.y = script_eval_expression(&cursor);
        object->position.z = script_eval_expression(&cursor);
        object->rotation.x = script_eval_expression(&cursor);
        object->rotation.y = script_eval_expression(&cursor);
        object->rotation.z = script_eval_expression(&cursor);
        object->camera[0] = script_eval_expression(&cursor);
        object->camera[1] = script_eval_expression(&cursor);
        object->camera[2] = script_eval_expression(&cursor);
        object->camera[3] = script_eval_expression(&cursor);
        object->camera[4] = script_eval_expression(&cursor);
        object->camera[5] = script_eval_expression(&cursor);
        script_pose_set_position_rotation(&object->position, &object->rotation);

        task->cursor = cursor;
        task->field_04 = 0;
        object->banner_x = 640.0f;
        object->banner_alpha = 0.0f;
        task->discovery = discovery;

        if (discovery >= ACTOR_DISCOVERY_BASE) {
            actor = actor_find_by_id(discovery);
            if (actor == 0) {
                debug_print_compiled_out("scptGetHakken(%d) actptr == NULL ", discovery);
            }
        }

        if (discovery < ACTOR_DISCOVERY_BASE) {
            index = discovery;
        } else {
            s16 selected_entry;

            if (actor == 0) {
                return 0;
            }
            selected_entry = actor->selected_entry;
            if (selected_entry == 0) {
                object->selected_entry = 13;
            } else {
                object->selected_entry = selected_entry;
            }
            object->entry_count = actor->list->entries[0];
            object->entries = actor->list->entries + 1;
            index = object->entries[object->selected_entry];
        }

        task->phase = 0;
        word = &FLAG_WORD(index + FLAG_DISCOVERED);
        mask = FLAG_MASK(index + FLAG_DISCOVERED);
        found = *word;
        found = !!(mask & found);
        if (found != 0) {
            task->started = 1;
            task->is_new = 0;
            object->wait_handle = 0;
        } else {
            task->started = 0;
            if (!bit_is_set(FLAG_UNLOCK_SCAN_OFF)) {
                s32 choice;

                choice = find_unlock_choice();
                if (choice > discovery_entries[index].rank) {
                    SET_FLAG(index + FLAG_DISCOVERY_RANKED);
                }
            }

            task->is_new = 1;
            *word |= mask;
            script_byte_variables[0x33] = 0;
            {
                s32 i;
                u8 is_set;

                for (i = 0; i < DISCOVERY_COUNT; i++) {
                    is_set = bit_is_set(i + FLAG_DISCOVERED);
                    if (is_set) {
                        script_byte_variables[0x33]++;
                    }
                }
            }

            {
                u32 identifier;

                identifier = task->discovery;
                if (identifier < ACTOR_DISCOVERY_BASE) {
                    identifier += ACTOR_DISCOVERY_BASE;
                }
                if (actor_find_by_id(identifier) != 0) {
                    script_request_queue_tag1(identifier);
                }
            }

            if (task->discovery >= ACTOR_DISCOVERY_BASE) {
                s32 entry;

                script_object_queue_tag0f(task->discovery, 0);
                for (entry = object->selected_entry + 2;
                     entry < object->entry_count; entry++) {
                    script_request_queue_tag1(object->entries[entry]);
                }
                if (task->discovery != object->entries[object->selected_entry + 1]) {
                    script_object_queue_tag0f(object->entries[object->selected_entry + 1], 0);
                }
                for (entry = object->selected_entry + 2;
                     entry < object->entry_count; entry++) {
                    script_object_queue_tag0f(object->entries[entry], 0);
                }
            }

            sound_effect_start_keep(1, 1, 0x21, 1);
            object->wait_handle = field_script_state.wait_handle;
        }
        script_object_queue_tag0f(0xFFFF, 0);
    }

    if (flags & 2) {
        char path[0x20];

        discovery = task->discovery;
        object = task->object;
        if (discovery >= ACTOR_DISCOVERY_BASE) {
            discovery -= ACTOR_DISCOVERY_BASE;
        }

        if (task->started != 0) {
            switch (task->phase) {
            case 0:
                fn_8025CB24(path, "hakken%02d.mld", discovery);
                discovery_resources_start_load(named_file_request(path));
                task->phase++;
                task->timer = 0;
                /* fall through */
            case 1:
                if (task->is_new == 0) {
                    task->phase++;
                    break;
                }
                if (field_script_state.mode > 2) {
                    break;
                }
                if (script_task_uses_callback(0x18) == 1) {
                    break;
                }
                if (task->discovery >= ACTOR_DISCOVERY_BASE) {
                    s32 slot;

                    if (script_task_uses_callback(0xAF) == 1) {
                        break;
                    }

                    actor_morph_step(actor_script_target(actor_find_by_id(task->discovery)), 0);
                    slot = script_slot_find_by_id(task->discovery);
                    field_script_state.slots[slot].active = 0;

                    if (task->is_new != 0) {
                        if (task->discovery !=
                            object->entries[object->selected_entry + 1]) {
                            actor_morph_step(actor_script_target(actor_find_by_id(
                                object->entries[object->selected_entry + 1])), 0);
                            slot = script_slot_find_by_id(
                                object->entries[object->selected_entry + 1]);
                            field_script_state.slots[slot].active = 0;
                        }

                        {
                            s32 entry;

                            for (entry = 15; entry < object->entry_count; entry++) {
                                actor_morph_step(actor_script_target(actor_find_by_id(
                                    object->entries[entry])), 0);
                                slot = script_slot_find_by_id(object->entries[entry]);
                                field_script_state.slots[slot].active = 0;
                            }
                        }
                    }
                }
                task->phase++;
                break;

            case 2:
                fn_8025CB24(path, "hakken%02d.mld", discovery);
                if (named_file_take_if_loaded(path) == 1) {
                    task->phase = 4;
                }
                break;

            case 3:
                if (task->is_new == 0 || input_pressed()) {
                    task->phase++;
                }
                break;

            case 4:
                script_pose_set_position_rotation(&object->position, &object->rotation);
                task->phase++;
                task->timer = 0;
                /* fall through */

            case 5: {
                f32 x_step;
                f32 alpha_step;

                x_step = 0.2f * (16.0f - object->banner_x);
                alpha_step = 0.05f * (1.0f - object->banner_alpha);
                if (alpha_step < 0.005f && x_step < 0.001f) {
                    task->phase++;
                }
                discovery_banner_draw(object->banner_x, object->banner_alpha, discovery);
                object->banner_x += x_step;
                object->banner_alpha += alpha_step;
                break;
            }

            case 6:
                discovery_banner_draw(object->banner_x, 1.0f, discovery);
                if (input_pressed()) {
                    task->phase++;
                }
                break;

            case 7:
                discovery_banner_draw(object->banner_x, 1.0f, discovery);
                if (object->wait_handle == 0) {
                    task->phase++;
                    break;
                }
                if (sound_handle_is_playing(object->wait_handle) == 0) {
                    task->phase++;
                }
                break;

            case 8: {
                CameraTarget *target;
                ActorModel *model;
                DiscoveryActor *actor;
                u32 identifier;

                discovery_banner_draw(object->banner_x, 1.0f, discovery);
                task->phase++;
                if (party_route.map == 0x63 || party_route.map == 0x7A) {
                    camera_view_request_start(0x0D);
                    camera_request_set_opt1000_byte(2);
                    camera_request_set_flag0(1);
                }

                identifier = task->discovery;
                if (identifier < ACTOR_DISCOVERY_BASE) {
                    identifier += ACTOR_DISCOVERY_BASE;
                }
                actor = actor_find_by_id(identifier);
                if (actor != 0) {
                    model = actor_script_target(actor);
                    if (player_collision_list_touches(model->motion) != 0) {
                        target = actor_script_target(player_actor);
                        if (3.4028235e+38f != object->camera[0]) {
                            target->x = object->camera[0];
                        }
                        if (3.4028235e+38f != object->camera[1]) {
                            target->y = object->camera[1];
                        }
                        if (3.4028235e+38f != object->camera[2]) {
                            target->z = object->camera[2];
                        }
                        if (3.4028235e+38f != object->camera[3]) {
                            target->angle_x = (s32)(182.04445f * object->camera[3]);
                        }
                        if (3.4028235e+38f != object->camera[4]) {
                            target->angle_y = (s32)(182.04445f * object->camera[4]);
                        }
                        if (3.4028235e+38f != object->camera[5]) {
                            target->angle_z = (s32)(182.04445f * object->camera[5]);
                        }
                    }
                }

                script_task_queue_tag0d(0xFFFF);
                CLEAR_FLAG(FLAG_DISCOVERY_ACTIVE);
                release_resources();
                break;
            }

            case 9:
                fn_8025CB24(path, "hakken%02d.mld", discovery);
                field_data_unload_base_name(path);
                discovery_archive_release();
                if (task->object != 0) {
                    arena_free_list0(task->object);
                    task->object = 0;
                }
                task->timer = 0;
                task->phase = 0;
                task->started = 0;
                task->discovery = 0;
                sound_handle_fade_volume(1, 0x7F, 100);
                return 0;

            default:
                break;
            }
        } else {
            if (task->discovery >= ACTOR_DISCOVERY_BASE) {
                discovery_card_start_particles(object->entries[object->selected_entry + 1]);
            }
            fn_8025CB24(script_award_message_text, SCPTEVE_TEXT_FE8,
                        discovery_entries[discovery].title);
            script_message_show_text(script_award_message_text);
            sound_handle_fade_volume(1, -20, 100);
            task->started = 1;
            task->phase = 0;
        }
    }

    return 1;
}
