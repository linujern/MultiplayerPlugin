#pragma once
#include "CoreMinimal.h"
#include "InteractionTracer.h"
#include "InteractionOverlapTracer.generated.h"

class UInteractorComponent;

UENUM(BlueprintType)
enum class ETracerDirectionSource : uint8
{
	ActorForward,       // Uses the owner actor's forward vector
	CameraForward,      // Uses the player camera's forward vector
	ControllerForward   // Uses the controller's view rotation as a forward vector
};

UENUM(BlueprintType)
enum class ETracerOriginSource : uint8
{
	ActorLocation,      // Uses the owner actor's root location
	CameraLocation,     // Uses the player camera's world position
	ControllerLocation  // Uses the controller's pawn view location
};

/**
 * UInteractionOverlapTracer
 *
 * Finds the best interactable by performing a sphere overlap around the owner,
 * then selecting the candidate most aligned with the owner's forward vector,
 * within a configurable angle and range.
 *
 * More forgiving than a line trace — suitable for third-person or gamepad play
 * where pixel-perfect aiming is not expected.
 */

UCLASS(EditInlineNew)
class EXTENSIBLEINTERACTIONSYSTEM_API UInteractionOverlapTracer : public UInteractionTracer
{
	GENERATED_BODY()

public:
	// The rotation source for the trace. Note that this only affects the trace direction, not the origin - the origin source is determined separately by LocationSource.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Tracer")
	ETracerDirectionSource RotationSource = ETracerDirectionSource::ActorForward;

	// The location source for the trace. Note that this only affects the trace origin, not the direction - the direction source is determined separately by RotationSource.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Tracer")
	ETracerOriginSource LocationSource = ETracerOriginSource::ActorLocation;

	// If true, traced targets that are not in direct line of sight (e.g. behind a wall) are filtered out. Enabling this may have performance implications depending on the number of candidates returned by the overlap.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Tracer")
	bool bRequireLineOfSight = true;

	// The distance at which candidates are considered by the tracer. This is the radius of the sphere overlap, so candidates within this distance of the trace origin may be returned (subject to angle and line of sight checks).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Tracer")
	float OverlapRadius = 300.f;

	// The maximum angle from the trace forward within which candidates are considered. For example, a value of 45 means candidates must be within a 90 degree cone in front of the trace origin to be considered.
	// This forms the cone-like shape from within which interactables are found.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Tracer")
	float MaxAngleDegrees = 45.f;

	// The channel through which this tracer considers collision. Use a pre-made CollisionChannel, or create bespoke versions that suit your needs.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Tracer")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	virtual UInteractableComponent* FindBestInteractable_Implementation(AActor* Owner, UInteractorComponent* Interactor) override;

private:
	void GetTraceOriginAndDirection(AActor* Owner, FVector& OutOrigin, FVector& OutForward) const;
};
