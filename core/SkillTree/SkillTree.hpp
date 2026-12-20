#ifndef H_SKILLTREE_H
#define H_SKILLTREE_H
#include<string>
#include<unordered_map>
#include<vector>
#include "Node.hpp"
namespace SkillTree
{
    /*
        the SkillTree is done Except for the UI
    */
    /*
    *   the class that holds all skill trees
    *       master 
    *       world
    *       etc
    */
    class Tree
    {
    private:
        FirstNode *FN;
        std::string TreeName;
        std::unordered_map<std::string, Node *> Index; // NodeName -> Node, built at load

        void BuildIndex(); // call once after the node graph is fully linked

    public:
        // Returns true if the skill was gained. False if: unknown name, already
        // owned, or any of its parents is not owned yet.
        bool GainSkill(const std::string &SkillName);

        // Refunds the skill and every owned descendant (a child goes as soon as
        // any one of its parents is refunded). Returns total points refunded (5 per special, 1 per regular);
        // 0 if the skill is unknown or not owned.
        int RefundSkill(const std::string &SkillName);

        // Total stat bonus per stat from every owned regular node. Stats with
        // no owned nodes are absent from the map. Special nodes are not included.
        std::unordered_map<Stat_e, float> GetBonuses() const;

        // Ability pointers of every owned special node. The pointers are not
        // owned by the tree; don't delete them. Order is unspecified.
        std::vector<ability *> GetOwnedAbilities() const;
        Tree(void *Data); // Build the tree from the save data 
        ~Tree();
    };

} // namespace SkillTree



#endif