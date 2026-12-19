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
#ifndef IRENDERBACKEND_H
#define IRENDERBACKEND_H

#include <cstddef>
#include <cstdint>
#include <memory>

#include <glm/glm.hpp>

#include "../ContratoRender.h"

namespace Rendering {
namespace Backend {

// Handle opaco a un recurso GPU (0 = vacio/null). El engine trabaja a traves
// de la interfaz; el backend concreto traduce cada handle a su objeto nativo
// (un id de buffer, una imagen, ...). La interfaz no filtra detalles de la API.
using Handle = std::uint64_t;
constexpr Handle kInvalidHandle = 0;

// Geometria CPU a subir a GPU (misma informacion que los parametros posicionales
// de MeshGPU::upload, pero agrupada para la interfaz).
struct MeshData {
    const float* vertices = nullptr;
    std::size_t vertexCount = 0;
    const float* normals = nullptr;
    std::size_t normalCount = 0;
    const float* uvs = nullptr;
    std::size_t uvCount = 0;
    const float* tangents = nullptr;
    std::size_t tangentCount = 0;
    const float* bitangents = nullptr;
    std::size_t bitangentCount = 0;
    const unsigned int* indices = nullptr;
    std::size_t indexCount = 0;
    // Skinning esqueletico opcional: 4 floats por vertice (indices y pesos).
    const float* boneIds = nullptr;
    std::size_t boneIdCount = 0;
    const float* boneWeights = nullptr;
    std::size_t boneWeightCount = 0;
};

// Filtro de muestreo de texturas 2D: Linear suaviza texels (por defecto),
// Nearest conserva bordes nitidos de sprites pixel-art / arcade.
enum class TextureFilter { Linear, Nearest };

// Formato de los pixels de una imagen 2D. RGBA8 es el color general; R8 y R16
// son mascaras y alturas de terreno. El backend traduce el formato a su API.
enum class TextureFormat { RGBA8, R8, R16 };

// Bytes por pixel de un formato.
constexpr int bytesPorPixel(TextureFormat formato) {
    return formato == TextureFormat::RGBA8 ? 4 : (formato == TextureFormat::R16 ? 2 : 1);
}

// Pixels de una imagen CPU (para subir texturas 2D), en el formato indicado
// (RGBA8 si no se dice otro).
struct Image2D {
    int width = 0;
    int height = 0;
    const unsigned char* pixels = nullptr;
    TextureFormat format = TextureFormat::RGBA8;
    // Genera la cadena de mipmaps (muestreo trilinear al minificar). Si el
    // backend no puede generarlos cae a lineal (solo el nivel base).
    bool generateMipmaps = false;
    TextureFilter filter = TextureFilter::Linear;
    bool clampToEdge = false;
};

// Funcion de comparacion de profundidad, en los terminos de la interfaz (no los
// de ninguna API). Solo se exponen las dos que el engine usa: la base del
// pipeline y la que acepta un fragmento en el plano lejano (fondo del Skybox).
enum class DepthFunc { Less, LessEqual };
constexpr DepthFunc kDepthFuncLess = DepthFunc::Less;
constexpr DepthFunc kDepthFuncLessEqual = DepthFunc::LessEqual;

// Modo de mezcla del lote. "Alfa" es la mezcla normal; "aditivo" suma el color
// (fuego, chispas, humo caliente). El consumidor del batch elige el modo.
enum class BlendMode { Alpha, Additive };
constexpr BlendMode kBlendModeAlpha = BlendMode::Alpha;
constexpr BlendMode kBlendModeAdditive = BlendMode::Additive;

// Contrato de backend grafico. Los recursos se crean/destruyen por handle y
// las operaciones de dibujado son el pipeline moderno completo: no queda
// superficie fixed-function. Los consumidores de la capa de entidades nunca ven
// la API grafica: todo pasa por aca (o por sus wrappers RAII).
//
// Las capacidades opcionales tienen implementacion por defecto que no dibuja:
// un backend que no las soporta sigue cumpliendo el contrato. Asi una API nueva
// puede incorporarse sin tocar el motor y sin condicionales por API.
class IRenderBackend {
public:
    virtual ~IRenderBackend() = default;

