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
#ifndef RAIZASSETS_H
#define RAIZASSETS_H

#include <string>

// Raiz de assets del proyecto abierto (src<nombre>) y conversion de rutas para
// la serializacion portable.
//
// Vive en Core y NO depende de las preferencias del editor: el motor, los
// componentes serializables y el runtime necesitan resolver rutas relativas a
// la raiz del proyecto sin arrastrar EditorConfig (tema, gizmo, ventanas...).
// El editor delega aqui sus antiguos metodos estaticos para conservar la API
// historica.
//
// Con raiz fijada la serializacion guarda las rutas de assets (mallas,
// texturas, fuentes de script) RELATIVAS a esa raiz y las resuelve a absolutas
// al cargar. Asi la escena es portable: renombrar o mover el proyecto desplaza
// la carpeta src entera y las referencias siguen encajando sin reescritura.
// Sin raiz (sin proyecto o tests) las rutas se guardan/cargan tal cual.
namespace RaizAssets {

// Fija la raiz de assets del proyecto abierto; main la fija al entrar a un
// proyecto y la limpia al volver al estado "sin proyecto".
void fijar(const std::string& srcRoot) noexcept;
void limpiar() noexcept;

// Hay raiz fijada.
bool fijada() noexcept;

// La raiz fijada, para leerla desde afuera (vacia si no hay proyecto abierto).
// fijar/limpiar siguen siendo los unicos setters.
const std::string& ruta() noexcept;

// Convierte una ruta absoluta que cae bajo la raiz de assets en relativa;
// cualquier otra ruta se devuelve sin tocar.
std::string relativizar(const std::string& rutaAbsoluta);

// Resuelve una ruta guardada: las relativas se unen con la raiz de assets y
// las absolutas (escenas legacy) se devuelven tal cual.
std::string absolutizar(const std::string& rutaGuardada);

// Reemplaza el prefijo de una ruta; devuelve vacio si la ruta no cae bajo
// `anterior`. Base de la actualizacion automatica de referencias al mover o
// renombrar archivos o carpetas dentro del explorador.
std::string reemplazarPrefijo(const std::string& ruta,
                              const std::string& anterior,
                              const std::string& reemplazo);

} // namespace RaizAssets

#endif // RAIZASSETS_H
