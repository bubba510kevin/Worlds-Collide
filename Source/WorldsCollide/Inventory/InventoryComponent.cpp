#include "Inventory/InventoryComponent.h"

#include "CoreLibrary.h"

wc_player* UInventoryComponent::GetPlayer() const
{
	const FCoreLibrary* Library = FCoreLibrary::Get();
	if (!Player && Library)
	{
		Player = Library->PlayerCreate();
	}
	return Player;
}

bool UInventoryComponent::RegisterItem(const FString& ItemId, int32 MaxStack)
{
	const FCoreLibrary* Library = FCoreLibrary::Get();
	return Library && Library->ItemRegister(TCHAR_TO_UTF8(*ItemId), MaxStack) != 0;
}

int32 UInventoryComponent::AddItem(const FString& ItemId, int32 Count)
{
	wc_player* Handle = GetPlayer();
	return Handle ? FCoreLibrary::Get()->InventoryAdd(Handle, TCHAR_TO_UTF8(*ItemId), Count) : 0;
}

bool UInventoryComponent::GetSlot(int32 Slot, FInventorySlot& OutSlot) const
{
	OutSlot = FInventorySlot();
	wc_player* Handle = GetPlayer();
	char Id[WC_ITEM_ID_CAPACITY];
	int32 Count = 0;
	if (!Handle || !FCoreLibrary::Get()->InventoryGet(Handle, Slot, Id, &Count))
	{
		return false;
	}
	OutSlot.ItemId = UTF8_TO_TCHAR(Id);
	OutSlot.Count = Count;
	return true;
}

bool UInventoryComponent::MoveStack(int32 To, int32 From)
{
	wc_player* Handle = GetPlayer();
	return Handle && FCoreLibrary::Get()->InventoryMove(Handle, To, From) != 0;
}

bool UInventoryComponent::SplitStack(int32 To, int32 From, int32 Amount)
{
	wc_player* Handle = GetPlayer();
	return Handle && FCoreLibrary::Get()->InventorySplit(Handle, To, From, Amount) != 0;
}

bool UInventoryComponent::Consume(int32 Slot, int32 Amount)
{
	wc_player* Handle = GetPlayer();
	return Handle && FCoreLibrary::Get()->InventoryConsume(Handle, Slot, Amount) != 0;
}

bool UInventoryComponent::RemoveStack(int32 Slot)
{
	wc_player* Handle = GetPlayer();
	return Handle && FCoreLibrary::Get()->InventoryRemove(Handle, Slot) != 0;
}

void UInventoryComponent::BeginDestroy()
{
	if (Player)
	{
		FCoreLibrary::Get()->PlayerDestroy(Player);
		Player = nullptr;
	}
	Super::BeginDestroy();
}
