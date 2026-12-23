#include "Player.hpp"

namespace PlayerNS
{

    float Player::CalculateEHP(){
        return current.Health * (1 + (max.Defence  / 100));
    }

    void Player::SubtractHealth(float d){
        
        current.Health -= d / (1 + (max.Defence / 100));
        return;
    }
} // namespace PlayerNS
