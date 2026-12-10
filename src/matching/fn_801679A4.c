typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct AudioState AudioState;
typedef struct AudioTask AudioTask;

struct AudioState {
    void *owner_00;
    u32 value_04;
    u32 state_08;
    u8 flag_0C;
    u8 flag_0D;
    s8 kind_0E;
    u8 mode_0F;
    u16 value_10;
    u16 value_12;
    void *value_14;
    void *context_18;
    f32 first_1C;
    f32 second_20;
    f32 third_24;
    f32 fourth_28;
    AudioTask *context_2C;
    AudioTask *previous_30;
    AudioTask *next_34;
    u32 count_38;
    f32 random_3C;
    f32 current_40;
    f32 rate_44;
    f32 elapsed_48;
};

struct AudioTask {
    void (*callback_00)(void);
    AudioTask *next_04;
    AudioTask *parent_08;
    void *context_0C;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 mode_1A;
    u8 child_count_1B;
    u32 value_1C;
    f32 value_20;
    AudioState *state_24;
};

extern unsigned int sfx_sequence_serial;
extern AudioTask *sound_emitter_list;
extern const float lbl_8034AB08,lbl_8034AB20,lbl_8034AB24;
extern const double lbl_8034AB28,lbl_8034AB30,lbl_8034AB38;
extern int positional_sound_volume_pan(AudioState *);
extern int sound_handle_is_playing(void *);
extern void sound_request_stop_by_id(void *);
extern void sound_handle_set_volume(void *,int);
/* Matching-only literal order: signed-conversion bias, 12.0f, 1.0f.
 * The configured function selector discards these two uncalled bodies and
 * retains their shared constants with the callback's remaining literals.
 * These are compilation aids, not audio behavior. */
static float order_conversion_bias(int value) { return (float)value; }
extern void literal_order_sink(float,float);
static void order_floats(void) { literal_order_sink(12.0f,1.0f); }
void positional_emitter_task(AudioTask *task)
{
    AudioState *state=task->state_24;
    float factor,target;
    if((task->flags_18&0x20)||(state->context_2C->flags_18&0x40)) task->state_19=0xFF;
    switch(task->state_19) {
    case 0: case 0xFE:
        if(++sfx_sequence_serial==0) sfx_sequence_serial=1;
        state->value_04=sfx_sequence_serial;
        task->state_19=10;
    case 10:
        if(sound_handle_is_playing(state->owner_00)==0) {
            task->state_19=0xFF;
            break;
        }
        factor=1.0f;
        if(task->state_24->elapsed_48!=lbl_8034AB08) {
            task->state_24->elapsed_48-=factor;
            if(task->state_24->elapsed_48==lbl_8034AB08) task->state_19=0xFF;
            factor=task->state_24->elapsed_48/12.0f;
        }
        if((task->state_24->count_38&3)==0) {
            target=(float)positional_sound_volume_pan(state);
            if(target!=state->random_3C) {
                state->random_3C=target;
                state->rate_44=(state->random_3C-state->current_40)/12.0f;
            }
            if(state->rate_44!=lbl_8034AB08) {
                state->current_40+=state->rate_44;
                if(state->current_40<=0.5+state->random_3C && state->current_40>=state->random_3C-0.5) {
                    state->current_40=state->random_3C;
                    state->rate_44=lbl_8034AB08;
                }
            }
            if(state->rate_44!=lbl_8034AB08 || 1.0!=factor)
                sound_handle_set_volume(state->owner_00,(int)((float)(state->current_40*factor)-127.0));
        }
        task->state_24->count_38++;
        break;
    case 0xFF:
        if(sound_handle_is_playing(state->owner_00)==1) sound_request_stop_by_id(state->owner_00);
        if(task->state_24->previous_30==0) sound_emitter_list=task->state_24->next_34;
        else task->state_24->previous_30->state_24->next_34=task->state_24->next_34;
        if(task->state_24->next_34!=0) task->state_24->next_34->state_24->previous_30=task->state_24->previous_30;
        task->flags_18|=0x40;
        break;
    }
}
