// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/GameUI/UMG/Core/UI_Slot.h"
#include "UI_InventorySlot.generated.h"

class UImage;
class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class STONEDEFENCE_API UUI_InventorySlot : public UUI_Slot
{
	GENERATED_BODY()

	friend class UUI_Inventory;

	//Towers Prepare Building Number;
	UPROPERTY(meta = (BindWidget))
	UTextBlock *TowersPBNumber;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_ICODragDrog> ICODragDrogClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_TowerTip> TowerTipClass;

public:
	virtual void NativeConstruct() override;
	//Tick
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	virtual void OnClickedWidget();

	UFUNCTION(BlueprintCallable,BlueprintPure,Category = Tip)
	UWidget *GetTowerTip();

	void UpdateUI();

	FBuildingTower &GetBuildingTower();

	void ClearSlot();
private:
    UPROPERTY(Transient)
    TObjectPtr<class UTextBlock> Price;


	UTexture2D* GetTowerIcon();
	void UpdateTowersBuildingInfo();
	
protected:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent);
};