    // Prepara el backend para dibujar. ventanaNativa es el puntero opaco de la
    // ventana del sistema; el backend crea la superficie sobre la que dibuja.
    // El valor por defecto permite arrancar cuando no hay ventana (headless).
    virtual bool init(void* ventanaNativa = nullptr) = 0;
    virtual bool available() const = 0;

    // Limite de frame: beginFrame abre y endFrame cierra cada frame.
    virtual void beginFrame() = 0;
    virtual void endFrame() = 0;

    // --- Malla GPU ------------------------------------------------------------
    virtual Handle createMesh(const MeshData& data) = 0;
    virtual void destroyMesh(Handle mesh) = 0;
    // Dibuja un rango del EBO: firstIndex es el primer elemento e indexCount
    // cuantos se dibujan. Con 0 y el total, dibuja la malla entera.
    virtual void drawMesh(Handle mesh, unsigned int firstIndex,
                          unsigned int indexCount) = 0;

    // --- Batch de lineas (geometria expandida por LineBuilder) ----------------
    virtual Handle createLineBatch(const float* vertices,
                                   std::size_t vertexCount) = 0;
    virtual void destroyLineBatch(Handle batch) = 0;
    virtual void updateLineBatch(Handle batch, const float* vertices,
                                 std::size_t vertexCount) = 0;
    virtual void drawLineBatch(Handle batch, unsigned int vertexCount) = 0;

    // --- Batch de particulas (geometria expandida por ParticulasBuilder) ------
    virtual Handle createParticulasBatch(const float*, std::size_t) {
        return kInvalidHandle;
    }
    virtual void destroyParticulasBatch(Handle) {}
    virtual void updateParticulasBatch(Handle, const float*, std::size_t) {}
    virtual void drawParticulasBatch(Handle, unsigned int) {}

    // --- Textura 2D -----------------------------------------------------------
    virtual Handle createTexture2D(const Image2D& image) = 0;
    virtual void destroyTexture2D(Handle texture) = 0;
    virtual void bindTexture2D(Handle texture, int unit) = 0;
    virtual void updateTexture2D(Handle texture, const Image2D& image) = 0;
    // Reescribe un rectangulo de una textura ya creada (pincel de terreno).
    virtual void updateTexture2DRegion(Handle, int, int, const Image2D&) {}

    // --- Arreglo de texturas 2D ------------------------------------------------
    struct DescArregloTexturas2D {
        int width = 0;
        int height = 0;
        int layers = 0;
        TextureFormat format = TextureFormat::RGBA8;
        TextureFilter filter = TextureFilter::Linear;
        bool generateMipmaps = false;
        bool clampToEdge = false;
    };
    virtual Handle createTexture2DArray(const DescArregloTexturas2D&) {
        return kInvalidHandle;
    }
    virtual void destroyTexture2DArray(Handle) {}
    virtual void bindTexture2DArray(Handle, int /*unit*/) {}
    virtual void updateTexture2DArray(Handle, int /*capa*/, int /*x*/, int /*y*/,
                                      const Image2D&) {}
    virtual void generateMipmaps2DArray(Handle) {}

    // --- Textura Cubemap -----------------------------------------------------
    struct ImageCube {
        int width = 0;
        int height = 0;
        // En orden: +X, -X, +Y, -Y, +Z, -Z
        const unsigned char* faces[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
        bool generateMipmaps = false;
    };
    virtual Handle createTextureCube(const ImageCube& image) = 0;
    virtual void destroyTextureCube(Handle texture) = 0;
    virtual void bindTextureCube(Handle texture, int unit) = 0;

