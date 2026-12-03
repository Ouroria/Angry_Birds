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
#include "GameStateMachine.h"

class Game_Controller
{
public:
    Game_Controller();

    void ProcessInput();

    void Firing(InputController::InputSnapshot _snapshot, float _dt);

    bool FireProjectile(std::optional<EntityId> _id, const ShotSettings& _settings);

    void FixedTick(cyclone::real _dt);

    void Draw();

    void DrawUI();

    void Restart();

    Camera3D getCamera() const;

    void UpdateGameplay(cyclone::real _dt);

    void HandleGameplayInput(
        const InputController::InputSnapshot& _snapshot,
        cyclone::real _dt);

    int getProjectilesRemaining() const;

    int getActiveProjectileCount() const;

    void ChangeState(States _next);

    void StartGame();

    void ClearLevel();

    void SwitchProjectiles();

    const char* getProjectileName();

    bool AreAllBlocksDestroyed() const;

    void SetGameResult(GameResult _result);

private:
    InputController m_input_controller;
    OrbitCamera m_orbit_camera;
    CameraManager m_camera_manager;

    PhysicsWorld m_physicsWorld;
    SceneObjects m_sceneObjects;

    Launcher m_launcher;
    LevelBuilder m_levelBuilder;
    TrajectoryPredictor m_trajectory_predictor;
    GameStateMachine m_state_machine;

    projectileKind m_selected_projectiles = projectileKind::Standard;
    static constexpr int m_max_projectiles = 5;
    int m_projectiles_remaining = m_max_projectiles;
};

#endif