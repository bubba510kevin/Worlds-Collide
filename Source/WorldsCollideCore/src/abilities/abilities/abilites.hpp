#pragma once

#include "../ability.hpp"
#include "../../player/Player.hpp"
#include "string"
/**
 * put base abilites here 
 */
namespace Abilites
{
    typedef void (* DllUse)(PlayerNS::Player &Player);

    /**
     * this is the base class to load an ability from a DLL 
     */
    class ExtAbl : public ability
    {
    private:
        DllUse func;
        void *library; // OS handle of the loaded ability library
    public:
        ExtAbl (std::string DllPathC, std::string FuncNameC, std::string NameC);
        ~ExtAbl ();
        void Use(PlayerNS::Player &Player) override;
    };
    

    

} // namespace Abilites
