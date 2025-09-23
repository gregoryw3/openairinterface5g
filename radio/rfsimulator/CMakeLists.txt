add_library(rfsimulator SHARED
            simulator.c
            apply_channelmod.c
            ../../openair1/PHY/TOOLS/signal_energy.c
)
target_link_libraries(rfsimulator PRIVATE SIMU log_headers)
set_target_properties(rfsimulator PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR} VERSION ${OAI_VERSION} SOVERSION ${OAI_SOVERSION})

add_executable(replay_node stored_node.c)
target_link_libraries (replay_node minimal_lib)
