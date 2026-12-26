# Build inside CloudCompare 2.14.0 under plugins/private/MouseNavigation.
project(MouseNavigation)
AddPlugin(NAME ${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE MouseNavigation.h MouseNavigation.cpp)
