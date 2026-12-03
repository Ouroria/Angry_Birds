#include "pch.h"
#include "GameController.h"
#include <iostream>

Game_Controller::Game_Controller()
    : m_orbit_camera(
        Vector3{ 0.0f, 0.0f, 0.0f },
        12.0f,
        90.0f),
    m_sceneObjects(m_physicsWorld),
    m_levelBuilder(m_sceneObjects),
    m_state_machine(*this)
{
    m_camera_manager.setController(m_orbit_camera);

    m_state_machine.Initialize();
}

void Game_Controller::ProcessInput()
{
    InputController::InputSnapshot snapshot =
        m_input_controller.Capture();

    m_camera_manager.Update(GetFrameTime(), snapshot);

    float dt = GetFrameTime();

    m_state_machine.Update(dt, snapshot);
}

void Game_Controller::Firing(InputController::InputSnapshot _snapshot, 
    float _dt)
{
    if (m_projectiles_remaining <= 0) return;
    ShotSettings settings =
        m_launcher.BuildShotSettings(m_selected_projectiles);

    m_trajectory_predictor.PredictUntilContact(settings);
    if (!_snapshot.m_shoot_pressed) return;
    switch (settings.getProjectileKind())
    {
    case projectileKind::Standard:
    {
        auto id = m_sceneObjects.createEntity<StandardProjectile>();
        if (FireProjectile(id, settings)) --m_projectiles_remaining;
        std::cout << "projectile: " << m_projectiles_remaining << std::endl;
        break;
    }
    case projectileKind::Heavy:
    {
        auto id = m_sceneObjects.createEntity<HeavyProjectile>();
        if (FireProjectile(id, settings)) --m_projectiles_remaining;
        std::cout << "projectile: " << m_projectiles_remaining << std::endl;
        break;
    }
    }
}

bool Game_Controller::FireProjectile(
    std::optional<EntityId> _id,
    const ShotSettings& _settings)
{
    if (!_id.has_value())
        return false;

    GameEntity* projectile = m_sceneObjects.getEntity(*_id);

    if (projectile == nullptr)
        return false;

    projectile->Fire(_settings);
    return true;
}

void Game_Controller::FixedTick(cyclone::real _dt)
{
    m_physicsWorld.Step(_dt);
}

void Game_Controller::Draw()
{
    if (m_state_machine.GetCurrentState() == States::PlayingState) {
        DrawGrid(20, 1.0f);
    }
    m_trajectory_predictor.Draw(m_camera_manager.getCamera());
    m_sceneObjects.Draw();
}

void Game_Controller::DrawUI()
{
    m_state_machine.Draw();
}

void Game_Controller::Restart()
{
    m_projectiles_remaining = m_max_projectiles;

    m_levelBuilder.Build();

    m_state_machine.Transition(States::PlayingState);
}

Camera3D Game_Controller::getCamera() const
{
    return m_camera_manager.getCamera();
}

void Game_Controller::UpdateGameplay(cyclone::real _dt)
{
    m_sceneObjects.update(_dt);
}

void Game_Controller::HandleGameplayInput(
    const InputController::InputSnapshot& _snapshot,
    cyclone::real _dt)
{
    m_launcher.setYaw(
        m_launcher.getYaw() +
        _snapshot.m_horizontal_axis * 30.0f * _dt
    );

    m_launcher.setPitch(
        m_launcher.getPitch() +
        _snapshot.m_vertical_axis * 30.0f * _dt
    );

    m_launcher.setSpeed(
        m_launcher.getSpeed() +
        _snapshot.m_speed_axis * 5.0f * _dt
    );

    Firing(_snapshot, _dt);
}

int Game_Controller::getProjectilesRemaining() const
{
    return m_projectiles_remaining;
}

int Game_Controller::getActiveProjectileCount() const
{
    return m_sceneObjects.getActiveProjectileCount();
}

void Game_Controller::ChangeState(States _next)
{
    m_state_machine.Transition(_next);
}

void Game_Controller::StartGame()
{
    m_levelBuilder.Build();
}

void Game_Controller::ClearLevel()
{
    m_sceneObjects.Clear();
    m_trajectory_predictor.Clear();
}

void Game_Controller::SwitchProjectiles()
{
    if (m_selected_projectiles == projectileKind::Standard)
    {
        m_selected_projectiles = projectileKind::Heavy;
    }
    else
    {
        m_selected_projectiles = projectileKind::Standard;
    }
}

const char* Game_Controller::getProjectileName()
{
    switch (m_selected_projectiles)
    {
    case projectileKind::Standard:
        return "Standard";
    case projectileKind::Heavy:
        return "Heavy";
    }

    return "Unknown";
}

bool Game_Controller::AreAllBlocksDestroyed() const
{
    return m_sceneObjects.AreAllBlocksDestroyed();
}

void Game_Controller::SetGameResult(GameResult _result)
{
    m_state_machine.SetGameResult(_result);
}
