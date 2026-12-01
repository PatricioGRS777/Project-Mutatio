


#include "PMAudioSubsystem.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

UPMAudioSubsystem::UPMAudioSubsystem()
{
    LoadSFX();
    LoadMusic();
}

void UPMAudioSubsystem::LoadSFX()
{
    DamageImpactSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/WAV/SFX/Combat/SFX_Player_DamageImpact"));

    if (!DamageImpactSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() PlayerDamageImpact is null."));
        return;
    }

    PlayerParrySound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/WAV/SFX/Combat/SFX_Player_Parry"));

    if (!PlayerParrySound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() PlayerParrySound is null."));
        return;
    }

    StealthFailSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/WAV/SFX/Combat/SFX_Stealth_Fail"));

    if (!StealthFailSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() StealthFailSound is null."));
        return;
    }

    StealthMeterSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/WAV/SFX/Combat/SFX_Stealth_Meter.SFX_Stealth_Meter"));

    if (!StealthMeterSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() StealthMeterSound is null."));
        return;
    }

    ClosingDoorSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Doors/Cue_ClosingDoor"));

    if (!ClosingDoorSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() ClosingDoorSound is null."));
        return;
    }

    OpeningDoorSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Doors/Cue_OpeningDoor"));

    if (!OpeningDoorSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() OpeningDoorSound is null."));   
        return;
    }

    LockedDoorSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Doors/Cue_LockedDoor"));

    if (!LockedDoorSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() LockedDoorSound is null."));   
        return;
    }

    UnlockedDoorSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Doors/Cue_UnlockedDoor"));

    if (!UnlockedDoorSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() UnlockedDoorSound is null."));   
        return;
    }

    FootstepsSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Footsteps/Cue_Footsteps"));

    if (!FootstepsSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() FootstepsSound is null."));
        return;
    }

    GuardFootstepsSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Footsteps/Cue_GuardFootsteps"));

    if(!GuardFootstepsSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() GuardFootstepsSound is null."));
        return;
    }

    VacuumSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/SFX/Vacuum/Cue_VacuumLoop"));
    
    if (!VacuumSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadSFX() VacuumSound is null."));
        return;
    }
}

void UPMAudioSubsystem::LoadMusic()
{
    MainThemeSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/Music/Cue_MainTheme"));

    if (!MainThemeSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadMusic() MainThemeSound is null."));
        return;
    }

    SpottedThemeSound = LoadObject<USoundBase>
        (nullptr, TEXT("/Game/Audio/Cues/Music/Cue_SpottedTheme"));
    
    if (!SpottedThemeSound)
    {
        UE_LOG(LogTemp, Error, TEXT("UPMAudioSubsystem::LoadMusic() SpottedThemeSound is null."));
        return;
    }
}

void UPMAudioSubsystem::PlaySFX(USoundBase* NewSound, float Volume)
{
    if (!NewSound || !GetWorld())
    {
        return;
    }

    StopSFX(NewSound);

    UAudioComponent* SpawnedComp = UGameplayStatics::SpawnSound2D(
        GetWorld(),
        NewSound,
        Volume,
        1.0f
    );

    if (SpawnedComp)
    {
        ActiveSFXMap.Add(NewSound, SpawnedComp);
    }
}

void UPMAudioSubsystem::StopSFX(USoundBase* SoundToStop)
{
    if (!SoundToStop)
    {
        return;
    }

    if (UAudioComponent** FoundComp = ActiveSFXMap.Find(SoundToStop))
    {
        UAudioComponent* Comp = *FoundComp;
        if (IsValid(Comp) && Comp->IsPlaying())
        {
            Comp->Stop();
        }
        
        ActiveSFXMap.Remove(SoundToStop);
    }
}

void UPMAudioSubsystem::PlayMusic(USoundBase* NewMusic, float Volume)
{
    if (!NewMusic || !GetWorld())
    {
        return;
    }

    StopSFX(NewMusic);

    UAudioComponent* SpawnedComp = UGameplayStatics::SpawnSound2D(
        GetWorld(),
        NewMusic,
        Volume,
        1.0f
    );

    if (SpawnedComp)
    {
        ActiveSFXMap.Add(NewMusic, SpawnedComp);
    }
}

void UPMAudioSubsystem::StopMusic(USoundBase* MusicToStop)
{
    if (!MusicToStop)
    {
        return;
    }

    if (UAudioComponent** FoundComp = ActiveSFXMap.Find(MusicToStop))
    {
        UAudioComponent* Comp = *FoundComp;
        if (IsValid(Comp) && Comp->IsPlaying())
        {
            Comp->Stop();
        }
        
        ActiveSFXMap.Remove(MusicToStop);
    }
}

