# meta-hexametric

Yocto layer for [HexaMetric](https://github.com/HexaMetricLabs/hexametric-core). It supports Yocto 6.0 (`wrynose`).

| Recipe | Contents |
|---|---|
| `hexametric-cli` | Command-line application |
| `hexametric-gui` | Qt Quick desktop application. Needs `meta-qt5` and `meta-oe` |
| `hexametric-core` | Static libraries, headers and CMake package files for other recipes |
| `hexametric-image` | Small console image with the CLI |
| `hexametric-gui-image` | X11 image with the GUI and the CLI |

The GUI recipes are only visible when `meta-qt5` is in `bblayers.conf`. The other recipes only need `openembedded-core`.

## Build and run an image

The [kas](https://kas.readthedocs.io) files download the other layers and configure the build. You need Docker or Podman and [`kas-container`](https://github.com/siemens/kas/blob/5.5/kas-container). Run it from this repository:

```sh
kas-container build kas/hexametric.yml       # CLI
kas-container build kas/hexametric-gui.yml   # GUI and CLI
```

The machine is `qemux86-64`. Set `KAS_MACHINE` to build for another one. The lock files in `kas/` pin the layers. Run `kas-container lock --update kas/hexametric.yml` to update them, and do the same for `kas/hexametric-gui.yml`.

These images are for development: root can log in over SSH without a password. That comes from `kas/hexametric.yml`, not from the image recipes.

Start the image in QEMU, log in as `root` and run `hexametric-cli --help`:

```sh
kas-container shell kas/hexametric.yml -c 'runqemu slirp nographic'
```

## Test

This boots the image in QEMU and runs a calculation in it. For the GUI image it also checks that the GUI starts.

```sh
kas-container shell kas/hexametric.yml -c 'bitbake -c testimage hexametric-image'
kas-container shell kas/hexametric-gui.yml -c 'bitbake -c testimage hexametric-gui-image'
```

## Use the layer in your build

Add the layer to `bblayers.conf` and the application to your image:

```bitbake
IMAGE_INSTALL:append = " hexametric-cli"
```

For the GUI, also add `meta-oe` and `meta-qt5`, and build Qt with fontconfig. Otherwise it doesn't find the installed fonts:

```bitbake
IMAGE_INSTALL:append = " hexametric-gui liberation-fonts"
PACKAGECONFIG_FONTS:pn-qtbase = "fontconfig"
```

To link the library in your own recipe, add `DEPENDS = "hexametric-core"` and use `find_package(hexametric-core CONFIG REQUIRED)` in CMake.

## Maintainer

HexaMetricLabs <contact@supersonicbee.com>. Report problems and send patches as pull requests on [GitHub](https://github.com/HexaMetricLabs/meta-hexametric).
