typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct BattleCameraNearestCandidateRadiusState {
    s8 index_00;
    char pad_01[0xEB];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x68];
    float radius_15C;
} BattleCameraNearestCandidateRadiusState;

typedef struct BattleCameraNearestCandidateRadiusMiddle {
    char pad_00[0x4C];
    BattleCameraNearestCandidateRadiusState *state_4C;
} BattleCameraNearestCandidateRadiusMiddle;

typedef struct BattleCameraNearestCandidateRadiusEntry {
    char pad_00[0x24];
    BattleCameraNearestCandidateRadiusMiddle *middle_24;
} BattleCameraNearestCandidateRadiusEntry;

extern BattleCameraNearestCandidateRadiusEntry *battle_character_tasks[12];
extern float lbl_803481B8;
extern float lbl_803481BC;
extern float lbl_803481C0;
extern float lbl_803481E0;
extern float lbl_803481E4;
extern int game_rand(void);
extern int battle_camera_projected_distance(Vec3f *arg0, Vec3f *arg1, float *arg2,
                       Vec3f *arg3);

float battle_camera_nearest_candidate_radius(Vec3f *arg0, s16 arg1, Vec3f *arg2, s8 *arg3)
{
    float total = 0.0f;
    float best = 0.0f;
    float distance;
    s8 i;

    *arg3 = -1;
    for (i = 0; i < 12; i++) {
        BattleCameraNearestCandidateRadiusEntry *entry = battle_character_tasks[i];

        if (entry != 0) {
            BattleCameraNearestCandidateRadiusMiddle *middle = entry->middle_24;
            BattleCameraNearestCandidateRadiusState *state = middle->state_4C;

            if ((state->flags_F0 & 0x80000000u) == 0 &&
                state->index_00 != arg1 &&
                battle_camera_projected_distance(arg0, (Vec3f *)((char *)middle + 0x1C),
                             &distance, arg2) != 0) {
                float adjustment = lbl_803481BC;

                if ((state->flags_EC & 0x00200000) != 0) {
                    adjustment *= lbl_803481C0;
                }
                distance -= adjustment;
                total += distance;
                if (best <= state->radius_15C) {
                    *arg3 = state->index_00;
                    best = state->radius_15C;
                }
            }
        }
    }

    if (lbl_803481B8 == total) {
        return lbl_803481E4 * (float)game_rand() + lbl_803481E0;
    }
    return total;
}
