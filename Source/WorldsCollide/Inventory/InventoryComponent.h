#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WorldsCollideCore.h"
#include "InventoryComponent.generated.h"

/** A copy of one slot. Changing it does not change the inventory. */
USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	FString ItemId;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 Count = 0;
};

/**
 * Wraps the core library's player inventory.
 * Slots: 0-26 inventory, 27-30 armor, 31-39 hotbar, 40 offhand.
 */
UCLASS(ClassGroup = (WorldsCollide), meta = (BlueprintSpawnableComponent))
class WORLDSCOLLIDE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Registers an item ID such as "base:arrow". Call before adding it. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	static bool RegisterItem(const FString& ItemId, int32 MaxStack);

	/** Returns how many fit. Leave the rest in the world. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 AddItem(const FString& ItemId, int32 Count);

	/** False if the slot is empty or does not exist. */
	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool GetSlot(int32 Slot, FInventorySlot& OutSlot) const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool MoveStack(int32 To, int32 From);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SplitStack(int32 To, int32 From, int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool Consume(int32 Slot, int32 Amount = 1);

	/** Destroys the whole stack. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveStack(int32 Slot);

	virtual void BeginDestroy() override;

private:
	/** Creates the core player on first use; null if the core library is unavailable. */
	wc_player* GetPlayer() const;

	mutable wc_player* Player = nullptr;
};
