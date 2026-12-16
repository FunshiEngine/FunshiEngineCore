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

// Punto de entrada DEDICADO para el JUEGO EXPORTADO.
// NO incluye codigo del editor (GUIManager, MenuGUI, paneles, atajos de editor).
// Solo lo que corre en modo "Play": escena, fisica, scripts, render, input de
// juego. La composicion real vive en Runtime/RuntimeApp (Core, S5): este
// archivo solo elige la fabrica del backend de la variante y le pasa el control.

#include <string>
#include <vector>

#include "../Rendering/Backend/ComposicionBackend.h"
#include "../Runtime/RuntimeApp.h"
#ifdef FUNSHI_CEF
#include "../WebUI/WebUIRuntime.h"
#endif

// Windows GUI entry point (sin consola)
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>

static int EjecutarJuego(int argc, char* argv[]);

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    LPWSTR* wargv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::vector<char*> argvAnsi;
    if (wargv) {
        for (int i = 0; i < argc; ++i) {
            int largo = WideCharToMultiByte(CP_ACP, 0, wargv[i], -1, nullptr, 0,
                                            nullptr, nullptr);
            if (largo > 0) {
                std::string s(largo, '\0');
                WideCharToMultiByte(CP_ACP, 0, wargv[i], -1, &s[0], largo,
                                    nullptr, nullptr);
                s.pop_back();
                argvAnsi.push_back(strdup(s.c_str()));
            }
        }
        LocalFree(wargv);
    }
    int ret = EjecutarJuego(static_cast<int>(argvAnsi.size()), argvAnsi.data());
    for (auto p : argvAnsi) free(p);
    return ret;
}
#endif

// Entry point principal (Linux y fallback Windows)
int EjecutarJuego(int argc, char* argv[]) {
#ifdef FUNSHI_CEF
    // Igual que en el editor: si CEF relanzo este binario como subproceso, se
    // ejecuta ese rol y no se arranca el juego.
    {
        const int codigoSubproceso = WebUIRuntime::ejecutarSubproceso(argc, argv);
        if (codigoSubproceso >= 0) return codigoSubproceso;
    }
#endif

    // Punto de composicion del backend (S6). El juego exportado enlaza la
    // variante; sin ella se usa el nulo para no impedir el arranque.
    auto fabricaBackend =
        Rendering::Backend::crearFabricaBackendDelEjecutable();

    RuntimeApp::OpcionesRuntime opciones;
    opciones.argc = argc;
    opciones.argv = argv;
    // Sin --proyecto: la escena se resuelve desde JuegoExportado.json junto al
    // ejecutable. El runtime siempre corre en modo juego.
    opciones.modoJuego = true;
    return RuntimeApp::ejecutar(opciones, *fabricaBackend);
}

#ifndef _WIN32
int main(int argc, char* argv[]) { return EjecutarJuego(argc, argv); }
#endif
