cmake_minimum_required(VERSION 3.16)

project(cameparker_card_reader LANGUAGES C)

add_executable(cameparker_card_reader main.c)

include(GNUInstallDirs)
install(TARGETS cameparker_card_reader
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
