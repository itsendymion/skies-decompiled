typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleStatusWindowAvoidOverlapObj {
    s32 flags;
    s32 active;
    s32 type;
    char padC[4];
    s16 index;
    s16 state;
    char pad14[0x44];
    f32 value58;
    f32 value5C;
    char pad60[4];
    f32 value64;
    char pad68[8];
    s16 count70;
} BattleStatusWindowAvoidOverlapObj;

extern BattleStatusWindowAvoidOverlapObj *battle_status_windows[];
extern double fn_802623AC(f32 value);
extern const f32 lbl_803484C8;
extern const f32 lbl_803484CC;
extern const f32 lbl_803484D0;
extern const f32 lbl_803484D4;
extern const f32 lbl_803484D8;

void battle_status_window_avoid_overlap(BattleStatusWindowAvoidOverlapObj *self) {
    s32 i;

    if (self->state != 2 && self->active == 1) {
        for (i = 0; i < 12; i++) {
            f32 delta;
            f32 angle;

            if (battle_status_windows[i] == 0 || i == self->index ||
                self->count70 >= battle_status_windows[i]->count70 ||
                battle_status_windows[i]->type != 1 || battle_status_windows[i]->active != 1) {
                continue;
            }

            delta = (f32)fn_802623AC(self->value58 - battle_status_windows[i]->value58);
            angle = (f32)fn_802623AC(self->value5C - battle_status_windows[i]->value5C);
            if ((f32)__fabs(delta) < lbl_803484C8 &&
                (f32)__fabs(angle) < lbl_803484CC) {
                if (angle < lbl_803484D0) {
                    if (lbl_803484D4 == self->value64) {
                        self->value64 = lbl_803484D0;
                    }
                    if (self->value64 <= lbl_803484D0) {
                        self->value64 = (lbl_803484D8 + self->value64) +
                            self->value64;
                    } else {
                        self->value64 -= lbl_803484D4;
                    }
                    if (self->value64 < -(lbl_803484CC + angle)) {
                        self->value64 = -(lbl_803484CC + angle);
                    }
                } else {
                    if (lbl_803484D8 == self->value64) {
                        self->value64 = lbl_803484D0;
                    }
                    if (self->value64 >= lbl_803484D0) {
                        self->value64 = (lbl_803484D4 + self->value64) +
                            self->value64;
                    } else {
                        self->value64 += lbl_803484D4;
                    }
                    if (self->value64 > lbl_803484CC) {
                        self->value64 = lbl_803484CC;
                    }
                }
            }
        }
        self->value5C += self->value64;
    }
}