    // --- Programa de shaders (pipeline moderno) ------------------------------
    // El motor pide un programa por tipo (Contrato::ShaderKind) y el backend lo
    // construye con su propio dialecto: el fuente GLSL (o SPIR-V, o el que
    // corresponda) vive en el backend, no en el motor.
    virtual Handle createProgram(Contrato::ShaderKind kind) = 0;
    virtual void destroyProgram(Handle program) = 0;
    virtual void useProgram(Handle program) = 0;
    // Token opaco: en una API con uniforms por bloque puede ser un offset; -1
    // significa que el programa no expone ese uniforme.
    virtual int uniformLocation(Handle program, const char* name) = 0;
    virtual void setUniformMat4(int location, const glm::mat4& value) = 0;
    // Arreglo contiguo de matrices (uBones[MAX_BONES] para skinning en GPU).
    virtual void setUniformMat4Array(int location, const glm::mat4* values,
                                     int count) {
        if (count > 0 && values) setUniformMat4(location, values[0]);
    }
    virtual void setUniformMat3(int location, const glm::mat3& value) = 0;
    virtual void setUniformVec3(int location, const glm::vec3& value) = 0;
    virtual void setUniformVec4(int location, const float* value) = 0;
    virtual void setUniformFloat(int location, float value) = 0;
    virtual void setUniformInt(int location, int value) = 0;

    // --- Render target (textura con destino de render para viewports) --------
    virtual Handle createRenderTarget(int width, int height) = 0;
    virtual void destroyRenderTarget(Handle target) = 0;
    virtual void bindRenderTarget(Handle target) = 0;
    virtual void bindDefaultFramebuffer() = 0;
    virtual Handle renderTargetColorTexture(Handle target) const = 0;

    // --- Objetivo de profundidad (mapas de sombras) ---------------------------
    virtual Handle createDepthTarget(int /*size*/) { return kInvalidHandle; }
    virtual Handle createDepthTargetCubo(int /*size*/) { return kInvalidHandle; }
    virtual void bindDepthTargetCuboFace(Handle, int /*cara*/) {}
    virtual void destroyDepthTarget(Handle) {}
    virtual void bindDepthTarget(Handle) {}
    virtual Handle depthTargetTexture(Handle) const { return kInvalidHandle; }

    // Handle opaco para la GUI (ImGui::Image): la GUI solo lo reenvia.
    virtual void* imguiTextureId(Handle texture) const = 0;

    // --- Estado de la pasada y del framebuffer -------------------------------
    virtual void setViewport(int x, int y, int width, int height) = 0;
    virtual void clearScreen(const float color[3]) = 0;
    virtual void applyBaseState() = 0;
    virtual void setClearColor(const float color[3]) = 0;
    virtual const char* diagnosticoGPU() const = 0;
    virtual void setBlendEnabled(bool enabled) = 0;
    virtual void setBlendMode(BlendMode /*mode*/) {}
    virtual void setDepthTestEnabled(bool enabled) = 0;
    virtual void setDepthMask(bool enabled) = 0;
    virtual void setDepthFunc(DepthFunc func) = 0;

    // Dibujo en aristas (vista "Malla" del editor). Una API sin este modo
    // devuelve false y el setter no hace nada.
    virtual bool supportsWireframe() const { return false; }
    virtual void setWireframeEnabled(bool /*enabled*/) {}

    // --- Pasada a pantalla completa (sin atributos) ---------------------------
    virtual void drawFullscreenTriangle() = 0;
};

// Backend activo del engine. Por defecto es el backend nulo; un backend real
// se instala con instalarBackend() antes de arrancar el bucle.
IRenderBackend& activeBackend();

// Reemplaza el backend activo. La propiedad pasa al motor. nullptr restaura
// el backend nulo. Permite inyectar otra API o un backend de prueba headless.
void instalarBackend(std::unique_ptr<IRenderBackend> backend);

} // namespace Backend
} // namespace Rendering

#endif
