#include "InteractionPresentationHandler.h"

void UInteractionPresentationHandler::HandleFocusGained_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, bool bCanInteract, const FInteractionDeniedContext& Context) {}
void UInteractionPresentationHandler::HandleFocusLost_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor) {}

void UInteractionPresentationHandler::HandleInteractionStart_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, float ProgressPercent) {}
void UInteractionPresentationHandler::HandleInteractionFinished_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, float ProgressPercent) {}
void UInteractionPresentationHandler::HandleInteractionCancelled_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, float ProgressPercent) {}
void UInteractionPresentationHandler::HandleProgressUpdate_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, float ProgressPercent) {}

void UInteractionPresentationHandler::HandleInteractionStateChanged_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, bool bCanBeFocused, bool bCanInteract, const FInteractionDeniedContext& Context) {}

void UInteractionPresentationHandler::HandleInteractionDenied_Implementation
(UInteractableComponent* Interactable, UInteractorComponent* Interactor, const FInteractionDeniedContext& Context) {}
