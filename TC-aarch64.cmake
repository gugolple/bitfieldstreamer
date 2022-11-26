# Set target system
set(CMAKE_SYSTEM_NAME Linux)
# Set target architecture
set(CMAKE_SYSTEM_PROCESSOR arm)

#set(CMAKE_SYSROOT /home/devel/rasp-pi-rootfs) # If sysroot is available
#set(CMAKE_STAGING_PREFIX /home/devel/stage) # If host path for install is required

#set(tools /home/devel/gcc-4.7-linaro-rpi-gnueabihf) # Expample sysroot
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
