/**
 * GamepadManager - Lectura de mandos Xbox en Windows mediante XInput.
 * Ver GamepadManager.hpp para el contrato y las limitaciones.
 */
#include "GamepadManager.hpp"

#include <math.h>

bool GamepadManager::s_enabled = true;
int GamepadManager::s_index = 0;

void GamepadManager::SetEnabled(bool enabled)
{
    s_enabled = enabled;
}

bool GamepadManager::IsEnabled()
{
    return s_enabled;
}

void GamepadManager::SetIndex(int index)
{
    if (index < 0)
        index = 0;
    if (index > 3)
        index = 3;
    s_index = index;
}

#ifdef _WIN32

namespace {
// Puntero a XInputGetState, resuelto una sola vez. El HMODULE se deja
// cargado durante toda la vida del proceso a proposito.
typedef DWORD(WINAPI *PFN_XInputGetState)(DWORD, XINPUT_STATE *);
PFN_XInputGetState g_pfnXInputGetState = NULL;
bool g_xinputTried = false;
} // namespace

bool GamepadManager::LoadXInput()
{
    if (g_xinputTried)
        return g_pfnXInputGetState != NULL;
    g_xinputTried = true;

    // Probar de mas nueva a mas antigua.
    static const char *kDlls[] = {
        "xinput1_4.dll",   // Windows 8+
        "xinput1_3.dll",   // DirectX SDK / Windows 7
        "xinput9_1_0.dll", // Windows Vista / 7 (incluido en el SO)
    };
    for (int i = 0; i < 3; i++)
    {
        HMODULE handle = LoadLibraryA(kDlls[i]);
        if (handle == NULL)
            continue;
        g_pfnXInputGetState = reinterpret_cast<PFN_XInputGetState>(
            GetProcAddress(handle, "XInputGetState"));
        if (g_pfnXInputGetState != NULL)
            return true;
    }
    return false;
}

void GamepadManager::ApplyDeadzone(SHORT rawX, SHORT rawY, SHORT deadzone,
                                   float &outX, float &outY)
{
    float fx = static_cast<float>(rawX);
    float fy = static_cast<float>(rawY);
    float magnitude = sqrtf(fx * fx + fy * fy);
    float dz = static_cast<float>(deadzone);

    if (magnitude < dz)
    {
        outX = 0.0f;
        outY = 0.0f;
        return;
    }

    // Reescalar para que justo fuera de la zona muerta sea ~0 y el
    // tope sea 1, manteniendo la direccion.
    float scaled = (magnitude - dz) / (32767.0f - dz);
    if (scaled > 1.0f)
        scaled = 1.0f;
    outX = (fx / magnitude) * scaled;
    outY = (fy / magnitude) * scaled;
}

bool GamepadManager::Poll(GamepadState &state)
{
    state = GamepadState();

    if (!s_enabled)
        return false;
    if (!LoadXInput())
        return false;

    XINPUT_STATE xs;
    ZeroMemory(&xs, sizeof(xs));
    if (g_pfnXInputGetState(static_cast<DWORD>(s_index), &xs) !=
        ERROR_SUCCESS)
        return false;

    const XINPUT_GAMEPAD &g = xs.Gamepad;
    state.connected = true;

    state.buttons[0] = (g.wButtons & XINPUT_GAMEPAD_A) != 0;
    state.buttons[1] = (g.wButtons & XINPUT_GAMEPAD_B) != 0;
    state.buttons[2] = (g.wButtons & XINPUT_GAMEPAD_X) != 0;
    state.buttons[3] = (g.wButtons & XINPUT_GAMEPAD_Y) != 0;
    state.buttons[4] = (g.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
    state.buttons[5] = (g.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
    // Gatillos: analogicos 0..255, y digitales a partir de 30.
    state.leftTrigger = static_cast<float>(g.bLeftTrigger) / 255.0f;
    state.rightTrigger = static_cast<float>(g.bRightTrigger) / 255.0f;
    state.buttons[6] = g.bLeftTrigger > 30;
    state.buttons[7] = g.bRightTrigger > 30;
    state.buttons[8] = (g.wButtons & XINPUT_GAMEPAD_BACK) != 0;
    state.buttons[9] = (g.wButtons & XINPUT_GAMEPAD_START) != 0;
    state.buttons[10] = (g.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) != 0;
    state.buttons[11] = (g.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0;
    state.buttons[12] = (g.wButtons & XINPUT_GAMEPAD_DPAD_UP) != 0;
    state.buttons[13] = (g.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0;
    state.buttons[14] = (g.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) != 0;
    state.buttons[15] = (g.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0;

    ApplyDeadzone(g.sThumbLX, g.sThumbLY,
                  XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE, state.leftX,
                  state.leftY);
    ApplyDeadzone(g.sThumbRX, g.sThumbRY,
                  XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE, state.rightX,
                  state.rightY);
    return true;
}

#else // !_WIN32

bool GamepadManager::Poll(GamepadState &state)
{
    state = GamepadState();
    return false;
}

#endif // _WIN32
