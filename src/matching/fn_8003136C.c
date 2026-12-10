typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

#define FN_8003136C_POINTER(base, offset, type) \
    (*(type **)((u8 *)(base) + (offset)))
#define FN_8003136C_INDEX(object) (*(s8 *)((u8 *)(object) + 0x00))
#define FN_8003136C_STATE(object) (*(s16 *)((u8 *)(object) + 0x32))
#define FN_8003136C_RESOURCE(object) \
    (*(void **)((u8 *)(object) + 0x1DC))

extern void battle_actor_effective_mode(void *source, s16 *type, s16 *subtype);
extern s16 battle_resource_class_byte(s16 subtype);
extern s16 battle_weapon_class_byte(s16 subtype);
extern s16 battle_slot_command_class(s32 index);

int battle_command_source_classify(void *source)
{
    s16 type;
    s16 subtype;
    void *inner;
    void *object;
    s8 state;

    battle_actor_effective_mode(source, &type, &subtype);
    inner = FN_8003136C_POINTER(source, 0x24, void);
    object = FN_8003136C_POINTER(inner, 0x4C, void);

    if (FN_8003136C_RESOURCE(object) != 0) {
        switch (type) {
        case 0x18:
            FN_8003136C_STATE(object) = battle_weapon_class_byte(subtype);
            break;
        case 0x1D:
            FN_8003136C_STATE(object) = battle_resource_class_byte(subtype);
            break;
        default:
            FN_8003136C_STATE(object) =
                battle_slot_command_class(FN_8003136C_INDEX(object));
            break;
        }
    } else {
        FN_8003136C_STATE(object) = 0;
    }

    state = (s8)FN_8003136C_STATE(object);
    switch (state) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 24:
    case 25:
    case 26:
    case 65:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        return 1;
    default:
        return 0;
    }
}
