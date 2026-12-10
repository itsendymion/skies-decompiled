extern unsigned char ship_push_velocity[];
extern int ship_push_fed;
extern void push_vector_add_capped(void* state, void* object, float magnitude);

void ship_push_add(void* object, float magnitude) {
    ship_push_fed = 1;
    push_vector_add_capped(ship_push_velocity, object, magnitude);
}
