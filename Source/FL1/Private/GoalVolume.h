// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GoalVolume.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class AGoalVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGoalVolume();

	virtual void Tick(float DeltaTime) override;

	// 他のC++クラスからゴール状態を取得できる
	UFUNCTION(BlueprintPure, Category = "Goal")
	bool IsGoalReached() const { return bGoalReached; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// 判定領域。サイズはコンポーネントのBox Extentで設定する
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Goal")
	TObjectPtr<UBoxComponent> GoalBox;

	// エディター上で確認できるが、直接変更はさせない
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Goal")
	bool bGoalReached = false;

	// 配置したActorごとに切り替え可能
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Goal|Debug")
	bool bShowDebug = true;

private:	

	UFUNCTION()
	void OnGoalBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	void TryReachGoal(AActor* OtherActor);
	
};
