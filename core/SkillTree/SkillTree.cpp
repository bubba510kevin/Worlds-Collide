#include "SkillTree.hpp"
#include "Node.hpp"
#include "stack/stack.h"
#include <stdlib.h>
#include <stdio.h>
#include <unordered_set>
#include <vector>

namespace SkillTree
{


    Tree::Tree(void *data) : FN(nullptr)
    {
        // must build regular nodes like node->NT = NodeType(NodeKind::Regular, Health, 5.0f);
        // TODO: build FN and the node graph from the save data, then:
        BuildIndex();
    }

    void Tree::BuildIndex(){
        Index.clear();
        if(this->FN == nullptr) return;

        // A node with 2 parents is reachable by two paths, so the map doubles
        // as the visited set (insert fails if the name was already seen).
        std::vector<Node *> todo;

        auto enqueue = [&](Node *c){
            if(c != nullptr && Index.emplace(c->NodeName, c).second) todo.push_back(c);
        };

        for(int i = 0; i < MAX_CONECTING_NODES_FIRST_NODE; i++){
            enqueue(this->FN->Child[i]);
        }
        while(!todo.empty()){
            Node *curr = todo.back();
            todo.pop_back();
            for(int n = 0; n < MAX_CONECTING_NODES; n++){
                enqueue(curr->Child[n]);
            }
        }
    }

    bool Tree::GainSkill(const std::string &SkillName){
        auto it = Index.find(SkillName);
        if(it == Index.end()) return false;   // unknown skill

        Node *node = it->second;
        if(node->NT.PlayerHas()) return false; // already owned

        // Every non-null parent must be owned. Root-level nodes have no Node
        // parents (their parent is the FirstNode), so they are always available.
        for(int p = 0; p < MAX_CONECTING_NODES; p++){
            Node *par = node->Parents[p];
            if(par != nullptr && !par->NT.PlayerHas()) return false;
        }

        node->NT.PlayerGain();
        return true;
    }

    std::unordered_map<Stat_e, float> Tree::GetBonuses() const{
        // Index holds every node exactly once, so iterating it is a full walk
        // of the tree with no risk of double-counting a 2-parent node.
        std::unordered_map<Stat_e, float> totals;
        for(const auto &entry : Index){
            const NodeType &nt = entry.second->NT;
            if(nt.PlayerHas() && !nt.IsSpecial()){
                totals[nt.GetBonusStat()] += nt.GetBonusValue();
            }
        }
        return totals;
    }

    std::vector<ability *> Tree::GetOwnedAbilities() const{
        std::vector<ability *> owned;
        for(const auto &entry : Index){
            const NodeType &nt = entry.second->NT;
            if(nt.PlayerHas() && nt.IsSpecial() && nt.GetAbility() != nullptr){
                owned.push_back(nt.GetAbility());
            }
        }
        return owned;
    }

    int Tree::RefundSkill(const std::string &SkillName){
        auto it = Index.find(SkillName);
        if(it == Index.end()) return 0;       // unknown skill

        // Iterative so a deep tree can't overflow the call stack. Each node is
        // un-owned before its children are examined, and the PlayerHas() check
        // on pop stops a node reachable by two paths from being refunded twice.
        int points = 0;
        std::vector<Node *> todo;
        if(it->second->NT.PlayerHas()) todo.push_back(it->second);

        while(!todo.empty()){
            Node *curr = todo.back();
            todo.pop_back();
            if(!curr->NT.PlayerHas()) continue;   // already refunded via another path

            curr->NT.RefundNode();
            points += curr->NT.RefundPoints();

            for(int n = 0; n < MAX_CONECTING_NODES; n++){
                Node *child = curr->Child[n];
                // a child is refunded as soon as any one of its parents is refunded
                if(child != nullptr && child->NT.PlayerHas()) todo.push_back(child);
            }
        }
        return points;
    }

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
