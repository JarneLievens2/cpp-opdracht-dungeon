cmake_minimum_required(VERSION 3.19)
project(Cpp_opdracht_dungeon LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Cpp_opdracht_dungeon
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    character.h character.cpp
    player.h player.cpp
    enemy.h enemy.cpp
    chaser.h chaser.cpp
    shooter.h shooter.cpp
    charger.h charger.cpp
    boss.h boss.cpp
    item.h item.cpp
    weapon.h weapon.cpp
    armor.h armor.cpp
    shield.h shield.cpp
    potion.h potion.cpp
    inventory.h inventory.cpp
    equipment.h equipment.cpp
    room.h room.cpp
    charactergraphicsitem.h charactergraphicsitem.cpp
)

target_link_libraries(Cpp_opdracht_dungeon
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Cpp_opdracht_dungeon
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Cpp_opdracht_dungeon
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
