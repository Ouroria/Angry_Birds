#include "pch.h"
#include "PlayingState.h"
#include "GameController.h"
#include "raylib.h"

void PlayingState::OnEnter(Game_Controller& _context)
{
	_context.StartGame();
}

void PlayingState::OnExit(Game_Controller& _context)
{
}

void PlayingState::Update(Game_Controller& _context, cyclone::real _dt,
	const InputController::InputSnapshot& _input)
{
	if (_input.m_switch_pressed) {
		_context.SwitchProjectiles();
	}

	_context.HandleGameplayInput(_input, _dt);
	_context.UpdateGameplay(_dt);

	if (_context.AreAllBlocksDestroyed())
	{
		_context.SetGameResult(GameResult::Win);
		_context.ChangeState(States::GameOverState);
	}

	if (_context.getProjectilesRemaining() <= 0 &&
		_context.getActiveProjectileCount() == 0)
	{
		_context.SetGameResult(GameResult::Lose);
		_context.ChangeState(States::GameOverState);
	}
}

void PlayingState::Draw(Game_Controller& _context)
{
	DrawText(
		TextFormat("Projectiles left: %d",
			_context.getProjectilesRemaining()),
		20, 20, 20, BLACK
	);

	DrawText(
		TextFormat("Projectiles type: %s (F to switch)",
			_context.getProjectileName()),
		20, 50, 20, BLACK
	);
}
