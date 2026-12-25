#include "UI/AegisArt.h"
#include "Components/Button.h"
#include "Data/CharacterData.h"
#include "Engine/Texture2D.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"

namespace AegisArt
{
    // UMG brushes own the active textures. Unused screens can be collected by GC.
    static UTexture2D* Load(const TCHAR* RelativePath)
    {
        static TMap<FString, TWeakObjectPtr<UTexture2D>> Cache;
        check(IsInGameThread());
        const FString Key(RelativePath);
        if (const auto* Ref = Cache.Find(Key))
        {
            // A missing file should not cause disk retries on every unit spawn.
            if (!Ref->IsStale()) return Ref->Get();
        }
        const FString Filename = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Aegis"), Key);
        UTexture2D* Texture = FImageUtils::ImportFileAsTexture2D(Filename);
        Cache.Add(Key, Texture);
        return Texture;
    }

    UTexture2D* HallBackground()
    {
        return Load(TEXT("UI/Hall/T_HallBg.png"));
    }

    void StyleButton(UButton* Button)
    {
        if (!Button) return;
        UTexture2D* Normal = Load(TEXT("UI/Hall/T_Btn_Nor.png"));
        UTexture2D* Hover = Load(TEXT("UI/Hall/T_Btn_Hor.png"));
        UTexture2D* Press = Load(TEXT("UI/Hall/T_Btn_Press.png"));
        if (!Normal || !Hover || !Press) return;

        // Preserve layout, padding, disabled state and the original click sounds.
        FButtonStyle Style = Button->WidgetStyle;
        auto SetFace = [](FSlateBrush& Brush, UTexture2D* Face)
        {
            Brush.SetResourceObject(Face);
            Brush.DrawAs = ESlateBrushDrawType::Box;
            Brush.Margin = FMargin(0.05f, 0.20f);
            Brush.TintColor = FSlateColor(FLinearColor::White);
        };
        SetFace(Style.Normal, Normal);
        SetFace(Style.Hovered, Hover);
        SetFace(Style.Pressed, Press);
        Button->SetStyle(Style);
    }

    UTexture2D* TowerIcon(const FCharacterData* Data, UTexture2D* Fallback)
    {
        if (!Data) return Fallback;
        const FString Path = Data->CharacterBlueprintKey.ToSoftObjectPath().GetAssetPathString();
        UTexture2D* Icon = nullptr;
        if (Path == TEXT("/Game/Character/Towers/Alice/BP/Alice_BP.Alice_BP_C"))
            Icon = Load(TEXT("Towers/Alice/T_Icon.png"));
        else if (Path == TEXT("/Game/Character/Towers/Cannon/BP/Cannon_BP.Cannon_BP_C"))
            Icon = Load(TEXT("Towers/Cannon/T_Icon.png"));
        else if (Path == TEXT("/Game/Character/Towers/Ball/BP/Ball_BP.Ball_BP_C"))
            Icon = Load(TEXT("Towers/Ball/T_Icon.png"));
        return Icon ? Icon : Fallback;
    }

    UTexture2D* SkillIcon(const FSkillData& Data)
    {
        UTexture2D* Icon = nullptr;
        if (const UClass* Bullet = Data.BulletClass.Get())
        {
            const FString Path = Bullet->GetPathName();
            if (Path == TEXT("/Game/Character/Towers/Alice/BP/AliceBullet.AliceBullet_C"))
                Icon = Load(TEXT("Skills/Character/T_Skill_Alice.png"));
            else if (Path == TEXT("/Game/Character/Towers/Cannon/BP/Cannon_Bullet.Cannon_Bullet_C"))
                Icon = Load(TEXT("Skills/Character/T_Skill_Cannon.png"));
            else if (Path == TEXT("/Game/Character/Towers/Ball/BP/Ball_Line.Ball_Line_C"))
                Icon = Load(TEXT("Skills/Character/T_Skill_Ball.png"));
            else if (Path == TEXT("/Game/Character/Monster/LittleMonster/LittleMonster1/BP/LittleMonster1_Bullet.LittleMonster1_Bullet_C"))
                Icon = Load(TEXT("Skills/Character/T_Skill_Scout.png"));
        }
        return Icon ? Icon : Data.Icon.LoadSynchronous();
    }

    UTexture2D* MapMarker(const FCharacterData& Data)
    {
        UTexture2D* Marker = nullptr;
        if (Data.Team == ETeam::BLUE)
            Marker = Load(TEXT("UI/Game/T_Pip_Monster.png"));
        else if (Data.Team == ETeam::RED)
            Marker = Load(Data.bIsMainTower ? TEXT("UI/Game/T_Pip_Keep.png") : TEXT("UI/Game/T_Pip_Tower.png"));
        return Marker ? Marker : Data.Icon.LoadSynchronous();
    }
}
