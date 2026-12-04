#pragma once
#ifndef ANGRY_BIRDS_PLAYING_STATE_H
#define ANGRY_BIRDS_PLAYING_STATE_H

#include "IGameState.h"

class PlayingState : public IGameState
{
public:
    void OnEnter(Game_Controller& _context) override;
    void OnExit(Game_Controller& _context) override;
    void Update(Game_Controller& _context, cyclone::real _dt,
        const InputController::InputSnapshot& _input) override;
    void Draw(Game_Controller& _context) override;
};

#endif //ANGRY_BIRDS_PLAYING_STATE_H