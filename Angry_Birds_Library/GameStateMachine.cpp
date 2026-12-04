#include "pch.h"
#include "GameStateMachine.h"

GameStateMachine::GameStateMachine(Game_Controller& _context)
    : m_context(&_context)
{
}

IGameState* GameStateMachine::GetState(States _state)
{
    switch (_state)
    {
    case States::StartState:
        return &m_startState;

    case States::PlayingState:
        return &m_playingState;

    case States::GameOverState:
        return &m_gameOverState;
    }

    return nullptr;
}

void GameStateMachine::Initialize()
{
    if (m_currentState != nullptr)
        return;

    m_currentState = &m_startState;
    m_currentState->OnEnter(*m_context);
}

void GameStateMachine::Transition(States _next)
{
    if (m_transitioning || m_currentState == nullptr)
        return;

    IGameState* nextState = GetState(_next);

    if (nextState == nullptr || nextState == m_currentState)
        return;

    m_transitioning = true;

    m_currentState->OnExit(*m_context);

    m_currentState = nextState;

    m_currentState->OnEnter(*m_context);

    m_transitioning = false;
}

void GameStateMachine::Update(cyclone::real _dt,
    const InputController::InputSnapshot& _input)
{
    if (m_currentState == nullptr || m_transitioning)
        return;

    m_currentState->Update(*m_context, _dt, _input);
}

void GameStateMachine::Draw()
{
    if (m_currentState != nullptr)
        m_currentState->Draw(*m_context);
}

States GameStateMachine::GetCurrentState() const
{
    if (m_currentState == &m_startState)
        return States::StartState;

    if (m_currentState == &m_playingState)
        return States::PlayingState;

    return States::GameOverState;
}

void GameStateMachine::SetGameResult(GameResult _result)
{
    m_gameOverState.SetResult(_result);
}