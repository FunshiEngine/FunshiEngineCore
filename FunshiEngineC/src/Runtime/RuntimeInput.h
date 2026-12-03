/*
    FunshiEngineC - Motor de juegos 3D con API grafica intercambiable
    Copyright 2026 Gianfranco Ivan Enrique

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.

    SPDX-License-Identifier: Apache-2.0
*/
#ifndef RUNTIMEINPUT_H
#define RUNTIMEINPUT_H

struct GLFWwindow;

class GameScene;

// Entrada del runtime de juego (S5): solo reenvia a la escena los eventos que
// consumen los scripts (teclas y posicion del mouse). No conoce estados de la
// aplicacion, atajos de editor ni captura de la interfaz.
class RuntimeInput {
public:
    explicit RuntimeInput(GameScene* escena);
    ~RuntimeInput();

    RuntimeInput(const RuntimeInput&) = delete;
    RuntimeInput& operator=(const RuntimeInput&) = delete;

    void registrarCallbacks(GLFWwindow* window);

    static void teclado_callback(GLFWwindow* window, int key, int scancode,
                                 int action, int mods);
    static void mouse_callback(GLFWwindow* window, double xpos, double ypos);

private:
    static RuntimeInput* instancia;

    GameScene* scene = nullptr;
};

#endif // RUNTIMEINPUT_H
