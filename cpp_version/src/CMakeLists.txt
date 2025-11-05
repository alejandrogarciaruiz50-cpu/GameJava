# Recopilar fuentes
file(GLOB_RECURSE SOURCES "*.cpp")

# Crear ejecutable
add_executable(BattleSceneGame ${SOURCES})

# Vincular con SFML
target_link_libraries(BattleSceneGame 
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)