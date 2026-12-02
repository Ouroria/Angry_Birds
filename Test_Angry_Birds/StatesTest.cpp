#include "pch.h"
#include <gtest/gtest.h>

#include "GameController.h"
#include "GameStateMachine.h"
#include "GameOverState.h"

TEST(GameStateMachineTest, StartStateIsInitialState)
{
    Game_Controller context;
    GameStateMachine machine{ context };
    machine.Initialize();

    EXPECT_EQ(machine.GetCurrentState(), States::StartState);
}

TEST(GameStateMachineTest, StartToPlaying)
{
    Game_Controller context;
    GameStateMachine machine{ context };
    machine.Initialize();

    machine.Transition(States::PlayingState);

    EXPECT_EQ(machine.GetCurrentState(), States::PlayingState);
}

TEST(GameStateMachineTest, PlayingToGameOver)
{
    Game_Controller context;
    GameStateMachine machine{ context };
    machine.Initialize();

    machine.Transition(States::PlayingState);
    machine.Transition(States::GameOverState);

    EXPECT_EQ(machine.GetCurrentState(), States::GameOverState);
}

TEST(GameStateMachineTest, GameOverToStart)
{
    Game_Controller context;
    GameStateMachine machine{ context };
    machine.Initialize();

    machine.Transition(States::PlayingState);
    machine.Transition(States::GameOverState);
    machine.Transition(States::StartState);

    EXPECT_EQ(machine.GetCurrentState(), States::StartState);
}

TEST(GameStateMachineTest, SameStateTransitionIsIgnored)
{
    Game_Controller context;
    GameStateMachine machine{ context };
    machine.Initialize();

    machine.Transition(States::StartState);

    EXPECT_EQ(machine.GetCurrentState(), States::StartState);

    machine.Transition(States::PlayingState);
    machine.Transition(States::PlayingState);

    EXPECT_EQ(machine.GetCurrentState(), States::PlayingState);
}

TEST(GameStateMachineTest, InvalidTransitionIsIgnored)
{
    Game_Controller context;
    GameStateMachine machine{ context };
    machine.Initialize();

    machine.Transition(States::PlayingState);

    machine.Transition(static_cast<States>(999));

    EXPECT_EQ(machine.GetCurrentState(), States::PlayingState);
}

TEST(GameOverStateTest, StoresWinResult)
{
    GameOverState state;

    state.SetResult(GameResult::Win);

    EXPECT_EQ(state.GetResult(), GameResult::Win);
}

TEST(GameOverStateTest, StoresLoseResult)
{
    GameOverState state;

    state.SetResult(GameResult::Lose);

    EXPECT_EQ(state.GetResult(), GameResult::Lose);
}

TEST(GameOverStateTest, CanChangeResult)
{
    GameOverState state;

    state.SetResult(GameResult::Win);
    EXPECT_EQ(state.GetResult(), GameResult::Win);

    state.SetResult(GameResult::Lose);
    EXPECT_EQ(state.GetResult(), GameResult::Lose);
}
