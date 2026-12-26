SUMMARY = "X11 image with hexametric-gui and hexametric-cli"
LICENSE = "MIT"

inherit core-image features_check

REQUIRED_DISTRO_FEATURES = "x11 opengl"

IMAGE_FEATURES += "x11-base"
IMAGE_INSTALL += "hexametric-cli hexametric-gui liberation-fonts"
