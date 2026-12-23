#pragma once

#include <string>

namespace PlayerNS { class Player; } // forward declaration avoids an include cycle


/**
 * figure out a way to point use at the Dll
 */

class ability
{
private:

protected:
    std::string name;
public:
    ability(/* args */) = default;
    virtual ~ability() = default;
    
    /** fill in the UI code here, preform raytracing to find the target, subtract from player mana, 
     and subtract from target health **/
    virtual void Use(PlayerNS::Player &Player) = 0;
};
