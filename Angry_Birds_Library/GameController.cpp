#include "pch.h"
#include "GameController.h"

Game_Controller::Game_Controller()
    : m_orbit_camera(
        Vector3{ 0.0f, 0.0f, 0.0f },
        12.0f,
        90.0f),
    m_levelBuilder(m_sceneObjects)
{
    m_camera_manager.SetController(m_orbit_camera);

    m_levelBuilder.build();
}

void Game_Controller::processInput()
{
    InputController::InputSnapshot snapshot =
        m_input_controller.Capture();

    m_camera_manager.Update(GetFrameTime(), snapshot);

    float dt = GetFrameTime();

    m_launcher.setYaw(
        m_launcher.getYaw() +
        snapshot.horizontal_axis * 30.0f * dt
    );

    m_launcher.setPitch(
        m_launcher.getPitch() +
        snapshot.vertical_axis * 30.0f * dt
    );

    m_launcher.setSpeed(
        m_launcher.getSpeed() +
        snapshot.speed_axis * 5.0f * dt
    );
    firing(snapshot, dt);
}

void Game_Controller::firing(InputController::InputSnapshot _snapshot, float _dt)
{
    if (_snapshot.shoot_pressed)
    {
        ShotSettings settings =
            m_launcher.buildShotSettings(projectileKind::Standard);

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
                    projectile->fire(settings);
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
                    projectile->fire(settings);
            }
            break;
        }
        }
    }
    m_sceneObjects.update(_dt);
}

void Game_Controller::fixedTick(cyclone::real _dt)
{
}

void Game_Controller::draw() const
{
    m_sceneObjects.draw();
}

void Game_Controller::restart()
{
    m_sceneObjects.clear();
}

Camera3D Game_Controller::GetCamera() const
{
    return m_camera_manager.GetCamera();
}

const Launcher& Game_Controller::GetLauncher() const
{
    return m_launcher;
}
