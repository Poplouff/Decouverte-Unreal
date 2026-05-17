#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Portal.generated.h"

class UStaticMeshComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class USceneComponent;
class Portal_dictionary;

UCLASS()
class MYPROJECT_API APortal : public AActor
{
	GENERATED_BODY()

public:
	APortal();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	int32 PortalId = -1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	int32 LinkedPortalId = -1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	APortal* LinkedPortal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	float ExitOffset = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal|Components")
	UTextureRenderTarget2D* PortalCaptureScene = nullptr;

	UFUNCTION(BlueprintCallable, Category = "Portal")
	FTransform GetTeleportTransform(const FTransform& ActorWorldTransform) const;

	UFUNCTION(BlueprintCallable, Category = "Portal")
	bool ConnectToPortal(int _OtherPortalId);

	UFUNCTION(BlueprintCallable, Category = "Portal")
	bool ConnectPortal();

	UFUNCTION(BlueprintCallable, Category = "Portal|Render")
	UTextureRenderTarget2D* GetCaptureRenderTarget() const;

	UFUNCTION(BlueprintCallable, Category = "Portal|Render")
	UTextureRenderTarget2D* GetOtherCaptureRenderTarget() const;

	UPROPERTY(Transient)
	UMaterialInstanceDynamic* PortalMID = nullptr;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal|Components")
	USceneComponent* Root = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal|Components")
	UStaticMeshComponent* PortalPlane = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal|Components")
	USceneCaptureComponent2D* Capture = nullptr;
};