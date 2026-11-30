# SPDX-License-Identifier: GPL-2.0-or-later
cmake_minimum_required(VERSION 3.24)
project(ScreenEdgeResistance VERSION 1.0.0 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS DBus Quick Widgets)
find_package(KWin 6.3 REQUIRED)
find_package(KF6KCMUtils REQUIRED)

set(CMAKE_AUTOMOC ON)
add_library(bottomedgeresistance MODULE src/bottomedgeresistance.cpp)
target_compile_features(bottomedgeresistance PRIVATE cxx_std_20)
target_link_libraries(bottomedgeresistance PRIVATE KWin::kwin)
set_target_properties(bottomedgeresistance PROPERTIES PREFIX "" INSTALL_RPATH "")
install(TARGETS bottomedgeresistance DESTINATION qt-plugins/kwin/effects/plugins)

add_library(edgepressureconfig MODULE src/edgepressureconfig.cpp)
target_compile_features(edgepressureconfig PRIVATE cxx_std_20)
target_link_libraries(edgepressureconfig PRIVATE KF6::KCMUtils KF6::ConfigCore KF6::CoreAddons Qt6::DBus Qt6::Widgets)
set_target_properties(edgepressureconfig PROPERTIES PREFIX "")
install(TARGETS edgepressureconfig DESTINATION qt-plugins/kwin/effects/configs)
