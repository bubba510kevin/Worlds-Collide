#ifndef H_PLAYER_H
#define H_PLAYER_H

#include<string>
#include "../SkillTree/SkillTree.hpp"

namespace PlayerNS
{
    
    class Player
    {
    private:
        SkillTree::Tree *MasterTree;
        SkillTree::Tree *WorldTree;
        SkillTree::Tree *LineageTree;
        
    public:
        Player(/* args */);
        ~Player();
    };
    
    Player::Player(/* args */)
    {
    }
    
    Player::~Player()
    {
    }
    


} // namespace Player


#endif