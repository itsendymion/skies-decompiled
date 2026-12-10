extern void *collision_reference_resolve(void *value);
extern void *resource_carry_point(void *destination, void *source,
                         void *resolved, void *value);

void *resource_carry_point_resolved(void *destination, void *source, void *value)
{
    void *resolved = collision_reference_resolve(value);

    if (resolved != 0) {
        return resource_carry_point(destination, source, resolved, value);
    }
    return 0;
}
