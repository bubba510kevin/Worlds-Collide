#include "Skills/SkillTreeComponent.h"

#include "CoreLibrary.h"

static_assert(static_cast<int>(ESkillStat::Posture) + 1 == WC_STAT_COUNT,
	"ESkillStat must match the core's Stat_e");

wc_tree* USkillTreeComponent::GetTree() const
{
	const FCoreLibrary* Library = FCoreLibrary::Get();
	if (!Tree && Library)
	{
		Tree = Library->TreeCreate();
	}
	return Tree;
}

bool USkillTreeComponent::GainSkill(const FString& SkillName)
{
	wc_tree* Handle = GetTree();
	return Handle && FCoreLibrary::Get()->GainSkill(Handle, TCHAR_TO_UTF8(*SkillName)) != 0;
}

int32 USkillTreeComponent::RefundSkill(const FString& SkillName)
{
	wc_tree* Handle = GetTree();
	return Handle ? FCoreLibrary::Get()->RefundSkill(Handle, TCHAR_TO_UTF8(*SkillName)) : 0;
}

TMap<ESkillStat, float> USkillTreeComponent::GetBonuses() const
{
	TMap<ESkillStat, float> Result;
	if (wc_tree* Handle = GetTree())
	{
		float Values[WC_STAT_COUNT];
		uint8 Present[WC_STAT_COUNT];
		FCoreLibrary::Get()->GetBonuses(Handle, Values, Present);
		for (int32 Index = 0; Index < WC_STAT_COUNT; ++Index)
		{
			if (Present[Index])
			{
				Result.Add(static_cast<ESkillStat>(Index), Values[Index]);
			}
		}
	}
	return Result;
}

void USkillTreeComponent::BeginDestroy()
{
	if (Tree)
	{
		FCoreLibrary::Get()->TreeDestroy(Tree);
		Tree = nullptr;
	}
	Super::BeginDestroy();
}
