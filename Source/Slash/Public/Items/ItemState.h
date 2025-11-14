#pragma once
UENUM(BlueprintType)
enum class EItemState : uint8
{
	EIS_Unoccupied,
	EIS_Overlapping,
	EIS_Equipped,
};