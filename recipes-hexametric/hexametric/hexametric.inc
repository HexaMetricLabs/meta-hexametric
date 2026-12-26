# Source of all HexaMetric recipes. They build different parts of the same repository.
HOMEPAGE = "https://github.com/HexaMetricLabs/hexametric-core"
BUGTRACKER = "https://github.com/HexaMetricLabs/hexametric-core/issues"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSE;md5=bec6c770e9d50644a2ea05109ea4fbfc"

SRC_URI = "git://github.com/HexaMetricLabs/hexametric-core.git;protocol=https;branch=main;tag=v${PV}"
SRCREV = "57d03cab0e7c64fd8732d5b0b241808b453de7af"

# Set by each recipe: the CMake install component with its files
HEXAMETRIC_COMPONENT ?= "app"

do_install() {
    DESTDIR='${D}' cmake --install ${B} --component ${HEXAMETRIC_COMPONENT}
    # The license is handled by LICENSE and would be in several packages
    rm -rf ${D}${datadir}/doc
    # Empty directories fail the packaging check
    rmdir --ignore-fail-on-non-empty ${D}${datadir}
}
