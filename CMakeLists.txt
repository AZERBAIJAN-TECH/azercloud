cmake_minimum_required(VERSION 3.16)

project(azercloud VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Скачивание библиотеки CPR из GitHub до основного конфигурирования
include(FetchContent)
FetchContent_Declare(
    cpr
    GIT_REPOSITORY https://github.com/libcpr/cpr
    GIT_TAG        1.11.0 # Фиксированная стабильная версия
)
# Отключаем сборку тестов внутри CPR, чтобы не тратить время
set(CPR_BUILD_TESTS OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(cpr)

# 2. Поиск остальных пакетов (Qt, JSON, OpenSSL)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(nlohmann_json REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

# 3. Полный список исходных файлов проекта
set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        Api/api.cpp
        api.h
)

# 4. Создание исполняемого файла под Qt6 или Qt5
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(azercloud
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(azercloud SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(azercloud
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# 5. Линковка всех зависимостей (cpr теперь берется из скачанных исходников)
target_link_libraries(azercloud PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    cpr::cpr
    nlohmann_json::nlohmann_json
    OpenSSL::SSL
    OpenSSL::Crypto
    Threads::Threads
)

# Настройки бандлов для macOS/iOS/Windows
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.azercloud)
endif()

set_target_properties(azercloud PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Настройка путей установки
include(GNUInstallDirs)
install(TARGETS azercloud
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(azercloud)
endif()