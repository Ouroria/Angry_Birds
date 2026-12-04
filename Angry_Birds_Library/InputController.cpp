#include "pch.h"
#include "InputController.h"

InputController::InputSnapshot InputController::Capture()
{
    InputSnapshot snapshot{};

    snapshot.m_right_mouse_button_down = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

    snapshot.m_mouse_delta = GetMouseDelta();

    snapshot.m_mouse_wheel = GetMouseWheelMove();

    //for (int i = 0; i < (int)E_Keys::kCount; ++i)
    //    snapshot.keys[i] = IsKeyDown(raylibKeys[i]);

    snapshot.m_horizontal_axis = static_cast<float>(IsKeyDown(KEY_D)) 
        - static_cast<float>(IsKeyDown(KEY_A));

    snapshot.m_vertical_axis = static_cast<float>(IsKeyDown(KEY_W)) 
        - static_cast<float>(IsKeyDown(KEY_S));

    snapshot.m_speed_axis = static_cast<float>(IsKeyDown(KEY_E)) 
        - static_cast<float>(IsKeyDown(KEY_Q));

    snapshot.m_shoot_pressed = IsKeyPressed(KEY_SPACE);

    snapshot.m_start_pressed = IsKeyPressed(KEY_ENTER);

    snapshot.m_restart_pressed = IsKeyPressed(KEY_R);

    snapshot.m_switch_pressed = IsKeyPressed(KEY_F);
    return snapshot;
}