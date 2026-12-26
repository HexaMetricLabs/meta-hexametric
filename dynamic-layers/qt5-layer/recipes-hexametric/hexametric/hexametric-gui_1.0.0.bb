SUMMARY = "Desktop application to calculate the mass of parts"

require recipes-hexametric/hexametric/hexametric.inc

inherit cmake_qt5 features_check

# The 3D view needs OpenGL
REQUIRED_DISTRO_FEATURES = "opengl"

DEPENDS += "qtdeclarative"

EXTRA_OECMAKE += "-DHEXAMETRIC_BUILD_CLI=OFF -DHEXAMETRIC_BUILD_GUI=ON"

FILES:${PN} += "${datadir}/icons"

# QML modules are loaded at run time
RDEPENDS:${PN} += "qtdeclarative-qmlplugins qtquickcontrols2-qmlplugins"
