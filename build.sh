export STAGING_DIR=$HOME/git/openwrt/staging_dir
export PATH=$HOME/git/openwrt/staging_dir/toolchain-i386_pentium4_gcc-13.3.0_musl/bin:$PATH
export CROSS_COMPILE=i486-openwrt-linux-musl-
export ARCH=x86
export KDIR=$HOME/git/openwrt/build_dir/target-i386_pentium4_musl/linux-x86_generic/linux-6.6.104

rm -f *.o *.ko

# Build the module
make -C "$KDIR" M="$PWD" CONFIG_IGBE=m modules V=1

