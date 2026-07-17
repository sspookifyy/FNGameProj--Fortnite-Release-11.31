// Copyright 1998-2017 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/Data/FortWeaponItemDefinition.h"
#include "FortniteGame.h"
#include "FortWeaponMeleeItemDefinition.generated.h"

class USoundBase;

UCLASS()
class FORTNITEGAME_API UFortWeaponMeleeItemDefinition : public UFortWeaponItemDefinition
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (AllowPrivateAccess = true))
    TSoftObjectPtr<UParticleSystem> AnimTrails;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    TMap<TEnumAsByte<EPhysicalSurface>, TSoftObjectPtr<USoundBase>> ImpactPhysicalSurfaceSoundsMap;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    TMap<EFortReloadFXState, TSoftObjectPtr<USoundBase>> ReloadSoundsMap;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    TMap<TEnumAsByte<EFortWeaponSoundState>, TSoftObjectPtr<USoundBase>> PrimaryFireSoundMap;

    virtual FPrimaryAssetId GetPrimaryAssetId() const override
    {
        return FPrimaryAssetId("Weapon", GetFName());
    }
};