

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PMAudioSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTMUTATIO_API UPMAudioSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UPMAudioSubsystem();

	void LoadSFX();

	void LoadMusic();

	void PlaySFX(class USoundBase* NewSound, float Volume);

	void StopSFX(USoundBase* SoundToStop);

	void PlayMusic(class USoundBase* NewMusic, float Volume);

	void StopMusic(class USoundBase* MusicToStop);

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	TMap<class USoundBase*, class UAudioComponent*> ActiveSFXMap;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* DamageImpactSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* PlayerParrySound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* StealthFailSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* StealthMeterSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* ClosingDoorSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* OpeningDoorSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* LockedDoorSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* UnlockedDoorSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* FootstepsSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* GuardFootstepsSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|SFX")
	class USoundBase* VacuumSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|Music")
	TMap<class USoundBase*, class UAudioComponent*> ActiveMusicMap;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|Music")
	class USoundBase* MainThemeSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio|Music")
	class USoundBase* SpottedThemeSound;
};
