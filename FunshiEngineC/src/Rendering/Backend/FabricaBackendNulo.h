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
#ifndef FABRICABACKENDNULO_H
#define FABRICABACKENDNULO_H

#include "IBackendFactory.h"

namespace Rendering {
namespace Backend {

// Fabrica por defecto de Core: no hay API grafica implementada, asi que el
// backend nulo permite que el editor y el runtime arranquen sin dibujar.
class FabricaBackendNulo : public IBackendFactory {
public:
    std::unique_ptr<IRenderBackend> crear() override;
    const char* id() const override;
};

} // namespace Backend
} // namespace Rendering

#endif // FABRICABACKENDNULO_H
