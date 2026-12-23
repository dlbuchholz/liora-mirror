# The user manual: docs/manual/*.typ, made into a PDF with Typst (https://typst.app) and installed
# next to the program, where Liora opens it (F1, the sidebar's Help, Settings > About).
#
# LIORA_MANUAL:
#   AUTO (the default) builds it when Typst is found, and quietly leaves it out otherwise, so a
#        build without Typst still works
#   ON   needs Typst: for release builds, so a package never lacks its manual
#   OFF  leaves it out
#
# Only the fonts in docs/manual/fonts and Typst's own are used (--ignore-system-fonts), so the PDF
# looks the same wherever it's built. SOURCE_DATE_EPOCH, when set, becomes the PDF's date, as for
# reproducible builds.

set(LIORA_MANUAL AUTO CACHE STRING "Build the user manual as a PDF with Typst (AUTO, ON or OFF)")
set_property(CACHE LIORA_MANUAL PROPERTY STRINGS AUTO ON OFF)

# Where it's installed, relative to the prefix. The program looks there, relative to itself
# (src/manual.cpp): next to Liora.exe on Windows, in share/liora beside bin/ elsewhere.
if(WIN32)
    set(LIORA_MANUAL_DIR doc)
else()
    set(LIORA_MANUAL_DIR ${CMAKE_INSTALL_DATADIR}/liora)
endif()

if(LIORA_MANUAL STREQUAL "OFF")
    return()
endif()

find_program(TYPST_EXECUTABLE typst)
if(NOT TYPST_EXECUTABLE)
    if(LIORA_MANUAL STREQUAL "ON")
        message(FATAL_ERROR "LIORA_MANUAL is ON, but Typst wasn't found. Install it (https://typst.app) "
                            "or set TYPST_EXECUTABLE.")
    endif()
    message(STATUS "Typst not found: the user manual isn't built")
    return()
endif()
message(STATUS "Building the user manual with ${TYPST_EXECUTABLE}")

set(LIORA_MANUAL_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/docs/manual)

# The PDF goes into doc/ of the build folder, where a program run from the build finds it too
set(LIORA_MANUAL_PDF ${CMAKE_BINARY_DIR}/doc/${PROJECT_NAME}-Manual.pdf)
file(GLOB_RECURSE LIORA_MANUAL_DEPENDS CONFIGURE_DEPENDS
    ${LIORA_MANUAL_SOURCE_DIR}/*.typ
    ${LIORA_MANUAL_SOURCE_DIR}/*.png
    ${LIORA_MANUAL_SOURCE_DIR}/*.svg
    ${LIORA_MANUAL_SOURCE_DIR}/*.webp
    ${LIORA_MANUAL_SOURCE_DIR}/fonts/*.ttf)

set(LIORA_MANUAL_DATE "")
if(DEFINED ENV{SOURCE_DATE_EPOCH})
    set(LIORA_MANUAL_DATE --creation-timestamp $ENV{SOURCE_DATE_EPOCH})
endif()

add_custom_command(
    OUTPUT ${LIORA_MANUAL_PDF}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/doc
    # --root: the whole source tree, so the manual can show the README's screenshots
    COMMAND ${TYPST_EXECUTABLE} compile
            --root ${CMAKE_CURRENT_SOURCE_DIR}
            --ignore-system-fonts
            --font-path ${LIORA_MANUAL_SOURCE_DIR}/fonts
            --input name=${PROJECT_NAME}
            --input version=${PROJECT_VERSION}
            ${LIORA_MANUAL_DATE}
            ${LIORA_MANUAL_SOURCE_DIR}/manual.typ ${LIORA_MANUAL_PDF}
    DEPENDS ${LIORA_MANUAL_DEPENDS}
    COMMENT "Making the user manual"
    VERBATIM)
add_custom_target(manual ALL DEPENDS ${LIORA_MANUAL_PDF})

install(FILES ${LIORA_MANUAL_PDF} DESTINATION ${LIORA_MANUAL_DIR})
