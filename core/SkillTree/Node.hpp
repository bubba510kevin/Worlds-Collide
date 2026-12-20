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


    enum class NodeKind { Regular, Special };

    constexpr int REGULAR_NODE_POINTS = 1;
    constexpr int SPECIAL_NODE_POINTS = 5;

    class NodeType
    {
    private:
        bool PlayerHasF;
        NodeKind Kind;
        Stat_e BonusStat;    // only meaningful for Regular nodes
        float BonusValue;
        ability *Ability;    // only meaningful for Special nodes; NOT owned by the node
    public:
        explicit NodeType(NodeKind k = NodeKind::Regular, Stat_e stat = Strength,
                          float value = 0.0f, ability *abl = nullptr);
        virtual ~NodeType() = default;
        ability *GetAbility() const noexcept;
        bool IsSpecial() const noexcept;
        Stat_e GetBonusStat() const noexcept;
        float GetBonusValue() const noexcept;
        int RefundPoints() const noexcept; // 5 for special, 1 for regular
        bool PlayerHas() const noexcept;
        void PlayerGain() noexcept;
        void RefundNode() noexcept;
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