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
#ifndef CATALOGOPANELES_H
#define CATALOGOPANELES_H

#include <functional>
#include <map>
#include <memory>
#include <string>

#include "../../Configuracion/DimensionProyecto.h"

class Component;
class GameObject;
class SettingsComponent;
class EditorController;
class AudioEngine;
class IPreviewMaterial;

// Catalogo de paneles del inspector (contrato de editor, S1).
//
// El catalogo de componentes de Core declara QUE componentes existen y como se
// crean; este catalogo de editor declara COMO se dibuja cada uno. Asi Core no
// incluye cabeceras de GUI: el descriptor de un componente no lleva un puntero
// a su panel. El inspector pide el panel por el nombre del tipo (la misma clave
// que persiste el serializer).
//
// Los paneles por defecto se registran en CatalogoPaneles.cpp. Mods o variantes
// pueden registrar los suyos con registrar().
class CatalogoPaneles {
public:
    // Contexto que necesitan los paneles para construirse: el objeto y los
    // servicios que la escena inyecta (editor para undo/redo y colliders, audio
    // para la prueba de reproduccion, dimension para ocultar/limitar opciones).
    struct ContextoPanel {
        GameObject* object = nullptr;
        EditorController* editor = nullptr;
        AudioEngine* audio = nullptr;
        DimensionProyecto dimension = DimensionProyecto::TresD;
        // Vista previa de material (la esfera de muestra). Puede ser nullptr:
        // entonces el panel del material se dibuja sin vista previa.
        IPreviewMaterial* preview = nullptr;
    };

    using CreadorPanel = std::function<std::unique_ptr<SettingsComponent>(
        Component*, GameObject*, const ContextoPanel&)>;

    static CatalogoPaneles& instancia();

    // Registra (o reemplaza) el panel de un tipo de componente. Clave: nombre
    // demangle del tipo, igual que DescriptorComponente::nombre.
    void registrar(const std::string& tipo, CreadorPanel creador);

    bool tiene(const std::string& tipo) const;

    // Crea el panel del tipo pedido; nullptr si el tipo no tiene panel.
    std::unique_ptr<SettingsComponent> crear(
        const std::string& tipo, Component* componente, GameObject* object,
        const ContextoPanel& contexto) const;

private:
    CatalogoPaneles() = default;
    std::map<std::string, CreadorPanel> creadores_;
};

#endif // CATALOGOPANELES_H
