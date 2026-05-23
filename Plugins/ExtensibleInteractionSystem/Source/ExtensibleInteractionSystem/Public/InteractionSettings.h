#pragma once
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "InteractionSettings.generated.h"

class UInteractionPresentationHandler;
class UInteractionRegulationHandler;
class UInteractionRuleset;
class UInteractionTracer;

UCLASS(Config=Game, DefaultConfig, Blueprintable, meta=(DisplayName="Interaction Settings"))
class EXTENSIBLEINTERACTIONSYSTEM_API UInteractionSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UInteractionSettings();
	
	// The default ruleset data instance. Must be a UInteractionRuleset DataAsset
	UPROPERTY(Config, EditAnywhere, Category="Interaction")
	FSoftObjectPath DefaultRuleset;
	// The default Tracer class to instantiate. Always a UInteractionTracer subclass.
	UPROPERTY(Config, EditAnywhere, Category="Interaction")
	TSoftClassPtr<UInteractionTracer> DefaultTracerClass;
	
	// The default Local PresentationHandler class to instantiate. Controls presentations seen by the local player on focus and interaction events.
	UPROPERTY(Config, EditAnywhere, Category="Interaction")
	TSoftClassPtr<UInteractionPresentationHandler> DefaultLocalPresentationHandlerClass;
	// The default Global FocusHandler class to instantiate. Controls presentations seen by all non-local players see on local player focus and interaction events.
	UPROPERTY(Config, EditAnywhere, Category="Interaction")
	TSoftClassPtr<UInteractionPresentationHandler> DefaultGlobalPresentationHandlerClass;
	// The default RegulationHandler class to instantiate. Controls whether interactions and focus can occur.
	// Always a UInteractionRegulationHandler subclass.
	UPROPERTY(Config, EditAnywhere, Category="Interaction")
	TSoftClassPtr<UInteractionRegulationHandler> DefaultRegulationHandlerClass;
	
	UFUNCTION()
	UInteractionRuleset* GetDefaultRuleset() const;
	UFUNCTION()
	TSubclassOf<UInteractionTracer> GetDefaultTracerClass() const;
	UFUNCTION()
	TSubclassOf<UInteractionPresentationHandler> GetDefaultLocalPresentationHandlerClass() const;
	UFUNCTION()
	TSubclassOf<UInteractionPresentationHandler> GetDefaultGlobalPresentationHandlerClass() const;
	UFUNCTION()
	TSubclassOf<UInteractionRegulationHandler> GetDefaultRegulationHandlerClass() const;
};
