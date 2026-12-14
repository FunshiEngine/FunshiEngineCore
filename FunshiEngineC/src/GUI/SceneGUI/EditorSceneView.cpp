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
#include "EditorSceneView.h"

#include "../../GUIManager/GUIManager.h"
#include "../../Events/EditorEventBus.h"
#include "../../Objetos/GameObject.h"
#include "../../Objetos/SimpleObject.h"
#include "../../Objetos/Prefab.h"
#include "../../Objetos/PrefabLibrary.h"
#include "../../Objetos/Componentes/CameraComponent.h"
#include "../../Objetos/Componentes/InterfaceComponent.h"
#include "../../Objetos/Componentes/Model.h"
#include "../../Scenes/EditorController.h"
#include "../../Scenes/GameScene.h"
#include "../../Scenes/GizmoController.h"
#include "../../Scenes/IEditorGizmo.h"
#include "../../Scenes/SceneRegistry.h"
#include "../../Rendering/RenderTarget.h"
#include "../../Rendering/SceneRenderer.h"
#include "../../WebUI/WebUIRuntime.h"
#include "../Estado/StatusBarInterface.h"
#include "../ObjetosGUI/SettingsObjectInterface.h"
#include "SceneMenuBarInterface.h"
#include "SceneSelectedInterface.h"
#include "../WindowNames.h"

#include <imgui.h>
#include <glm/glm.hpp>

#include <cstdio>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

EditorSceneView::EditorSceneView(GUIManager& gui, GameScene& scene)
    : gui_(gui), scene_(scene) {
    // El gizmo se crea antes que la GUI: el menu toma su bool LOCAL/GLOBAL y la
    // escena lo usa en cada frame. La escena no lo posee.
    gizmo_ = std::make_unique<GizmoController>(scene_.getEditorController(),
                                               scene_.getSceneRegistry());
    scene_.setEditorGizmo(gizmo_.get());

    // El GUIManager recibe primero el motor de audio (bindScene lo inyecta al
    // inspector) y despues la escena real: jerarquia, barra de estado y
    // seleccion quedan enganchadas al EditorController.
    gui_.setAudioEngine(scene_.getAudioEngine());
    gui_.bindScene(scene_.getSceneRegistry(), scene_.getEditorController(),
                   scene_.getEventBus(),
                   [this]() { return scene_.getDimensionProyecto(); });
    seleccion_ = gui_.getSelecteableGUI();
    menuBar_ = gui_.getMenuBarGUI(scene_.direccionStart());
    if (menuBar_) {
        menuBar_->setPausa(scene_.direccionPausaSimulacion());
        menuBar_->setModoJuego(scene_.direccionModoJuego());
        // El menu del editor alterna LOCAL/GLOBAL del gizmo editando el mismo
        // bool que usa el controlador (mismo patron que play/stop).
        menuBar_->setGizmoGlobal(scene_.direccionGizmoGlobal());
    }
    // GameScene queda sin GUI: estos hooks son el unico canal con el editor.
    scene_.conectarEditor(
        [this]() {
            // Una carga o restauracion reconstruyo la escena: la jerarquia
            // vuelve a mirar el registro nuevo y el inspector se cierra (su
            // objeto ya no existe).
            if (seleccion_) {
                seleccion_->bindScene(scene_.getSceneRegistry(),
                                      scene_.getEditorController(),
                                      scene_.getEventBus());
                seleccion_->setReturnableEntity(nullptr);
            }
            gui_.removeSettingsGUI();
        },
        [this](const std::string& mensaje) {
            if (StatusBarInterface* barra = gui_.getStatusBarGUI())
                barra->mostrarMensaje(mensaje);
        });
}

EditorSceneView::~EditorSceneView() {
    scene_.desconectarEditor();
    // El gizmo vive en esta vista: se desengancha antes de liberarlo.
    scene_.setEditorGizmo(nullptr);
    gizmo_.reset();
}

