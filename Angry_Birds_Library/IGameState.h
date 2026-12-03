#pragma once
#ifndef ANGRY_BIRDS_I_GAME_STATE_H
#define ANGRY_BIRDS_I_GAMES_STATE_H

#include "cyclone.h"
#include "InputController.h"

enum class States
{
    StartState,
    PlayingState,
    GameOverState
};

class Game_Controller;

class IGameState
{
public:
    virtual ~IGameState() = default;

    virtual void OnEnter(Game_Controller& context) = 0;
    virtual void OnExit(Game_Controller& context) = 0;
    virtual  void Update(Game_Controller& _context, cyclone::real _dt,
        const InputController::InputSnapshot& _input) = 0;

    virtual void Draw(Game_Controller& context) = 0;
};

#endif // ANGRY_BIRDS_I_GAME_STATE_H