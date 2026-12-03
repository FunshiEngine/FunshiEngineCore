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
#ifndef COMPOSICIONBACKEND_H
#define COMPOSICIONBACKEND_H

#include <memory>

#include "FabricaBackendNulo.h"
#include "IBackendFactory.h"

// La variante puede aportar su fabrica (y su backend) por definicion de
// compilacion, sin que Core/Editor nombren ninguna API grafica:
//   FUNSHI_BACKEND_FACTORY_HEADER="Ruta/ALa/Fabrica.h"
//   FUNSHI_BACKEND_FACTORY_EXPR="std::make_unique<MiFabrica>()"
#ifdef FUNSHI_BACKEND_FACTORY_HEADER
#include FUNSHI_BACKEND_FACTORY_HEADER
#endif

namespace Rendering {
namespace Backend {

// Punto de composicion de los ejecutables (S6): elige la fabrica concreta.
// Sin variante enlazada, Core monta el backend nulo para que el editor y el
// runtime arranquen aunque no haya API grafica implementada.
inline std::unique_ptr<IBackendFactory> crearFabricaBackendDelEjecutable() {
#ifdef FUNSHI_BACKEND_FACTORY_HEADER
#ifndef FUNSHI_BACKEND_FACTORY_EXPR
#error "FUNSHI_BACKEND_FACTORY_HEADER requiere FUNSHI_BACKEND_FACTORY_EXPR"
#endif
    return FUNSHI_BACKEND_FACTORY_EXPR();
#else
    return std::make_unique<FabricaBackendNulo>();
#endif
}

} // namespace Backend
} // namespace Rendering

#endif // COMPOSICIONBACKEND_H
