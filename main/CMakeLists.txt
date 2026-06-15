idf_component_register(SRCS "Codec.cpp" "JbdBms.cpp" "test_main.cpp"
                       PRIV_REQUIRES spi_flash esp_driver_uart mp-units-wrapper
                       INCLUDE_DIRS "")

target_compile_options(${COMPONENT_LIB} PRIVATE -std=gnu++23)