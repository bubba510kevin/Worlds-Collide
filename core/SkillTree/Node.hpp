#ifndef H_NODE_H
#define H_NODE_H


#include <string>
#include "../abilities/ability.hpp"// dependency

namespace SkillTree
{
    enum Stat_e{
        //damage
        Strength,
        Damage,
        CriticalDamage,
        CriticalChance,
        Mana,

        //defence
        Health,
        Defence,
        Posture
    };


    class NodeType
    {
    private:
        /* data */
    public:
        NodeType(/* args */);
        virtual ~NodeType() = default;
    };
    
    class SpecialNode : public NodeType
    {
    private:
        ability *abl;
    public:
        std::string GetAbilityName() const noexcept;
        SpecialNode(std::string AbilityName); // TODO
        ~SpecialNode();
    };
    


    class RegularNode : public NodeType
    {
    private:
        Stat_e StatType;
        float value;
    public:
        Stat_e GetStatType() const noexcept;
        float GetStatValue() const noexcept;
        RegularNode(/* args */);
        ~RegularNode();
    };
    

    
    


    


    constexpr int MAX_CONECTING_NODES = 2; // 3 because 0, 1, 2
    constexpr int MAX_CONECTING_NODES_FIRST_NODE = 4;

    struct Node
    {
        Node *Parents[MAX_CONECTING_NODES];
        Node *Child[MAX_CONECTING_NODES];
        std::string NodeName;
        NodeType NT;
        int refcount;
    };

    struct FirstNode
    {
        std::string NodeName;
        Node *Child[MAX_CONECTING_NODES_FIRST_NODE];
    };
    
    



} // namespace SkillTree


#endif