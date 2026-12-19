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
#include "GestorShaders.h"

#include "ShaderException.h"

namespace Rendering {

GestorShaders::GestorShaders(Backend::IRenderBackend& backend)
    : backend_(backend) {}

bool GestorShaders::tipoDeNombre(const std::string& nombre,
                                 Contrato::ShaderKind& tipo) {
    using Contrato::ShaderKind;
    if (nombre == "malla") tipo = ShaderKind::Malla;
    else if (nombre == "linea") tipo = ShaderKind::Lineas;
    else if (nombre == "sprite") tipo = ShaderKind::Sprites;
    else if (nombre == "cielo") tipo = ShaderKind::Cielo;
    else if (nombre == "cubemap") tipo = ShaderKind::Cubemap;
    else if (nombre == "terreno") tipo = ShaderKind::Terreno;
    else if (nombre == "terreno_profundidad") tipo = ShaderKind::TerrenoProfundidad;
    else if (nombre == "particulas") tipo = ShaderKind::Particulas;
    else if (nombre == "ui3d") tipo = ShaderKind::UI3D;
    else if (nombre == "profundidad") tipo = ShaderKind::Profundidad;
    else if (nombre == "profundidad_cubo") tipo = ShaderKind::ProfundidadCubo;
    else return false;
    return true;
}

std::shared_ptr<ShaderProgram> GestorShaders::obtener(
    const std::string& nombre) {
    const auto existente = programas_.find(nombre);
    if (existente != programas_.end()) return existente->second;

    Contrato::ShaderKind tipo;
    if (!tipoDeNombre(nombre, tipo))
        throw ShaderIncludeException("No hay ningun shader con el nombre: " +
                                      nombre);

    // emplace no inserta si la construccion lanza: un shader que no compila
    // no deja una entrada a medias en el mapa.
    auto programa = std::make_shared<ShaderProgram>(
        ShaderProgram::create(backend_, tipo));
    return programas_.emplace(nombre, std::move(programa)).first->second;
}

bool GestorShaders::tiene(const std::string& nombre) const noexcept {
    Contrato::ShaderKind tipo;
    return tipoDeNombre(nombre, tipo);
}

void GestorShaders::invalidar() {
    programas_.clear();
}

std::size_t GestorShaders::cantidadProgramas() const noexcept {
    return programas_.size();
}

}  // namespace Rendering
