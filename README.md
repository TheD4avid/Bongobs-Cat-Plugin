
# Bongobs Cat OBS Plugin
 Obs Live2d 插件
 Bongo cat overlay for OBS plugin. This plugin is based on the built in Live2d CubismNativeFrameWork & Opengl. 
# 支持
* 支持 OBS Studio version : 25.0.0+
# Support
* Support OBS Studio version** : 25.0.0+
# 如何使用
* 下载 [Bongo.Cat.zip](https://github.com/a1928370421/Bongobs-Cat-Plugin/releases/download/0.1.1/Bango.Cat.zip)
* 解压缩文件到OBS根目录
# How to use
* Download [Bongo.Cat.zip](https://github.com/a1928370421/Bongobs-Cat-Plugin/releases/download/0.1.1/Bango.Cat.zip)
* Unzip file to OBS root direction
# Bongo cat
![](https://github.com/a1928370421/Bongobs-Cat-Plugin/blob/master/Resources/Bango%20Cat/ezgif-2-81825e3faab3.gif)

# Modo mando Xbox / Xbox controller mode

Nuevo modo `xbox`: en vez del gato con teclado, muestra una plantilla de un
mando Xbox que reacciona en vivo al mando conectado por USB o Bluetooth.

New mode `xbox`: instead of the keyboard cat, it shows an Xbox controller
template that reacts live to the connected controller (USB or Bluetooth).

## Como usarlo / How to use

1. Conecta el mando Xbox **antes** de abrir OBS (Windows lo reconoce como
   mando XInput).
2. En OBS, en la fuente `bongobs cat`, elige **Mode: xbox**.
3. Activa **Xbox Controller** en las propiedades de la fuente. Si tienes
   varios mandos, cambia **Controller Index (0-3)** hasta dar con el tuyo.

## Que trackea / What it tracks

* Botones: A, B, X, Y, LB, RB, View (Back), Menu (Start), L3, R3 y D-pad
  (arriba, abajo, izquierda, derecha). Cada boton se ilumina en verde (o en
  su color) al pulsarlo.
* Sticks: el izquierdo y el derecho se mueven en la plantilla segun la
  inclinacion real, con zona muerta.
* Gatillos LT / RT: se iluminan con una intensidad proporcional a la
  presion (analogicos), y cuentan como pulsados a partir de ~12%.

## Limitaciones

* Solo Windows, solo mandos compatibles con XInput (Xbox One / Series y
  la mayoria de mandos con driver XInput). Mandos DirectInput puros no se
  ven.
* El boton Guia (Xbox) **no** se puede leer con XInput, asi que no se
  ilumina.
* Los assets del mando estan en `Resources/Bango Cat/mode/xbox/`: si
  quieres otra plantilla, sustituye los PNG manteniendo los nombres y el
  tamano 612x354. El recorrido de los sticks se ajusta en
  `mode/xbox/config.json` (`StickTravelPx`).

## Como funciona (para desarrolladores)

* `GamepadManager.{hpp,cpp}`: lee el mando con `XInputGetState`, cargando
  la DLL en tiempo de ejecucion (`xinput1_4.dll` -> `xinput1_3.dll` ->
  `xinput9_1_0.dll`). Sin dependencias nuevas.
* `View::RenderGamepad()`: sondea el mando una vez por fotograma y
  actualiza `EventManager` (botones) y los sprites de sticks y gatillos.
* Los botones usan el mismo mecanismo que las teclas: `KeyDefine` en
  `Define.cpp` (`pad_a` ... `pad_right`, indices 61..76) + `KeyUse` en
  `mode/xbox/config.json` + un PNG por boton en `mode/xbox/keyboard/`.