void EditorSceneView::frame() {
    // La vista solo existe en el editor; el runtime no la construye.
    auto* gameObjects = scene_.getGameObjectsScene();
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, scene_.isEditorGUIVisible() ? 1.0f : 0.0f);
    ImGui::BeginDisabled(!scene_.isEditorGUIVisible());
    ImGui::BeginDisabled(scene_.isModoJuego());
    seleccion_->printGUI();
    if (gameObjects->isElement(seleccion_->getReturnableEntity())) {
        SettingsObjectInterface* settings =
            gui_.getSettingGUI(seleccion_->getReturnableEntity());
        if (settings) {
            settings->setMostrarVisualesDepuracion(!scene_.isModoJuego());
            settings->printGUI();
        }
    }
    pintarViewportsGUI();
    pintarVentanaCamaras();
    pintarVistaInterfaz();
    gui_.getStatusBarGUI()->printGUI();
    ImGui::EndDisabled();
    menuBar_->printGUI();
    if (TerminalInterface* terminal = gui_.getTerminalGUI())
        terminal->printGUI();
    // Taller de efectos (animaciones y particulas): como el terminal, queda
    // disponible mientras la GUI del editor este activa.
    if (AnimacionesParticulasInterface* tallerEfectos =
            gui_.getAnimacionesParticulasGUI())
        tallerEfectos->printGUI();
    // El overlay de las interfaces de juego (HUD) se dibuja aparte en
    // pintarInterfacesJuego(), porque tambien corre en el juego exportado,
    // donde no existe la GUI del editor.
    ImGui::EndDisabled();
    ImGui::PopStyleVar();

    // La barra "Estado" muestra la cola de compilacion de scripts. La escena
    // publica su estado por getters; la GUI se actualiza una vez por frame.
    if (StatusBarInterface* barra = gui_.getStatusBarGUI()) {
        barra->setEstadoCompilacion(
            scene_.compilacionEnCurso(), scene_.cargaActual(),
            scene_.cargaHecha(), scene_.cargaTotal(), scene_.resultadosCarga(),
            scene_.overlayProgresoVisible(), scene_.overlayResultadoVisible());
    }
}

void EditorSceneView::pintarVistaInterfaz() {
    GameObject* seleccionado =
        scene_.getEditorController() ? scene_.getEditorController()->getSelectedObject() : nullptr;
    InterfaceComponent* interfaz =
        seleccionado ? seleccionado->getComponent<InterfaceComponent>() : nullptr;
    if (!seleccionado || !interfaz || interfaz->getRutaHtml().empty()) return;

    // Sincronizar la vista del objeto seleccionado para el preview del editor,
    // de modo que la textura web este disponible en la ventana dockable.
    const ImGuiIO& io = ImGui::GetIO();
    std::vector<InterfaceComponent*> uno{interfaz};
    scene_.vistasWebUI().sincronizar(uno,
                             static_cast<int>(io.DisplaySize.x),
                             static_cast<int>(io.DisplaySize.y),
                             scene_.getDeltaTime(),
                             nullptr);

    if (!ImGui::Begin(WindowNames::VistaInterfaz)) {
        ImGui::End();
        return;
    }

    const VistaWebUI* vistaSoloLectura = scene_.vistasWebUI().buscar(interfaz);
    if (!vistaSoloLectura || !vistaSoloLectura->cargada) {
        ImGui::Text("Cargando %s ...", interfaz->getRutaHtml().c_str());
        ImGui::End();
        return;
    }
    if (!vistaSoloLectura->error.empty()) {
        ImGui::Text("Error: %s", vistaSoloLectura->error.c_str());
        ImGui::End();
        return;
    }
    if (!vistaSoloLectura->handleImGui || vistaSoloLectura->ancho <= 0 ||
        vistaSoloLectura->alto <= 0) {
        ImGui::Text("Esperando textura del motor web (%s)...",
                    interfaz->getRutaHtml().c_str());
        ImGui::End();
        return;
    }
    const int anchoVista = vistaSoloLectura->ancho;
    const int altoVista = vistaSoloLectura->alto;
    void* texturaImGui = vistaSoloLectura->handleImGui;

    const float anchoDisponible = ImGui::GetContentRegionAvail().x;
    const float escala =
        anchoDisponible > 0 ? anchoDisponible / static_cast<float>(anchoVista)
                            : 1.0f;
    const ImVec2 tamano(anchoDisponible > 0 ? anchoDisponible
                                            : static_cast<float>(anchoVista),
                        static_cast<float>(altoVista) * escala);
    const ImVec2 origen = ImGui::GetCursorScreenPos();
    ImGui::Image(static_cast<ImTextureID>(
                     reinterpret_cast<std::intptr_t>(texturaImGui)),
                 tamano);

    // Input local: el clic/rueda sobre la preview se reenvia a la vista en sus
    // coordenadas (origen arriba-izquierda). El foco sigue al raton: entrar en
    // la imagen activa la vista, salir la desactiva.
    VistaWebUI* vista = scene_.vistasWebUI().buscar(interfaz);
    if (!vista) {
        ImGui::End();
        return;
    }
    if (ImGui::IsItemHovered()) {
        const ImVec2 raton = ImGui::GetIO().MousePos;
        const int lx = static_cast<int>((raton.x - origen.x) / escala);
        const int ly = static_cast<int>((raton.y - origen.y) / escala);
        WebUIRuntime::foco(*vista, true);
        WebUIRuntime::ratonMover(*vista, lx, ly);
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
            WebUIRuntime::ratonBoton(*vista, 0, true);
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left))
            WebUIRuntime::ratonBoton(*vista, 0, false);
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
            WebUIRuntime::ratonBoton(*vista, 1, true);
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Right))
            WebUIRuntime::ratonBoton(*vista, 1, false);
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Middle))
            WebUIRuntime::ratonBoton(*vista, 2, true);
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Middle))
            WebUIRuntime::ratonBoton(*vista, 2, false);
        const float rueda = ImGui::GetIO().MouseWheel;
        if (rueda != 0.0f) WebUIRuntime::ratonRueda(*vista, rueda);
    } else if (ImGui::IsItemDeactivated()) {
        WebUIRuntime::foco(*vista, false);
    }

    ImGui::End();
}

