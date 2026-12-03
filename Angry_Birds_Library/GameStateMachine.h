#pragma once
#ifndef ANGRY_BIRDS_GAME_STATE_MACHINE_H
#define ANGRY_BIRDS_GAME_STATE_MACHINE_H

#include "IGameState.h"
#include "StartState.h"
#include "PlayingState.h"
#include "GameOverState.h"
#include "InputController.h"

class Game_Controller;

class GameStateMachine
{
private:
    StartState m_startState;
    PlayingState m_playingState;
    GameOverState m_gameOverState;

    IGameState* m_currentState = nullptr;

    Game_Controller* m_context = nullptr;

    bool m_transitioning = false;

    IGameState* GetState(States _state);

public:
    explicit GameStateMachine(Game_Controller& _context);

    void Initialize();

    void Transition(States _next);

    void Update(cyclone::real _dt,
        const InputController::InputSnapshot& _input);

    void Draw();

    States GetCurrentState() const;

    void SetGameResult(GameResult _result);
};

#endif