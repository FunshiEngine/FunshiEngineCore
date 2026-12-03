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
#include "RaizAssets.h"

#include "../Herramientas/PathUtils.h"

#include <cctype>

namespace RaizAssets {
namespace {

// Raiz de assets del proyecto abierto; vacia cuando no hay proyecto (tests,
// menu). Con raiz vacia las rutas se guardan/cargan tal cual.
std::string& raiz() {
    static std::string valor;
    return valor;
}

// Heuristica de ruta absoluta (legacy): empieza con separador (unix/windows)
// o con letra de unidad ("C:"). Los almacenados relativos (nuevo formato)
// nunca empiezan asi.
bool esRutaAbsoluta(const std::string& ruta) {
    if (ruta.empty()) return false;
    if (ruta[0] == '/' || ruta[0] == '\\') return true;
    return ruta.size() >= 2 &&
           std::isalpha(static_cast<unsigned char>(ruta[0])) && ruta[1] == ':';
}

} // namespace

void fijar(const std::string& srcRoot) noexcept {
    raiz() = srcRoot;
}

void limpiar() noexcept {
    raiz().clear();
}

bool fijada() noexcept {
    return !raiz().empty();
}

const std::string& ruta() noexcept {
    return raiz();
}

std::string relativizar(const std::string& rutaAbsoluta) {
    const std::string& base = raiz();
    if (base.empty() || !rutaBajo(rutaAbsoluta, base)) return rutaAbsoluta;
    if (rutaAbsoluta.size() == base.size()) return std::string();
    return rutaAbsoluta.substr(base.size() + 1);
}

std::string absolutizar(const std::string& rutaGuardada) {
    const std::string& base = raiz();
    if (base.empty() || rutaGuardada.empty() || esRutaAbsoluta(rutaGuardada))
        return rutaGuardada;
    return base + "/" + rutaGuardada;
}

std::string reemplazarPrefijo(const std::string& ruta,
                              const std::string& anterior,
                              const std::string& reemplazo) {
    if (anterior.empty() || anterior == reemplazo || !rutaBajo(ruta, anterior))
        return std::string();
    return reemplazo + ruta.substr(anterior.size());
}

} // namespace RaizAssets
