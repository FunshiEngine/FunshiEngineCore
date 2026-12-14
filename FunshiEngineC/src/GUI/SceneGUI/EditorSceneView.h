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
#ifndef EDITORSCENEVIEW_H
#define EDITORSCENEVIEW_H

#include <memory>

class GUIManager;
class GameScene;
class SceneSelectedInterface;
class SceneMenuBarInterface;
class GizmoController;

// Vista de editor de la escena (costura S2).
//
// GameScene queda como nucleo de simulacion/render: no incluye GUIManager ni
// las ventanas de la GUI. Esta clase, del lado del editor, es la encargada de
// dibujar los paneles que acompanan a la escena (jerarquia, inspector, vistas
// previas de camara, ventana de camaras y preview de interfaz) y de enganchar
// la escena al GUIManager.
//
// El runtime del juego exportado NO construye esta vista: solo llama a
// GameScene::gameScene().
class EditorSceneView {
public:
    EditorSceneView(GUIManager& gui, GameScene& scene);
    ~EditorSceneView();

    EditorSceneView(const EditorSceneView&) = delete;
    EditorSceneView& operator=(const EditorSceneView&) = delete;

    // Un frame de GUI de editor. Se llama despues de GameScene::gameScene()
    // (que ya dibujo la escena 3D en este mismo frame de ImGui).
    void frame();

private:
    // Ventanas que acompanan a la escena (antes vivian en GameScene::GUI).
    void pintarViewportsGUI();
    void pintarVentanaCamaras();
    void pintarVistaInterfaz();

    GUIManager& gui_;
    GameScene& scene_;
    SceneSelectedInterface* seleccion_ = nullptr;
    SceneMenuBarInterface* menuBar_ = nullptr;
    // Gizmo del editor: la escena solo ve la interfaz IEditorGizmo y esta vista
    // es la duena del controlador concreto (ImGuizmo).
    std::unique_ptr<GizmoController> gizmo_;
};

#endif // EDITORSCENEVIEW_H
