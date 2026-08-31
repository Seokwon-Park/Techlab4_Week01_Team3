#include "Input.h"
#include <cstring>

bool FInput::IsKeyDown(EKeyCode KeyCode)
{
    return bKeyStates[static_cast<int>(KeyCode)];
}

bool FInput::IsKeyPressed(EKeyCode KeyCode)
{
    const int Index = static_cast<int>(KeyCode);
    return bKeyStates[Index] && !bPrevKeyStates[Index];
}

bool FInput::IsKeyReleased(EKeyCode KeyCode)
{
    const int Index = static_cast<int>(KeyCode);
    return !bKeyStates[Index] && bPrevKeyStates[Index];
}

void FInput::SetKeyDown(int VirtualKey, bool bIsDown)
{
    if (VirtualKey < 256)
    {
        bKeyStates[VirtualKey] = bIsDown;
    }
}

void FInput::UpdateKeyStates()
{
    std::memcpy(bPrevKeyStates, bKeyStates, sizeof(bKeyStates));
}