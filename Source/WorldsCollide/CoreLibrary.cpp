#include "CoreLibrary.h"

#include "HAL/PlatformProcess.h"
#include "Misc/Paths.h"

namespace
{
	bool Load(FCoreLibrary& Library)
	{
#if PLATFORM_WINDOWS
		const TCHAR* Folder = TEXT("Win64");
		const TCHAR* Extension = TEXT("dll");
#elif PLATFORM_MAC
		const TCHAR* Folder = TEXT("Mac");
		const TCHAR* Extension = TEXT("dylib");
#else
		const TCHAR* Folder = TEXT("Linux");
		const TCHAR* Extension = TEXT("so");
#endif
#if UE_BUILD_SHIPPING
		const TCHAR* Config = TEXT("Release");
#else
		const TCHAR* Config = TEXT("Debug");
#endif
		const FString Path = FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectDir(), TEXT("Binaries/Core"),
			Folder, FString::Printf(TEXT("WorldsCollide.Core.%s.%s"), Config, Extension)));

		// Never freed: objects may still call into it while the game shuts down.
		void* Handle = FPlatformProcess::GetDllHandle(*Path);
		if (!Handle)
		{
			UE_LOG(LogTemp, Error, TEXT("Could not load %s. Run build.py first."), *Path);
			return false;
		}

#define WC_LOAD(Member, Name) \
		Library.Member = reinterpret_cast<decltype(Library.Member)>(FPlatformProcess::GetDllExport(Handle, TEXT(#Name))); \
		if (!Library.Member) \
		{ \
			UE_LOG(LogTemp, Error, TEXT("%s is missing %s"), *Path, TEXT(#Name)); \
			return false; \
		}

		WC_LOAD(ApiVersion, wc_core_api_version)
		WC_LOAD(TreeCreate, wc_tree_create)
		WC_LOAD(TreeDestroy, wc_tree_destroy)
		WC_LOAD(GainSkill, wc_tree_gain_skill)
		WC_LOAD(RefundSkill, wc_tree_refund_skill)
		WC_LOAD(GetBonuses, wc_tree_get_bonuses)
		WC_LOAD(ItemRegister, wc_item_register)
		WC_LOAD(PlayerCreate, wc_player_create)
		WC_LOAD(PlayerDestroy, wc_player_destroy)
		WC_LOAD(InventoryAdd, wc_inventory_add)
		WC_LOAD(InventoryGet, wc_inventory_get)
		WC_LOAD(InventoryMove, wc_inventory_move)
		WC_LOAD(InventorySplit, wc_inventory_split)
		WC_LOAD(InventoryConsume, wc_inventory_consume)
		WC_LOAD(InventoryRemove, wc_inventory_remove)
#undef WC_LOAD

		if (Library.ApiVersion() != WC_CORE_API_VERSION)
		{
			UE_LOG(LogTemp, Error, TEXT("%s has the wrong API version. Rebuild it with build.py."), *Path);
			return false;
		}
		return true;
	}
}

const FCoreLibrary* FCoreLibrary::Get()
{
	static FCoreLibrary Library;
	static const bool bLoaded = Load(Library);
	return bLoaded ? &Library : nullptr;
}
