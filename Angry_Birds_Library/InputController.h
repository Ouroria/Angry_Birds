#ifndef ANGRY_BIRD_INPUT_INPUTCONTROLLER_H
#define ANGRY_BIRD_INPUT_INPUTCONTROLLER_H

#include "raylib.h"

class InputController
{
    enum class E_Keys {
        kA = 0,
        kCount
    };
public:
    struct InputSnapshot
    {
        bool m_right_mouse_button_down;
        bool m_shoot_pressed = false;
        bool m_start_pressed = false;
        bool m_restart_pressed = false;
        bool m_switch_pressed = false;
        Vector2 m_mouse_delta;
        float m_mouse_wheel;

        float m_horizontal_axis;
        float m_vertical_axis;
        float m_speed_axis;

        bool keys[(int)E_Keys::kCount];
        
    };
    int raylibKeys[(int)E_Keys::kCount] = { KEY_A };
    InputSnapshot Capture();
};

#endif