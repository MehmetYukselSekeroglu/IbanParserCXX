cmake_minimum_required(VERSION 3.16)

project(IbanParserCXX VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt modülleri
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Network Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Network Widgets)

# Gumbo parser için manuel yol belirleme
set(GUMBO_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/libs/include")
set(GUMBO_LIBRARY "${CMAKE_SOURCE_DIR}/libs/gumbo.lib")

if(EXISTS "${GUMBO_INCLUDE_DIR}/gumbo.h" AND EXISTS "${GUMBO_LIBRARY}")
    message(STATUS "Gumbo parser bulundu: ${GUMBO_LIBRARY}")
    set(HAVE_GUMBO TRUE)
    include_directories(${GUMBO_INCLUDE_DIR})
else()
    message(WARNING "Gumbo parser bulunamadı. Web kazıma özelliği devre dışı kalacak.")
    set(HAVE_GUMBO FALSE)
endif()

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ibananalyzer.cpp
    ibananalyzer.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(IbanParserCXX
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(IbanParserCXX SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(IbanParserCXX
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# Qt modüllerini linkle
target_link_libraries(IbanParserCXX PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::Widgets
)

# Gumbo parser linkleme
if(HAVE_GUMBO)
    target_link_libraries(IbanParserCXX PRIVATE "${GUMBO_LIBRARY}")
    target_compile_definitions(IbanParserCXX PRIVATE HAVE_GUMBO)
endif()

# MacOS / iOS kimlik bilgileri
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.IbanParserCXX)
endif()

set_target_properties(IbanParserCXX PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS IbanParserCXX
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(IbanParserCXX)
endif()
