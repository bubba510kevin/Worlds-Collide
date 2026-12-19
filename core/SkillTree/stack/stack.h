#ifndef H_STACK_H
#define H_STACK_H

typedef struct stacks
{
    int Place;
    void * StackBase;
}stack_t;

stack_t *stack_init(void);
void stack_free(stack_t *s);
inline int push(stack_t *s, const void *data, int size);
inline int pop(stack_t *s, void *data, int size);
int stack_flip(stack_t *s, int elem_size)

#endif

