#include "SkillTree.hpp"
#include "Node.hpp"
#include "stack/stack.h"
#include <exception>
#include <stdlib.h>
#include <stdio.h>

namespace SkillTree
{
    Tree::~Tree()
    {
        stack_t *s = stack_init();
        

        for(int i = 0; i <= MAX_CONECTING_NODES_FIRST_NODE; i++){
            Node *Curr = this->FN->Child[i];

            while(true){
                push(s, &Curr, sizeof(Node));
                

                int temp = 0;
                for (int n = 0; n <= MAX_CONECTING_NODES; n++)
                {
                    if(Curr->Child[n] != nullptr){

                        if(push(s, &Curr->Child[n], sizeof(Node)) != 0){
                            printf("error in the stack \n");
                            exit(1);
                        }
                        Curr->Child[n] = nullptr;
                        temp++;
                    }
                }

                

                if(temp == 0 && Curr->refcount == 0){
                    if(pop(s, Curr, sizeof(Node)) == -1){
                        break;
                    }
                    delete Curr;
                }

                

                pop(s, Curr, sizeof(Node));
            }
        }
    }
} // namespace SkillTree
