#include "pch.h"
#include "PlayingState.h"
#include "GameController.h"
#include "raylib.h"

void PlayingState::OnEnter(Game_Controller& _context)
{
}

void PlayingState::OnExit(Game_Controller& _context)
{
}

void PlayingState::Update(Game_Controller& _context, cyclone::real _dt,
	const InputController::InputSnapshot& _input)
{
	_context.HandleGameplayInput(_input, _dt);
	_context.UpdateGameplay(_dt);
}