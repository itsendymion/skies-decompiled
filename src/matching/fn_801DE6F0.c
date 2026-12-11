typedef signed int s32;
typedef float f32;

typedef struct RoutePathSampleVec3 {
    f32 x;
    f32 y;
    f32 z;
} RoutePathSampleVec3;

typedef struct RoutePathSampleVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} RoutePathSampleVec4;

typedef struct RoutePathSampleEntry {
    f32 first[3];
    f32 first_delta[3];
    f32 second[3];
    f32 second_delta[3];
    f32 third[4];
    f32 third_delta[4];
} RoutePathSampleEntry;

typedef struct RoutePathSampleTable {
    RoutePathSampleEntry *entries_00;
    s32 count_04;
} RoutePathSampleTable;

#pragma fp_contract on
s32 route_path_sample(RoutePathSampleVec3 *out0, RoutePathSampleVec3 *out1,
                RoutePathSampleVec4 *out2, f32 position,
                RoutePathSampleTable *table) {
    RoutePathSampleEntry *entry;
    RoutePathSampleEntry *entries;
    s32 index;
    f32 fraction;

    entries = table->entries_00;
    if ((f32)(table->count_04 - 1) >= position) {
        index = (s32)position;
        entry = &entries[index];
        fraction = position - (f32)index;
        if (fraction == 0.0f) {
            if (out0 != 0) {
                out0->x = entry->first[0];
                out0->y = entry->first[1];
                out0->z = entry->first[2];
            }
            if (out1 != 0) {
                out1->x = entry->second[0];
                out1->y = entry->second[1];
                out1->z = entry->second[2];
            }
            if (out2 != 0) {
                out2->x = entry->third[0];
                out2->y = entry->third[1];
                out2->z = entry->third[2];
                out2->w = entry->third[3];
            }
        } else {
            if (out0 != 0) {
                out0->x = entry->first[0] + fraction * (entry[1].first[0] - entry->first[0]);
                out0->y = entry->first[1] + fraction * (entry[1].first[1] - entry->first[1]);
                out0->z = entry->first[2] + fraction * (entry[1].first[2] - entry->first[2]);
            }
            if (out1 != 0) {
                out1->x = entry->second[0] + fraction * (entry[1].second[0] - entry->second[0]);
                out1->y = entry->second[1] + fraction * (entry[1].second[1] - entry->second[1]);
                out1->z = entry->second[2] + fraction * (entry[1].second[2] - entry->second[2]);
            }
            if (out2 != 0) {
                out2->x = entry->third[0] + fraction * (entry[1].third[0] - entry->third[0]);
                out2->y = entry->third[1] + fraction * (entry[1].third[1] - entry->third[1]);
                out2->z = entry->third[2] + fraction * (entry[1].third[2] - entry->third[2]);
                out2->w = entry->third[3] + fraction * (entry[1].third[3] - entry->third[3]);
            }
        }

        return 1;
    }
    return 0;
}
#pragma fp_contract reset
