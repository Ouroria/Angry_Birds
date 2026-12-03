#include "pch.h"
#include "StartState.h"
#include "GameController.h"
#include "raylib.h"

void StartState::OnEnter(Game_Controller& _context)
{
}

void StartState::OnExit(Game_Controller& _context)
{
}

void StartState::Update(Game_Controller& _context, cyclone::real _dt,
    const InputController::InputSnapshot& _input)
{
    if (_input.m_start_pressed)
    {
        _context.ChangeState(States::PlayingState);
    }
}

void StartState::Draw(Game_Controller& _context)
{
    DrawText(
        TextFormat("Angry Birds"),
        190, 130, 70, RED
    );

    DrawText(
        TextFormat("Press ENTER to Starts"),
        215, 300, 30, BLACK
    );
}
