#include "pch.h"
#include "GameOverState.h"
#include "GameController.h"
#include "raylib.h"

void GameOverState::SetResult(GameResult _result)
{
    m_result = _result;
}

GameResult GameOverState::GetResult() const
{
    return m_result;
}

void GameOverState::OnEnter(Game_Controller& _context)
{
    _context.ClearLevel();
}

void GameOverState::OnExit(Game_Controller& _context)
{
}

void GameOverState::Update(Game_Controller& _context, cyclone::real _dt,
    const InputController::InputSnapshot& _input)
{
    if (_input.m_restart_pressed)
    {
        _context.Restart();
    }
}

void GameOverState::Draw(Game_Controller& _context)
{
    const char* message =
        m_result == GameResult::Win ? "YOU WON!" : "YOU LOST!";

    DrawText(message, 300, 200, 40, BLACK);
    DrawText("Press R to restart", 300, 260, 20, BLACK);
}
