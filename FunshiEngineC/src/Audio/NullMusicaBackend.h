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
#ifndef NULL_MUSICA_BACKEND_H
#define NULL_MUSICA_BACKEND_H

#include "IMusicaBackend.h"

// Backend de musica sin dispositivo (no-op): permite montar GestorMusica sin
// hardware de audio (tests headless, CI o si el driver falla). abrirPista()
// devuelve 0, asi que el reproductor no encuentra pista que sonar y todas las
// operaciones quedan en no-op. El backend real lo aporta la variante cuando
// existe un motor de audio concreto.
class NullMusicaBackend : public IMusicaBackend {
public:
    int abrirPista(const std::string&) override { return 0; }
    void cerrarPista(int) override {}
    bool reproducirPista(int, float) override { return false; }
    void detenerPista(int) override {}
    void volumenPista(int, float) override {}
    void volumenBus(float) override {}
    void silenciarBus(bool) override {}
    EstadoPista estadoPista(int) override { return EstadoPista::Detenida; }
    float posicionPista(int) override { return 0.0f; }
    float duracionPista(int) override { return 0.0f; }
};

#endif // NULL_MUSICA_BACKEND_H
