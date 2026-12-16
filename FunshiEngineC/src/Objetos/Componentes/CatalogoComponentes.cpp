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
#include "CatalogoComponentes.h"

#include "Animador2D.h"
#include "AudioSource.h"
#include "CameraComponent.h"
#include "Color.h"
#include "EmisorParticulas.h"
#include "Colliders/CubeCollider.h"
#include "Colliders/EsfereCollider.h"
#include "Colliders/MallaCollider.h"
#include "Colliders/TilemapCollider.h"
#include "Grid.h"
#include "InterfaceComponent.h"
#include "Light.h"
#include "Material.h"
#include "Materiales.h"
#include "Model.h"
#include "Musica.h"
#include "RigidBody/RigidBody.h"
#include "Script.h"
#include "Skybox.h"
#include "Sombras/Sombras.h"
#include "SpriteRenderer.h"
#include "Tilemap.h"
#include "Transform.h"
#include "UIComponent.h"
#include "../GameObject.h"

#include "../../Herramientas/TypeUtils.h"


namespace {

constexpr const char* kSubmenuColliders = "Add Collider";

// Iconos de componente (ruta relativa a la carpeta de imagenes del motor).
// Los dibuja el inspector a la izquierda del nombre del componente. El icono
// se deriva del tipo de componente, no se serializa: el nombre del tipo ya es
// el dato que se guarda en la escena.
constexpr const char* kIconoTransform =
    "GUI-Image/Component-Image/Transform/comp-transform-white.png";
constexpr const char* kIconoGenerico =
    "GUI-Image/Component-Image/comp-empty-white.png";
constexpr const char* kIconoCamara =
    "GUI-Image/Component-Image/Camara/camera-white.png";
constexpr const char* kIconoMaterial =
    "GUI-Image/Component-Image/Material/material-white.png";
constexpr const char* kIconoLuz =
    "GUI-Image/Component-Image/Iluminacion/comp-light-directional-white.png";
constexpr const char* kIconoModelo =
    "GUI-Image/Component-Image/Model/model-white.png";
constexpr const char* kIconoSkybox =
    "GUI-Image/Component-Image/Skybox/skybox-white.png";
constexpr const char* kIconoSprite =
    "GUI-Image/Component-Image/Sprite/sprite-white.png";
constexpr const char* kIconoAnimacion =
    "GUI-Image/Component-Image/animation-white.png";
constexpr const char* kIconoTilemap =
    "GUI-Image/Component-Image/tilemap-white.png";
constexpr const char* kIconoColliderEsfera =
    "GUI-Image/Component-Image/Fisicas/comp-collider-sphere-white.png";
constexpr const char* kIconoColliderCubo =
    "GUI-Image/Component-Image/Fisicas/comp-collider-box-white.png";
constexpr const char* kIconoColliderMalla =
    "GUI-Image/Component-Image/Fisicas/comp-collider-mesh-white.png";
constexpr const char* kIconoColliderTilemap =
    "GUI-Image/Component-Image/Fisicas/comp-collider-box-white.png";
constexpr const char* kIconoRigidBody =
    "GUI-Image/Component-Image/Fisicas/comp-rigidbody-white.png";
constexpr const char* kIconoScript =
    "GUI-Image/Component-Image/Scripts/script-white.png";
constexpr const char* kIconoAudio =
    "GUI-Image/Component-Image/Sonidos/audio-white.png";
constexpr const char* kIconoMusica =
    "GUI-Image/Component-Image/Sonidos/audio-white.png";
constexpr const char* kIconoInterfaz =
    "GUI-Image/Component-Image/Interfaces/ui-white.png";
// El HUD nativo (widgets del motor) es un lienzo de pantalla: por eso usa el
// icono de canvas y no el de la interfaz web.
constexpr const char* kIconoInterfazNativa =
    "GUI-Image/Component-Image/comp-canvas-white.png";

} // namespace

