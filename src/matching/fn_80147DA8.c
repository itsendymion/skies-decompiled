typedef unsigned int u32;

extern void ship_state_pair_publish(u32 first, u32 second);

void ship_state_pair_publish_forward(u32 first, u32 second) {
    ship_state_pair_publish(first, second);
}
