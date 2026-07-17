#include "FortGameplayAbility.h"
#include "Templates/SubclassOf.h"


void UFortGameplayAbility::TrackActor(AActor* ActorToTrack) {
}


void UFortGameplayAbility::SetAIFocalPoint(AActor* FocusTarget, FVector FocalPoint, bool bUseAttackingPriority) {
}




void UFortGameplayAbility::K2_AbilityCompleted() {
}

bool UFortGameplayAbility::IsTargetOutsideOfMaxYawRotation() const {
	return false;
}

TArray<AActor*> UFortGameplayAbility::GetTrackedGroupedActors(FGameplayTag GroupTag) const {
	return TArray<AActor*>();
}

TArray<AActor*> UFortGameplayAbility::GetTrackedActors() const {
	return TArray<AActor*>();
}


void UFortGameplayAbility::GetProjectileInitialValues(float& outProjectileSpeed, FRotator& outSpawnDirection, float& outProjectileGravity, AActor*& HomingTarget, bool bApplyInaccuracy, bool bApplyClampedMaxYawAngleToFire, bool bApplyLeading) const {
}

int32 UFortGameplayAbility::GetOwningPlayerTeamPerkProgressiveActivationLevel() const {
	return 0;
}

int32 UFortGameplayAbility::GetMaxNumTrackedActors() const {
	return 0;
}

FRotator UFortGameplayAbility::GetFireRotation(bool bApplyLeading, bool bApplyInaccuracy, bool bApplyClampedMaxYawAngleToFire) const {
	return FRotator{};
}

FVector UFortGameplayAbility::GetFireLocation() const {
	return FVector{};
}



AFortWeapon* UFortGameplayAbility::GetCurrentSourceWeapon() const {
	return NULL;
}

UFortWorldItemDefinition* UFortGameplayAbility::GetCurrentSourceItemDefinition() const {
	return NULL;
}

void UFortGameplayAbility::GetCurrentAbilitySourceLevel(float& OutSourceLevel) const {
}

FVector UFortGameplayAbility::GetAimLocationNearestPawn(AFortPawn* Instigator) {
	return FVector{};
}

AActor* UFortGameplayAbility::GetAIAbilityTarget() const {
	return NULL;
}

AFortPawn* UFortGameplayAbility::GetActivatingPawn() const {
	return NULL;
}


void UFortGameplayAbility::ForceCameraLookDown(APlayerController* PC) {
}

void UFortGameplayAbility::EquipVehicleWeapon(UFortWeaponItemDefinition* WeaponDefinition, const int32 SeatIndex, const int32 ItemLevel) {
}

void UFortGameplayAbility::EquipAbilityWeapon(UFortWeaponItemDefinition* WeaponDefinition, int32 ItemLevel) {
}

bool UFortGameplayAbility::DoesTargetHaveTags(const AActor* Target, const FGameplayTagContainer& Tags) const {
	return false;
}

bool UFortGameplayAbility::DoesTargetHaveProhibitedTagsForAI(const AActor* Target) const {
	return false;
}

void UFortGameplayAbility::ClearTrackedGroupedActors(FGameplayTag GroupTag, bool bDestroyActors) {
}

void UFortGameplayAbility::ClearTrackedActors(bool bDestroyActors) {
}

void UFortGameplayAbility::ClearCameraMode() {
}

void UFortGameplayAbility::ClearAIFocalPoint(bool bUseAttackingPriority) {
}

void UFortGameplayAbility::CalculateProjectileTrajectorySplineWithHit(FHitResult& OutHitResult, TArray<FVector>& OutSplinePoints, TArray<FVector>& OutSplineTangents, const AActor* Instigator, FVector InitialLocation, FVector InitialVelocity, float MaxSpeed, float Gravity, float Friction, float Bounciness, float TimeStep, float TraceExtent, TEnumAsByte<ECollisionChannel> TraceChannel, int32 MaxBounces, int32 MaxSteps, float MaxDistanceBetweenSplinePoints, float InitialDistance) {
}

void UFortGameplayAbility::CalculateProjectileTrajectorySpline(TArray<FVector>& OutSplinePoints, TArray<FVector>& OutSplineTangents, const AActor* Instigator, FVector InitialLocation, FVector InitialVelocity, float MaxSpeed, float Gravity, float Friction, float Bounciness, float TimeStep, float TraceExtent, TEnumAsByte<ECollisionChannel> TraceChannel, int32 MaxBounces, int32 MaxSteps, float MaxDistanceBetweenSplinePoints, float InitialDistance) {
}


FVector UFortGameplayAbility::ApplyAccuracyToTargetLocation(const FVector& SourceLocation, const FVector& TargetLocation, float inDesiredThrowAngle) const {
	return FVector{};
}

float UFortGameplayAbility::GetAbilityTargetingLevel_Implementation() const
{
	return 0.0f; // Or your default logic
}

void UFortGameplayAbility::OnGenericNotifyFromAnimation_Implementation(FGameplayTag NotifyTag)
{
	// Stub implementation
}

bool UFortGameplayAbility::SetupPreviewImageOverride_Implementation()
{
	return false; // Or your default logic
}

void UFortGameplayAbility::TrackGroupedActor(AActor* Actor, FGameplayTag Tag)
{
	// Stub
}

TArray<FActiveGameplayEffectHandle> UFortGameplayAbility::ApplyGameplayEffectContainerWithCSVStats(FGameplayAbilityTargetDataHandle TargetData, FGameplayTag Tag, int32 Level, const FString& StatName)
{
	return TArray<FActiveGameplayEffectHandle>();
}

TArray<FActiveGameplayEffectHandle> UFortGameplayAbility::ApplyGameplayEffectContainer(FGameplayAbilityTargetDataHandle TargetData, FGameplayTag Tag, int32 Level)
{
	return TArray<FActiveGameplayEffectHandle>();
}

UFortGameplayAbility::UFortGameplayAbility() {
	this->bShowWidgetForCosts = true;
	this->bApplyingCostsEnabled = true;
	this->bStartWithCooldown = false;
	this->bPersistOnDeath = true;
	this->bIgnoreClientActivationAttempts = false;
	this->bStopsAIBehaviorLogic = false;
	this->bStopsAIMovement = false;
	this->bStopsRVOAvoidance = false;
	this->bForceNormalAILOD = false;
	this->bRelevantForAIDespawning = true;
	this->bUseAIFireLocationAndRotation = false;
	this->bVerifyFireOffsetIsNotObstructedByWorldGeometry = false;
	this->bCanHitBallisticTestsOnlyTestIndesructiblesWhileFalling = true;
	this->ActivationNoiseRange = 1000.00f;
	this->ImpactNoiseRange = 1000.00f;
	this->ActivationNoiseLoudness = -1.00f;
	this->ImpactNoiseLoudness = -1.00f;
	this->bLeadPawnTargets = false;
	this->DesiredThrowAngle = 0.00f;
	this->MaxYawAngleToFire = 0.00f;
	this->bClampMaxYawAngleToFire = false;
	this->bUseTargetActorLocation = false;
	this->InitialAccuracyMax = 0.00f;
	this->InitialAccuracyMin = 0.00f;
	this->TargetAccuracyMax = 0.00f;
	this->TargetAccuracyMin = 0.00f;
	this->MinAccuracyDistance = 0.00f;
	this->MaxAccuracyDistance = 0.00f;
	this->AccuracyDistanceMultiplier = 0.00f;
	this->NumUsesToReachTargetAccuracy = 0;
	this->UseCount = 0;
	this->AbilityWeapon = NULL;
	this->SmallPreviewImageOverride = NULL;
		
}


