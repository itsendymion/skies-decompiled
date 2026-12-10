typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef struct Packet {
    u8 bytes[8];
} Packet;
typedef struct Config {
    u8 pad0[0x10];
    u32 flags;
    u8 pad14[4];
    s16 minimum, period, start, end, delay, mode, maximum;
    u8 pad26[2];
    f32 a, b, c, d, e;
} Config;
typedef struct Data {
    s16 frame;
    u8 pad2[2];
    void *source;
    s16 timer;
    u8 padA[2];
    f32 curve[5];
    u8 pad20[4];
    f32 first, second, third;
    Packet packet;
    Config *config;
} Data;
typedef struct Object {
    u8 pad0[0x18];
    u8 flags, state;
    u8 pad1A[0xA];
    Data *data;
} Object;
extern u8 battle_state[];
extern const f32 lbl_8034886C;
extern void battle_rumble_refresh_availability(void);
extern void *battle_character_resolve_partner(void *);
extern s32 battle_character_motion_matches_action(void *, s16, s16);
extern s32 oscillation_step(const f32 *, s32, f32 *, f32 *, f32 *, f32 *);
extern void battle_rumble_packet_set(const Packet *);
extern s32 battle_command_task_abort_check(Config *, u8 *);
void battle_command_pul_pack_task(Object *o) {
    Data *d = o->data;
    s32 ready = 0;
    Packet packet = d->packet;
    f32 value;
    switch (o->state) {
    case 0:
        if (*(u32 *)(battle_state + 0x6C) & 0x10000) {
            o->state = 250;
            return;
        }
        battle_rumble_refresh_availability();
        o->state = 1;
    case 1:
        if (d->config->flags & 0x8000) {
            void *source = battle_character_resolve_partner(d->source);
            if (battle_character_motion_matches_action(source, 11, -1) || battle_character_motion_matches_action(source, 32, -1) ||
                battle_character_motion_matches_action(source, 12, -1))
                ready = 1;
        } else if (d->frame >= d->config->delay)
            ready = 1;
        if (ready) {
            d->curve[0] = d->config->a;
            d->curve[3] = d->config->d;
            d->curve[1] = d->config->b;
            d->curve[2] = d->config->c;
            if (!(d->config->flags & 0x2000))
                d->curve[4] = d->config->e;
            d->timer = d->config->period;
            d->frame = 0;
            if (d->config->start != 0) {
                switch (d->config->mode) {
                case 0:
                case 1:
                case 4:
                case 5: {
                    s16 i;
                    value = lbl_8034886C;
                    for (i = 0; i < d->config->start; i++)
                        oscillation_step(d->curve, i, &d->first, &d->second, &d->third,
                                    &value);
                    if (i)
                        d->frame = 1;
                    break;
                }
                }
            }
            o->state = 2;
        } else
            d->frame++;
        break;
    case 2:
        if (d->frame >= d->config->end - d->config->start) {
            o->state = 250;
            packet.bytes[1] = 0;
            packet.bytes[2] = 0;
            packet.bytes[4] = 0;
            battle_rumble_packet_set(&packet);
        } else {
            switch (d->config->mode) {
            case 0:
            case 1:
            case 4:
            case 5:
                value = (s8)packet.bytes[2];
                if (!oscillation_step(d->curve, d->frame, &d->first, &d->second, &d->third,
                                 &value)) {
                    packet.bytes[2] = 0;
                    packet.bytes[1] = 0;
                    packet.bytes[4] = 0;
                    o->state = 250;
                } else {
                    packet.bytes[1] = 0;
                    packet.bytes[4] = 0;
                    switch (d->config->mode) {
                    default:
                    case 0:
                    case 4:
                        packet.bytes[2] = (s32)value;
                        if (d->config->mode < 4)
                            packet.bytes[1] = 1;
                        break;
                    case 1:
                    case 5:
                        packet.bytes[2] = (s32)value;
                        if ((s8)packet.bytes[2] < 0)
                            packet.bytes[2] *= -1;
                        if (d->config->mode < 4)
                            packet.bytes[1] = 1;
                        break;
                    }
                }
                break;
            default:
                packet.bytes[2] = (s32)d->config->c;
                packet.bytes[4] = d->config->maximum;
                switch (d->config->mode) {
                case 2:
                case 6:
                    if (d->config->mode < 4)
                        packet.bytes[1] = 9;
                    else
                        packet.bytes[1] = 8;
                    break;
                case 3:
                case 7:
                    if (d->config->mode < 4)
                        packet.bytes[1] = 0x81;
                    else
                        packet.bytes[1] = 0x80;
                    break;
                }
                o->state = 3;
                break;
            }
        }
        packet.bytes[3] = d->config->minimum;
        d->packet = packet;
        battle_rumble_packet_set(&packet);
        d->timer--;
        if (d->timer <= 0) {
            d->frame++;
            d->timer = d->config->period;
        }
        break;
    case 3:
        if (d->frame >= d->config->end - d->config->start) {
            o->state = 250;
            packet.bytes[1] = 0;
            packet.bytes[2] = 0;
            packet.bytes[4] = 0;
            battle_rumble_packet_set(&packet);
        }
        d->timer--;
        if (d->timer <= 0) {
            d->frame++;
            d->timer = d->config->period;
        }
        break;
    case 249:
        packet.bytes[1] = 0;
        packet.bytes[2] = 0;
        packet.bytes[4] = 0;
        battle_rumble_packet_set(&packet);
    case 250:
        o->flags |= 0x40;
        (*(s32 *)(battle_state + 0x1C4))--;
        return;
    }
    battle_command_task_abort_check(d->config, &o->state);
}
