SUMMARY = "Command-line application to calculate the mass of parts"

require hexametric.inc

inherit cmake

EXTRA_OECMAKE = "-DHEXAMETRIC_BUILD_CLI=ON"
