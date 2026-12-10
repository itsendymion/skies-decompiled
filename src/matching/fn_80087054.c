struct Fn800804B8Object;
extern void battle_piece_task_idle(struct Fn800804B8Object *object);

void battle_piece_task_idle_forward_twin(struct Fn800804B8Object *object) {
    battle_piece_task_idle(object);
}
