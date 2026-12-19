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
#ifndef SHADERPROGRAM_H
#define SHADERPROGRAM_H

#include <glm/glm.hpp>

#include <string>
#include <unordered_map>

#include "../Backend/IRenderBackend.h"
#include "../ContratoRender.h"

// Programa de shaders RAII: lo pide al backend y libera el handle en el
// destructor. El motor pide el programa por tipo (Contrato::ShaderKind); el
// fuente del shader vive en el backend, porque cada API tiene su dialecto.
// El backend puede inyectarse (lo reparte el gestor de shaders) o tomarse del
// activo. Los setters cachean el token del uniforme contra el backend: un
// uniforme optimizado devuelve -1 y se ignora sin ruido.
class ShaderProgram {
private:
    Rendering::Backend::Handle program_ = Rendering::Backend::kInvalidHandle;
    Rendering::Backend::IRenderBackend* backend_ = nullptr;
    mutable std::unordered_map<std::string, int> uniformLocations_;

    int findUniform(const char* name) const;
    Rendering::Backend::IRenderBackend& backend() const;

    ShaderProgram() = default;

public:
    ~ShaderProgram();
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram&& other) noexcept;
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;

    // Pide al backend activo el programa del tipo indicado.
    static ShaderProgram create(Rendering::Contrato::ShaderKind kind);

    // Pide el programa al backend indicado, sin depender del activo.
    static ShaderProgram create(Rendering::Backend::IRenderBackend& backend,
                                Rendering::Contrato::ShaderKind kind);

    Rendering::Backend::Handle getProgramId() const { return program_; }
    bool isValid() const {
        return program_ != Rendering::Backend::kInvalidHandle;
    }

    void use() const;
    // Deja el pipeline sin programa: sobre el backend activo o el inyectado.
    static void unbind();
    static void unbind(Rendering::Backend::IRenderBackend& backend);

    void setMat4(const char* name, const glm::mat4& value);
    void setMat4Array(const char* name, const glm::mat4* values, int count);
    void setMat3(const char* name, const glm::mat3& value);
    void setVec3(const char* name, const glm::vec3& value);
    void setVec4(const char* name, const float* value);
    void setFloat(const char* name, float value);
    void setInt(const char* name, int value);
};

#endif
