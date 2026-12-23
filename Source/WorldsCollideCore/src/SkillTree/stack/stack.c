#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

#define STACK_SIZE 0xff00

Stack *stack_init(void){

    Stack *st = malloc(sizeof(Stack));
    if(st == NULL){
        printf("error in malloc\n");
        return NULL;
    }

    char *mem = calloc(1, STACK_SIZE);
    if(mem == NULL){
        free(st);
        printf("error in malloc stack mem\n");
        return NULL;
    }

    st->StackBase = mem + STACK_SIZE;   // points at the top; the stack grows downward
    st->Place = 0;

    return st;
}

void stack_free(Stack *s){
    if(!s) return;
    free((char *)s->StackBase - STACK_SIZE);   // back to the pointer malloc returned
    free(s);
}


int push(Stack *s, const void *data, int size){
    if(size < 0 || size > STACK_SIZE - s->Place) return -1;   

    s->Place += size;                       
    char *pos = (char *)s->StackBase - s->Place;
    memcpy(pos, data, size);                
    return 0;
}

int pop(Stack *s, void *data, int size){
    if(size < 0 || size > s->Place) return -1;                

    char *pos = (char *)s->StackBase - s->Place;
    memcpy(data, pos, size);
    s->Place -= size;                       
    return 0;
}

int stack_flip(Stack *s, int elem_size){
    if(!s || elem_size <= 0 || s->Place % elem_size != 0) return -1;

    int n = s->Place / elem_size;            // number of elements
    char *base = (char *)s->StackBase;

    // element j (0 = bottom) lives at base - (j + 1) * elem_size
    for(int i = 0; i < n / 2; i++){
        char *a = base - (size_t)(i + 1) * elem_size;   // i-th from the bottom
        char *b = base - (size_t)(n - i)  * elem_size;  // i-th from the top

        for(int k = 0; k < elem_size; k++){             // swap, no temp buffer needed
            char t = a[k];
            a[k]   = b[k];
            b[k]   = t;
        }
    }
    return 0;
}