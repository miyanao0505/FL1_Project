// Fill out your copyright notice in the Description page of Project Settings.


#include "GoalVolume.h"

#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AGoalVolume::AGoalVolume()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GoalBox = CreateDefaultSubobject<UBoxComponent>(TEXT("GoalBox"));
	SetRootComponent(GoalBox);

	// 半サイズ。実際のサイズは400 x 400 x 300 cm
	GoalBox->InitBoxExtent(FVector(200.0f, 200.0f, 150.0f));
	
	// 物理趣味レーションを行わず、DverLap判定だけに使う
	GoalBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GoalBox->SetCollisionObjectType(ECC_WorldDynamic);

	// Pawnだけを検出する
	GoalBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	GoalBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	GoalBox->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void AGoalVolume::BeginPlay()
{
	Super::BeginPlay();

	GoalBox->OnComponentBeginOverlap.AddDynamic(this, &AGoalVolume::OnGoalBeginOverlap);
	
	// BeginPlay時点ですでに重なっているActorも確認する
	TArray<AActor*> OverlappingActors;
	GoalBox->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		TryReachGoal(Actor);
	}
}

void AGoalVolume::OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) 
{
	TryReachGoal(OtherActor);
}

void AGoalVolume::TryReachGoal(AActor* OtherActor) 
{
	// ゴール済みなら再実行しない
	if (bGoalReached || !IsValid(OtherActor))
	{
		return;
	}

	// シングルプレイの操作中Pawnだけを対象にする
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

	if (OtherActor != PlayerPawn)
	{
		return;
	}

	bGoalReached = true;

	UE_LOG(LogTemp, Log, TEXT("Goal reached: %s"), *GetName());

	// ゴール後の処理はここから↓
}

// Called every frame
void AGoalVolume::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

#if ENABLE_DRAW_DEBUG
	if (bShowDebug && GoalBox) 
	{
		const FColor Color = bGoalReached ? FColor::Yellow : FColor::Green;

		DrawDebugBox(
			GetWorld(),
			GoalBox->GetComponentLocation(), // 中心
			GoalBox->GetScaledBoxExtent(), // Scale反映済みの半サイズ
			GoalBox->GetComponentQuat(), // ワールド回転
			Color,
			false,
			0.f,
			0,
			2.f
		);
	}

#endif
}

