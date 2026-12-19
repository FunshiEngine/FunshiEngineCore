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
#include "ShaderProgram.h"

using Rendering::Backend::IRenderBackend;
using Rendering::Backend::kInvalidHandle;

ShaderProgram ShaderProgram::create(Rendering::Contrato::ShaderKind kind) {
    return create(Rendering::Backend::activeBackend(), kind);
}

ShaderProgram ShaderProgram::create(IRenderBackend& backend,
                                    Rendering::Contrato::ShaderKind kind) {
    ShaderProgram program;
    program.backend_ = &backend;
    program.program_ = backend.createProgram(kind);
    return program;
}

ShaderProgram::~ShaderProgram() {
    if (program_ != kInvalidHandle) backend().destroyProgram(program_);
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept
    : program_(other.program_), backend_(other.backend_) {
    other.program_ = kInvalidHandle;
    other.backend_ = nullptr;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
    if (this != &other) {
        if (program_ != kInvalidHandle) backend().destroyProgram(program_);
        program_ = other.program_;
        backend_ = other.backend_;
        other.program_ = kInvalidHandle;
        other.backend_ = nullptr;
        uniformLocations_.clear();
    }
    return *this;
}

IRenderBackend& ShaderProgram::backend() const {
    return *backend_;
}

void ShaderProgram::use() const {
    if (program_ != kInvalidHandle) backend().useProgram(program_);
}

void ShaderProgram::unbind() {
    Rendering::Backend::activeBackend().useProgram(kInvalidHandle);
}

void ShaderProgram::unbind(IRenderBackend& backend) {
    backend.useProgram(kInvalidHandle);
}

int ShaderProgram::findUniform(const char* name) const {
    auto it = uniformLocations_.find(name);
    if (it != uniformLocations_.end()) return it->second;

    int location = program_ != kInvalidHandle
                       ? backend().uniformLocation(program_, name)
                       : -1;
    uniformLocations_.emplace(name, location);
    return location;
}

void ShaderProgram::setMat4(const char* name, const glm::mat4& value) {
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformMat4(loc, value);
}

void ShaderProgram::setMat4Array(const char* name, const glm::mat4* values,
                                 int count) {
    if (!values || count <= 0) return;
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformMat4Array(loc, values, count);
}

void ShaderProgram::setMat3(const char* name, const glm::mat3& value) {
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformMat3(loc, value);
}

void ShaderProgram::setVec3(const char* name, const glm::vec3& value) {
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformVec3(loc, value);
}

void ShaderProgram::setVec4(const char* name, const float* value) {
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformVec4(loc, value);
}

void ShaderProgram::setFloat(const char* name, float value) {
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformFloat(loc, value);
}

void ShaderProgram::setInt(const char* name, int value) {
    const int loc = findUniform(name);
    if (loc < 0) return;
    backend().setUniformInt(loc, value);
}
