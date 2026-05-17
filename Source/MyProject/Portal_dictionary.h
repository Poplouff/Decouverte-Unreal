#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Portal_dictionary.generated.h"

class APortal;

UCLASS()
class MYPROJECT_API UPortal_dictionary : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    int32 RegisterOrAssignId(APortal* p_Portal, int32 DesiredId);
    void Unregister(APortal* p_Portal, int32 Id);
    APortal* GetPortal(int32 Id) const;
    bool GetPortalTransform(int32 Id, FTransform& OutTransform) const;

private:
    TMap<int32, TWeakObjectPtr<APortal>> Portals;
    int32 NextId = 1;

    int32 AllocateFreeId();
};