CatalogoComponentes::CatalogoComponentes() {
    using Creador = std::function<std::unique_ptr<Component>(GameObject&)>;

    auto add = [this](std::string nombre, std::string etiqueta,
                      DimensionesComponente dim, std::string submenu,
                      std::string icono, Creador crear,
                      std::function<bool(GameObject&)> prereq = nullptr,
                      std::string alias = std::string(),
                      std::string requisito = std::string()) {
        DescriptorComponente d;
        d.nombre = std::move(nombre);
        d.etiqueta = std::move(etiqueta);
        d.alias = std::move(alias);
        d.dimensiones = dim;
        d.submenu = std::move(submenu);
        d.icono = std::move(icono);
        d.prerequisito = std::move(prereq);
        d.requisito = std::move(requisito);
        d.crear = std::move(crear);
        items_.push_back(std::move(d));
    };

    // Nucleo: presentes en cualquier dimension.
    add(
        "Transform",
        "Transform",
        DimensionesComponente::Ambas,
        "",
        kIconoTransform,
        [](GameObject&) { return std::unique_ptr<Component>(new Transform()); }
    );
    add(
        "Color",
        "Color",
        DimensionesComponente::Ambas,
        "",
        kIconoGenerico,
        [](GameObject&) { return std::unique_ptr<Component>(new Color()); }
    );
    add(
        "CameraComponent",
        "CameraComponent",
        DimensionesComponente::Ambas,
        "",
        kIconoCamara,
        [](GameObject&) {
            return std::unique_ptr<Component>(new CameraComponent());
        },
        nullptr,
        "Camera"
    );

    // Render 3D: solo tienen sentido con profundidad.
    add(
        "Material",
        "Material",
        DimensionesComponente::TresD,
        "",
        kIconoMaterial,
        [](GameObject&) { return std::unique_ptr<Component>(new Material()); }
    );
    // Materiales por region: cada parte de la malla (la cara de un cubo, la
    // parte de un personaje) puede llevar su propio material.
    add(
        "Materiales",
        "Materiales por region",
        DimensionesComponente::TresD,
        "",
        kIconoMaterial,
        [](GameObject&) { return std::unique_ptr<Component>(new Materiales()); }
    );
    add(
        "Light",
        "Light",
        DimensionesComponente::TresD,
        "",
        kIconoLuz,
        [](GameObject&) { return std::unique_ptr<Component>(new Light()); }
    );
    add(
        "Model",
        "Model",
        DimensionesComponente::TresD,
        "",
        kIconoModelo,
        [](GameObject&) { return std::unique_ptr<Component>(new Model()); }
    );
    add(
        "Grid",
        "Grid",
        DimensionesComponente::TresD,
        "",
        kIconoGenerico,
        [](GameObject&) { return std::unique_ptr<Component>(new Grid()); }
    );
    add(
        "Skybox",
        "Skybox",
        DimensionesComponente::TresD,
        "",
        kIconoSkybox,
        [](GameObject&) { return std::unique_ptr<Component>(new Skybox()); }
    );
    // Sombras: se agrega al objeto de la luz, asi que sin luz no tiene sentido.
    add(
        "Sombras",
        "Sombras",
        DimensionesComponente::TresD,
        "",
        kIconoGenerico,
        [](GameObject& o) -> std::unique_ptr<Component> {
            if (!o.getComponent<Light>()) return nullptr;
            return std::unique_ptr<Component>(new Sombras());
        },
        [](GameObject& o) { return o.getComponent<Light>() != nullptr; },
        "",
        "necesita una Light"
    );

    // Render 2D: el sprite se puede usar en ambas; el animador es propio del
    // plano.
    add(
        "SpriteRenderer",
        "SpriteRenderer",
        DimensionesComponente::Ambas,
        "",
        kIconoSprite,
        [](GameObject&) {
            return std::unique_ptr<Component>(new SpriteRenderer());
        }
    );
    add(
        "Animador2D",
        "Animador2D",
        DimensionesComponente::DosD,
        "",
        kIconoAnimacion,
        [](GameObject& o) -> std::unique_ptr<Component> {
            if (!o.getComponent<SpriteRenderer>()) return nullptr;
            return std::unique_ptr<Component>(new Animador2D());
        },
        [](GameObject& o) {
            return o.getComponent<SpriteRenderer>() != nullptr;
        },
        "",
        "necesita un SpriteRenderer"
    );
    add(
        "Tilemap",
        "Tilemap",
        DimensionesComponente::DosD,
        "",
        kIconoTilemap,
        [](GameObject&) { return std::unique_ptr<Component>(new Tilemap()); }
    );

    // Colision: requieren Transform y en el menu se agrupan en un submenu.
    auto exigeTransform = [](GameObject& o) {
        return o.getComponent<Transform>() != nullptr;
    };
    add(
        "EsfereCollider",
        "EsfereCollider",
        DimensionesComponente::Ambas,
        kSubmenuColliders,
        kIconoColliderEsfera,
        [](GameObject& o) -> std::unique_ptr<Component> {
            Transform* t = o.getComponent<Transform>();
            if (!t) return nullptr;
            return std::unique_ptr<Component>(new EsfereCollider(5.0f, t, &o));
        },
        exigeTransform,
        "",
        "necesita un Transform"
    );
    add(
        "CubeCollider",
        "CubeCollider",
        DimensionesComponente::Ambas,
        kSubmenuColliders,
        kIconoColliderCubo,
        [](GameObject& o) -> std::unique_ptr<Component> {
            Transform* t = o.getComponent<Transform>();
            if (!t) return nullptr;
            return std::unique_ptr<Component>(new CubeCollider(5.0f, t, &o));
        },
        exigeTransform,
        "",
        "necesita un Transform"
    );
    add(
        "MallaCollider",
        "MallaCollider",
        DimensionesComponente::TresD,
        kSubmenuColliders,
        kIconoColliderMalla,
        [](GameObject& o) -> std::unique_ptr<Component> {
            Transform* t = o.getComponent<Transform>();
            if (!t) return nullptr;
            return std::unique_ptr<Component>(new MallaCollider(5.0f, t, &o));
        },
        exigeTransform,
        "",
        "necesita un Transform"
    );
    add(
        "TilemapCollider",
        "TilemapCollider",
        DimensionesComponente::DosD,
        kSubmenuColliders,
        kIconoColliderTilemap,
        [](GameObject& o) -> std::unique_ptr<Component> {
            Transform* t = o.getComponent<Transform>();
            if (!t) return nullptr;
            return std::unique_ptr<Component>(new TilemapCollider(5.0f, t, &o));
        },
        [](GameObject& o) {
            return o.getComponent<Transform>() != nullptr &&
                   o.getComponent<Tilemap>() != nullptr;
        },
        "",
        "necesita un Transform y un Tilemap"
    );
    add(
        "RigidBody",
        "RigidBody",
        DimensionesComponente::Ambas,
        "",
        kIconoRigidBody,
        [](GameObject& o) -> std::unique_ptr<Component> {
            Collider* col = o.getComponent<Collider>();
            if (!col) return nullptr;
            return std::unique_ptr<Component>(new RigidBody(col, 1.0f));
        },
        [](GameObject& o) { return o.getComponent<Collider>() != nullptr; },
        "",
        "necesita un Collider"
    );

    // Script, audio e interfaz: disponibles en cualquier dimension.
    add(
        "Script",
        "Script",
        DimensionesComponente::Ambas,
        "",
        kIconoScript,
        [](GameObject&) { return std::unique_ptr<Component>(new Script()); }
    );
    add(
        "AudioSource",
        "AudioSource",
        DimensionesComponente::Ambas,
        "",
        kIconoAudio,
        [](GameObject&) {
            return std::unique_ptr<Component>(new AudioSource());
        }
    );
    add(
        "Musica",
        "Musica",
        DimensionesComponente::Ambas,
        "",
        kIconoMusica,
        [](GameObject&) {
            return std::unique_ptr<Component>(new Musica());
        }
    );
    // Emisor de particulas: funciona en cualquier dimension y no exige nada.
    add(
        "EmisorParticulas",
        "Emisor de particulas",
        DimensionesComponente::Ambas,
        "",
        kIconoGenerico,
        [](GameObject&) {
            return std::unique_ptr<Component>(new EmisorParticulas());
        }
    );
    add(
        "InterfaceComponent",
        "Interfaz de juego (HTML)",
        DimensionesComponente::Ambas,
        "",
        kIconoInterfaz,
        [](GameObject&) {
            return std::unique_ptr<Component>(new InterfaceComponent());
        }
    );
    // Interfaz de juego NATIVA: los widgets los dibuja el motor, sin
    // navegador web. Convive con la interfaz HTML.
    add(
        "UIComponent",
        "Interfaz de juego (nativa)",
        DimensionesComponente::Ambas,
        "",
        kIconoInterfazNativa,
        [](GameObject&) {
            return std::unique_ptr<Component>(new UIComponent());
        }
    );
}

const CatalogoComponentes& CatalogoComponentes::instancia() {
    static const CatalogoComponentes catalogo;
    return catalogo;
}

const DescriptorComponente* CatalogoComponentes::buscar(
    const std::string& nombre) const {
    // El nombre se normaliza al simple (sin namespace y sin el prefijo de
    // class-key de MSVC) para que el mismo tipo se encuentre con el nombre
    // que se persistio en otra plataforma.
    const std::string normalizado = nombreSimpleTipo(nombre);
    for (const DescriptorComponente& d : items_) {
        if (d.nombre == normalizado ||
            (!d.alias.empty() && d.alias == normalizado))
            return &d;
    }
    return nullptr;
}
