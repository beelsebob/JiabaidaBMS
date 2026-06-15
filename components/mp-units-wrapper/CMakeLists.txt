idf_component_register(
    INCLUDE_DIRS
        "mp-units/src/core/include"
        "mp-units/src/systems/include"
)

target_compile_features(${COMPONENT_LIB} INTERFACE cxx_std_23)
