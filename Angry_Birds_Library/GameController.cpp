#include "pch.h"
#include "GameController.h"

Game_Controller::Game_Controller()
    : m_orbit_camera(
        Vector3{ 0.0f, 0.0f, 0.0f },
        12.0f,
        90.0f),
    m_sceneObjects(m_physicsWorld),
    m_levelBuilder(m_sceneObjects)
{
    m_camera_manager.setController(m_orbit_camera);
    m_levelBuilder.Build();
}

void Game_Controller::ProcessInput()
{
    InputController::InputSnapshot snapshot =
        m_input_controller.Capture();

    m_camera_manager.Update(GetFrameTime(), snapshot);

    float dt = GetFrameTime();

    m_launcher.setYaw(
        m_launcher.getYaw() +
        snapshot.m_horizontal_axis * 30.0f * dt
    );

    m_launcher.setPitch(
        m_launcher.getPitch() +
        snapshot.m_vertical_axis * 30.0f * dt
    );

    m_launcher.setSpeed(
        m_launcher.getSpeed() +
        snapshot.m_speed_axis * 5.0f * dt
    );
    Firing(snapshot, dt);
}

void Game_Controller::Firing(InputController::InputSnapshot _snapshot, float _dt)
{
    if (_snapshot.m_shoot_pressed)
    {
        ShotSettings settings =
            m_launcher.BuildShotSettings(projectileKind::Standard);

        switch (settings.getProjectileKind())
        {
        case projectileKind::Standard:
        {
            auto id =
                m_sceneObjects.createEntity<StandardProjectile>();

            if (id.has_value())
            {
                auto* projectile =
                    dynamic_cast<Projectile*>(
                        m_sceneObjects.getEntity(*id)
                        );

                if (projectile)
                    projectile->Fire(settings);
            }
            break;
        }

        case projectileKind::Heavy:
        {
            auto id =
                m_sceneObjects.createEntity<HeavyProjectile>();

            if (id.has_value())
            {
                auto* projectile =
                    dynamic_cast<Projectile*>(
                        m_sceneObjects.getEntity(*id)
                        );

                if (projectile)
                    projectile->Fire(settings);
            }
            break;
        }
        }
    }
    m_sceneObjects.update(_dt);
}

void Game_Controller::FixedTick(cyclone::real _dt)
{
    m_physicsWorld.Step(_dt);
}

void Game_Controller::Draw()
{
    m_sceneObjects.Draw();
}

void Game_Controller::Restart()
{
    m_sceneObjects.clear();
}

Camera3D Game_Controller::getCamera() const
{
    return m_camera_manager.getCamera();
}