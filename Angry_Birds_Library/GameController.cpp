#include "pch.h"
#include "GameController.h"

Game_Controller::Game_Controller()
    : m_orbit_camera(
        Vector3{ 0.0f, 0.0f, 0.0f },
        12.0f,
        90.0f),
    m_sceneObjects(m_physicsWorld),
    m_levelBuilder(m_sceneObjects)
    m_stateMachine(*this)
{
    m_camera_manager.setController(m_orbit_camera);
    m_levelBuilder.Build();

    m_stateMachine.Initialize();
}

void Game_Controller::ProcessInput()
{
    InputController::InputSnapshot snapshot =
        m_input_controller.Capture();

    m_camera_manager.Update(GetFrameTime(), snapshot);

    float dt = GetFrameTime();

    m_stateMachine.Update(dt, snapshot);
}

void Game_Controller::Firing(InputController::InputSnapshot _snapshot, float _dt)
{
    ShotSettings settings = 
        m_launcher.BuildShotSettings(projectileKind::Standard);
    m_trajectory_predictor.PredictUntilContact(settings);

    if (_snapshot.m_shoot_pressed)
    {
        switch (settings.getProjectileKind())
        {
        case projectileKind::Standard:
        {
            auto id = m_sceneObjects.createEntity<StandardProjectile>();
            FireProjectile(id, settings);
        }

        case projectileKind::Heavy:
        {
            auto id = m_sceneObjects.createEntity<HeavyProjectile>();
            FireProjectile(id, settings);
        }
        }
    }
}

void Game_Controller::FireProjectile(std::optional<EntityId> _id, const ShotSettings& _settings)
{
    if (_id.has_value())
    {
        auto* projectile = m_sceneObjects.getEntity(*_id);

        if (projectile)
            projectile->Fire(_settings);
    }
}

void Game_Controller::FixedTick(cyclone::real _dt)
{
    m_physicsWorld.Step(_dt);
}

void Game_Controller::Draw()
{
    m_trajectory_predictor.Draw(m_camera_manager.getCamera());
    m_sceneObjects.Draw();
}

void Game_Controller::Restart()
{
    m_sceneObjects.clear();

    m_levelBuilder.Build();

    m_stateMachine.Transition(States::StartState);
}

Camera3D Game_Controller::getCamera() const
{
    return m_camera_manager.getCamera();
}

void Game_Controller::UpdateGameplay(cyclone::real _dt)
{
    m_sceneObjects.update(_dt);
}

void Game_Controller::StartGame()
{
    m_stateMachine.Transition(States::PlayingState);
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
