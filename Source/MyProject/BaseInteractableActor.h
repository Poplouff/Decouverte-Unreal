// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractionInterface.h"
#include "BaseInteractableActor.generated.h"

UCLASS()
class MYPROJECT_API ABaseInteractableActor : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseInteractableActor();

	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual bool CanInteract_Implementation() const override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	bool bIsEnabled = true;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
