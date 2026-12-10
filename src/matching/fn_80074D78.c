typedef struct Fn80074A3CNode Fn80074A3CNode;

extern void battle_ninja_tree_first_model(Fn80074A3CNode *object, Fn80074A3CNode **result);

int battle_object_operation_return_one(Fn80074A3CNode *object, Fn80074A3CNode **result)
{
    battle_ninja_tree_first_model(object, result);
    return 1;
}
