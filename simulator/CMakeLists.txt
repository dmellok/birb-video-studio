cmake_minimum_required(VERSION 3.20)
project(birb_studio C)
set(CMAKE_C_STANDARD 11)
set(ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(LV_BUILD_CONF_PATH ${ROOT}/ui/lv_conf.h CACHE PATH "" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_USE_THORVG OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "" FORCE)
if(NOT EXISTS "${CMAKE_BINARY_DIR}/lvgl/CMakeLists.txt")
  file(ARCHIVE_EXTRACT INPUT "${ROOT}/lvgl-9.6.1.tar.gz" DESTINATION "${CMAKE_BINARY_DIR}/lvgl")
endif()
add_subdirectory("${CMAKE_BINARY_DIR}/lvgl" lvgl-build EXCLUDE_FROM_ALL)
file(GLOB CORE CONFIGURE_DEPENDS core/src/*.c)
add_library(pixeon_core ${CORE})
target_include_directories(pixeon_core PUBLIC core/include)
# Pictures and large fonts go into an art pack at build time; the simulator loads the file.
set(PACK_DIR ${CMAKE_CURRENT_BINARY_DIR}/pack)
file(GLOB ART_PNG ${ROOT}/assets/art/sheets/*.png ${ROOT}/assets/art/mono/*.png ${ROOT}/assets/art/masks/*.png)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_custom_command(OUTPUT ${PACK_DIR}/pack.bin ${PACK_DIR}/px_pack_want.h ${PACK_DIR}/big_city_tables.inc
  COMMAND ${Python3_EXECUTABLE} ${ROOT}/tools/make_pack.py all ${ROOT} ${PACK_DIR}
  DEPENDS ${ROOT}/tools/make_pack.py ${ROOT}/tools/make_art.py ${ROOT}/assets/art/pixeon_emoji.h ${ART_PNG}
          ${ROOT}/assets/city/big_city_data.inc
          ${ROOT}/ui/fonts/px_font_cjk_1x.c ${ROOT}/ui/fonts/px_font_cjk_1x_more.c ${ROOT}/ui/fonts/px_font_cjk_2x.c ${ROOT}/ui/fonts/px_font_cjk_view.c)
add_custom_target(pixeon_pack DEPENDS ${PACK_DIR}/pack.bin)

add_library(pixeon_ui
  ${ROOT}/ui/px_direct.c ${ROOT}/ui/px_app.c ${ROOT}/ui/px_draw.c ${ROOT}/ui/px_model.c ${ROOT}/ui/px_art.c ${ROOT}/ui/px_pack.c ${ROOT}/ui/px_lang.c ${ROOT}/ui/city/big_city.c ${PACK_DIR}/px_pack_want.h
  ${ROOT}/ui/fonts/px_font_text_1x.c ${ROOT}/ui/fonts/px_font_text_2x.c
  ${ROOT}/ui/fonts/px_font_bold_1x.c ${ROOT}/ui/fonts/px_font_bold_2x.c
  ${ROOT}/ui/fonts/px_heading_28.c ${ROOT}/ui/fonts/px_heading_36.c
    ${ROOT}/ui/fonts/px_font_cjk_1x.c ${ROOT}/ui/fonts/px_font_cjk_1x_more.c ${ROOT}/ui/fonts/px_font_cjk_2x.c ${ROOT}/ui/fonts/px_font_cjk_view.c
    ${ROOT}/ui/fonts/px_viewer_regular.c ${ROOT}/ui/fonts/px_viewer_bold.c)
target_include_directories(pixeon_ui PUBLIC ${ROOT}/ui ${ROOT}/assets/art ${PACK_DIR})
add_dependencies(pixeon_ui pixeon_pack)
target_compile_definitions(pixeon_ui PUBLIC PX_PACK_FILE="${PACK_DIR}/pack.bin")
target_link_libraries(pixeon_ui PUBLIC lvgl pixeon_core m)
set_source_files_properties(${ROOT}/ui/px_app.c ${ROOT}/ui/px_draw.c ${ROOT}/ui/px_model.c ${ROOT}/ui/px_art.c ${ROOT}/ui/px_pack.c
  PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra")

add_executable(sticky sim/sticky.c sim/panel.c)
target_compile_options(sticky PRIVATE -UNDEBUG)
target_link_libraries(sticky PRIVATE pixeon_ui)
