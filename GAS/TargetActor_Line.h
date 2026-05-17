// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "GenericTeamAgentInterface.h"
#include "TargetActor_Line.generated.h"

/**
 * 
 */
UCLASS()
class ATargetActor_Line : public AGameplayAbilityTargetActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
public:
	ATargetActor_Line();
	void ConfigureTargetSetting(
		float NewTargetRange,
		float NewDetectionCylinderRadius,
		float NewTargetingInterval,
		FGenericTeamId OwnerTeamId,
		bool bShouldDrawDebug
	);

	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;
	FORCEINLINE virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void StartTargeting(UGameplayAbility* Ability) override;
	virtual void Tick(float DeltaTime) override;
	virtual void BeginDestroy() override;

private:
	UPROPERTY(Replicated)
	float TargetRange;
	
	UPROPERTY(Replicated)
	float DetectionCylinderRadius;
	
	UPROPERTY()
	float TargetingInterval;
	
	UPROPERTY(Replicated)
	FGenericTeamId TeamId;

	UPROPERTY()
	bool bDrawDebug;

	UPROPERTY(Replicated)
	const AActor* AvatarActor;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	FName LineFXLengthParamName = "Length";

	UPROPERTY(VisibleDefaultsOnly, Category = "Components")
	class USceneComponent* RootComp;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Components")
	class UNiagaraComponent* LazerVFX;

	UPROPERTY(VisibleDefaultsOnly, Category = "Components")
	class USphereComponent* TargetEndDetectionSphere;

	FTimerHandle PeriodicalTargetingTimerHandle;

	void DoTargetCheckAndReport();

	void UpdateTargetTrace();

	bool ShouldReportActorAsTarget(const AActor* ActorToCheck) const;
};
