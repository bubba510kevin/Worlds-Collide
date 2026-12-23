#include "Node.hpp"


namespace SkillTree
{
    
    NodeType::NodeType(NodeKind k, Stat_e stat, float value, ability *abl)
        : PlayerHasF(false), Kind(k), BonusStat(stat), BonusValue(value), Ability(abl) {}

    ability *NodeType::GetAbility() const noexcept{
        return Ability;
    }

    bool NodeType::IsSpecial() const noexcept{
        return Kind == NodeKind::Special;
    }

    Stat_e NodeType::GetBonusStat() const noexcept{
        return BonusStat;
    }

    float NodeType::GetBonusValue() const noexcept{
        return BonusValue;
    }

    int NodeType::RefundPoints() const noexcept{
        return Kind == NodeKind::Special ? SPECIAL_NODE_POINTS : REGULAR_NODE_POINTS;
    }

    bool NodeType::PlayerHas() const noexcept{
        return this->PlayerHasF;
    }

    void NodeType::PlayerGain() noexcept{
        PlayerHasF = true;
    }

    void NodeType::RefundNode() noexcept{
        PlayerHasF = false;
    }


} // namespace SkillTree
