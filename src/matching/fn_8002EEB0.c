typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8002EEB0Inner {
    unsigned char pad00[0x32];
    s16 value32;
    unsigned char pad34[0x1DC - 0x34];
    void *field1DC;
} Fn8002EEB0Inner;

typedef struct Fn8002EEB0Middle {
    unsigned char pad00[0x3C];
    u32 flags3C;
    unsigned char pad40[0x4C - 0x40];
    Fn8002EEB0Inner *inner4C;
} Fn8002EEB0Middle;

typedef struct Fn8002EEB0Root {
    unsigned char pad00[0x24];
    Fn8002EEB0Middle *middle24;
} Fn8002EEB0Root;

extern Fn8002EEB0Root *lbl_80347394;
extern int battle_id_in_listed_groups(s16 value);

int battle_actor_read_action_flags(Fn8002EEB0Root *root) {
    Fn8002EEB0Inner *inner = root->middle24->inner4C;

    if (inner->field1DC != 0) {
        return battle_id_in_listed_groups(inner->value32);
    }
    return (lbl_80347394->middle24->flags3C >> 10) & 1;
}