void EditorSceneView::pintarViewportsGUI() {
    if (!scene_.getSceneRenderer()) return;
    const auto& targets = scene_.getSceneRenderer()->viewportTargets();
    const auto& objetos = scene_.getSceneRenderer()->viewportObjects();
    for (size_t index = 0; index < targets.size(); ++index) {
        RenderTarget* target = targets[index].get();
        GameObject* objeto = objetos[index];
        if (!target || !objeto) continue;

        char title[96];
        // "##<id camara>" oculta el sufijo del id de la ventana (el titulo se
        // ve "Vista previa: <nombre>") y da un ID ESTABLE a ImGui: renombrar la
        // camara o tener dos con el mismo nombre ya no crea una ventana nueva
        // ni pierde la posicion/dock guardados en el imgui.ini del proyecto
        // (antes, "Vista previa: %s" hacia que cada rename mudara el id y la
        // ventana saltara de lugar).
        std::snprintf(title, sizeof(title), "Vista previa: %s##%d",
                      objeto->inputName[0] != '\0' ? objeto->inputName
                                                   : "Camara",
                      static_cast<int>(objeto->getId()));

        ImGui::SetNextWindowSize(
            ImVec2(static_cast<float>(target->getWidth()) + 16.f,
                   static_cast<float>(target->getHeight()) + 38.f),
            ImGuiCond_Once);
        ImGui::Begin(title);
        // La textura del FBO tiene origen abajo-izquierda; se voltea el UV
        // vertical ("v" invertida) para que la vista previa no quede dada
        // vuelta. La GUI no ve handles concretos: pide al backend el descriptor
        // opaco (en GL el GLuint viaja como puntero = ImTextureID).
        const void* imguiTex = Rendering::Backend::activeBackend()
                                   .imguiTextureId(target->getColorTexture());
        ImGui::Image(
            static_cast<ImTextureID>(reinterpret_cast<std::intptr_t>(imguiTex)),
            ImVec2(static_cast<float>(target->getWidth()),
                   static_cast<float>(target->getHeight())),
            ImVec2(0.f, 1.f), ImVec2(1.f, 0.f));

        // Drag & drop: .prefab -> instanciar; .obj -> crear objeto con Model
        // Usa InvisibleButton superpuesto para crear zona de drop válida
        ImGui::InvisibleButton(("##ViewportDropTarget" + std::to_string(index)).c_str(),
                               ImVec2(static_cast<float>(target->getWidth()),
                                      static_cast<float>(target->getHeight())));
        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ARCHIVO_PATH")) {
                const char* path = static_cast<const char*>(payload->Data);
                if (path && scene_.getEditorController()) {
                    std::string pathStr(path);
                    std::cout << "[DEBUG Viewport] Drag-drop received: " << pathStr << std::endl;
                    if (pathStr.size() >= 7 && pathStr.substr(pathStr.size() - 7) == ".prefab") {
                        // Instanciar prefab
                        std::string nombre = std::filesystem::path(pathStr).stem().string();
                        if (auto* prefabLib = scene_.getEditorController()->getPrefabLibrary()) {
                            if (Prefab* prefab = prefabLib->obtener(nombre)) {
                                GameObject* instancia = prefab->instanciar(scene_.getEditorController(), nullptr);
                                if (instancia) scene_.getEditorController()->selectObject(instancia);
                            }
                        }
                    } else if (pathStr.size() >= 4 && pathStr.substr(pathStr.size() - 4) == ".obj") {
                        // Crear objeto con Model component
                        auto obj = std::make_unique<SimpleObject>();
                        std::string nombre = std::filesystem::path(pathStr).stem().string();
                        std::snprintf(obj->inputName, sizeof(obj->inputName), "%s", nombre.c_str());
                        GameObject* creado = scene_.getEditorController()->createGameObject(std::move(obj), nullptr);
                        if (creado) {
                            auto* model = new Model();
                            model->setAssetManager(scene_.getEditorController()->getAssetManager());
                            model->setPath(pathStr);
                            creado->addComponent(std::unique_ptr<Component>(model));
                            scene_.getEditorController()->selectObject(creado);
                        }
                    }
                }
            }
            ImGui::EndDragDropTarget();
        }
        ImGui::End();
    }
}

