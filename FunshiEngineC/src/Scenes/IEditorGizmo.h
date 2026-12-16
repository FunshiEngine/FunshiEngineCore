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
#ifndef IEDITORGIZMO_H
#define IEDITORGIZMO_H

#include "OperacionGizmo.h"

struct ImGuiIO;
class CameraComponent;
class GameObject;
template <typename T> class ListaDE;

// Costura entre la escena (Core) y el gizmo de manipulacion (editor).
//
// GameScene solo conoce esta interfaz: en el juego exportado no hay gizmo y el
// puntero queda nulo; el EditorSceneView inyecta la implementacion real
// (GizmoController, sobre ImGuizmo) mientras corre el editor. Asi el target de
// Core no compila ni enlaza el gizmo ni su dependencia de ImGuizmo.
class IEditorGizmo {
public:
    virtual ~IEditorGizmo() = default;

    virtual void setGizmoOperation(OperacionGizmo operation) = 0;
    virtual OperacionGizmo getGizmoOperation() const noexcept = 0;
    virtual void setGizmoGlobal(bool global) noexcept = 0;
    virtual bool isGizmoGlobal() const noexcept = 0;

    // El gizmo captura el input del raton (no deseleccionar al arrastrarlo).
    virtual bool isCapturingInput() const noexcept = 0;
    // True solo mientras se arrastra un eje.
    virtual bool gizmoInUse() const noexcept = 0;

    // Fase 1: prepara ImGuizmo y resuelve el clic de seleccion/deseleccion.
    virtual void procesarSeleccion(ImGuiIO& io, CameraComponent* camara,
                                   ListaDE<GameObject*>* objetos) = 0;
    // Navegacion libre / modo Juego: apaga el gizmo.
    virtual void apagar() noexcept = 0;
    // Fase 2: dibuja y manipula el gizmo del objeto seleccionado.
    virtual void dibujarYRastrear(ImGuiIO& io, CameraComponent* camara,
                                  bool modo2D) = 0;

    // Picking sobre la escena 3D.
    virtual GameObject* pickObject(float mouseX, float mouseY,
                                   CameraComponent* camara,
                                   ListaDE<GameObject*>* objetos) = 0;

    // Direccion del bool LOCAL/GLOBAL que edita el menu del editor.
    virtual bool* direccionGizmoGlobal() noexcept = 0;
};

#endif // IEDITORGIZMO_H
