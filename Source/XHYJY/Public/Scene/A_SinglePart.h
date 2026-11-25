// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/DataType.h"
#include "GameFramework/Actor.h"
#include "A_SinglePart.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FDelegateRocketClick, AA_SinglePart*)

UCLASS()
class XHYJY_API AA_SinglePart : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AA_SinglePart();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void NotifyActorOnClicked(FKey ButtonPressed) override;

	UFUNCTION()
	virtual void NotifyActorOnInputTouchBegin(
		const ETouchIndex::Type FingerIndex) override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void InitMesh(UStaticMesh* Mesh, ERocketPartsType _RocketPartType, FString  _RocketPartName);

	FString GetSingleMeshName()
	{
		return RocketPartName;
	}
	
	ERocketPartsType GetSingleMeshType()
	{
		return RocketPartType;
	}

	UStaticMesh* GetStaticMesh()
	{
		return RocketDispatchMesh->GetStaticMesh();
	}

	void AbleRotatorSelf();
	
	void AbleUpSelf();
	
protected:

	ERocketPartsType RocketPartType = ERocketPartsType::ERP_None;

	FString  RocketPartName;

	bool bAbleRotator = false;
	bool bAbleUp = false;
public:
	
	
	UPROPERTY()
	UStaticMeshComponent* RocketDispatchMesh;
	
	FDelegateRocketClick OnRocketClick;
};
