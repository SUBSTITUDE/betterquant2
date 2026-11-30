include(ExternalProject)
include(cmake/config.cmake)

set(BOOST_MAJOR_VER 1)
set(BOOST_MINOR_VER 90)
set(BOOST_PATCH_VER 0)
set(BOOST_URL_HASH  SHA256=9e6bee9ab529fb2b0733049692d57d10a72202af085e553539a05b4204211a6f)

set(BOOST_VER           ${BOOST_MAJOR_VER}.${BOOST_MINOR_VER}.${BOOST_PATCH_VER})
set(BOOST_DOWNLOAD_NAME boost-${BOOST_VER}-b2-nodocs.tar.xz)

set(BOOST_ROOT      ${3RDPARTY_PATH}/boost)
set(BOOST_INC_DIR   /usr/local/include)
set(BOOST_LIB_DIR   /usr/local/lib)

set(BOOST_URL           https://gh-proxy.com/https://github.com/boostorg/boost/releases/download/boost-${BOOST_VER}/${BOOST_DOWNLOAD_NAME})
set(BOOST_CONFIGURE     cd ${BOOST_ROOT}/src/boost-${BOOST_VER} && ./bootstrap.sh --with-python=/usr/bin/python3)
set(BOOST_BUILD         cd ${BOOST_ROOT}/src/boost-${BOOST_VER} && ./b2 --with-date_time --with-filesystem --with-iostreams --with-locale --with-process --with-system --with-python python=3.14 variant=release link=static threading=multi runtime-link=shared address-model=64 cxxflags=-fPIC install)

set(BOOST_INSTALL       echo "install boost")

ExternalProject_Add(boost-${BOOST_VER}
    URL                   ${BOOST_URL}
    URL_HASH              ${BOOST_URL_HASH} 
    DOWNLOAD_NAME         ${BOOST_DOWNLOAD_NAME}
    PREFIX                ${BOOST_ROOT}
    CONFIGURE_COMMAND     ${BOOST_CONFIGURE}
    BUILD_COMMAND         ${BOOST_BUILD}
    INSTALL_COMMAND       ${BOOST_INSTALL}
    )

set(3RDPARTY_DEPENDENCIES ${3RDPARTY_DEPENDENCIES} boost-${BOOST_VER})

if (NOT EXISTS ${BOOST_ROOT}/src/boost-${BOOST_VER})
    add_custom_target(rescan-boost ${CMAKE_COMMAND} ${CMAKE_SOURCE_DIR} DEPENDS boost-${BOOST_VER})
else()
    add_custom_target(rescan-boost)
endif()

