#pragma once
#include "UI/AegisArt.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/ButtonSlot.h"
#include "Engine/Texture2D.h"

namespace WatchUI
{
    inline const FLinearColor Gold(.91f,.65f,.29f);
    inline const FLinearColor Jade(.29f,.9f,.78f);
    inline const FLinearColor Ink(.005f,.015f,.022f,.92f);

    inline void Place(UWidget* Widget, FVector2D Anchor, FVector2D Offset, FVector2D Size, int32 Z = 0)
    {
        auto* Layout = Widget ? Cast<UCanvasPanelSlot>(Widget->Slot) : nullptr;
        if (!Layout) return;
        Layout->SetAutoSize(false);
        Layout->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
        Layout->SetAlignment(Anchor);
        Layout->SetPosition(Offset);
        Layout->SetSize(Size);
        Layout->SetZOrder(Z);
    }

    inline UImage* Image(UCanvasPanel* Canvas, const TCHAR* Path, FVector2D Anchor, FVector2D Offset,
        FVector2D Size, int32 Z, FLinearColor Tint = FLinearColor::White)
    {
        auto* Item = NewObject<UImage>(Canvas);
        auto* Layout = Canvas->AddChildToCanvas(Item);
        if (Path) Item->SetBrushFromTexture(AegisArt::Load(Path));
        Item->SetColorAndOpacity(Tint);
        Item->SetVisibility(ESlateVisibility::HitTestInvisible);
        Place(Item, Anchor, Offset, Size, Z);
        if (Size.IsZero())
        {
            Layout->SetAnchors(FAnchors(0,0,1,1));
            Layout->SetOffsets(FMargin(0));
        }
        return Item;
    }

    inline void Style(UTextBlock* Text, float Size, FLinearColor Color, int32 Spacing = 0)
    {
        FSlateFontInfo Font = Text->GetFont();
        Font.Size = Size;
        Font.LetterSpacing = Spacing;
        Font.TypefaceFontName = TEXT("Regular");
        Text->SetFont(Font);
        Text->SetColorAndOpacity(FSlateColor(Color));
        Text->SetShadowOffset(FVector2D(0, 2));
        Text->SetShadowColorAndOpacity(FLinearColor(0,0,0,.85f));
        Text->SetVisibility(ESlateVisibility::HitTestInvisible);
    }

    inline UTextBlock* Label(UCanvasPanel* Canvas, const TCHAR* Value, FVector2D Anchor, FVector2D Offset,
        FVector2D Size, float Points, FLinearColor Color, int32 Spacing = 0)
    {
        auto* Item = NewObject<UTextBlock>(Canvas);
        Canvas->AddChildToCanvas(Item);
        Place(Item, Anchor, Offset, Size, 2);
        Item->SetJustification(ETextJustify::Center);
        Item->SetText(FText::FromString(Value));
        Style(Item, Points, Color, Spacing);
        return Item;
    }

    inline void Button(UButton* Target, const TCHAR* Caption)
    {
        AegisArt::StyleButton(Target);
        Target->SetToolTipText(FText::GetEmpty());
        Target->SetBackgroundColor(FLinearColor::White);
        Target->SetColorAndOpacity(FLinearColor::White);
        auto* Text = Cast<UTextBlock>(Target->GetContent());
        if (!Text)
        {
            Text = NewObject<UTextBlock>(Target);
            Target->SetContent(Text);
        }
        Text->SetText(FText::FromString(Caption));
        Style(Text, 21, FLinearColor(1,.87f,.59f), 85);
        if (auto* Box = Cast<UVerticalBoxSlot>(Target->Slot))
        {
            Box->SetPadding(FMargin(0,6));
            Box->SetSize(ESlateSizeRule::Fill);
        }
        if (auto* ContentSlot = Cast<UButtonSlot>(Text->Slot))
        {
            ContentSlot->SetHorizontalAlignment(HAlign_Center);
            ContentSlot->SetVerticalAlignment(VAlign_Center);
        }
    }

    inline void IconButton(UButton* Target, const TCHAR* Path)
    {
        auto* Texture = AegisArt::Load(Path);
        if (!Texture) return;
        FButtonStyle Style = Target->GetStyle();
        for (auto* Face : {&Style.Normal, &Style.Hovered, &Style.Pressed})
        {
            Face->SetResourceObject(Texture);
            Face->DrawAs = ESlateBrushDrawType::Image;
            Face->TintColor = FSlateColor(FLinearColor::White);
        }
        Style.Hovered.TintColor = FSlateColor(FLinearColor(1.4f,1.25f,.94f));
        Style.Pressed.TintColor = FSlateColor(FLinearColor(.6f,.65f,.62f));
        Target->SetBackgroundColor(FLinearColor::White);
        Target->SetStyle(Style);
    }
}