void EditorSceneView::pintarVentanaCamaras() {
    if (!ImGui::Begin(WindowNames::CameraList, scene_.direccionVentanaCamaras())) {
        ImGui::End();
        return;
    }

    if (ImGui::Button("Agregar camara")) {
        scene_.agregarCamaraEnVistaActiva();
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(
        "Crea una camara en la vista activa y abre su vista previa.");

    ImGui::Separator();

    auto* gameObjects = scene_.getGameObjectsScene();
    if (gameObjects && !gameObjects->isEmpty()) {
        Position<GameObject*>* pos = gameObjects->first();
        while (pos && pos->getElement()) {
            GameObject* objeto = pos->getElement();
            if (CameraComponent* camara =
                    objeto->getComponent<CameraComponent>()) {
                const std::string nombre =
                    objeto->inputName[0] ? objeto->inputName : "Camara";
                const bool esActiva =
                    objeto == scene_.getRequestedActiveCamera() ||
                    (scene_.getRequestedActiveCamera() == nullptr &&
                     objeto == scene_.getActiveCameraObject());

                ImGui::PushID(static_cast<int>(objeto->getId()));
                if (ImGui::Selectable(nombre.c_str(), esActiva)) {
                    scene_.setActiveCamera(objeto);
                    // "Usar" una camara publica el cambio en el bus de GUI: la
                    // fachada (GUIManager) selecciona el objeto para el
                    // inspector y los demas suscriptores reaccionan sin que la
                    // escena conozca a las ventanas.
                    {
                        EditorEvent ev;
                        ev.type = EditorEventType::CamaraActivaCambio;
                        ev.camara = objeto;
                        gui_.getEditorEventBus()->publish(ev);
                    }
                }
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Usar esta camara (navegacion + vista)");
                }

                bool pintar = camara->getPintar();
                if (ImGui::Checkbox("Vista previa", &pintar)) {
                    camara->setPintar(pintar);
                }
                ImGui::SameLine();
                if (ImGui::SmallButton("Eliminar")) {
                    GameObject* objetivo = objeto;
                    if (objetivo == scene_.getRequestedActiveCamera())
                        scene_.setRequestedActiveCamera(nullptr);
                    if (scene_.getEditorController()) scene_.getEditorController()->deleteGameObject(objetivo);
                    ImGui::PopID();
                    break; // la lista se muto; se cierra el paso por el frame
                }
                ImGui::PopID();
            }
            pos = (pos != gameObjects->last()) ? gameObjects->next(pos)
                                               : nullptr;
        }
    }

    ImGui::End();
}