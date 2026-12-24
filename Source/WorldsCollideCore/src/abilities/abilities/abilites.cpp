#include "abilites.hpp"
#include "../../player/Player.hpp"

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #define NOMINMAX
  #include <windows.h>
#else
  #include <dlfcn.h>
#endif


namespace Abilites
{


    /**
     * put all abilites in the base game in this namespace
     * you might need to put the logic in the unreal section and just inhrite the ability
     */

    /**
     * this is unsafe code because it is executing arb code,
     * but the worlds component of this is build around modular worlds 
     * so rip
     */
    ExtAbl::ExtAbl(std::string DllPathC, std::string FuncNameC, std::string NameC)
        : func(nullptr), library(nullptr)
    {
        this->name = NameC;
#ifdef _WIN32
        HMODULE hDll = LoadLibraryA(DllPathC.c_str());
        if (hDll) this->func = reinterpret_cast<DllUse>(GetProcAddress(hDll, FuncNameC.c_str()));
        this->library = hDll;
#else
        this->library = dlopen(DllPathC.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (this->library) this->func = reinterpret_cast<DllUse>(dlsym(this->library, FuncNameC.c_str()));
#endif
    }

    ExtAbl::~ExtAbl()
    {
        if (!this->library) return;
#ifdef _WIN32
        FreeLibrary(static_cast<HMODULE>(this->library));
#else
        dlclose(this->library);
#endif
    }

    void ExtAbl::Use(PlayerNS::Player &Player){
        if (this->func) this->func(Player); // does nothing if loading failed
    }

} // namespace Abilites