typedef signed char s8;

typedef struct Fn8010690CInner {
    char pad000[0x180];
    int counter180;
    char pad184[0x88];
    void *arg20C;
    int arg210;
    int arg214;
} Fn8010690CInner;

typedef struct Fn8010690CObject {
    char pad00[0x19];
    unsigned char state19;
    char pad1A[0x0A];
    Fn8010690CInner *inner24;
} Fn8010690CObject;

extern void sound_effect_play(void *arg0, s8 arg1, s8 arg2);
extern void task_flag_finished_set(Fn8010690CObject *object);

void delayed_sound_task(Fn8010690CObject *object) {
    Fn8010690CInner *inner;
    int count;

    if (object == 0) return;
    inner = object->inner24;
    if (inner == 0) return;
    switch (object->state19) {
    case 0:
        count = inner->counter180;
        if (count > 0) {
            if (count > 0) count--;
            inner->counter180 = count;
        } else {
            sound_effect_play(inner->arg20C, (s8)inner->arg210, (s8)inner->arg214);
            task_flag_finished_set(object);
        }
        break;
    case 0xFE:
        break;
    }
}
