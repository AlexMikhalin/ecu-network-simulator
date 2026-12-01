add_library(ecu_network
    Can.cpp
)

target_include_directories(ecu_network
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

target_compile_features(ecu_network PUBLIC cxx_std_17)
