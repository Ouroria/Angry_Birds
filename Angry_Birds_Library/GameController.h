#ifndef ANGRY_BIRDS_GAME_CONTROLLER_H
#define ANGRY_BIRDS_GAME_CONTROLLER_H

#include "CameraManager.h"
#include "InputController.h"
#include "OrbitCamera.h"
#include "cyclone.h"
#include "Launcher.h"
#include "ObjectPool.h"
#include "SceneObject.h"
#include "StandardProjectile.h"
#include "HeavyProjectile.h"
#include "LevelBuilder.h"
#include "PhisicsWorld.h"
#include "TrajectoryPredictor.h"

class Game_Controller
{
public:
    Game_Controller();

    void ProcessInput();
    void Firing(InputController::InputSnapshot _snapshot, float _dt);
    void FixedTick(cyclone::real _dt);
    void Draw();
    void Restart();
    Camera3D getCamera() const;

private:
    InputController m_input_controller;
    OrbitCamera m_orbit_camera;
    CameraManager m_camera_manager;

    PhysicsWorld m_physicsWorld;
    SceneObjects m_sceneObjects;

    Launcher m_launcher;
    LevelBuilder m_levelBuilder;
    TrajectoryPredictor m_trajectory_predictor;
};

#endif