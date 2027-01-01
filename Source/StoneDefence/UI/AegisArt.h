#pragma once

#include "CoreMinimal.h"

class UButton;
class UTexture2D;
struct FCharacterData;
struct FSkillData;

// Presentation only. Never put a transient texture into a save slot or a data table.
namespace AegisArt
{
    UTexture2D* Load(const TCHAR* RelativePath);
    void StyleButton(UButton* Button);
    UTexture2D* TowerIcon(const FCharacterData* Data, UTexture2D* Fallback);
    UTexture2D* SkillIcon(const FSkillData& Data);
    UTexture2D* MapMarker(const FCharacterData& Data);
}
