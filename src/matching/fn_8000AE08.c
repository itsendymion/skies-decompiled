typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleStageEdgeApproachFactorGlobal {
    u16 id_00;
    u8 pad_02[0x2A];
} BattleStageEdgeApproachFactorGlobal;

extern BattleStageEdgeApproachFactorGlobal battle_stage_state;
extern const f32 lbl_80348100;
extern const f32 lbl_80348104;
extern const f32 lbl_80348108;
extern const f32 lbl_8034810C;
extern const f32 lbl_80348110;
extern const f32 lbl_80348114;
extern const f32 lbl_80348118;
extern const f64 lbl_80348120;

extern void battle_camera_copy_eye(Vec3f *destination);
extern void battle_camera_copy_state_64(Vec3f *destination);
extern void battle_camera_copy_target(Vec3f *destination);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern f32 battle_distance_3d(Vec3f *first, Vec3f *second);
extern s32 battle_position_reached_reference(u8 direction);

/* Scenes whose edge factor is capped at -0.9 instead of -1.0. */
static inline void fn_8000AE08_limit(f32 *out)
{
    switch (battle_stage_state.id_00) {
    case 0x46:
    case 0x47:
    case 0x49:
    case 0x4B:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
        *out = lbl_80348104;
        break;
    default:
        *out = lbl_80348108;
        break;
    }
}

/* Edge approach factor: steps `position` 2.5 units along `direction`
 * (0 +x, 1 -x, 2 +z, 3 -z, 4 +y) toward the edge point from battle_camera_copy_eye and
 * reports -1.0 (-0.9 in the scenes above) once the step reaches it;
 * otherwise, unless battle_position_reached_reference vetoes the direction (scenes 0x3E and 6 are
 * exempt), scales the remaining distance over 15 or 45 units into (-1, 0).
 * Returns 1 when *out was written. The vectors from battle_camera_copy_state_64 and
 * battle_camera_copy_target are fetched but not read here. */
s32 battle_stage_edge_approach_factor(Vec3f *position, f32 *out, u8 direction)
{
    Vec3f edge;
    Vec3f second;
    Vec3f probe;
    Vec3f first;
    f32 distance;
    f32 range;
    u16 id;

    battle_camera_copy_eye(&edge);
    battle_camera_copy_state_64(&first);
    battle_camera_copy_target(&second);
    battle_vector_copy(position, &probe);
    switch (direction) {
    case 0:
        probe.z = edge.z;
        probe.y = edge.y;
        probe.x += lbl_80348100;
        if (edge.x >= probe.x) {
            fn_8000AE08_limit(out);
            return 1;
        }
        break;
    case 1:
        probe.z = edge.z;
        probe.y = edge.y;
        probe.x -= lbl_80348100;
        if (edge.x <= probe.x) {
            fn_8000AE08_limit(out);
            return 1;
        }
        break;
    case 2:
        probe.x = edge.x;
        probe.y = edge.y;
        probe.z += lbl_80348100;
        if (edge.z >= probe.z) {
            fn_8000AE08_limit(out);
            return 1;
        }
        break;
    case 3:
        probe.x = edge.x;
        probe.y = edge.y;
        probe.z -= lbl_80348100;
        if (edge.z <= probe.z) {
            fn_8000AE08_limit(out);
            return 1;
        }
        break;
    case 4:
        probe.z = edge.z;
        probe.x = edge.x;
        probe.y += lbl_80348100;
        if (edge.y >= probe.y) {
            fn_8000AE08_limit(out);
            return 1;
        }
        break;
    }

    if (battle_stage_state.id_00 != 0x3E && battle_stage_state.id_00 != 6 && battle_position_reached_reference(direction) == 1) {
        return 0;
    }
    distance = battle_distance_3d(&edge, &probe);
    id = battle_stage_state.id_00;
    switch (id) {
    case 0x46:
    case 0x47:
    case 0x4B:
    case 0x81:
        range = lbl_8034810C;
        break;
    default:
        range = lbl_80348110;
        break;
    }
    if (distance < lbl_80348114) {
        distance = lbl_80348114;
    }
    distance = -(lbl_80348118 - distance / range);
    if (distance < lbl_80348114) {
        if (distance <= lbl_80348120) {
            distance = lbl_80348108;
        }
        switch (id) {
        case 0x46:
        case 0x47:
        case 0x49:
        case 0x4B:
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x92:
        case 0x93:
        case 0x94:
        case 0x95:
            if (distance <= lbl_80348104) {
                distance = lbl_80348104;
            }
            *out = distance;
            break;
        default:
            *out = distance;
            break;
        }
        return 1;
    }
    return 0;
}
