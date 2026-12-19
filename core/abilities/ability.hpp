#ifndef H_ABILITY_H
#define H_ABILITY_H


class ability
{
private:
    std::string name;
public:
    ability(/* args */);
    virtual ~ability() = default;
    virtual void Use() = 0;
};

ability::ability(/* args */)
{
}

ability::~ability()
{
}


#endif