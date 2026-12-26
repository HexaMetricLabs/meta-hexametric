# Source of all HexaMetric recipes. They build different parts of the same repository.
HOMEPAGE = "https://github.com/HexaMetricLabs/hexametric-core"
BUGTRACKER = "https://github.com/HexaMetricLabs/hexametric-core/issues"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSE;md5=bec6c770e9d50644a2ea05109ea4fbfc"

# Commit of release 1.0.0. nobranch, because it isn't on main yet
SRC_URI = "git://github.com/HexaMetricLabs/hexametric-core.git;protocol=https;nobranch=1"
SRCREV = "fcbd112191adf69b43402af650669e1288dd0ba2"

# Set by each recipe: the CMake install component with its files
HEXAMETRIC_COMPONENT ?= "app"

do_install() {
    DESTDIR='${D}' cmake --install ${B} --component ${HEXAMETRIC_COMPONENT}
    # The license is handled by LICENSE and would be in several packages
    rm -rf ${D}${datadir}/doc
}
