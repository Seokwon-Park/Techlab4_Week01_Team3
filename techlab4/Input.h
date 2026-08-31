#pragma once

#include "KeyCode.h"

class FInput
{
public:
    static bool IsKeyPressed(EKeyCode KeyCode);
    static bool IsKeyReleased(EKeyCode KeyCode);
    static bool IsKeyDown(EKeyCode KeyCode);

    static void UpdateKeyStates();
    static void SetKeyDown(int VirtualKey, bool bIsDown);

private:
    FInput() = delete;

    static inline bool bKeyStates[256] = {};
    static inline bool bPrevKeyStates[256] = {};
};