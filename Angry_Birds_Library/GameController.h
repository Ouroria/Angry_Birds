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
#include "../Angry_Birds_Library/SceneObject.h"
#include "LevelBuilder.h"

class Game_Controller
{
public:
    Game_Controller();

    void processInput();
    void firing(InputController::InputSnapshot _snapshot, float _dt);
    void fixedTick(cyclone::real _dt);
    void draw() const;
    void restart();
    Camera3D GetCamera() const;
    const Launcher& GetLauncher() const;
    void Draw();

private:
    InputController m_input_controller;
    OrbitCamera m_orbit_camera;
    CameraManager m_camera_manager;
    SceneObjects m_sceneObjects;
    Launcher m_launcher;
    LevelBuilder m_levelBuilder;
};

#endif