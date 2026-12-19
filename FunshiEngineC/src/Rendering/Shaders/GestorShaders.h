/*
    FunshiEngineC - Motor de juegos 3D con API grafica intercambiable e ImGui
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
#ifndef GESTORSHADERS_H
#define GESTORSHADERS_H

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

#include "../ContratoRender.h"
#include "ShaderProgram.h"

namespace Rendering {
namespace Backend {
class IRenderBackend;
}

// Dueno de los programas de shader del motor.
//
// Un programa se identifica por un nombre y se resuelve a un tipo del contrato
// (Contrato::ShaderKind). El gestor lo pide al backend la primera vez y lo
// comparte con quien lo pide despues, asi el codigo que dibuja no necesita
// saber de donde sale el shader. El fuente, su dialecto y su compilacion son
// responsabilidad del backend: el motor solo conoce el tipo de programa.
//
// El backend se inyecta: el gestor no busca el localizador global.
class GestorShaders {
public:
    explicit GestorShaders(Backend::IRenderBackend& backend);

    // Los nombres que pide el codigo que dibuja. Cada uno corresponde a un
    // tipo del contrato; el backend decide como construirlo.
    static bool tipoDeNombre(const std::string& nombre,
                             Contrato::ShaderKind& tipo);

    std::shared_ptr<ShaderProgram> obtener(const std::string& nombre);
    bool tiene(const std::string& nombre) const noexcept;

    // Libera los programas compilados; los que se pidan despues se vuelven a
    // construir.
    void invalidar();

    std::size_t cantidadProgramas() const noexcept;

private:
    Backend::IRenderBackend& backend_;
    std::unordered_map<std::string, std::shared_ptr<ShaderProgram>> programas_;
};

}  // namespace Rendering

#endif  // GESTORSHADERS_H
