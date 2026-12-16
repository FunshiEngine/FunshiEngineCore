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
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "RuntimeInput.h"

#include "../Scenes/GameScene.h"

RuntimeInput* RuntimeInput::instancia = nullptr;

RuntimeInput::RuntimeInput(GameScene* escena) : scene(escena) {}

RuntimeInput::~RuntimeInput() {
    if (instancia == this) instancia = nullptr;
}

void RuntimeInput::registrarCallbacks(GLFWwindow* window) {
    instancia = this;
    glfwSetKeyCallback(window, RuntimeInput::teclado_callback);
    glfwSetCursorPosCallback(window, RuntimeInput::mouse_callback);
}

void RuntimeInput::teclado_callback(GLFWwindow* window, int key, int scancode,
                                    int action, int mods) {
    (void)window;
    (void)scancode;
    (void)mods;
    if (instancia && instancia->scene)
        instancia->scene->registrarTeclaScript(key, action);
}

void RuntimeInput::mouse_callback(GLFWwindow* window, double xpos,
                                  double ypos) {
    (void)window;
    if (instancia && instancia->scene)
        instancia->scene->registrarMouseScript(xpos, ypos);
}
