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
#ifndef IBACKENDFACTORY_H
#define IBACKENDFACTORY_H

#include <memory>

namespace Rendering {
namespace Backend {

class IRenderBackend;

// Fabrica del backend grafico concreto (OpenGL, Vulkan, ...).
//
// El motor y el editor no conocen ninguna API: reciben esta fabrica desde el
// punto de composicion (main de la variante) y piden con crear() el backend
// activo. Asi el mismo codigo de Core/Editor se compone con cualquier API sin
// condicionales por backend.
class IBackendFactory {
public:
    virtual ~IBackendFactory() = default;

    // Crea e instala el backend que la variante aporta. Puede devolver
    // nullptr si no hay backend disponible; el llamador cae al nulo.
    virtual std::unique_ptr<IRenderBackend> crear() = 0;

    // Identificador estable para logs/diagnostico ("nulo", "opengl", ...).
    virtual const char* id() const = 0;
};

} // namespace Backend
} // namespace Rendering

#endif // IBACKENDFACTORY_H
