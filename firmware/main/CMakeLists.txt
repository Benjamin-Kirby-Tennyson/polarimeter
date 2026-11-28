idf_component_register(SRCS "main.cpp" INCLUDE_DIRS "." "../shared" REQUIRES esp_timer)
target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_17)
# Xtensa's default separate literal pool can be out of range in this generated
# self-test translation unit. Keep literals with their bounded text functions.
target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror -fstack-usage -mtext-section-literals)
if(NOT CONFIG_QWP_MOCK_SELFTEST)
    message(FATAL_ERROR "Operational target is not implemented; only the inhibited self-test image can build")
endif()
