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
#ifndef RUNTIMEAPP_H
#define RUNTIMEAPP_H

#include <string>

namespace Rendering {
namespace Backend {
class IBackendFactory;
}
} // namespace Rendering

namespace RuntimeApp {

// Opciones del runtime de juego exportado (contrato de Core, S5).
//
// El runtime NO conoce el editor: no incluye GUIManager, MenuGUI, EditorInput,
// EditorConfig ni la maquina de estados de la aplicacion. Solo arranca la
// ventana, carga la escena, corre el bucle de simulacion y dibuja.
struct OpcionesRuntime {
    // Proyecto/escena a cargar. Vacio: se lee JuegoExportado.json junto al
    // ejecutable. Un valor explicito (--proyecto) tiene prioridad.
    std::string proyecto;
    // Arrancar en modo juego (el runtime exportado siempre juega, pero el
    // campo deja la puerta abierta a un visor/editor de variante).
    bool modoJuego = true;
    // Argumentos del proceso: los usa el backend web (CEF) y el log.
    int argc = 0;
    char** argv = nullptr;
};

// Punto de entrada del runtime. La variante inyecta la fabrica del backend
// concreto (OpenGL, Vulkan, ...); sin backend disponible el motor cae al nulo
// y el juego sigue corriendo sin dibujar.
int ejecutar(const OpcionesRuntime& opciones,
             Rendering::Backend::IBackendFactory& fabricaBackend);

} // namespace RuntimeApp

#endif // RUNTIMEAPP_H
