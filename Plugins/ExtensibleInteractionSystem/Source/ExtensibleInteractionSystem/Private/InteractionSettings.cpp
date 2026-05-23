#include "InteractionSettings.h"
#include "InteractionRuleset.h"
#include "InteractionTracer.h"
#include "InteractionPresentationHandler.h"
#include "InteractionRegulationHandler.h"

UInteractionSettings::UInteractionSettings() {}

UInteractionRuleset* UInteractionSettings::GetDefaultRuleset() const
{
	return Cast<UInteractionRuleset>(DefaultRuleset.TryLoad());
}

TSubclassOf<UInteractionTracer> UInteractionSettings::GetDefaultTracerClass() const
{
	return DefaultTracerClass.LoadSynchronous();
}

TSubclassOf<UInteractionPresentationHandler> UInteractionSettings::GetDefaultLocalPresentationHandlerClass() const
{
	return DefaultLocalPresentationHandlerClass.LoadSynchronous();
}

TSubclassOf<UInteractionPresentationHandler> UInteractionSettings::GetDefaultGlobalPresentationHandlerClass() const
{
	return DefaultGlobalPresentationHandlerClass.LoadSynchronous();
}

TSubclassOf<UInteractionRegulationHandler> UInteractionSettings::GetDefaultRegulationHandlerClass() const
{
	return DefaultRegulationHandlerClass.LoadSynchronous();
}