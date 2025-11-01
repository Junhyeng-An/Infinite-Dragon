// EffectItem.cpp
#include "EffectItem.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AEffectItem::AEffectItem()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
}

void AEffectItem::ActivateEffectItem()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
}

void AEffectItem::DeactivateEffectItem()
{
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
}

void AEffectItem::ApplyEffectToTarget(AActor* Target, TSubclassOf<UGameplayEffect> Effect,USoundBase* HitSound)
{
	UAbilitySystemComponent* AbilitySystem = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);

	if (!AbilitySystem)  return;
	FGameplayEffectContextHandle EffectContextHandle = AbilitySystem->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystem->MakeOutgoingSpec(Effect,1.f,EffectContextHandle);
	AbilitySystem->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());

	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
	}
	
	Destroy();
	
}