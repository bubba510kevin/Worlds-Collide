#include "SkillTree.hpp"
#include "Node.hpp"
#include "stack/stack.h"
#include <stdlib.h>
#include <stdio.h>
#include <unordered_set>

namespace SkillTree
{
    Tree::~Tree()
    {
        if(this->FN == nullptr) return;

        // A node with 2 parents is reachable by two paths, so a plain walk
        // would visit (and delete) it twice. Track what we've already seen
        // and delete every node exactly once, after the walk is finished.
        std::unordered_set<Node *> seen;
        Stack *todo = stack_init();   // nodes still to be walked
        Stack *all  = stack_init();   // every unique node found
        if(todo == nullptr || all == nullptr){
            printf("error allocating stacks\n");
            if(todo) stack_free(todo);
            if(all)  stack_free(all);
            return;
        }

        // the stack stores the pointer values (sizeof(Node *)), not Node contents
        auto enqueue = [&](Node *c){
            if(c == nullptr || !seen.insert(c).second) return;
            if(push(todo, &c, sizeof(Node *)) != 0){
                printf("error in the stack\n");
                exit(1);
            }
        };

        for(int i = 0; i < MAX_CONECTING_NODES_FIRST_NODE; i++){
            enqueue(this->FN->Child[i]);
        }

        Node *curr = nullptr;
        while(pop(todo, &curr, sizeof(Node *)) == 0){
            if(push(all, &curr, sizeof(Node *)) != 0){
                printf("error in the stack\n");
                exit(1);
            }
            for(int n = 0; n < MAX_CONECTING_NODES; n++){
                enqueue(curr->Child[n]);
            }
        }

        while(pop(all, &curr, sizeof(Node *)) == 0){
            delete curr;
        }

        stack_free(todo);
        stack_free(all);

        delete this->FN;
        this->FN = nullptr;
    }
} // namespace SkillTree
