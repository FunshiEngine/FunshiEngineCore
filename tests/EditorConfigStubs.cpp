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
// Stubs de EditorConfig para el test aislado de AudioSource.
// El test no ejercita serializeComponent/deserializeComponent, por lo que
// estas funciones solo necesitan ser passthrough sin depender de la cadena
// completa de configuracion del proyecto (ConfigPersistence, ProjectPaths,
// ProjectManager, nlohmann, etc.).
#include "../FunshiEngineC/src/Configuracion/EditorConfig.h"
#include "../FunshiEngineC/src/Configuracion/RaizAssets.h"

std::string EditorConfig::relativizarRuta(const std::string& rutaAbsoluta) {
    return RaizAssets::relativizar(rutaAbsoluta);
}

std::string EditorConfig::absolutizarRuta(const std::string& rutaGuardada) {
    return RaizAssets::absolutizar(rutaGuardada);
}

const std::string& EditorConfig::raizAssetsFijada() noexcept {
    return RaizAssets::ruta();
}
