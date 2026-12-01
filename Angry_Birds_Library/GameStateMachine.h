#pragma once
#ifndef ANGRY_BIRDS_GAME_STATE_MACHINE_H
#define ANGRY_BIRDS_GAME_STATE_MACHINE_H

#include "cyclone.h"
#include "IGameState.h"

class GameStateMachine
{
public:
	void Transition(states _next);

	void Update(cyclone::real _dt);
};

#endif // ANGRY_BIRDS_GAME_STATE_MACHINE_H