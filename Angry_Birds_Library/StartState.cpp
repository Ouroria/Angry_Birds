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
        _context.StartGame();
    }
}