typedef unsigned int u32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct FadeTarget {
    u8 pad0[0x1c];
    float value;
} FadeTarget;

extern float lbl_8034AA44;
extern float lbl_8034AA48;
extern float lbl_8034AA58;

void actor_fade_step(u8* owner) {
    u8* owner_alias = owner;
    s16 mode;
    u8* state = *(u8**)(owner_alias + 0x1d8);
    FadeTarget* target;

    if (!(*(u32*)state & 0x10)) {
        return;
    }

    mode = *(s16*)(state + 0xe);
    target = *(FadeTarget**)(state + 8);
    if (mode == 0) {
        return;
    }

    switch (mode) {
    case 0:
        if (target != 0) {
            target->value = lbl_8034AA48;
        } else {
            *(float*)(owner + 0x1c) = lbl_8034AA48;
        }
        *(s16*)(state + 0xe) = 4;
        return;
    case 2:
        if (target != 0) {
            float value = target->value;
            if (value > lbl_8034AA44) {
                target->value = value - lbl_8034AA58;
                return;
            }
            *(s16*)(state + 0xe) = 3;
            return;
        }
        {
            float value = *(float*)(owner + 0x1c);
            if (value > lbl_8034AA44) {
                *(float*)(owner + 0x1c) = value - lbl_8034AA58;
                return;
            }
        }
        *(s16*)(state + 0xe) = 3;
        return;
    case 1:
        if (target != 0) {
            float value = target->value;
            if (value < lbl_8034AA48) {
                target->value = value + lbl_8034AA58;
                return;
            }
            *(s16*)(state + 0xe) = 0;
            return;
        }
        {
            float value = *(float*)(owner + 0x1c);
            if (value < lbl_8034AA48) {
                *(float*)(owner + 0x1c) = value + lbl_8034AA58;
                return;
            }
        }
        *(s16*)(state + 0xe) = 0;
        return;
    case 3:
        if (target != 0) {
            target->value = lbl_8034AA44;
        } else {
            *(float*)(owner + 0x1c) = lbl_8034AA44;
        }
        *(s16*)(state + 0xe) = 4;
        return;
    case 4:
    default:
        return;
    }
}
