// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CombatantCharacter.h"
#include "LockOn/LockOnTarget.h"
#include "EnemyCharacter.generated.h"

/**
 * 
 */
UCLASS()
class ACTIONPORTFOLIO_API AEnemyCharacter : public ACombatantCharacter, public ILockOnTarget
{
	GENERATED_BODY()
	AEnemyCharacter();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	virtual void OnGroggy(bool bIsGroggy) override;

	//LockOn
	UPROPERTY(VisibleAnywhere, Category = "Scene")
	USceneComponent* LockOnPoint;
	UPROPERTY(VisibleAnywhere, Category = "Scene")
	UMeshComponent* LockOnPointMesh;

	virtual void OnLockedOn_Implementation() override;
	virtual void OnLockReleased_Implementation() override;
	virtual FVector GetLockOnPointLocation_Implementation() const override;


	/*DefaultMaterial <--> GroggyMaterial*/
	UPROPERTY(EditAnywhere, Category = "Material")
	UMaterialInterface* DefaultMaterial;

	UPROPERTY(EditAnywhere, Category = "Material")
	UMaterialInterface* GroggyMaterial;

public:
	//AttackTestCode
	UPROPERTY(EditAnywhere)
	float AttackInterval = 3.f;

	FTimerHandle AttackTimerHandle;

	UFUNCTION()
	void StartTestAttack();

	void TestAttack();

	UFUNCTION()
	void StopTestAttack();

};
