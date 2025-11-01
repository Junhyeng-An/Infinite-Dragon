// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "MainAttributeSet.generated.h"



#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
/**
 * 
 */
UCLASS()
class PP_API UMainAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UMainAttributeSet();
	ATTRIBUTE_ACCESSORS(ThisClass, Health);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth);
	ATTRIBUTE_ACCESSORS(ThisClass, Coin);
	ATTRIBUTE_ACCESSORS(ThisClass, Speed);
	ATTRIBUTE_ACCESSORS(ThisClass, Hit);
	
protected:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

	
	UPROPERTY(BlueprintReadOnly, Category = "Attribute" , ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);
	

	UPROPERTY(BlueprintReadOnly, Category = "Attribute" , ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attribute" , ReplicatedUsing = OnRep_Coin)
	FGameplayAttributeData Coin;
	UFUNCTION()
	void OnRep_Coin(const FGameplayAttributeData& OldValue);

	UPROPERTY(BlueprintReadOnly, Category = "Attribute" , ReplicatedUsing = OnRep_Speed)
	FGameplayAttributeData Speed;
	UFUNCTION()
	void OnRep_Speed(const FGameplayAttributeData& OldValue);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attribute" , ReplicatedUsing = OnRep_Hit)
	FGameplayAttributeData Hit;
	UFUNCTION()
	void OnRep_Hit(const FGameplayAttributeData& OldValue);
	
	
};
