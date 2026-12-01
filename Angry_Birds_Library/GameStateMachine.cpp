#include "pch.h"
#include "GameStateMachine.h"

void GameStateMachine::Transition(states _next)
{
	switch (_next) 
	{
	case states::StartState:
		break;

	case states::PlayingState:
		break;

	case states::GameOverState:
		break;

	}
}

void GameStateMachine::Update(cyclone::real _dt)
{
}
