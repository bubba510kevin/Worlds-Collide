#pragma once

#include<string>
#include "../SkillTree/SkillTree.hpp"
#include "../inventory/inventory.hpp"

namespace PlayerNS
{
    /** 
     * These are all player stats 
     * **/
    struct Player_stats
    {
        float Strength;
        float Damage;
        float CriticalDamage;
        float CriticalChance; 

        unsigned int mana;

        float Health;
        float Defence;
        float Posture;
    };

    /**
     * these sats can change without a level up 
     * or change of skill points
     */
    struct Var_Player_Stats
    {
        unsigned int mana;
        float Health;
        float Posture;
    };
    
    
    
    class Player
    {
    private:
        SkillTree::Tree *MasterTree;
        SkillTree::Tree *WorldTree;
        SkillTree::Tree *LineageTree;
        Player_stats max;
        Var_Player_Stats current;
        inventory Inventory;
        float CalculateEHP();
    public:
        Player(/* args */);
        ~Player();
        void SubtractHealth(float damage);
        inventory &GetInventory() noexcept { return Inventory; }
        
    };
    
    
    


} // namespace Player
