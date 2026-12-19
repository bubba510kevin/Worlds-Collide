#ifndef H_STACK_H
#define H_STACK_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct stacks
{
    int Place;
    void * StackBase;
}Stack;

Stack *stack_init(void);
void stack_free(Stack *s);
int push(Stack *s, const void *data, int size);
int pop(Stack *s, void *data, int size);
int stack_flip(Stack *s, int elem_size);

#ifdef __cplusplus
}
#endif

#endif

