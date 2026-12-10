typedef signed int s32;
typedef float f32;

extern s32 sound_category_distances[];

/* Keeps the nearest distance per sound category: categories 3, 4 and 20..24
   map to sound_category_distances[0..6], which field_ambience_task reads and resets to 1000
   each frame. */
void sound_category_nearest_distance(s32 arg0, f32 arg1) {
    switch (arg0) {
    case 3:
        if ((f32)sound_category_distances[0] < arg1) {
            arg1 = (f32)sound_category_distances[0];
        }
        sound_category_distances[0] = (s32)arg1;
        break;
    case 4:
        if ((f32)sound_category_distances[1] < arg1) {
            arg1 = (f32)sound_category_distances[1];
        }
        sound_category_distances[1] = (s32)arg1;
        break;
    case 20:
        if ((f32)sound_category_distances[2] < arg1) {
            arg1 = (f32)sound_category_distances[2];
        }
        sound_category_distances[2] = (s32)arg1;
        break;
    case 21:
        if ((f32)sound_category_distances[3] < arg1) {
            arg1 = (f32)sound_category_distances[3];
        }
        sound_category_distances[3] = (s32)arg1;
        break;
    case 22:
        if ((f32)sound_category_distances[4] < arg1) {
            arg1 = (f32)sound_category_distances[4];
        }
        sound_category_distances[4] = (s32)arg1;
        break;
    case 23:
        if ((f32)sound_category_distances[5] < arg1) {
            arg1 = (f32)sound_category_distances[5];
        }
        sound_category_distances[5] = (s32)arg1;
        break;
    case 24:
        if ((f32)sound_category_distances[6] < arg1) {
            arg1 = (f32)sound_category_distances[6];
        }
        sound_category_distances[6] = (s32)arg1;
        break;
    default:
        return;
    }
}
