#include "Portal_dictionary.h"
#include "Portal.h"

int32 UPortal_dictionary::AllocateFreeId()
{
    while (true)
    {
        TWeakObjectPtr<APortal>* Existing = Portals.Find(NextId);
        if (!Existing || !Existing->IsValid())
        {
            return NextId++;
        }
        NextId++;
    }
}

//assigne le portail dans le tableau
int32 UPortal_dictionary::RegisterOrAssignId(APortal* p_Portal, int32 DesiredId)
{
    if (!p_Portal) return -1;

    //check si besoin d'assigner un autre ID ou non
    if (DesiredId > 0)
    {
        if (TWeakObjectPtr<APortal>* ExistingPortal = Portals.Find(DesiredId))
        {
            if (ExistingPortal->IsValid() && ExistingPortal->Get() != p_Portal)
            {
                const int32 NewId = AllocateFreeId();
                Portals.Add(NewId, p_Portal);
                return NewId;
            }
        }

        Portals.Add(DesiredId, p_Portal);
        NextId = FMath::Max(NextId, DesiredId + 1);
        return DesiredId;
    }

    //assigne un autre id car celui demandé ne passe pas
    const int32 Assigned = AllocateFreeId();
    Portals.Add(Assigned, p_Portal);
    return Assigned;
}

void UPortal_dictionary::Unregister(APortal* p_Portal, int32 Id)
{
    if (TWeakObjectPtr<APortal>* Existing = Portals.Find(Id))
    {
        if (!Existing->IsValid() || Existing->Get() == p_Portal)
        {
            Portals.Remove(Id);
        }
    }
}

APortal* UPortal_dictionary::GetPortal(int32 Id) const
{
    const TWeakObjectPtr<APortal>* Found = Portals.Find(Id);

    if (Found && Found->IsValid()) {
        return Found->Get();
    }
    return nullptr;
}

bool UPortal_dictionary::GetPortalTransform(int32 Id, FTransform& OutTransform) const
{
    if (APortal* P = GetPortal(Id))
    {
        OutTransform = P->GetActorTransform();
        return true;
    }
    return false;
}