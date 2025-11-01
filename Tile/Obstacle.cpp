// Obstacle.cpp
#include "Obstacle.h"
#include "Components/StaticMeshComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PP/Character/MainCharacter.h"

AObstacle::AObstacle()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
}

void AObstacle::ActivateObstacle()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
}

void AObstacle::DeactivateObstacle()
{
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
}

void AObstacle::ApplyEffectToTarget(AActor* Target, TSubclassOf<UGameplayEffect> Effect, USoundBase* HitSound)
{
	UAbilitySystemComponent* AbilitySystem = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);

	//Effect
	if (!AbilitySystem)  return;
	FGameplayEffectContextHandle EffectContextHandle = AbilitySystem->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystem->MakeOutgoingSpec(Effect,1.f,EffectContextHandle);
	AbilitySystem->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());

	//Sound
	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
	}

	Destroy();

	//Animation
	Cast<AMainCharacter>(Target)->Hit_Montage();

	
}