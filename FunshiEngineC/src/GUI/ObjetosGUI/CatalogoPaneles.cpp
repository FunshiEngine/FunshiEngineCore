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
#include "CatalogoPaneles.h"

#include "SettingsComponent.h"
#include "Animador2D/SettingsAnimador2D.h"
#include "Audio/SettingsAudioSource.h"
#include "Audio/SettingsMusica.h"
#include "Camera/SettingsCamera.h"
#include "Color/SettingsColor.h"
#include "Colliders/SettingsColliderCubo.h"
#include "Colliders/SettingsColliderEsfera.h"
#include "Colliders/SettingsColliderMalla.h"
#include "Colliders/SettingsColliderTilemap.h"
#include "Grid/SettingsGrid.h"
#include "Interface/SettingsInterface.h"
#include "Particulas/SettingsEmisorParticulas.h"
#include "Light/SettingsLight.h"
#include "Material/SettingsMaterial.h"
#include "Materiales/SettingsMateriales.h"
#include "Model/SettingsModel.h"
#include "RigidBody/SettingsRigidBody.h"
#include "Script/SettingsScript.h"
#include "Skybox/SettingsSkybox.h"
#include "Sombras/SettingsSombras.h"
#include "Sprite/SettingsSpriteRenderer.h"
#include "Tilemap/SettingsTilemap.h"
#include "Transform/SettingsTransform.h"
#include "Interfaz/SettingsUIComponent.h"
#include "../../Objetos/Componentes/Script.h"
#include "../../Objetos/Componentes/Transform.h"

namespace {

using CreadorPanel = CatalogoPaneles::CreadorPanel;
using ContextoPanel = CatalogoPaneles::ContextoPanel;

void registrarPanelesDeComponentes() {
    CatalogoPaneles& catalogo = CatalogoPaneles::instancia();
    catalogo.registrar("Transform",
        [](Component* c, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsTransform(dynamic_cast<Transform*>(c), o);
            s->setDimension(ctx.dimension);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("Color",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsColor(o));
        }
    );
    catalogo.registrar("CameraComponent",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsCamera(o);
            s->setDimension(ctx.dimension);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("Material",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsMaterial(o, ctx.preview));
        }
    );
    catalogo.registrar("Materiales",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsMateriales(o, ctx.editor, ctx.preview));
        }
    );
    catalogo.registrar("Light",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsLight(o));
        }
    );
    catalogo.registrar("Model",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsModel(o));
        }
    );
    catalogo.registrar("Grid",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsGrid(o));
        }
    );
    catalogo.registrar("Skybox",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsSkybox(o));
        }
    );
    catalogo.registrar("Sombras",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsSombras(o));
        }
    );
    catalogo.registrar("SpriteRenderer",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsSpriteRenderer(o));
        }
    );
    catalogo.registrar("Animador2D",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsAnimador2D(o));
        }
    );
    catalogo.registrar("Tilemap",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsTilemap(o));
        }
    );
    catalogo.registrar("EsfereCollider",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsColliderEsfera(o);
            s->setEditor(ctx.editor);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("CubeCollider",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsColliderCubo(o);
            s->setEditor(ctx.editor);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("MallaCollider",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsColliderMalla(o);
            s->setEditor(ctx.editor);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("TilemapCollider",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsColliderTilemap(o);
            s->setEditor(ctx.editor);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("RigidBody",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsRigidBody(o);
            s->setEditor(ctx.editor);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("Script",
        [](Component* c, GameObject*, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsScript(dynamic_cast<Script*>(c)));
        }
    );
    catalogo.registrar("AudioSource",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsAudioSource(o);
            s->setAudioEngine(ctx.audio);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("Musica",
        [](Component*, GameObject* o, const ContextoPanel& ctx) {
            auto* s = new SettingsMusica(o);
            s->setAudioEngine(ctx.audio);
            return std::unique_ptr<SettingsComponent>(s);
        }
    );
    catalogo.registrar("EmisorParticulas",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsEmisorParticulas(o));
        }
    );
    catalogo.registrar("InterfaceComponent",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(new SettingsInterface(o));
        }
    );
    catalogo.registrar("UIComponent",
        [](Component*, GameObject* o, const ContextoPanel&) {
            return std::unique_ptr<SettingsComponent>(
                new SettingsUIComponent(o));
        }
    );
}

struct RegistroPaneles {
    RegistroPaneles() { registrarPanelesDeComponentes(); }
};

RegistroPaneles gRegistroPaneles;

} // namespace

CatalogoPaneles& CatalogoPaneles::instancia() {
    static CatalogoPaneles catalogo;
    return catalogo;
}

void CatalogoPaneles::registrar(const std::string& tipo, CreadorPanel creador) {
    if (tipo.empty() || !creador) return;
    creadores_[tipo] = std::move(creador);
}

bool CatalogoPaneles::tiene(const std::string& tipo) const {
    return creadores_.find(tipo) != creadores_.end();
}

std::unique_ptr<SettingsComponent> CatalogoPaneles::crear(
    const std::string& tipo, Component* componente, GameObject* object,
    const ContextoPanel& contexto) const {
    auto it = creadores_.find(tipo);
    if (it == creadores_.end() || !it->second) return nullptr;
    return it->second(componente, object, contexto);
}
