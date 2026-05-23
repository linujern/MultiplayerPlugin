#pragma once
#include "CoreMinimal.h"
#include "InteractorComponent.h"
#include "Components/ActorComponent.h"
#include "InteractableComponent.generated.h"

struct FInteractionDeniedContext;
class UInteractionPresentationHandler;
class UInteractorComponent;
class UInteractionRuleset;
class UInteractionRegulationHandler;

// ============================================================
// ENUMS
// ============================================================

// Represents the persistent replicated state of this interactable.
// Note that finished and cancelled are not states but transient events delivered via NetMulticastRPCs to ensure they are
// received by clients even if the interaction state changes back to idle immediately after.
UENUM(BlueprintType)
enum class EInteractionState : uint8
{
	Idle,
	Interacting
};

// ============================================================
// Delegates
// ============================================================

// All delegates pass the instigating UInteractorComponent so listeners can apply player-specific logic without needing to query the component separately.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam	(FOnBeginInteract,		UInteractorComponent*, Interactor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam	(FOnFinishInteract,		UInteractorComponent*, Interactor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam	(FOnCancelInteract,		UInteractorComponent*, Interactor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnUpdateProgress,		UInteractorComponent*, Interactor, float, ProgressPercent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractionDenied,	UInteractorComponent*, Interactor, const FInteractionDeniedContext&, DeniedContext); 
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam	(FOnFocusGained,		UInteractorComponent*, Interactor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam	(FOnFocusLost,			UInteractorComponent*, Interactor);


// ============================================================
// UINTERACTABLECOMPONENT
// ============================================================

/**
 * UInteractableComponent
 *
 * Add to any actor that should be interactable. Manages interaction state replication,
 * broadcasts delegates for gameplay logic, and dispatches presentation events to PresentationHandlers.
 *
 * Interaction is initiated and terminated by UInteractorComponent via server-side entry points.
 * Focus events are local-only and never replicated.
 *
 * Interactions can be cleanly gated using an instanced RegulationHandler class or disabled using a runtime flag.
 *
 * Presentation behaviour is configured via PresentationHandler pointer arrays:
 *   - Local handlers run only on the focusing/interacting client's side.
 *   - Global handlers run on all clients via NetMulticast.
 */

UCLASS(Blueprintable, ClassGroup=(Interaction), meta=(BlueprintSpawnableComponent) )
class EXTENSIBLEINTERACTIONSYSTEM_API UInteractableComponent : public UActorComponent
{
	GENERATED_BODY()
	friend UInteractorComponent;

public:	
	UInteractableComponent();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	// ============================================================
	// Handler setters
	// ============================================================

	// Sets the Instanced Ruleset for this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void SetInstancedRuleset(UInteractionRuleset* NewRuleset) { InstanceRuleset = NewRuleset; }

	// Sets the LocalPresentationHandlers array used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction", meta = (DeterminesOutputType = "NewPresentationHandlers"))
	void SetLocalPresentationHandlers(const TArray<TSubclassOf<UInteractionPresentationHandler>>& NewPresentationHandlers);
	// Adds a PresentationHandler to the LocalPresentationHandlers array used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction", meta = (DeterminesOutputType = "PresentationhandlerToAdd"))
	UInteractionPresentationHandler* AddLocalPresentationHandler(TSubclassOf<UInteractionPresentationHandler> PresentationHandlerToAdd);
	// Removes a PresentationHandler by Reference from the LocalPresentationHandlers array used by this interactable. Passes true if remove succeeds.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool RemoveLocalPresentationHandler(UInteractionPresentationHandler* PresentationHandlerToRemove);
	// Removes a PresentationHandler by Index from the LocalPresentationHandlers array used by this interactable. Passes true if remove succeeds.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool RemoveLocalPresentationHandlerAt(const int Index);
	// Removes all LocalPresentationHandlers used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void ClearAllLocalPresentationHandlers() { LocalPresentationHandlers.Empty(); }
	
	// Sets the GlobalPresentationHandlers array used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction", meta = (DeterminesOutputType = "NewPresentationHandlers"))
	void SetGlobalPresentationHandlers(const TArray<TSubclassOf<UInteractionPresentationHandler>>& NewPresentationHandlers);
	// Adds a PresentationHandler to the GlobalPresentationHandlers array used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction", meta = (DeterminesOutputType = "PresentationHandlerToAdd"))
	UInteractionPresentationHandler* AddGlobalPresentationHandler(TSubclassOf<UInteractionPresentationHandler> PresentationHandlerToAdd);
	// Removes a PresentationHandler from the GlobalPresentationHandlers array used by this interactable. Passes true if remove succeeds.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool RemoveGlobalPresentationHandler(UInteractionPresentationHandler* PresentationHandlerToRemove);
	// Removes a PresentationHandler by Index from the GlobalPresentationHandlers array used by this interactable. Passes true if remove succeeds.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool RemoveGlobalPresentationHandlerAt(const int Index);
	// Removes all GlobalPresentationHandlers used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void ClearAllGlobalPresentationHandlers() { GlobalPresentationHandlers.Empty(); }

	// Sets the RegulationHandler used by this interactable.
	UFUNCTION(BlueprintCallable, Category = "Interaction", meta = (DeterminesOutputType = "NewRegulationHandler"))
	void SetRegulationHandler(const TSubclassOf<UInteractionRegulationHandler>& NewRegulationHandler);
	
	// ============================================================
	// Server-Side Entry Points
	// Called by UInteractorComponent via its ServerRPCs. Must execute on the server.
	// ============================================================
	
	// Called by UInteractionComponent::Server_StartInteracting. Server-side only
	void BeginInteraction(UInteractorComponent* Interactor, float ProgressPercent);
	// Called by UInteractorComponent::Server_RequestFinishInteraction. Server-side only
	void FinishInteraction(UInteractorComponent* Interactor, float ProgressPercent);
	// Called by UInteractionComponent::Server_CancelInteraction. Server-side only
	void CancelInteraction(UInteractorComponent* Interactor, float ProgressPercent);

	// ============================================================
	// Local-Only Entry Points
	// Called by UInteractorComponent on the local client. Never replicated.
	// ============================================================
	
	// Called by UInteractionComponent when focus initiates. Local only
	void FocusGained(UInteractorComponent* Interactor);
	// Called by UInteractionComponent when focus ends. Local only
	void FocusLost(UInteractorComponent* Interactor);

	void InteractBegin(UInteractorComponent* Interactor, float ProgressPercent);
	void InteractCancel(UInteractorComponent* Interactor, float ProgressPercent);
	void InteractFinish(UInteractorComponent* Interactor, float ProgressPercent);

	// Called by UInteractionComponent each tick while interacting. Local only
	// ProgressPercent is in the unit interval [0-1].
	void UpdateProgress(UInteractorComponent* Interactor, float ProgressPercent);

	// ============================================================
	// Ruleset
	// ============================================================
	
	// Returns the active ruleset for this component resolving in priority order:
	// 1. InstanceRuleset (per-object override)
	// 2. UInteractionSettings::DefaultRuleset (project-wide default)
	// 3. UInteractionRuleset CDO (hardcoded fallback - always valid)
	UFUNCTION(BlueprintPure, Category = "InteractionSystem")
	const UInteractionRuleset* GetRuleset() const;
	
	UFUNCTION()
	bool EvaluateInteractionGates(UInteractorComponent* Interactor, FInteractionDeniedContext& OutContext, bool bNotifyDisplayHandlers);

	// Returns whether this component can be focused, checking 1: Local override, 2: Ruleset Override, 3: RegulationHandler
	UFUNCTION(BlueprintCallable, Category = "InteractionSystem")
	bool IsFocusable(UInteractorComponent* Interactor, FInteractionDeniedContext& OutDeniedContext);

	// Returns whether this component can be interacted with, checking 1: Local override, 2: Ruleset Override, 3: RegulationHandler
	UFUNCTION(BlueprintCallable, Category = "InteractionSystem")
	bool IsInteractable(UInteractorComponent* Interactor, FInteractionDeniedContext& OutDeniedContext);

	// ============================================================
	// Delegates
	// Broadcast on all clients via NetMulticast when interactions occur, and locally when focus events occur.
	// ============================================================

	// Broadcast by the server when an interaction begins. "Interactor" is the instigating component. 
	// Multicast_OnInteractionBegun is called by BeginInteraction, which replicates to all clients via NetMulticast and broadcasts this delegate on each client.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnBeginInteract OnBeginInteraction;
	
	// Broadcast by the server when an interaction finishes. "Interactor" is the instigating component. 
	// Multicast_OnInteractionFinished is called by FinishInteraction, which replicates to all clients via NetMulticast and broadcasts this delegate on each client.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnFinishInteract OnFinishInteraction;
	
	// Broadcast by the server when an interaction is cancelled. "Interactor" is the instigating component. 
	// Multicast_OnInteractionCancelled is called by CancelInteraction, which replicates to all clients via NetMulticast and broadcasts this delegate on each client.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnCancelInteract OnCancelInteraction;

	// Broadcast by the server when an interaction update happens. "Interactor" is the instigating component.
	// Multicast_UpdateProgress is called by Server_NotifyProgress.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnUpdateProgress OnUpdateProgress;

	// Broadcast via EvaluateInteractionGates when an interactor is denied interaction by the ruleset or regulation handler. "Interactor" is the instigating component.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnInteractionDenied OnInteractionDenied;

	// Broadcast locally when this interactable gains focus from an interactor. "Interactor" is the instigating component. 
	// UInteractableComponent::FocusGained is called by UInteractorComponent on the local client when focus is detected, which broadcasts this delegate.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnFocusGained OnFocusGained;
	
	// Broadcast locally when this interactable loses focus from an interactor. "Interactor" is the instigating component. 
	// UInteractableComponent::FocusLost is called by UInteractorComponent on the local client when focus is lost, which broadcasts this delegate.
	UPROPERTY(BlueprintAssignable, Category = "InteractionSystem")
	FOnFocusLost OnFocusLost;
	
protected:

	// ============================================================
	// Ruleset
	// ============================================================

	// Overrides the project default ruleset for this specific component instance. Leave empty to fall through to project default or CDO fallback.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	TObjectPtr<UInteractionRuleset> InstanceRuleset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Interaction")
	bool bFallBackToDefaultHandlers = true;
	
	// Toggles interactability at runtime regardless of ruleset. Overrides RegulationHandler if true. Does not affect focus events.
	// Use this to gate interaction on a per-instance basis via gameplay logic (e.g. a puzzle prerequisite).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	bool bDisableInteraction = false;

	// Toggles focusability at runtime regardless of ruleset. Overrides RegulationHandler if true.
	// Use this to gate interaction on a per-instance basis via gameplay logic (e.g. a puzzle prerequisite).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	bool bDisableFocus = false;

	// ============================================================
	// Presentation Handlers
	//
	// PresentationHandlers Receive callbacks related to focus and interaction progress.
	// Local handlers fire only on the local interactor.
	// Global handlers fire on all clients via NetMulticast.
	//
	// If no classes are set, the project default from UInteractionSettings is used.
	// ============================================================

	// The classes which dictate standardized presentation-only behaviour related to the focus/interaction state of this component, as seen by the local player.
	// (such as highlighting a focused object or showing a widget).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction", Instanced)
	TArray<TObjectPtr<UInteractionPresentationHandler>> LocalPresentationHandlers;

	// The classes which dictate standardized presentation-only behaviour related to the focus/interaction state of this component, as seen by *ALL* players.
	// (such as a world-space widget appearing above the object when focused or when interacted with).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction", Instanced)
	TArray<TObjectPtr<UInteractionPresentationHandler>> GlobalPresentationHandlers;

	// ============================================================
	// RegulationHandler
	//
	// The RegulationHandler receives callbacks from interaction events.
	// It uses these callbacks to gate interactions via the CanBeFocused and CanInteract checks.
	// Both of these have global (all players) and local (per-player) methods.
	// ============================================================
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction", Instanced)
	TObjectPtr<UInteractionRegulationHandler> RegulationHandler;

private:
	// ============================================================
	// Replicated State
	// ============================================================

	// EInteractionState replicates the persistent state of this interactable.
	UPROPERTY(Replicated)
	EInteractionState InteractState = EInteractionState::Idle;

	// Replicated so clients can identify the interactor. Note that this only tracks the current interactors, so it won't update on finished or cancelled interactions.
	// These transient events are instead delivered via NetMulticastRPCs to ensure they are received even if the interaction state changes back to idle immediately after.
	UPROPERTY(Replicated)
	TArray<TObjectPtr<UInteractorComponent>> CurrentInteractors;

	// --- Local State Cache ---
	bool bCachedCanFocus = true;
	bool bCachedCanInteract = true;
	UInteractorComponent* CachedLocalFocusInteractor = nullptr;

	// ============================================================
	// Helpers
	// ============================================================

	static bool IsLocallyInstigated(const UInteractorComponent* Interactor);
	
	// ============================================================
	// Multicast RPCs
	// ============================================================

	// Called by BeginInteraction
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnInteractionBegun(UInteractorComponent* Interactor, float ProgressPercent);
	
	// Called by FinishInteraction.
	// Must be Reliable because it represents authoritative state changes that must not be missed.
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnInteractionFinished(UInteractorComponent* Interactor, float ProgressPercent);

	// Called by CancelInteraction.
	// Must be Reliable because it represents authoritative state changes that must not be missed.
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnInteractionCancelled(UInteractorComponent* Interactor, float ProgressPercent);
	
	// Called by UInteractorComponent::Server_NotifyFocusGained
	// Unreliable since focus can change frequently and missed packages are harmless
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_FocusGained(UInteractorComponent* Interactor);

	// Called by UInteractorComponent::Server_NotifyFocusLost
	// Unreliable since focus can change frequently and missed packages are harmless
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_FocusLost(UInteractorComponent* Interactor);
	
	// Called by UInteractorComponent::Server_NotifyProgress
	// Unreliable since progress will update frequently and missed packages are harmless
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_UpdateProgress(UInteractorComponent* Interactor, const float ProgressPercent);
	
};
