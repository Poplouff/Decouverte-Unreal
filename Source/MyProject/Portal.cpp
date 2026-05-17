#include "Portal.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Portal_dictionary.h"

APortal::APortal()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    PortalPlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalPlane"));
    PortalPlane->SetupAttachment(Root);
    PortalPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderMesh.Succeeded())
    {
        PortalPlane->SetStaticMesh(CylinderMesh.Object);
    }
        
    PortalPlane->SetRelativeScale3D(FVector(1.0f, 1.0f, 0.02f));

    Capture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Capture2D"));
    Capture->SetupAttachment(Root);
    Capture->bCaptureEveryFrame = false;
    Capture->bCaptureOnMovement = false;

    Capture->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
}

void APortal::BeginPlay()
{
    Super::BeginPlay();
}


bool APortal::ConnectPortal()
{
    if (UPortal_dictionary* dict = GetWorld()->GetSubsystem<UPortal_dictionary>())
    {
        PortalId = dict->RegisterOrAssignId(this, PortalId);
        return true;
    }
    return false;
}

FTransform APortal::GetTeleportTransform(const FTransform& ActorWorldTransform) const
{
    if (UPortal_dictionary* dict = GetWorld()->GetSubsystem<UPortal_dictionary>())

    {
        FTransform OtherPortalTransform;

        APortal* OtherPortal = dict->GetPortal(LinkedPortalId);
        if (OtherPortal != nullptr)
        {
            dict->GetPortalTransform(LinkedPortalId, OtherPortalTransform);

            OtherPortalTransform.AddToTranslation(OtherPortal->GetActorForwardVector() * OtherPortal->ExitOffset);
            return OtherPortalTransform;
        }
    }

    return this->GetActorTransform();
}


bool APortal::ConnectToPortal(int _OtherPortalId)
{
    if (UPortal_dictionary* dict = GetWorld()->GetSubsystem<UPortal_dictionary>())
    {
        if (_OtherPortalId != -1) 
        {
            LinkedPortalId = _OtherPortalId;
        }

        APortal* portal = dict->GetPortal(LinkedPortalId);

        UMaterialInterface* BaseMat = PortalPlane->GetMaterial(0);  

        if (BaseMat)
        {
            UMaterialInstanceDynamic* Dyn = UMaterialInstanceDynamic::Create(BaseMat, this);
            PortalPlane->SetMaterial(0, Dyn);
            Dyn->SetTextureParameterValue(TEXT("PortalTexture"), portal->GetCaptureRenderTarget());
            return true;
        }
    }

    return false;
}


UTextureRenderTarget2D* APortal::GetCaptureRenderTarget() const
{
    return PortalCaptureScene;
}

UTextureRenderTarget2D* APortal::GetOtherCaptureRenderTarget() const
{
    if (UPortal_dictionary* dict = GetWorld()->GetSubsystem<UPortal_dictionary>())
    {
        return dict->GetPortal(LinkedPortalId)->GetCaptureRenderTarget();
    }
    return nullptr;
}
