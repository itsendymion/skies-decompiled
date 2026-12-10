typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef struct Vec { f32 x,y,z; } Vec;
typedef struct State { u8 reserved[2]; s16 primary, secondary; u8 reserved6[0x29]; s8 mode; s16 stage; } State;
typedef struct Work { u8 reserved[0x20]; Vec current; u32 context[3]; Vec previous; u8 reserved44[0x28]; State *state; } Work;
typedef struct Owner { u8 reserved[0x24]; Work *work; } Owner;
typedef struct Action { u8 reserved[0x30]; void *context; } Action;
typedef struct Data { u8 reserved[6]; s16 type, subtype; u8 reservedA[0xE6]; u32 flags; u8 reservedF4[0x70]; f32 value; u8 reserved168[0x84]; u32 flags1EC; } Data;
typedef struct Body { u8 reserved[0x10]; Action *action; u8 reserved14[0x38]; Data *data; } Body;
typedef struct Actor { u8 reserved[0x24]; Body *body; } Actor;
typedef struct ActorLoop { s8 index; Actor **position; } ActorLoop;
extern struct { u8 reserved[0x4C]; Vec current, previous; u32 context[3]; } battle_camera_globals;
extern Actor *battle_character_tasks[14];
extern const f32 lbl_803481B8;
extern int battle_selection_pair_resolved(s16 *, s16 *);
extern Actor *battle_character_find_by_id_or_first(s8);
extern int battle_route_key_classify(int,int);
extern void battle_status_window_reset_forward(void), battle_status_window_set_step_gated(int,int), battle_camera_action_start_task(int,int), battle_status_window_show_or_hide_gated(int,int);
extern int battle_match_table_count(void *,int,int,s16,s16);
extern void battle_vector_copy(Vec *,Vec *), battle_vector_copy_words(u32 *,u32 *);
void battle_camera_select_behaviour(Owner *owner) {
    s16 primary, secondary;
    Work *work = owner->work;
    State *state = work->state;
    Actor *actor;
    Data *data;
    s8 mode;
    int changed = battle_selection_pair_resolved(&primary, &secondary);
    if (primary != state->primary) {
        if ((s16)changed) state->stage = 2;
        else state->stage = 0;
    }
    actor = battle_character_find_by_id_or_first((s8)primary);
    data = actor->body->data;
    switch (data->type) {
    case 6: mode=0; break;
    case 4: case 8: case 9: mode=2; break;
    case 5: case 10: mode=3; break;
    case 2: case 7: case 12: mode=4; break;
    case 29: {
        u32 supported = battle_route_key_classify(29,data->subtype);
        if (supported) mode=1;
        else mode=5;
        break;
    }
    default: mode=1; break;
    }
    if (mode != state->mode) {
        switch(data->type) {
        case 30:
            switch(data->subtype) {
            case 36: case 37:
                if (state->primary != primary) state->stage=0;
                break;
            }
            break;
        case 2: case 7: case 11:
            if (state->primary != primary) state->stage=0;
            break;
        default: state->stage=0; break;
        }
    }
    switch(state->stage) {
    case 0: {
        ActorLoop actors;
        state->mode=mode;
        battle_status_window_reset_forward();
        actors.index=0;
        actors.position=&battle_character_tasks[actors.index];
        for (; actors.index<14; actors.position++,actors.index++) {
            if (*actors.position) {
                Data *entry=(*actors.position)->body->data;
                if (!(entry->flags & 0x80000000U)) {
                    entry->value=lbl_803481B8;
                    entry->flags1EC |= 0x20000000U;
                }
            }
        }
        battle_status_window_set_step_gated((s8)primary,1);
        battle_status_window_set_step_gated((s8)secondary,1);
        if (state->primary != primary) battle_camera_action_start_task((s8)primary,1);
        state->stage=1;
    }
    /* fall through */
    case 1:
        if (!(data->flags & 0x02000000U)) state->stage=2;
        break;
    }
    mode=state->mode;
    state->primary=primary;
    state->secondary=secondary;
    switch(mode) {
    case 0: case 4:
        switch(state->stage) {
        case 2: battle_camera_action_start_task((s8)primary,0); state->stage=3; break;
        case 3:
            battle_vector_copy(&battle_camera_globals.current,&work->current);
            battle_vector_copy(&battle_camera_globals.previous,&work->previous);
            battle_vector_copy_words(battle_camera_globals.context,work->context);
            break;
        }
        break;
    case 1:
        switch(state->stage) {
        case 2: state->stage=3; battle_status_window_show_or_hide_gated((s8)primary,0); break;
        case 3:
            battle_vector_copy(&battle_camera_globals.current,&work->current);
            battle_vector_copy(&battle_camera_globals.previous,&work->previous);
            battle_vector_copy_words(battle_camera_globals.context,work->context);
            break;
        }
        break;
    case 2:
        switch(state->stage) {
        case 2:
            if ((s16)battle_match_table_count(actor->body->action->context,4,-1,42,3)==0) battle_camera_action_start_task((s8)primary,0);
            state->stage=3;
            break;
        case 3:
            battle_vector_copy(&battle_camera_globals.current,&work->current);
            battle_vector_copy(&battle_camera_globals.previous,&work->previous);
            battle_vector_copy_words(battle_camera_globals.context,work->context);
            break;
        }
        battle_status_window_show_or_hide_gated((s8)primary,1);
        break;
    case 3:
        switch(state->stage) {
        case 2:
            if ((s16)battle_match_table_count(actor->body->action->context,5,-1,42,3)==0) battle_camera_action_start_task((s8)primary,0);
            state->stage=3;
            break;
        case 3:
            battle_vector_copy(&battle_camera_globals.current,&work->current);
            battle_vector_copy(&battle_camera_globals.previous,&work->previous);
            battle_vector_copy_words(battle_camera_globals.context,work->context);
            break;
        }
        break;
    case 5:
        switch(state->stage) {
        case 2:
            if ((s16)battle_match_table_count(actor->body->action->context,data->type,data->subtype,46,3)) {
                state->stage=4;
                break;
            }
            state->stage=3;
            /* fall through */
        case 3:
            battle_status_window_show_or_hide_gated((s8)primary,0);
            /* fall through */
        case 4:
            battle_vector_copy(&battle_camera_globals.current,&work->current);
            battle_vector_copy(&battle_camera_globals.previous,&work->previous);
            battle_vector_copy_words(battle_camera_globals.context,work->context);
            break;
        }
        break;
    }
}
