/**
 * GamepadManager - Lectura de mandos Xbox en Windows mediante XInput.
 *
 * No anade ninguna dependencia: XInput se carga en tiempo de ejecucion
 * (xinput1_4.dll -> xinput1_3.dll -> xinput9_1_0.dll), asi que el plugin
 * sigue cargando aunque no haya mando conectado o falte la DLL.
 *
 * El orden de los botones (0..15) es el mismo que el de KeyDefine en
 * Define.cpp ("pad_a", "pad_b", ...) y que KeyUse en
 * Resources/Bango Cat/mode/xbox/config.json. No cambiarlo sin cambiar
 * los otros dos.
 *
 * Limitacion conocida de XInput: el boton Guia (Xbox) no se puede leer
 * con XInputGetState, por eso no esta en la lista.
 */
#pragma once

#ifdef _WIN32
#include <Windows.h>
#include <Xinput.h>
#endif

struct GamepadState
{
    bool connected;
    // 0 A, 1 B, 2 X, 3 Y, 4 LB, 5 RB, 6 LT, 7 RT, 8 Back(View),
    // 9 Start(Menu), 10 LS, 11 RS, 12 D-pad arriba, 13 abajo,
    // 14 izquierda, 15 derecha.
    bool buttons[16];
    // Sticks normalizados a [-1, 1] (Y positivo = hacia arriba),
    // con zona muerta aplicada. Gatillos a [0, 1].
    float leftX;
    float leftY;
    float rightX;
    float rightY;
    float leftTrigger;
    float rightTrigger;

    GamepadState()
        : connected(false)
        , leftX(0.0f)
        , leftY(0.0f)
        , rightX(0.0f)
        , rightY(0.0f)
        , leftTrigger(0.0f)
        , rightTrigger(0.0f)
    {
        for (int i = 0; i < 16; i++)
            buttons[i] = false;
    }
};

class GamepadManager
{
public:
    // Activa/desactiva el sondeo (ajuste "gamepad" de la fuente OBS).
    static void SetEnabled(bool enabled);
    static bool IsEnabled();

    // Indice del mando XInput a leer (0..3). Por defecto 0, el primer mando.
    static void SetIndex(int index);

    // Lee el mando seleccionado y rellena `state`. Devuelve true si hay
    // un mando conectado. Es barato (~microsegundos): se llama una vez
    // por fotograma desde View::Render().
    static bool Poll(GamepadState &state);

private:
#ifdef _WIN32
    static bool LoadXInput();
    static void ApplyDeadzone(SHORT rawX, SHORT rawY, SHORT deadzone,
                              float &outX, float &outY);
#endif

    static bool s_enabled;
    static int s_index;
};
