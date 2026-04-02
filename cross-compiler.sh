#!/bin/bash

export PREFIX="${HOME}/opt/cross"
export TARGET=i686-elf
export PATH="${PREFIX}/bin:${PATH}"

set -e

error_exit() {
    echo "Error: $1"
    exit 1
}

if [ -f "${HOME}/opt/cross/bin/${TARGET}-gcc" ] && "${HOME}/opt/cross/bin/${TARGET}-gcc" --version &>/dev/null; then
    echo "Cross-compiler appears to be already installed. Use --force to reinstall."
    if [ "$1" != "--force" ]; then
        echo "Exiting without making changes."
        exit 0
    fi
fi

sudo apt-get install build-essential bison flex libgmp3-dev libmpc-dev libmpfr-dev texinfo libisl-dev -y || error_exit "Failed to install dependencies"



GCC_VERSION=14.2.0
BINUTILS_VERSION=2.44
GDB_VERSION=16.1

SRC_DIR=${HOME}/src


# Download and extract the source code
mkdir -p ${SRC_DIR}
cd ${SRC_DIR}
if [! -e "gcc-${GCC_VERSION}.tar.xz"]; then
    wget -c https://ftp.gnu.org/gnu/gcc/gcc-${GCC_VERSION}/gcc-${GCC_VERSION}.tar.xz
fi
if [! -e "binutils-${BINUTILS_VERSION}.tar.xz"]; then
    wget -c https://ftp.gnu.org/gnu/binutils/binutils-${BINUTILS_VERSION}.tar.xz
fi
if [! -e "gdb-${GDB_VERSION}.tar.xz"]; then
    wget -c https://ftp.gnu.org/gnu/gdb/gdb-${GDB_VERSION}.tar.xz
fi

tar -xf gcc-${GCC_VERSION}.tar.xz
tar -xf binutils-${BINUTILS_VERSION}.tar.xz
tar -xf gdb-${GDB_VERSION}.tar.xz

# Build binutils
echo "Building binutils"
mkdir -p ${SRC_DIR}/build-binutils
cd ${SRC_DIR}/build-binutils
${SRC_DIR}/binutils-${BINUTILS_VERSION}/configure --target=${TARGET} --prefix="${PREFIX}" --with-sysroot --disable-nls --disable-werror
make -j$(nproc)
make install

# Build gdb
mkdir -p ${SRC_DIR}/build-gdb
cd ${SRC_DIR}/build-gdb
${SRC_DIR}/gdb-${GDB_VERSION}/configure --target=${TARGET} --prefix="${PREFIX}" --disable-werror
make all-gdb -j$(nproc)
make install-gdb

# Build GCC
mkdir -p ${SRC_DIR}/build-gcc
cd ${SRC_DIR}/build-gcc
${SRC_DIR}/gcc-${GCC_VERSION}/configure --target=${TARGET} --prefix="${PREFIX}" --disable-nls --enable-languages=c,c++ --without-headers --disable-hosted-libstdcxx
make all-gcc -j$(nproc)
make all-target-libgcc -j$(nproc)
make all-target-libstdc++-v3 -j$(nproc)
make install-gcc
make install-target-libgcc
make install-target-libstdc++-v3


${HOME}/opt/cross/bin/${TARGET}-gcc --version

echo "to export the new cc path: export PATH=\"\${HOME}/opt/cross/bin:\${PATH}\""