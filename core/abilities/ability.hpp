#ifndef H_ABILITY_H
#define H_ABILITY_H

#include <string>

class ability
{
private:
    std::string name;
public:
    ability(/* args */) = default;
    virtual ~ability() = default;
    virtual void Use() = 0;
};

#endif
