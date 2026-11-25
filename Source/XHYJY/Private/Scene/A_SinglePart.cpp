// Fill out your copyright notice in the Description page of Project Settings.


#include "Scene/A_SinglePart.h"
#include "GM/VDPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Manager/ResourceManager.h"
#include "Manager/SceneManager.h"


// Sets default values
AA_SinglePart::AA_SinglePart()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RocketDispatchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RocketDispatchMesh"));
	SetRootComponent(RocketDispatchMesh);
}

// Called when the game starts or when spawned
void AA_SinglePart::BeginPlay()
{
	Super::BeginPlay();
	
}

void AA_SinglePart::NotifyActorOnClicked(FKey ButtonPressed)
{
	AVDPawn* MyPawn = nullptr;
	MyPawn = Cast<AVDPawn>(UGameplayStatics::GetPlayerPawn(this, 0));
	if(MyPawn->SceneManager->GetSelectable())
	{
		Super::NotifyActorOnClicked(ButtonPressed);
		OnRocketClick.Broadcast(this);
		MyPawn->SceneManager->SetSelectable(false);
	}
}

void AA_SinglePart::NotifyActorOnInputTouchBegin(
	const ETouchIndex::Type FingerIndex)
{
	UE_LOG(LogTemp, Warning, TEXT("触摸到了火箭部件"));

	AVDPawn* Pawn = Cast<AVDPawn>(
		UGameplayStatics::GetPlayerPawn(this, 0));

	if (!IsValid(Pawn) || !IsValid(Pawn->SceneManager) ||
		!Pawn->SceneManager->GetSelectable())
	{
		return;
	}

	Super::NotifyActorOnInputTouchBegin(FingerIndex);

	Pawn->SceneManager->SetSelectable(false);
	OnRocketClick.Broadcast(this);
}


// Called every frame
void AA_SinglePart::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(bAbleRotator)
	{
		FRotator NewRotator = FRotator(GetActorRotation().Pitch + 3, GetActorRotation().Yaw, GetActorRotation().Roll);
		SetActorRotation(NewRotator);
		if(GetActorRotation().Pitch > 89)
		{
			SetActorRotation(FRotator(90, GetActorRotation().Yaw, GetActorRotation().Roll));
			bAbleRotator = false;
		}
	}

	if(bAbleUp)
	{
		FVector NewLocation = FVector(GetActorLocation().X, GetActorLocation().Y, GetActorLocation().Z + 12);
		SetActorLocation(NewLocation);
		if(GetActorLocation().Z > 1199)
		{
			SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, 1200));
			bAbleUp = false;
			
		}
	}
}

void AA_SinglePart::InitMesh(UStaticMesh* Mesh, ERocketPartsType _RocketPartType, FString _RocketPartName)
{
	RocketDispatchMesh->SetStaticMesh(Mesh);
	RocketPartType = _RocketPartType;
	RocketPartName = _RocketPartName;
}

void AA_SinglePart::AbleRotatorSelf()
{
	bAbleRotator = true;
}

void AA_SinglePart::AbleUpSelf()
{
	bAbleUp = true;
}



