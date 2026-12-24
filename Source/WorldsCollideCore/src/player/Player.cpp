#include "Player.hpp"

namespace PlayerNS
{

    Player::Player()
        : MasterTree(nullptr), WorldTree(nullptr), LineageTree(nullptr), max{}, current{} {}

    // The trees are not owned yet: nothing creates them here.
    Player::~Player() = default;

    float Player::CalculateEHP(){
        return current.Health * (1 + (max.Defence  / 100));
    }

    void Player::SubtractHealth(float d){
        
        current.Health -= d / (1 + (max.Defence / 100));
        return;
    }
} // namespace PlayerNS
