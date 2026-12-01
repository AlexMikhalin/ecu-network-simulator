add_executable(ecu_sim main.cpp)
target_link_libraries(ecu_sim PRIVATE ecu_network)
