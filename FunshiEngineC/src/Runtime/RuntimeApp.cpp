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
#include "RuntimeApp.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#ifdef _WIN32
#define _HAS_STD_BYTE 0
#endif

#include "../Scenes/GameScene.h"
#include "../Configuracion/RaizAssets.h"
#include "../Configuracion/ProjectPaths.h"
#include "../Configuracion/RutasLog.h"
#include "../Exportador/ConfigJuegoExportado.h"
#include "../EngineTime.h"
#include "../Ventana.h"
#include "../Rendering/Backend/IBackendFactory.h"
#include "../Rendering/Backend/IRenderBackend.h"
#include "../Behaviour/ScriptRuntime.h"
#include "RuntimeInput.h"
#ifdef FUNSHI_CEF
#include "../WebUI/WebUIRuntime.h"
#endif

#include <imgui.h>
#include "ImGui/BackendImGui.h"

#include <cstdio>
#include <ctime>
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace RuntimeApp {
namespace {

FILE* g_logSalida = nullptr;

// Redirige stdout/stderr a un log con timestamp junto al ejecutable (o a la
// carpeta de datos del usuario si no hay permiso de escritura).
std::string redirigirSalidaALog(char* argv0) {
    const fs::path ejecutable =
        argv0 && argv0[0] != '\0' ? fs::path(argv0).parent_path() : fs::path(".");
    std::error_code ec;
    const fs::path temporal = fs::temp_directory_path(ec);

    const std::time_t ahora = std::time(nullptr);
    const std::tm tmUtc = *std::gmtime(&ahora);
    char sufijo[32];
    std::strftime(sufijo, sizeof(sufijo), "%Y%m%d_%H%M%S", &tmUtc);
    const std::string nombre = "JuegoExportado_" + std::string(sufijo) + ".log";

    for (const std::string& carpeta :
         RutasLog::candidatas(ProjectPaths::directorioBase(),
                              ejecutable.string(), temporal.string())) {
        try {
            fs::create_directories(carpeta);
            const std::string ruta = (fs::path(carpeta) / nombre).string();
            g_logSalida = std::freopen(ruta.c_str(), "a", stdout);
            if (!g_logSalida) continue;
            std::freopen(ruta.c_str(), "a", stderr);
            std::cout << "\n========== Arranque JuegoExportado " << sufijo
                      << " ==========\n";
            std::cout << "Log en: " << ruta << "\n";
            return ruta;
        } catch (...) {
            g_logSalida = nullptr;
        }
    }
    return std::string();
}

} // namespace

int ejecutar(const OpcionesRuntime& opciones,
             Rendering::Backend::IBackendFactory& fabricaBackend) {
    const char* argv0 =
        opciones.argc > 0 && opciones.argv ? opciones.argv[0] : nullptr;
    redirigirSalidaALog(const_cast<char*>(argv0));

    // El ejecutable instala el backend de su variante; sin uno disponible el
    // motor cae al nulo y sigue simulando sin dibujar.
    Rendering::Backend::instalarBackend(fabricaBackend.crear());
    std::cout << "[render] Fabrica de backend: " << fabricaBackend.id()
              << std::endl;

    glfwSetErrorCallback([](int error, const char* desc) {
        std::cerr << "[GLFW] error " << error << ": " << desc << '\n';
    });

    Ventana* auxVentana = new Ventana();
    auxVentana->initVentana();
    GLFWwindow* window = auxVentana->getWindow();

    // Contexto de ImGui sin GUIManager del editor: el juego exportado solo
    // dibuja la interfaz que pide la escena.
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.IniFilename = nullptr;
    MotorImGui::init(window, true);

    // GameScene sin GUIManager: nucleo de render, fisica, scripts e input. El
    // backend activo es el que instalo la fabrica de la variante mas arriba.
    GameScene* scene = new GameScene(nullptr, Rendering::Backend::activeBackend());
    // El HUD de las interfaces de juego lo dibuja GameScene a traves de
    // CapaInterfazJuego; no hay un interruptor separado en el runtime.

    const std::string dirEjecutable = ProjectPaths::directorioEjecutable();
    std::string nombreProyecto = opciones.proyecto;
    bool modoJuego = true;
    if (nombreProyecto.empty()) {
        if (!ConfigJuegoExportado::leer(
                ConfigJuegoExportado::rutaPorDefecto(dirEjecutable),
                nombreProyecto, modoJuego)) {
            std::cerr << "Advertencia: no se encontro JuegoExportado.json, "
                         "usando configuracion por defecto\n";
            nombreProyecto = "JuegoExportado";
        }
    }
    if (!opciones.proyecto.empty()) modoJuego = opciones.modoJuego;

    const std::string dirEjecutableConBarra =
        dirEjecutable.back() == '/' || dirEjecutable.back() == '\\'
            ? dirEjecutable
            : dirEjecutable + "/";
    const std::string scriptsDir = dirEjecutableConBarra + "scripts";
    const std::string cacheDir = dirEjecutableConBarra + "cache";
    std::error_code ec;
    fs::create_directories(scriptsDir, ec);
    fs::create_directories(cacheDir, ec);

    // Las rutas de assets de la escena se guardan relativas a la raiz del
    // juego: se fija ANTES de cargar para que se resuelvan contra el
    // directorio del ejecutable y no contra el cwd.
    RaizAssets::fijar(dirEjecutable);
    const std::string sceneBBDD = dirEjecutableConBarra + "scenes/Scene.db";
    const std::string sceneDir = dirEjecutableConBarra + "scenes/SceneDir";

    if (fs::exists(sceneBBDD)) {
        scene->loadScene(sceneBBDD, sceneDir);
        std::cout << "[juego] Escena cargada desde: " << sceneBBDD << '\n';
    } else {
        std::cerr << "[juego] ADVERTENCIA: No se encontro Scene.db en: "
                  << sceneBBDD << '\n';
        std::cerr << "[juego] Iniciando con escena vacia (el juego seguira "
                     "ejecutandose)\n";
    }

    scene->configurarProyecto(nombreProyecto);
    scene->setModoJuego(modoJuego);
    scene->setStart(true);

    RuntimeInput* input = new RuntimeInput(scene);
    input->registrarCallbacks(window);

    Time::start();

#ifdef FUNSHI_CEF
    if (!WebUIRuntime::inicializar(opciones.argc, opciones.argv)) {
        std::cout << "[webui] Sin backend web real en el juego exportado."
                  << std::endl;
    }
#endif

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        Rendering::Backend::activeBackend().beginFrame();
#ifdef FUNSHI_CEF
        WebUIRuntime::bombear();
#endif
        Time::update();

        MotorImGui::newFrame();
        ImGui::NewFrame();

        // El juego exportado siempre corre en Playing: habilita fisica y
        // scripts cada frame.
        scene->setStart(true);
        scene->setModoJuego(true);
        scene->update(Time::getDeltaTime());
        scene->gameScene();

        ImGui::Render();
        MotorImGui::render(ImGui::GetDrawData());
        Rendering::Backend::activeBackend().endFrame();
    }

    scene->cerrarSimulacionAntesDeGuardar();
    scene->descargarScripts();
    ScriptRuntime::apagarScripts();

#ifdef FUNSHI_CEF
    WebUIRuntime::apagar();
#endif

    MotorImGui::shutdown();
    ImGui::DestroyContext();

    delete input;
    delete scene;
    delete auxVentana;
    glfwTerminate();
    return 0;
}

} // namespace RuntimeApp
