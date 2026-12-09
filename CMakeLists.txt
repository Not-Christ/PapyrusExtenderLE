cmake_minimum_required(VERSION 3.21)

project(
    po3_PapyrusExtender
    VERSION 6.5.3
    LANGUAGES CXX
)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "po3-PapyrusExtender-LE must be configured for Win32 (32-bit x86), e.g. -A Win32")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/include/Version.h"
    @ONLY
)
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.rc.in"
    "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
    @ONLY
)

set(PO3_LE_BRIDGE_SOURCES
    src/LE/X86Detour.cpp
    src/LE/SKSECompat.cpp
    src/LE/PapyrusVM.cpp
    src/LE/SkyrimLE.cpp
)

set(PO3_PLUGIN_SOURCES
    src/API/DescriptionFrameworkAPI.cpp
    src/Game/EventHandler.cpp
    src/Game/HookedEventHandler.cpp
    src/Game/Manager.cpp
    src/Papyrus/Functions/ActiveMagicEffect/Events.cpp
    src/Papyrus/Functions/ActiveMagicEffect/Functions.cpp
    src/Papyrus/Functions/Actor.cpp
    src/Papyrus/Functions/ActorBase.cpp
    src/Papyrus/Functions/Alias/Events.cpp
    src/Papyrus/Functions/Alias/Functions.cpp
    src/Papyrus/Functions/Ammo.cpp
    src/Papyrus/Functions/ArmorAddon.cpp
    src/Papyrus/Functions/Array.cpp
    src/Papyrus/Functions/Book.cpp
    src/Papyrus/Functions/Cell.cpp
    src/Papyrus/Functions/Debug.cpp
    src/Papyrus/Functions/Detection.cpp
    src/Papyrus/Functions/EffectShader.cpp
    src/Papyrus/Functions/Enchantment.cpp
    src/Papyrus/Functions/Faction.cpp
    src/Papyrus/Functions/Form/Events.cpp
    src/Papyrus/Functions/Form/Functions.cpp
    src/Papyrus/Functions/Furniture.cpp
    src/Papyrus/Functions/Game.cpp
    src/Papyrus/Functions/Graphics.cpp
    src/Papyrus/Functions/Hazard.cpp
    src/Papyrus/Functions/Idle.cpp
    src/Papyrus/Functions/LeveledList.cpp
    src/Papyrus/Functions/Light.cpp
    src/Papyrus/Functions/Location.cpp
    src/Papyrus/Functions/MagicEffect.cpp
    src/Papyrus/Functions/ObjectReference.cpp
    src/Papyrus/Functions/Package.cpp
    src/Papyrus/Functions/Potion.cpp
    src/Papyrus/Functions/Projectile.cpp
    src/Papyrus/Functions/Quest.cpp
    src/Papyrus/Functions/Scene.cpp
    src/Papyrus/Functions/Scroll.cpp
    src/Papyrus/Functions/Sound.cpp
    src/Papyrus/Functions/Spell.cpp
    src/Papyrus/Functions/Strings.cpp
    src/Papyrus/Functions/UI.cpp
    src/Papyrus/Functions/Utility.cpp
    src/Papyrus/Functions/VisualEffect.cpp
    src/Papyrus/Functions/Weather.cpp
    src/Papyrus/Manager.cpp
    src/Papyrus/ObjectTypes.cpp
    src/Papyrus/Util/ConditionParser.cpp
    src/Papyrus/Util/Graphics/ActorGraphics.cpp
    src/Papyrus/Util/Graphics/Graphics.cpp
    src/Papyrus/Util/Inventory.cpp
    src/Papyrus/Util/Magic.cpp
    src/Papyrus/Util/Script.cpp
    src/Serialization/EventHolder.cpp
    src/Serialization/Manager.cpp
    src/main.cpp
)

add_library(po3_PapyrusExtender SHARED
    ${PO3_LE_BRIDGE_SOURCES}
    ${PO3_PLUGIN_SOURCES}
    exports.def
    "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
)

target_include_directories(po3_PapyrusExtender PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_precompile_headers(po3_PapyrusExtender PRIVATE
    include/PCH.h
)

target_compile_definitions(po3_PapyrusExtender PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
    UNICODE
    _UNICODE
    SKYRIM_LE=1
)

if(MSVC)
    target_compile_options(po3_PapyrusExtender PRIVATE
        /W3
        /MP
        /utf-8
        /permissive-
        /Zc:preprocessor
        /EHsc
        /wd4100
        /wd4200
        /wd4201
        /wd4244
        /wd4267
        /wd4324
        /wd4505
    )
    set_target_properties(po3_PapyrusExtender PROPERTIES
        OUTPUT_NAME "po3_PapyrusExtender"
        PREFIX ""
        SUFFIX ".dll"
    )
endif()

option(PO3_PE_BUILD_TESTS "Build standalone Win32 unit tests" ON)
if(PO3_PE_BUILD_TESTS)
    enable_testing()
    add_executable(po3_PapyrusExtender_tests
        tests/test_main.cpp
        ${PO3_LE_BRIDGE_SOURCES}
        src/Papyrus/Util/ConditionParser.cpp
        src/Papyrus/Util/Graphics/Graphics.cpp
    )
    target_include_directories(po3_PapyrusExtender_tests PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )
    target_precompile_headers(po3_PapyrusExtender_tests PRIVATE
        include/PCH.h
    )
    target_compile_definitions(po3_PapyrusExtender_tests PRIVATE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        _CRT_SECURE_NO_WARNINGS
        UNICODE
        _UNICODE
        SKYRIM_LE=1
        PO3_PE_UNIT_TESTS=1
    )
    if(MSVC)
        target_compile_options(po3_PapyrusExtender_tests PRIVATE
            /W3
            /MP
            /utf-8
            /permissive-
            /Zc:preprocessor
            /EHsc
            /wd4100
            /wd4200
            /wd4201
            /wd4244
            /wd4267
            /wd4324
            /wd4505
        )
    endif()
    add_test(NAME po3_PapyrusExtender_unit_tests COMMAND po3_PapyrusExtender_tests)
endif()
