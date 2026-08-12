#/bin/sh
set -e

export PREFIX=$THEOS/toolchain/Xcode11.xctoolchain/usr/bin/

make clean
make package FINALPACKAGE=1

export PREFIX=$THEOS/toolchain/Xcode16.xctoolchain/usr/bin/

make clean
make package FINALPACKAGE=1 THEOS_PACKAGE_SCHEME=rootless