#include "SteamMultiplayerInstance.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"

void USteamMultiplayerInstance::Init()
{
    Super::Init();

    IOnlineSubsystem* Subsystem = IOnlineSubsystem::Get();
    if (Subsystem)
    {
        IOnlineSessionPtr SessionInterface = Subsystem->GetSessionInterface();
        if (SessionInterface.IsValid())
        {
            SessionInterface->OnSessionUserInviteAcceptedDelegates.AddUObject(this, &USteamMultiplayerInstance::OnSessionInviteAccepted);
        }
    }
}

void USteamMultiplayerInstance::OnSessionInviteAccepted(const bool bWasSuccessful, const int32 ControllerId, FUniqueNetIdPtr UserId, const FOnlineSessionSearchResult& InviteResult)
{
    if (bWasSuccessful)
    {
        OnSteamInviteReceived();

        IOnlineSubsystem* Subsystem = IOnlineSubsystem::Get();
        if (Subsystem)
        {
            IOnlineSessionPtr SessionInterface = Subsystem->GetSessionInterface();
            if (SessionInterface.IsValid())
            {
                SessionInterface->JoinSession(ControllerId, NAME_GameSession, InviteResult);
            }
        }
    }
}
