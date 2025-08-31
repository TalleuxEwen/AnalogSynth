cmake_minimum_required(VERSION 3.16)
project(AnalogSynth)

set(CMAKE_CXX_STANDARD 14)

# Récupère automatiquement tous les .cpp sous src/ à chaque reconfiguration
file(GLOB_RECURSE ANALOGSYNTH_SOURCES
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(AnalogSynth
        src/main.cpp
        ${ANALOGSYNTH_SOURCES}
)

target_include_directories(AnalogSynth PRIVATE src)

# --- Ajout de RtAudio via FetchContent ---
include(FetchContent)

# On prend une version stable (change le tag si besoin)
FetchContent_Declare(
    rtaudio
    GIT_REPOSITORY https://github.com/thestk/rtaudio.git
    GIT_TAG 6.0.1
)

# Désactive les tests de RtAudio
set(RTAUDIO_BUILD_TESTING OFF CACHE BOOL "" FORCE)

# Active automatiquement l'API adaptée selon la plateforme (tu peux forcer si besoin)
# Exemple pour macOS:
set(RTAUDIO_API_CORE ON CACHE BOOL "" FORCE)
# Exemple pour Linux:
# set(RTAUDIO_API_ALSA ON CACHE BOOL "" FORCE)
# Exemple pour Windows:
# set(RTAUDIO_API_WASAPI ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(rtaudio)

# Lier RtAudio à ton exécutable
target_link_libraries(AnalogSynth PRIVATE rtaudio)

# Remarque plateformes:
# - macOS: RtAudio gère normalement les frameworks CoreAudio/AudioToolbox tout seul.
# - Linux: Il faut souvent la lib ALSA dev (sudo apt install libasound2-dev).
# - Windows: WASAPI/DSound sont inclus avec le SDK Windows.



