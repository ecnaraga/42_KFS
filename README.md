# KFS

## Prerequisites

[NASM](https://www.nasm.us/)
[NASM Documentation](https://www.nasm.us/xdoc/2.16.03/nasmdoc.pdf)  
[QEMU](https://www.qemu.org/)  
[GCC](https://gcc.gnu.org/)

## Documentation

[OSDev Wiki](https://wiki.osdev.org/Main_Page)  
[GRUB OSDev](https://wiki.osdev.org/GRUB)  
[GRUB](https://www.gnu.org/software/grub/manual/grub/grub.html)  
[Multiboot Specification](https://www.gnu.org/software/grub/manual/multiboot/multiboot.html)  
[Multiboot OSDev](https://wiki.osdev.org/Multiboot)  
[VSCode Debug](https://wiki.osdev.org/User:TheCool1Kevin/VSCode_Debug)  
[++x86 Assembly Instructions reference](https://www.felixcloutier.com/x86/)  
[++James Molloy's Kernel Development Tutorial](https://archive.is/dWJGu)  
[++BKernelDev](http://www.osdever.net/bkerndev/index.php)


## Installing the cross compiler

dependencies:

```bash
sudo apt install build-essential bison flex libgmp3-dev libmpc-dev libmpfr-dev texinfo libisl-dev grub-pc-bin
```

getting binutils:

```bash
wget https://ftp.gnu.org/gnu/binutils/binutils-2.44.tar.gz
mkdir $HOME/src/
tar -xf binutils-2.44.tar.gz
mv binutils-2.44 $HOME/src/
```

### Building

```bash
export PREFIX="$HOME/opt/cross"
export TARGET=i686-elf
export PATH="$PREFIX/bin:$PATH"
```

binutils:

```bash
cd $HOME/src
mkdir build-binutils
cd build-binutils
../binutils-2.44/configure --target=$TARGET --prefix="$PREFIX" --with-sysroot --disable-nls --disable-werror
make -j8
make install
```

gdb:

```bash
wget https://ftp.gnu.org/gnu/gdb/gdb-16.1.tar.gz
tar -xf gdb-16.1.tar.gz
mv gdb-16.1 $HOME/src/
cd $HOME/src/
mkdir build-gdb
cd build-gdb
../gdb-16.1/configure --target=$TARGET --prefix="$PREFIX" --disable-werror
make all-gdb -j8
make install-gdb
```

gcc

```bash
wget https://ftp.gnu.org/gnu/gcc/gcc-14.2.0/gcc-14.2.0.tar.gz
tar -xf gcc-14.2.0.tar.gz
mv gcc-14.2.0 $HOME/src/
cd $HOME/src/
which -- $TARGET-as || echo $TARGET-as is not in the PATH
mkdir build-gcc
cd build-gcc
../gcc-14.2.0/configure --target=$TARGET --prefix="$PREFIX" --disable-nls --enable-languages=c,c++ --without-headers --disable-hosted-libstdcxx
make all-gcc -j8
make all-target-libgcc -j8
make all-target-libstdc++-v3 -j8
make install-gcc
make install-target-libgcc
make install-target-libstdc++-v3
```

using the crosscompiler:

```bash
$HOME/opt/cross/bin/$TARGET-gcc --version
```

exporting in env:

```bash
export PATH="$HOME/opt/cross/bin:$PATH"
```

```bash
i686-elf-                                                                                 i686-elf-addr2line      i686-elf-g++            i686-elf-gcov-dump      i686-elf-ld.bfd         i686-elf-size
i686-elf-ar             i686-elf-gcc            i686-elf-gcov-tool      i686-elf-lto-dump       i686-elf-strings
i686-elf-as             i686-elf-gcc-14.2.0     i686-elf-gdb            i686-elf-nm             i686-elf-strip
i686-elf-c++            i686-elf-gcc-ar         i686-elf-gdb-add-index  i686-elf-objcopy
i686-elf-c++filt        i686-elf-gcc-nm         i686-elf-gprof          i686-elf-objdump
i686-elf-cpp            i686-elf-gcc-ranlib     i686-elf-gstack         i686-elf-ranlib
i686-elf-elfedit        i686-elf-gcov           i686-elf-ld             i686-elf-readelf
```
