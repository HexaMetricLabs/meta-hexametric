SUMMARY = "Library to calculate the mass of parts from geometry and material"
DESCRIPTION = "Static libraries, headers and CMake package files. Applications use \
find_package(hexametric-core) and link hexametric::hexametric-core."

require hexametric.inc

inherit cmake

EXTRA_OECMAKE = "-DHEXAMETRIC_BUILD_CLI=OFF"
HEXAMETRIC_COMPONENT = "development"

# The CMake package refers to the static libraries, so an SDK needs both packages
RDEPENDS:${PN}-dev += "${PN}-staticdev"
