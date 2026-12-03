#pragma once
#ifndef ANGRY_BIRDS_GAME_OVER_STATE_H
#define ANGRY_BIRDS_GAME_OVER_STATE_H

#include "IGameState.h"

enum class GameResult
{
    Win,
    Lose
};

class GameOverState : public IGameState
{
private:
    GameResult m_result = GameResult::Lose;

public:
    void SetResult(GameResult _result);

    GameResult GetResult() const;

    void OnEnter(Game_Controller& _context) override;
    void OnExit(Game_Controller& _context) override;
    void Update(Game_Controller& _context, cyclone::real _dt,
        const InputController::InputSnapshot& _input) override;
    void Draw(Game_Controller& _context) override;
};

#endif //ANGRY_BIRDS_GAME_OVER_STATE_H