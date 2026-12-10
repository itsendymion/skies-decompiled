typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800AE000Input {
    u32 count_00;
} Fn800AE000Input;

typedef struct Fn800AE000RouteInput {
    s32 count_00;
    u8 pad_04[0x20];
    f32 rate_24;
    u32 duration_28;
} Fn800AE000RouteInput;

typedef struct Fn800AE000Entry {
    u8 pad_00[4];
    u32 length_04;
} Fn800AE000Entry;

typedef struct Fn800AE000List {
    s32 count_00;
    Fn800AE000Entry *first_04;
    Fn800AE000Entry *second_08;
} Fn800AE000List;

typedef struct Fn800AE000Mid {
    u8 pad_00[0x10];
    Fn800AE000Input *input_10;
    u8 pad_14[8];
    Fn800AE000List *list_1C;
} Fn800AE000Mid;

typedef struct Fn800AE000RouteMid {
    u8 pad_00[0x10];
    Fn800AE000RouteInput *input_10;
} Fn800AE000RouteMid;

typedef struct Fn800AE000Route {
    u8 pad_000[0x1C8];
    Fn800AE000RouteMid *mid_1C8;
} Fn800AE000Route;

typedef struct Fn800AE000Owner {
    u8 pad_000[0x170];
    u16 phase_170;
    u8 pad_172[8];
    u16 identifier_17A;
    u8 pad_17C[0x4C];
    Fn800AE000Mid *mid_1C8;
    u8 pad_1CC[0x2F];
    s8 active_1FB;
    u8 pad_1FC[0x50];
    f32 timer_24C;
    u8 pad_250[0x1C];
    u8 field_26C;
} Fn800AE000Owner;

typedef struct Fn800AE000Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800AE000Owner *owner_24;
} Fn800AE000Object;

extern const f32 lbl_80348E60;
extern const f32 lbl_80348E64;

extern void actor_script_state_create(Fn800AE000Object *self);
extern s32 script_actor_step(Fn800AE000Owner *owner);
extern void camera_request_set_kind15(void);
extern Fn800AE000Route *actor_script_target(Fn800AE000Owner *owner);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_opt1000_values_scalar(u16 identifier, f32 rate, s8 value);
extern void camera_request_set_opt2000_values_scalar(u16 identifier, f32 rate, s8 enabled);
extern void actor_script_state_free(Fn800AE000Owner *owner);
extern void route_task_release(Fn800AE000Object *self);

void sound_fade_effect_task(Fn800AE000Object *self)
{
    Fn800AE000Owner *owner = self->owner_24;
    Fn800AE000Route *route;
    Fn800AE000List *list;
    Fn800AE000Entry *first;
    Fn800AE000Entry *second;
    Fn800AE000RouteInput *input;
    u32 first_length;
    u32 second_length;
    u32 duration;
    f32 rate;
    f32 step;

    switch (self->state_19) {
    case 0:
    case 0xFE:
        owner->field_26C = 1;
        owner->phase_170 = 0;
        owner->active_1FB = 0;
        actor_script_state_create(self);
        if (owner->mid_1C8->input_10->count_00 < 10) {
            self->state_19 = 4;
            break;
        }
        self->state_19 = 1;
        /* fall through */
    case 1:
        script_actor_step(owner);
        if (owner->active_1FB != 0) {
            if (owner->timer_24C > lbl_80348E60) {
                camera_request_set_kind15();
                owner->phase_170 = 0;
                owner->timer_24C = lbl_80348E60;
            }
            owner->active_1FB = 0;
        }
        break;
    case 2:
        script_actor_step(owner);
        first = owner->mid_1C8->list_1C->count_00 > 0 ? owner->mid_1C8->list_1C->first_04 : 0;
        if (first == 0 || (owner->mid_1C8->list_1C->count_00 > 1 ? owner->mid_1C8->list_1C->second_08 : 0) == 0) {
            self->state_19 = 1;
            break;
        }
        switch (owner->phase_170) {
        case 0:
            route = actor_script_target(owner);
            rate = route->mid_1C8->input_10->rate_24;
            camera_view_request_start(7);
            camera_request_set_opt1000_values_scalar(owner->identifier_17A, rate, 0);
            camera_request_set_opt2000_values_scalar(owner->identifier_17A, rate, 1);
            list = owner->mid_1C8->list_1C;
            first = list->count_00 > 0 ? list->first_04 : 0;
            first_length = first->length_04;
            second = list->count_00 > 1 ? list->second_08 : 0;
            second_length = second->length_04;
            input = route->mid_1C8->input_10;
            duration = input->count_00 > 9 ? input->duration_28 : 0;
            owner->timer_24C = (f32)duration;
            if (first_length > second_length) {
                step = (f32)first_length * rate;
            } else {
                step = (f32)second_length * rate;
            }
            owner->timer_24C += step;
            owner->phase_170 = 1;
            break;
        case 1:
            owner->timer_24C -= lbl_80348E64;
            if (owner->timer_24C <= lbl_80348E60) {
                camera_request_set_kind15();
                owner->phase_170 = 0;
                self->state_19 = 1;
                owner->active_1FB = 0;
            }
            break;
        }
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        route_task_release(self);
        break;
    case 4:
        if (owner->mid_1C8->input_10->count_00 >= 10) {
            self->state_19 = 1;
        }
        break;
    }
}
