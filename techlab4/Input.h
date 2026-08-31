#pragma once

#include "KeyCode.h"
#include "MouseButton.h"

class FInput
{
public:
    static bool IsKeyPressed(EKeyCode KeyCode);
    static bool IsKeyReleased(EKeyCode KeyCode);
    static bool IsKeyDown(EKeyCode KeyCode);

    static bool IsMouseDown(EMouseButton MouseCode);
    static bool IsMousePressed(EMouseButton MouseCode);
    static bool IsMouseReleased(EMouseButton MouseCode);

    static void UpdateInputStates();
    static void SetKeyDown(int VirtualKey, bool bIsDown);
    static void SetMouseButtonDown(EMouseButton MouseCode, bool bIsDown);

private:
    FInput() = delete;

    static inline bool bMouseStates[5] = {};
    static inline bool bPrevMouseStates[5] = {};

    static inline bool bKeyStates[256] = {};
    static inline bool bPrevKeyStates[256] = {};
};